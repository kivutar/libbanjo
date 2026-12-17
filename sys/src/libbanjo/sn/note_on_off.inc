	/* banjo sound driver */
	/* Joe Kennedy 2023 */
	/* b  : current channel number */
	/* hl : pointer to current instruction in pattern */
	/* ix : channel pointer */
	/* iy : pointer to music state */
TEXT	music_sn_note_on<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* update note-on status */
	SET	$CHAN_FLAG_BIT_NOTE_ON, channel_flags(IX)
	/* update volume level on chip */
	MOVB	channel_volume(IX), A
	MOVB	channel_port(IX), C
	OUTB	A, (C)
	/* update midi number field */
	INCW	HL
	MOVB	(HL), A
	MOVB	A, channel_midi_note(IX)
	/* multiply note number by 2 to get offset into lookup table */
	MOVW	$sn_tone_lookup<>(SB), DE
	ADDB	A, A
	ADDB	E, A
	MOVB	A, E
	ADCB	D, A
	SUBB	E, A
	MOVB	A, D
	/* decide where to put fnum depending on portamento mode */
	MOVB	channel_slide_type(IX), A
	CMPB	$SLIDE_TYPE_PORTA, A
	JEQ	msnno_portamento
msnno_no_portamento:
	/* reset current vibrato level */
	MOVB	$VIBRATO_CENTRE, channel_vibrato_current(IX)
	/* portamento off, put fnum in freq */
	MOVB	(DE), A
	MOVB	A, channel_freq(IX)
	INCW	DE
	MOVB	(DE), A
	MOVB	A, (channel_freq+1)(IX)
	JMP	msnno_done
msnno_portamento:
	/* portamento on, put fnum in target_freq */
	MOVB	(DE), A
	MOVB	A, channel_target_freq(IX)
	INCW	DE
	MOVB	(DE), A
	MOVB	A, (channel_target_freq+1)(IX)
	DECW	DE
	/* check high byte of freq */
	/* if it's 0xff that implies no notes have played so far */
	/* so we write to freq too */
	MOVB	(channel_freq+1)(IX), A
	CMPB	$0xff, A
	JEQ	msnno_no_portamento
msnno_done:
	INCW	HL
	JMP	music_process_new_line_subloop
	/* b  : current channel number */
	/* hl : pointer to current instruction in pattern */
	/* ix : pointer to current channel */
	/* iy : pointer to music state */
TEXT	music_sn_note_off<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* clear note on flag */
	RES	$CHAN_FLAG_BIT_NOTE_ON, channel_flags(IX)
	/* get channel (already shifted to the correct position) */
	MOVB	channel_subchannel(IX), A
	/* set latch = 1, type = volume, volume = 0 */
	ORB	$0x9f, A
	MOVB	channel_port(IX), C
	OUTB	A, (C)
	INCW	HL
	JMP	music_process_new_line_subloop
