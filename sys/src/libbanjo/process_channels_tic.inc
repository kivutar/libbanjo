	/* banjo sound driver */
	/* Joe Kennedy 2023 */
	/* iy: song_state */
	/* ix: channels */
music_process_channels_tic:
	/* number of channels to process */
	MOVB	music_state_channel_count(IY), B
music_process_channels_tic_loop:
	/* check that the note is on and the channel isn't muted */
	MOVB	channel_flags(IX), A
	ANDB	$(CHAN_FLAG_MUTED|CHAN_FLAG_NOTE_ON), A
	CMPB	$CHAN_FLAG_NOTE_ON, A
	JNE	mpct_next_channel
	/* apply volume macro */
	BIT	$CHAN_FLAG_BIT_VOLUME_MACRO, channel_flags(IX)
	JEQ	xc12
	CALL	music_update_volume_macro
xc12:
	/* apply pitch slides/portamento */
	BIT	$CHAN_FLAG_BIT_SLIDE, channel_flags(IX)
	JEQ	xc13
	CALL	music_update_pitch_slide
xc13:
	/* apply vibrato */
	BIT	$CHAN_FLAG_BIT_VIBRATO, channel_flags(IX)
	JEQ	xc14
	CALL	music_update_vibrato
xc14:
	/* check if there's an active arpeggio */
	BIT	$CHAN_FLAG_BIT_ARPEGGIO, channel_flags(IX)
	JEQ	xc15
	CALL	music_update_arpeggio
xc15:
	/* check if we need to update the pitch of this channel */
	BIT	$CHAN_FLAG_BIT_PITCH_CHANGED, channel_flags(IX)
	JEQ	xc16
	CALL	music_update_pitch_registers
xc16:
mpct_next_channel:
	/* next channel */
	MOVW	$sizeof_channel, DE
	ADDW	DE, IX
	DJNZ	music_process_channels_tic_loop
	RET
