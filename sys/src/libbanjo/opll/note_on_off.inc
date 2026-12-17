	/* banjo sound driver */
	/* Joe Kennedy 2023 */
	/* include full opll code */
	/* b  : current channel number */
	/* hl : pointer to current instruction in pattern */
	/* ix : pointer to current channel */
	/* iy : pointer to music state */
TEXT	music_fm_note_on<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* send note off if there's a note currently playing and we're not playing legato */
	BIT	$CHAN_FLAG_BIT_NOTE_ON, channel_flags(IX)
	JEQ	mufm_no_legato_done
	BIT	$CHAN_FLAG_BIT_LEGATO, channel_flags(IX)
	JNE	mufm_no_legato_done
	/* send note off */
	MOVB	channel_subchannel(IX), A
	ADDB	$0x20, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	(channel_freq+1)(IX), A
	ANDB	$0xf, A
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
mufm_no_legato_done:
	/* select volume and instrument register to write to */
	MOVB	channel_subchannel(IX), A
	ADDB	$0x30, A
	OUTB	A, $OPLL_REG_PORT
	/* volume */
	MOVB	channel_volume(IX), A
	ANDB	$0xf, A
	/* combine with shifted patch number */
	ORB	channel_fm_patch_shifted(IX), A
	/* write data */
	OUTB	A, $OPLL_DATA_PORT
	/* update note on status */
	SET	$CHAN_FLAG_BIT_NOTE_ON, channel_flags(IX)
	/* update midi number field */
	INCW	HL
	MOVB	(HL), A
	MOVB	A, channel_midi_note(IX)
	/* look up tone data by note number */
	MOVW	$fm_tone_lookup<>(SB), DE
	ADDB	A, A
	ADDB	E, A
	MOVB	A, E
	ADCB	D, A
	SUBB	E, A
	MOVB	A, D
	/* check whether portamento is enabled so */
	/* we need to store the fnum in target frequency instead */
	MOVB	channel_slide_type(IX), A
	CMPB	$SLIDE_TYPE_PORTA, A
	JEQ	mfmno_portamento
mfmno_no_portamento:
	/* reset current vibrato level */
	MOVB	$VIBRATO_CENTRE, channel_vibrato_current(IX)
	/* store lower byte of fnum */
	MOVB	(DE), A
	MOVB	A, channel_freq(IX)
	/* store octave and 9th bit of f number */
	INCW	DE
	MOVB	(DE), A
	MOVB	A, (channel_freq+1)(IX)
	JMP	mfmno_done
mfmno_portamento:
	/* store lower byte of fnum */
	MOVB	(DE), A
	MOVB	A, channel_target_freq(IX)
	/* store octave and 9th bit of f number */
	INCW	DE
	MOVB	(DE), A
	MOVB	A, (channel_target_freq+1)(IX)
	/* check high byte of freq */
	/* if it's 0xff that implies no notes have played so far */
	/* so we write to freq too */
	MOVB	(channel_freq+1)(IX), A
	CMPB	$0xff, A
	DECW	DE
	JEQ	mfmno_no_portamento
mfmno_done:
	INCW	HL
	JMP	music_process_new_line_subloop
	/* b  : current channel number */
	/* hl : pointer to current instruction in pattern */
	/* ix : pointer to current channel */
	/* iy : pointer to music state */
TEXT	music_fm_note_off<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* clear note on flag */
	RES	$CHAN_FLAG_BIT_NOTE_ON, channel_flags(IX)
	/* select octave + key on register */
	MOVB	channel_subchannel(IX), A
	ADDB	$0x20, A
	OUTB	A, $OPLL_REG_PORT
	/* write current octave + key off */
	MOVB	(channel_freq+1)(IX), A
	ANDB	$0xf, A
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	INCW	HL
	JMP	music_process_new_line_subloop
	/* b  : current channel number */
	/* hl : pointer to current instruction in pattern */
	/* ix : pointer to current channel */
	/* iy : pointer to music state */
