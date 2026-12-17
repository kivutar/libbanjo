	/* banjo sound driver */
	/* Joe Kennedy 2024 */
DATA	muvib_jump_table<>+0(SB)/2, $music_update_vibrato_sn<>(SB)
DATA	muvib_jump_table<>+2(SB)/2, $music_update_vibrato_fm<>(SB)
DATA	muvib_jump_table<>+4(SB)/2, $vibratodone<>(SB)
GLOBL	muvib_jump_table<>(SB), RODATA, $6
music_update_vibrato:
	/* flag that we need to update the pitch */
	SET	$CHAN_FLAG_BIT_PITCH_CHANGED, channel_flags(IX)
	/* get channel frequency into de */
	MOVB	channel_freq(IX), E
	MOVB	(channel_freq+1)(IX), D
	/* get address in jump table for this channel type in hl */
	MOVB	channel_type(IX), A
	ADDB	A, A
	/* the table holds the addresses of the handlers */
	MOVW	$muvib_jump_table<>(SB), HL
	ADDB	L, A
	MOVB	A, L
	ADCB	H, A
	SUBB	L, A
	MOVB	A, H
	MOVB	(HL), A
	INCW	HL
	MOVB	(HL), H
	MOVB	A, L
	JMP	(HL)
TEXT	vibratodone<>(SB), $0
muvib_done:
	/* update channel frequency */
	MOVB	E, channel_freq(IX)
	MOVB	D, (channel_freq+1)(IX)
	RET
