	/* banjo sound driver */
	/* Joe Kennedy 2023 */
DATA	music_update_pitch_slide_jump_table<>+0(SB)/2, $slidedone<>(SB)
DATA	music_update_pitch_slide_jump_table<>+2(SB)/2, $music_update_sn_pitch_slide_upward<>(SB)
DATA	music_update_pitch_slide_jump_table<>+4(SB)/2, $music_update_sn_pitch_slide_downward<>(SB)
DATA	music_update_pitch_slide_jump_table<>+6(SB)/2, $music_update_sn_portamento<>(SB)
DATA	music_update_pitch_slide_jump_table<>+8(SB)/2, $slidedone<>(SB)
DATA	music_update_pitch_slide_jump_table<>+10(SB)/2, $music_update_fm_pitch_slide_upward<>(SB)
DATA	music_update_pitch_slide_jump_table<>+12(SB)/2, $music_update_fm_pitch_slide_downward<>(SB)
DATA	music_update_pitch_slide_jump_table<>+14(SB)/2, $music_update_fm_portamento<>(SB)
DATA	music_update_pitch_slide_jump_table<>+16(SB)/2, $slidedone<>(SB)
DATA	music_update_pitch_slide_jump_table<>+18(SB)/2, $slidedone<>(SB)
DATA	music_update_pitch_slide_jump_table<>+20(SB)/2, $slidedone<>(SB)
DATA	music_update_pitch_slide_jump_table<>+22(SB)/2, $slidedone<>(SB)
GLOBL	music_update_pitch_slide_jump_table<>(SB), RODATA, $24
music_update_pitch_slide:
	/* flag that we need to update the pitch */
	SET	$CHAN_FLAG_BIT_PITCH_CHANGED, channel_flags(IX)
	/* get current freq into de */
	MOVB	channel_freq(IX), E
	MOVB	(channel_freq+1)(IX), D
	/* offset into jump table by channel.type * 4 */
	MOVB	channel_type(IX), A
	RLCA
	RLCA
	/* offset into jump table by slide type */
	ADDB	channel_slide_type(IX), A
	/* double it: the table holds addresses */
	ADDB	A, A
	/* get address in table to jump to */
	/* the table holds the addresses of the handlers */
	MOVW	$music_update_pitch_slide_jump_table<>(SB), HL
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
TEXT	slidedone<>(SB), $0
music_update_pitch_slide_done:
	/* update freq with new value */
	MOVB	E, channel_freq(IX)
	MOVB	D, (channel_freq+1)(IX)
	RET
