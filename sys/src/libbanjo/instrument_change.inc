	/* banjo sound driver */
	/* Joe Kennedy 2023 */
	/* ix: channel */
	/* iy: state */
	/* a: new instrument number */
music_instrument_change:
	/* store the new instrument number in the channel */
	MOVB	A, channel_instrument_num(IX)
	/* get pointer to instrument address table in hl */
	MOVB	music_state_instrument_ptrs(IY), L
	MOVB	(music_state_instrument_ptrs+1)(IY), H
	/* offset to get instrument pointer by adding instrument_num * 2 to de */
	ADDB	A, A
	ADDB	L, A
	MOVB	A, L
	ADCB	H, A
	SUBB	L, A
	MOVB	A, H
	/* get pointer to instrument into de */
	MOVB	(HL), A
	INCW	HL
	MOVB	(HL), H
	MOVB	A, L
	/* volume macro */
	/* set initial macro position */
	MOVB	$0, channel_volume_macro_pos(IX)
	/* copy over macro info */
	MOVB	(HL), A
	MOVB	A, channel_volume_macro_len(IX)
	/* check if volume_macro_len > 0 */
	ORB	A, A
	JEQ	mic_no_volume_macro
	INCW	HL
	MOVB	(HL), A
	MOVB	A, channel_volume_macro_loop(IX)
	INCW	HL
	MOVB	(HL), A
	MOVB	A, channel_volume_macro_ptr(IX)
	INCW	HL
	MOVB	(HL), A
	MOVB	A, (channel_volume_macro_ptr+1)(IX)
	/* set volume macro flag */
	SET	$CHAN_FLAG_BIT_VOLUME_MACRO, channel_flags(IX)
	JMP	mic_volume_macro_done
mic_no_volume_macro:
	INCW	HL
	INCW	HL
	INCW	HL
	MOVB	$0, channel_volume_macro_loop(IX)
	MOVB	$0, channel_volume_macro_ptr(IX)
	MOVB	$0, (channel_volume_macro_ptr+1)(IX)
	/* clear volume macro flag */
	RES	$CHAN_FLAG_BIT_VOLUME_MACRO, channel_flags(IX)
mic_volume_macro_done:
	/* check if this is a normal fm channel, skip ahead if it's not */
	MOVB	channel_type(IX), A
	CMPB	$CHAN_OPLL, A
	JNE	music_instrument_change_done
	/* it is an fm instrument, store the patch number shifted left by 4 */
	INCW	HL
	MOVB	(HL), A
	MOVB	A, channel_fm_patch_shifted(IX)
	/* if it's patch 0, update the fm registers with the custom patch data */
	/* otherwise we're done */
	ORB	A, A
	JNE	music_instrument_change_done
	/* load custom patch */
	INCW	HL
	/* start register number */
	MOVB	$0x00, C
music_instrument_change_fm_patch:
	MOVB	C, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	(HL), A
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	/* next register and next patch data */
	INCW	HL
	INCB	C
	/* reached the last register? */
	MOVB	$0x08, A
	CMPB	C, A
	JNE	music_instrument_change_fm_patch
music_instrument_change_done:
	RET
	/* hl: music instruction pointer */
music_fm_drum_change:
	/* get instrument number in a */
	INCW	HL
	MOVB	(HL), A
	MOVB	A, channel_instrument_num(IX)
	/* preserve hl in de */
	XCHGW	DE, HL
	/* get pointer to pointer to instrument in hl */
	MOVB	music_state_instrument_ptrs(IY), L
	MOVB	(music_state_instrument_ptrs+1)(IY), H
	/* double it to get offset into instrument pointers */
	ADDB	A, A
	/* apply offset */
	ADDB	L, A
	MOVB	A, L
	ADCB	H, A
	SUBB	L, A
	MOVB	A, H
	/* get instrument pointer into hl */
	MOVB	(HL), A
	INCW	HL
	MOVB	(HL), H
	/* move hl along to fm patch data */
	ADDB	$4, A
	MOVB	A, L
	ADCB	H, A
	SUBB	L, A
	MOVB	A, H
	/* restore hl from de */
	/* pointer to fm data now in de */
	XCHGW	DE, HL
	/* is this a fixed-frequency patch? */
	MOVB	(DE), A
	CMPB	$0xff, A
	JEQ	music_fm_drum_change_fixed_freq
	/* not fixed freq */
	MOVB	channel_fm_drum_trigger(IX), A
	ANDB	$0x1f, A
	MOVB	A, channel_fm_drum_trigger(IX)
	JMP	music_fm_drum_change_done
music_fm_drum_change_fixed_freq:
	/* enable fixed pitch mode on drum trigger */
	MOVB	channel_fm_drum_trigger(IX), A
	ORB	$0x20, A
	MOVB	A, channel_fm_drum_trigger(IX)
	/* fixed pitch fnums and blocks */
	INCW	DE
	/* kick? */
	MOVB	$0x16, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	(DE), A
	OUTB	A, $OPLL_DATA_PORT
	INCW	DE
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	MOVB	$0x26, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	(DE), A
	OUTB	A, $OPLL_DATA_PORT
	INCW	DE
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
	MOVB	(DE), A
	OUTB	A, $OPLL_DATA_PORT
	INCW	DE
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	MOVB	$0x27, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	(DE), A
	OUTB	A, $OPLL_DATA_PORT
	INCW	DE
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	/* tom? */
	MOVB	$0x18, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	(DE), A
	OUTB	A, $OPLL_DATA_PORT
	INCW	DE
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	MOVB	$0x28, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	(DE), A
	OUTB	A, $OPLL_DATA_PORT
music_fm_drum_change_done:
	INCW	HL
	JMP	music_process_new_line_subloop
