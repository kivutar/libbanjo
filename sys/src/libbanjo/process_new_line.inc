	/* banjo sound driver */
	/* Joe Kennedy 2023 */
	/* ix: channels */
	/* iy: state */
music_process_new_line:
	/* number of channels to process */
	MOVB	music_state_channel_count(IY), B
music_process_new_line_loop:
	/* don't do anything if line_wait > 0 */
	MOVB	channel_line_wait(IX), A
	ORB	A, A
	JEQ	mpnll_no_line_wait
	/* update line_wait value */
	DECB	A
	MOVB	A, channel_line_wait(IX)
	/* move to next channel or finish */
	MOVW	$sizeof_channel, DE
	ADDW	DE, IX
	DJNZ	music_process_new_line_loop
	RET
mpnll_no_line_wait:
	/* get current pattern pointer for this channel */
	MOVB	channel_pattern_ptr(IX), L
	MOVB	(channel_pattern_ptr+1)(IX), H
music_process_new_line_subloop:
	/* get command */
	MOVB	(HL), A
	/* is the end of this line for this channel? (bit 7 set, a >= 0x80) */
	/* if not, use jump table */
	BIT	$7, A
	JEQ	mpnl_use_jump_table
	/* end of this line reached */
	/* get line_wait amount and set it in channel */
	ANDB	$0x7f, A
	MOVB	A, channel_line_wait(IX)
	/* store the pointer to the next command */
	INCW	HL
	MOVB	L, channel_pattern_ptr(IX)
	MOVB	H, (channel_pattern_ptr+1)(IX)
	/* move to next channel */
	MOVW	$sizeof_channel, DE
	ADDW	DE, IX
	/* decrease b, start processing next channel if it's > 0 */
	DJNZ	music_process_new_line_loop
	/* last channel processed, we're done */
	RET
	/* if not, process the command */
mpnl_use_jump_table:
	/* preserve pattern pointer (currently in hl) in de */
	/* we want to use hl's ability to jump */
	XCHGW	DE, HL
	/* offset in the table is command num * 2 */
	ADDB	A, A
	/* use it to offset into the jump table */
	/* note we still need to restore hl from de after the jump! */
	/* the table holds the addresses of the handlers */
	MOVW	$music_process_jump_table<>(SB), HL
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
DATA	music_process_jump_table<>+0(SB)/2, $mpnl_note_on<>(SB)
DATA	music_process_jump_table<>+2(SB)/2, $mpnl_note_off<>(SB)
DATA	music_process_jump_table<>+4(SB)/2, $mpnl_instrument_change<>(SB)
DATA	music_process_jump_table<>+6(SB)/2, $mpnl_volume_change<>(SB)
DATA	music_process_jump_table<>+8(SB)/2, $mpnl_fm_drum<>(SB)
DATA	music_process_jump_table<>+10(SB)/2, $mpnl_noise_mode<>(SB)
DATA	music_process_jump_table<>+12(SB)/2, $mpnl_pitch_slide_up<>(SB)
DATA	music_process_jump_table<>+14(SB)/2, $mpnl_pitch_slide_down<>(SB)
DATA	music_process_jump_table<>+16(SB)/2, $mpnl_portamento<>(SB)
DATA	music_process_jump_table<>+18(SB)/2, $mpnl_slide_off<>(SB)
DATA	music_process_jump_table<>+20(SB)/2, $mpnl_arpeggio<>(SB)
DATA	music_process_jump_table<>+22(SB)/2, $mpnl_arpeggio_off<>(SB)
DATA	music_process_jump_table<>+24(SB)/2, $mpnl_vibrato<>(SB)
DATA	music_process_jump_table<>+26(SB)/2, $mpnl_vibrato_off<>(SB)
DATA	music_process_jump_table<>+28(SB)/2, $mpnl_legato_on<>(SB)
DATA	music_process_jump_table<>+30(SB)/2, $mpnl_legato_off<>(SB)
DATA	music_process_jump_table<>+32(SB)/2, $mpnl_game_gear_pan<>(SB)
GLOBL	music_process_jump_table<>(SB), RODATA, $34
DATA	music_process_note_on_jump_table<>+0(SB)/2, $music_sn_note_on<>(SB)
DATA	music_process_note_on_jump_table<>+2(SB)/2, $music_fm_note_on<>(SB)
DATA	music_process_note_on_jump_table<>+4(SB)/2, $music_fm_drums_note_on<>(SB)
GLOBL	music_process_note_on_jump_table<>(SB), RODATA, $6
DATA	music_process_note_off_jump_table<>+0(SB)/2, $music_sn_note_off<>(SB)
DATA	music_process_note_off_jump_table<>+2(SB)/2, $music_fm_note_off<>(SB)
DATA	music_process_note_off_jump_table<>+4(SB)/2, $music_fm_drums_note_off<>(SB)
GLOBL	music_process_note_off_jump_table<>(SB), RODATA, $6
DATA	music_process_volume_change_jump_table<>+0(SB)/2, $music_volume_change_sn<>(SB)
DATA	music_process_volume_change_jump_table<>+2(SB)/2, $music_volume_change_fm<>(SB)
DATA	music_process_volume_change_jump_table<>+4(SB)/2, $music_volume_change_fm_drums<>(SB)
GLOBL	music_process_volume_change_jump_table<>(SB), RODATA, $6
TEXT	mpnl_note_on<>(SB), $0
	/* check if the channel is muted */
	BIT	$CHAN_FLAG_BIT_MUTED, channel_flags(IX)
	JEQ	mpnl_note_on_not_muted
	/* restore original hl */
	XCHGW	DE, HL
	/* don't do anything if channel muted */
	INCW	HL
	INCW	HL
	JMP	music_process_new_line_subloop
