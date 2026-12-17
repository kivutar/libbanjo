	/* banjo sound driver */
	/* Joe Kennedy 2023 */
	/* a: channel to mute */
_banjo_mute_song_channel:
	/* use a to get an offset into song_channel_ptrs into hl */
	ADDB	A, A
	MOVW	$song_channel_ptrs<>(SB), HL
	ADDB	L, A
	MOVB	A, L
	ADCB	H, A
	SUBB	L, A
	MOVB	A, H
	/* get actual pointer into channel in hl */
	MOVB	(HL), A
	INCW	HL
	MOVB	(HL), H
	MOVB	A, L
	/* this falls through! */
	/* hl: pointer to channel to mute */
music_mute_channel:
	/* mute channel by setting channel.muted = 1 */
	SET	$CHAN_FLAG_BIT_MUTED, (HL)
	/* get chip type */
	INCW	HL
	MOVB	(HL), A
	/* SN */
	CMPB	$CHAN_SN76489, A
	JNE	mmc_check_opll
	/* get subchannel */
	INCW	HL
	MOVB	(HL), A
	ORB	$0x9f, A
	/* get port */
	INCW	HL
	MOVB	(HL), C
	/* write to chip */
	OUTB	A, (C)
	JMP	mmc_done
	/* FM - mute channel by sending key-off */
mmc_check_opll:
	CMPB	$CHAN_OPLL, A
	JNE	mmc_done
	/* get subchannel */
	INCW	HL
	MOVB	(HL), A
	ADDB	$0x20, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	$0, A
	OUTB	A, $OPLL_DATA_PORT
	JMP	mmc_done
mmc_done:
	RET
	/* a: channel to mute */
_banjo_unmute_song_channel:
	/* use a to get an offset into song_channel_ptrs into hl */
	ADDB	A, A
	MOVW	$song_channel_ptrs<>(SB), HL
	ADDB	L, A
	MOVB	A, L
	ADCB	H, A
	SUBB	L, A
	MOVB	A, H
	/* get actual pointer into channel in hl */
	MOVB	(HL), A
	INCW	HL
	MOVB	(HL), H
	MOVB	A, L
	/* unmute channel by setting channel.muted = 0 */
	RES	$CHAN_FLAG_BIT_MUTED, (HL)
	/* get the type of channel */
	INCW	HL
	MOVB	(HL), A
	/* if it's an opll channel we want to restore to instrument */
	CMPB	$CHAN_OPLL, A
	JNE	music_unmute_channel_done
	/* preserve ix and iy */
	PUSHW	IX
	PUSHW	IY
	/* get channel in ix */
	DECW	HL
	PUSHW	HL
	POPW	IX
	/* get song state in iy */
	MOVW	$song_state(SB), IY
	/* change to song bank */
	MOVB	music_state_bank(IY), A
	MOVB	A, SLOT_2_BANK_CHANGE
	/* get the current instrument number for this channel */
	MOVB	channel_instrument_num(IX), A
	CALL	music_instrument_change
	/* restore ix and iy */
	POPW	IY
	POPW	IX
music_unmute_channel_done:
	RET
	/* mute all FM channels by sending key-offs */
music_mute_all_fm:
	MOVB	$9, B
	MOVB	$0x20, D
music_mute_fm_noteoff:
	MOVB	D, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	$0, A
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	INCB	D
	DJNZ	music_mute_fm_noteoff
	RET
	/* mute all SN channels */
	/* writes to both the top SN port for the SMS */
	/* and the port for the second SN in the System E */
	/* on SMS this second SN port just goes to the SN again */
music_mute_all_sn:
	/* mute all psg channels */
	MOVB	$(0x9f|(0<<5)), A
	OUTB	A, $SN76489_PORT
	OUTB	A, $SN76489_2_PORT
	MOVB	$(0x9f|(1<<5)), A
	OUTB	A, $SN76489_PORT
	OUTB	A, $SN76489_2_PORT
	MOVB	$(0x9f|(2<<5)), A
	OUTB	A, $SN76489_PORT
	OUTB	A, $SN76489_2_PORT
	MOVB	$(0x9f|(3<<5)), A
	OUTB	A, $SN76489_PORT
	OUTB	A, $SN76489_2_PORT
	RET
