	/* banjo sound driver */
	/* Joe Kennedy 2023 */
	/* stop the currently playing song and mute all channels */
_banjo_song_stop:
	/* do nothing if a song isn't playing */
	MOVB	song_playing<>(SB), A
	ORB	A, A
	JNE	xr8
	RET
xr8:
	MOVW	$song_state(SB), IY
	/* does this song have fm channels? if so, mute them */
	MOVB	music_state_has_fm(IY), A
	ORB	music_state_has_fm_drums(IY), A
	JEQ	xc9
	CALL	music_mute_all_fm
xc9:
	/* does this song have sn channels? if so, mute them */
	BIT	$0, music_state_has_sn(IY)
	JEQ	xc10
	CALL	music_mute_all_sn
xc10:
	MOVB	$0, A
	MOVB	A, song_playing<>(SB)
	RET
	/* stop the currently playing sfx, muting its channel */
	/* if a song is playing, unmute the corresponding channel */
_banjo_sfx_stop:
	/* do nothing if an sfx isn't playing */
	MOVB	sfx_playing<>(SB), A
	ORB	A, A
	JEQ	banjo_sfx_stop_done
	/* mute the sfx channel */
	MOVW	$sfx_channel(SB), HL
	CALL	music_mute_channel
	/* check if a song is playing */
	MOVB	song_playing<>(SB), A
	ORB	A, A
	JEQ	banjo_sfx_stop_done
	/* get the sfx channel */
	MOVW	$sfx_state(SB), IY
	MOVB	music_state_sfx_channel(IY), A
	/* unmute the channel in the song */
	CALL	_banjo_unmute_song_channel
banjo_sfx_stop_done:
	MOVB	$0, A
	MOVB	A, sfx_playing<>(SB)
	MOVB	A, sfx_priority<>(SB)
	RET