mpnl_note_on_not_muted:
	/* reset volume macro position and pointer if we have one */
	MOVB	channel_volume_macro_len(IX), A
	ORB	A, A
	JEQ	music_process_new_line_no_volume_macro
	/* don't reset the volume macro position if legato is on */
	BIT	$CHAN_FLAG_BIT_LEGATO, channel_flags(IX)
	JNE	music_process_new_line_no_volume_macro
	/* subtract current macro position from the */
	/* volume macro pointer address to reset it */
	/* to the start */
	MOVB	channel_volume_macro_ptr(IX), A
	SUBB	channel_volume_macro_pos(IX), A
	MOVB	A, channel_volume_macro_ptr(IX)
	/* reset pos with c = 0 so we can use */
	/* c = 0 again with sbc */
	MOVB	$0, C
	MOVB	C, channel_volume_macro_pos(IX)
	/* update the upper byte of the macro's address */
	MOVB	(channel_volume_macro_ptr+1)(IX), A
	SBCB	C, A
	MOVB	A, (channel_volume_macro_ptr+1)(IX)
music_process_new_line_no_volume_macro:
	/* mark pitch as requiring update */
	SET	$CHAN_FLAG_BIT_PITCH_CHANGED, channel_flags(IX)
	/* different note-on procedures per-channel type */
	/* they should all do */
	/* jp music_process_new_line_subloop */
	/* when they're done */
	/* get channel_type * 2 */
	MOVB	channel_type(IX), A
	ADDB	A, A
	/* add to jump table */
	/* note we still need to restore hl from de after the jump! */
	/* the table holds the addresses of the handlers */
	MOVW	$music_process_note_on_jump_table<>(SB), HL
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
TEXT	mpnl_note_off<>(SB), $0
	/* check if the channel is muted */
	BIT	$CHAN_FLAG_BIT_MUTED, channel_flags(IX)
	JEQ	mpnl_note_off_not_muted
	/* restore original hl */
	XCHGW	DE, HL
	/* don't do anything if channel muted */
	INCW	HL
	JMP	music_process_new_line_subloop
mpnl_note_off_not_muted:
	/* different note-off procedures per-channel type */
	/* they should all do */
	/* jp music_process_new_line_subloop */
	/* when they're done */
	/* get channel_type * 2 */
	MOVB	channel_type(IX), A
	ADDB	A, A
	/* add to jump table */
	/* note we still need to restore hl from de after the jump! */
	/* the table holds the addresses of the handlers */
	MOVW	$music_process_note_off_jump_table<>(SB), HL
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
TEXT	mpnl_instrument_change<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* check if the channel is muted */
	BIT	$CHAN_FLAG_BIT_MUTED, channel_flags(IX)
	JEQ	mpnl_instrument_change_not_muted
	/* don't do anything if it is */
	INCW	HL
	INCW	HL
	JMP	music_process_new_line_subloop
