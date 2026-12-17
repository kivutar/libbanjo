	/* banjo sound driver */
	/* Joe Kennedy 2023 */
	/* include full opll code */
	/* bits which correspond to noteons in rhythm register */
DATA	fm_drum_triggers<>+0(SB)/1, $0x10
DATA	fm_drum_triggers<>+1(SB)/1, $0x08
DATA	fm_drum_triggers<>+2(SB)/1, $0x04
DATA	fm_drum_triggers<>+3(SB)/1, $0x02
DATA	fm_drum_triggers<>+4(SB)/1, $0x01
GLOBL	fm_drum_triggers<>(SB), RODATA, $5
DATA	fm_drum_pitch_registers<>+0(SB)/1, $0x16
DATA	fm_drum_pitch_registers<>+1(SB)/1, $0x17
DATA	fm_drum_pitch_registers<>+2(SB)/1, $0x18
DATA	fm_drum_pitch_registers<>+3(SB)/1, $0x18
DATA	fm_drum_pitch_registers<>+4(SB)/1, $0x17
GLOBL	fm_drum_pitch_registers<>(SB), RODATA, $5
DATA	fm_drum_volume_masks<>+0(SB)/1, $0xf0
DATA	fm_drum_volume_masks<>+1(SB)/1, $0xf0
DATA	fm_drum_volume_masks<>+2(SB)/1, $0x0f
DATA	fm_drum_volume_masks<>+3(SB)/1, $0xf0
DATA	fm_drum_volume_masks<>+4(SB)/1, $0x0f
GLOBL	fm_drum_volume_masks<>(SB), RODATA, $5
music_set_default_fm_drum_pitches:
	/* tom? */
	MOVB	$0x16, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	$0x20, A
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	MOVB	$0x26, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	$0x05, A
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	/* snare? */
	MOVB	$0x17, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	$0x50, A
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	MOVB	$0x27, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	$0x05, A
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	/* kick? */
	MOVB	$0x18, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	$0xc0, A
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	MOVB	$0x28, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	$0x01, A
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	RET
	/* don't include full opll code */
