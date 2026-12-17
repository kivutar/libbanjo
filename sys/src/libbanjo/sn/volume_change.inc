	/* banjo sound driver */
	/* Joe Kennedy 2024 */
TEXT	music_volume_change_sn<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* update local volume variable */
	INCW	HL
	MOVB	(HL), A
	MOVB	A, channel_volume(IX)
	/* preserve volume in c */
	MOVB	A, C
	/* don't update chip volume if */
	/* channel is muted, volume macro is active or note-on is false */
	MOVB	channel_flags(IX), A
	XORB	$CHAN_FLAG_NOTE_ON, A
	ANDB	$(CHAN_FLAG_MUTED+CHAN_FLAG_NOTE_ON+CHAN_FLAG_VOLUME_MACRO), A
	JNE	mvc_sn_dont_update_chip
	/* get volume back into a */
	/* and write it to the chip */
	MOVB	C, A
	MOVB	channel_port(IX), C
	OUTB	A, (C)
mvc_sn_dont_update_chip:
	INCW	HL
	JMP	music_process_new_line_subloop