mpnl_instrument_change_not_muted:
	/* get current instrument */
	MOVB	channel_instrument_num(IX), A
	MOVB	A, C
	/* get new instrument */
	INCW	HL
	MOVB	(HL), A
	/* don't do anything if the instrument number is the same */
	CMPB	C, A
	JEQ	mpnl_instrument_change_done
	/* exchange de and hl so we can use "ld r, (hl)"" instructions */
	XCHGW	DE, HL
	/* update the instrument */
	CALL	music_instrument_change
	/* restore original hl */
	XCHGW	DE, HL
mpnl_instrument_change_done:
	INCW	HL
	JMP	music_process_new_line_subloop
TEXT	mpnl_volume_change<>(SB), $0
	/* get channel_type * 2 */
	MOVB	channel_type(IX), A
	ADDB	A, A
	/* add to jump table */
	/* note we still need to restore hl from de after the jump! */
	/* the table holds the addresses of the handlers */
	MOVW	$music_process_volume_change_jump_table<>(SB), HL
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
TEXT	mpnl_fm_drum<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* check if the channel is muted */
	BIT	$CHAN_FLAG_BIT_MUTED, channel_flags(IX)
	JEQ	mpnl_fm_drum_not_muted
	/* don't do anything if it is */
	INCW	HL
	INCW	HL
	JMP	music_process_new_line_subloop
mpnl_fm_drum_not_muted:
	JMP	music_fm_drum_change
TEXT	mpnl_noise_mode<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* check if the channel is muted */
	BIT	$CHAN_FLAG_BIT_MUTED, channel_flags(IX)
	JEQ	mpnl_noise_mode_not_muted
	/* don't do anything if it is */
	INCW	HL
	INCW	HL
	JMP	music_process_new_line_subloop
mpnl_noise_mode_not_muted:
	MOVB	channel_port(IX), C
	/* update noise mode */
	INCW	HL
	MOVB	(HL), A
	OUTB	A, (C)
	/* store for later */
	MOVB	A, music_state_noise_mode(IY)
	INCW	HL
	JMP	music_process_new_line_subloop
TEXT	mpnl_pitch_slide_up<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* get slide amount and store it for later */
	INCW	HL
	MOVB	(HL), A
	MOVB	A, channel_slide_amount(IX)
	/* set slide_type = 1 */
	MOVB	$SLIDE_TYPE_UP, channel_slide_type(IX)
	/* set pitch slide flag */
	SET	$CHAN_FLAG_BIT_SLIDE, channel_flags(IX)
	INCW	HL
	JMP	music_process_new_line_subloop
TEXT	mpnl_pitch_slide_down<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* get slide amount and store it for later */
	INCW	HL
	MOVB	(HL), A
	MOVB	A, channel_slide_amount(IX)
	/* set slide_type = 2 */
	MOVB	$SLIDE_TYPE_DOWN, channel_slide_type(IX)
	/* set pitch slide flag */
	SET	$CHAN_FLAG_BIT_SLIDE, channel_flags(IX)
	INCW	HL
	JMP	music_process_new_line_subloop
TEXT	mpnl_portamento<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* load portamento amount */
	INCW	HL
	MOVB	(HL), A
	MOVB	A, channel_slide_amount(IX)
	/* set slide_type = 3 */
	MOVB	$SLIDE_TYPE_PORTA, channel_slide_type(IX)
	/* set pitch slide flag */
	SET	$CHAN_FLAG_BIT_SLIDE, channel_flags(IX)
	INCW	HL
	JMP	music_process_new_line_subloop
TEXT	mpnl_slide_off<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* clear arpeggio */
	MOVB	$0, channel_slide_amount(IX)
	MOVB	$0, channel_slide_type(IX)
	/* clear arpeggio flag */
	RES	$CHAN_FLAG_BIT_SLIDE, channel_flags(IX)
	INCW	HL
	JMP	music_process_new_line_subloop
TEXT	mpnl_arpeggio<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* load arpeggio offsets */
	INCW	HL
	MOVB	(HL), A
	MOVB	A, channel_arpeggio(IX)
	/* set arpeggio position to 0 */
	MOVB	$0, channel_arpeggio_pos(IX)
	/* set arpeggio flag */
	SET	$CHAN_FLAG_BIT_ARPEGGIO, channel_flags(IX)
	INCW	HL
	JMP	music_process_new_line_subloop
TEXT	mpnl_arpeggio_off<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* clear arpeggio */
	MOVB	$0, channel_arpeggio_pos(IX)
	MOVB	$0, channel_arpeggio(IX)
	/* clear arpeggio flag */
	RES	$CHAN_FLAG_BIT_ARPEGGIO, channel_flags(IX)
	INCW	HL
	JMP	music_process_new_line_subloop
