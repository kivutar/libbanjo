	/* banjo sound driver */
	/* Joe Kennedy 2024 */
	/* include full opll code */
TEXT	music_volume_change_fm<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* update local volume variable */
	INCW	HL
	MOVB	(HL), A
	ANDB	$0xf, A
	MOVB	A, channel_volume(IX)
	/* preserve volume in c */
	MOVB	A, C
	/* don't update chip volume if */
	/* channel is muted, volume macro is active or note-on is false */
	MOVB	channel_flags(IX), A
	XORB	$CHAN_FLAG_NOTE_ON, A
	ANDB	$(CHAN_FLAG_MUTED+CHAN_FLAG_NOTE_ON+CHAN_FLAG_VOLUME_MACRO), A
	JNE	mvc_fm_dont_update_chip
	/* select volume/patch register */
	MOVB	channel_subchannel(IX), A
	ADDB	$0x30, A
	OUTB	A, $OPLL_REG_PORT
	/* get volume back into a */
	/* combine with patch number and write to chip */
	MOVB	C, A
	ORB	channel_fm_patch_shifted(IX), A
	OUTB	A, $OPLL_DATA_PORT
mvc_fm_dont_update_chip:
	INCW	HL
	JMP	music_process_new_line_subloop
TEXT	music_volume_change_fm_drums<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* update local volume variable */
	INCW	HL
	MOVB	(HL), A
	MOVB	A, channel_volume(IX)
	INCW	HL
	JMP	music_process_new_line_subloop
	/* don't include full opll code */
