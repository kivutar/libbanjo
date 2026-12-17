	/* banjo sound driver */
	/* Joe Kennedy 2023 */
	/* a: song number to queue */
_banjo_queue_song:
	MOVB	A, queue_song<>(SB)
	/* clear loop mode modifier variable */
	MOVB	$0xff, A
	MOVB	A, queue_song_loop<>(SB)
	RET
	/* a: sfx number to queue */
_banjo_queue_sfx:
	MOVB	A, queue_sfx<>(SB)
	/* clear loop mode modifier variable */
	MOVB	$0xff, A
	MOVB	A, queue_sfx_loop<>(SB)
	RET
	/* a: loop mode for queued sfx */
_banjo_queue_song_loop_mode:
	MOVB	A, queue_song_loop<>(SB)
	RET
	/* a: loop mode for queued sfx */
_banjo_queue_sfx_loop_mode:
	MOVB	A, queue_sfx_loop<>(SB)
	RET
music_handle_sfx_queue:
	MOVB	queue_sfx<>(SB), A
	/* get address of queued sfx in table */
	/* (multiply a by 4 and add to hl) */
	MOVW	sfx_table_ptr<>(SB), HL
	ADDB	A, A
	ADDB	A, A
	ADDB	L, A
	MOVB	A, L
	ADCB	H, A
	SUBB	L, A
	MOVB	A, H
	/* check priority of current sfx vs new priority */
	/* don't play if if the priority is lower */
	MOVB	sfx_priority<>(SB), A
	MOVB	A, B
	MOVB	(HL), A
	CMPB	B, A
	JCS	mhsfq_done
	/* update priority variable */
	MOVB	B, A
	MOVB	A, sfx_priority<>(SB)
	/* get bank and change slot 2 bank to this bank */
	INCW	HL
	MOVB	(HL), A
	MOVB	A, SLOT_2_BANK_CHANGE
	/* keep it in c */
	MOVB	A, C
	/* get address of sfx into hl */
	INCW	HL
	MOVB	(HL), A
	INCW	HL
	MOVB	(HL), H
	MOVB	A, L
	/* check if it's a valid song from the header */
	MOVB	(HL), A
	CMPB	$BANJO_MAGIC_BYTE, A
	JNE	mhsfq_done
	MOVB	queue_sfx_loop<>(SB), A
	MOVB	A, B
	MOVW	$sfx_channel(SB), IX
	MOVW	$sfx_state(SB), IY
	CALL	music_play
	/* sfx is now playing */
	MOVB	$1, A
	MOVB	A, sfx_playing<>(SB)
mhsfq_done:
	MOVB	$0xff, A
	MOVB	A, queue_sfx<>(SB)
	RET
music_handle_song_queue:
	/* check whether a song has been queued */
	MOVB	queue_song<>(SB), A
	/* add offset to song table */
	MOVW	song_table_ptr<>(SB), HL
	ADDB	A, A
	ADDB	A, A
	ADDB	L, A
	MOVB	A, L
	ADCB	H, A
	SUBB	L, A
	MOVB	A, H
	/* get bank and change slot 2 bank to this bank */
	INCW	HL
	MOVB	(HL), A
	MOVB	A, SLOT_2_BANK_CHANGE
	/* keep it in c */
	MOVB	A, C
	/* get address of song into hl */
	INCW	HL
	MOVB	(HL), A
	INCW	HL
	MOVB	(HL), H
	MOVB	A, L
	/* check if it's a valid song from the header */
	MOVB	(HL), A
	CMPB	$BANJO_MAGIC_BYTE, A
	JNE	mhsoq_done
	/* get channnel count */
	/* abort if this song uses > CHANNEL_COUNT */
	INCW	HL
	INCW	HL
	MOVB	$CHANNEL_COUNT, A
	CMPB	(HL), A
	JCC	xr7
	RET
xr7:
	/* move pointer back */
	DECW	HL
	DECW	HL
	MOVB	queue_song_loop<>(SB), A
	MOVB	A, B
	MOVW	$song_channels(SB), IX
	MOVW	$song_state(SB), IY
	CALL	music_play
	/* song is now playing */
	MOVB	$1, A
	MOVB	A, song_playing<>(SB)
mhsoq_done:
	/* clear song queue */
	MOVB	$0xff, A
	MOVB	A, queue_song<>(SB)
	RET