TEXT	mpnl_vibrato<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* initialise vibrato counter */
	MOVB	$0, channel_vibrato_counter(IX)
	/* get vibrato counter add amount */
	INCW	HL
	MOVB	(HL), A
	MOVB	A, channel_vibrato_counter_add(IX)
	/* if vibrato is already happening we don't want to reset the current vibrato amplitude */
	/* as it would effectively make the current freq into the new centre pitch */
	BIT	$CHAN_FLAG_BIT_VIBRATO, channel_flags(IX)
	JNE	mpnl_dont_reset_vibrato
	/* initialise vibrato_current to VIBRATO_CENTRE (equivalent to 0 vibrato) */
	MOVB	$VIBRATO_CENTRE, channel_vibrato_current(IX)
mpnl_dont_reset_vibrato:
	/* load full vibrato amplitude plus VIBRATO_CENTRE offset into vibrato_target */
	INCW	HL
	MOVB	(HL), A
	ADDB	$VIBRATO_CENTRE, A
	MOVB	A, channel_vibrato_target(IX)
	/* set vibrato flag */
	SET	$CHAN_FLAG_BIT_VIBRATO, channel_flags(IX)
	INCW	HL
	JMP	music_process_new_line_subloop
TEXT	mpnl_vibrato_off<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* move past this instruction */
	INCW	HL
	/* check whether this channel has vibrato */
	BIT	$CHAN_FLAG_BIT_VIBRATO, channel_flags(IX)
	JEQ	music_process_new_line_subloop
	/* clear vibrato flag */
	RES	$CHAN_FLAG_BIT_VIBRATO, channel_flags(IX)
	/* mark pitch as requiring update */
	SET	$CHAN_FLAG_BIT_PITCH_CHANGED, channel_flags(IX)
	/* get current vibrato offset and */
	/* subtract VIBRATO_CENTRE so it's now a */
	/* two's complement number */
	MOVB	channel_vibrato_current(IX), A
	SUBB	$VIBRATO_CENTRE, A
	/* undo the vibrato offset to return to the original note */
	/* is the value positive or negative? */
	BIT	$7, A
	JNE	mpnl_vo_neg
	ADDB	channel_freq(IX), A
	MOVB	A, channel_freq(IX)
	MOVB	$0, A
	ADCB	(channel_freq+1)(IX), A
	MOVB	A, (channel_freq+1)(IX)
	JMP	music_process_new_line_subloop
mpnl_vo_neg:
	NEGB	A
	MOVB	A, C
	MOVB	channel_freq(IX), A
	SUBB	C, A
	MOVB	A, channel_freq(IX)
	MOVB	(channel_freq+1)(IX), A
	SBCB	$0, A
	MOVB	A, (channel_freq+1)(IX)
	JMP	music_process_new_line_subloop
TEXT	mpnl_legato_on<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* switch legato flag on */
	SET	$CHAN_FLAG_BIT_LEGATO, channel_flags(IX)
	INCW	HL
	JMP	music_process_new_line_subloop
TEXT	mpnl_legato_off<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* switch legato flag off */
	RES	$CHAN_FLAG_BIT_LEGATO, channel_flags(IX)
	INCW	HL
	JMP	music_process_new_line_subloop
TEXT	mpnl_game_gear_pan<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* get pan value */
	INCW	HL
	MOVB	(HL), C
	/* get pan mask */
	INCW	HL
	MOVB	(HL), A
	/* mask off current music state pan value */
	ANDB	music_state_panning(IY), A
	/* update with new pan value */
	ORB	C, A
	MOVB	A, music_state_panning(IY)
	MOVB	A, C
	/* check if we're in game gear mode */
	MOVB	banjo_game_gear_mode(SB), A
	CMPB	$1, A
	JNE	mpnl_game_gear_pan_muted
	/* update chip if this channel isn't muted */
	BIT	$CHAN_FLAG_BIT_MUTED, channel_flags(IX)
	JNE	mpnl_game_gear_pan_muted
	MOVB	C, A
	OUTB	A, $GAME_GEAR_PAN_PORT
mpnl_game_gear_pan_muted:
	INCW	HL
	JMP	music_process_new_line_subloop
mpnl_instruction_check_done:
	/* restore original hl */
	XCHGW	DE, HL
	INCW	HL
	JMP	music_process_new_line_subloop