TEXT	music_fm_drums_note_on<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* send note off if we're not playing legato and there's a note currently playing */
	BIT	$CHAN_FLAG_BIT_NOTE_ON, channel_flags(IX)
	JEQ	mfmdno_legato_done
	BIT	$CHAN_FLAG_BIT_LEGATO, channel_flags(IX)
	JNE	mfmdno_legato_done
	/* select rhythm trigger register */
	MOVB	$0xe, A
	OUTB	A, $OPLL_REG_PORT
	/* mask out current bit for this drum's trigger */
	MOVB	channel_fm_drum_trigger(IX), A
	ANDB	$0x1f, A
	COMB	A
	MOVB	A, C
	/* get current drum state */
	MOVB	fm_drum_note_ons<>(SB), A
	/* mask out this drum's bit and update the triggers to note-off */
	ANDB	C, A
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
mfmdno_legato_done:
	/* volume */
	/* select volume register for this drum */
	MOVB	channel_port(IX), A
	ADDB	$0x20, A
	OUTB	A, $OPLL_REG_PORT
	/* get volume and store in c */
	MOVB	channel_volume(IX), C
	/* point de at current volume status for this register */
	/* and store in e, keep de around for later */
	MOVW	$fm_drum_volumes<>(SB), DE
	MOVB	E, A
	ADDB	channel_subchannel(IX), A
	MOVB	A, E
	ADCB	D, A
	SUBB	E, A
	MOVB	A, D
	/* get volume */
	MOVB	(DE), A
	/* mask for clearing old volume */
	/* mask off old volume */
	ANDB	channel_fm_drum_volume_mask(IX), A
	/* update with the new volumes and then write back to the register */
	ORB	C, A
	OUTB	A, $OPLL_DATA_PORT
	/* store the new volumes there */
	MOVB	A, (DE)
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	/* update note on status */
	SET	$CHAN_FLAG_BIT_NOTE_ON, channel_flags(IX)
	/* move to midi number */
	INCW	HL
	/* check if we should be in rhythm or fixed mode */
	MOVB	channel_fm_drum_trigger(IX), A
	ANDB	$0x20, A
	JNE	mfmdno_fixed_pitch
	/* set pitch register for this drum */
	/* set register for low 8 bits of f number */
	MOVB	channel_port(IX), A
	OUTB	A, $OPLL_REG_PORT
	/* update midi number field */
	MOVB	(HL), A
	MOVB	A, channel_midi_note(IX)
	/* get pitch data */
	MOVW	$fm_tone_lookup<>(SB), DE
	ADDB	A, A
	ADDB	E, A
	MOVB	A, E
	ADCB	D, A
	SUBB	E, A
	MOVB	A, D
	/* low 8 bits of f number */
	MOVB	(DE), A
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	/* set register for 9th bit of f number and octave */
	MOVB	channel_port(IX), A
	ADDB	$0x10, A
	OUTB	A, $OPLL_REG_PORT
	/* output 9th bit of f number and octave */
	INCW	DE
	MOVB	(DE), A
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
mfmdno_fixed_pitch:
	/* select rhythm control register */
	MOVB	$0x0e, A
	OUTB	A, $OPLL_REG_PORT
	/* get trigger bits to send to rhythm control */
	MOVB	channel_fm_drum_trigger(IX), C
	/* update current status of drum triggers */
	MOVB	fm_drum_note_ons<>(SB), A
	ORB	C, A
	ORB	$0x20, A
	MOVB	A, fm_drum_note_ons<>(SB)
	/* send trigger bits */
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	INCW	HL
	JMP	music_process_new_line_subloop
	/* b  : current channel number */
	/* hl : pointer to current instruction in pattern */
	/* ix : pointer to current channel */
	/* iy : pointer to music state */
TEXT	music_fm_drums_note_off<>(SB), $0
	/* restore original hl */
	XCHGW	DE, HL
	/* clear note on flag */
	RES	$CHAN_FLAG_BIT_NOTE_ON, channel_flags(IX)
	/* select rhythm control register */
	MOVB	$0x0e, A
	OUTB	A, $OPLL_REG_PORT
	/* get trigger bit for this drum */
	MOVB	channel_fm_drum_trigger(IX), A
	ANDB	$0x1f, A
	/* invert trigger byte to make a mask for this drum's bit */
	COMB	A
	MOVB	A, C
	/* mask out this drum's bit */
	MOVB	fm_drum_note_ons<>(SB), A
	ANDB	C, A
	MOVB	A, fm_drum_note_ons<>(SB)
	/* send trigger bits */
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	INCW	HL
	JMP	music_process_new_line_subloop
	/* don't include full opll code */
