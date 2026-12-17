	/* banjo sound driver */
	/* Joe Kennedy 2023 */
	/* get fnum for note into de */
	/* hl: tone lookup table address */
	/* ix: channel */
	/* iy: state */
music_calc_fnum:
	/* check if we have a pitch slide going as */
	/* it takes precedence over arpeggios */
	BIT	$CHAN_FLAG_BIT_SLIDE, channel_flags(IX)
	JNE	mcf_no_arp
	/* check if we have an arpeggio running */
	BIT	$CHAN_FLAG_BIT_ARPEGGIO, channel_flags(IX)
	JEQ	mcf_no_arp
	/* check arpeggio pos */
	MOVB	channel_arpeggio_pos(IX), A
	ORB	A, A
	JEQ	mcf_arp_pos_0
	/* isolate lower nibble */
	/* the arpeggio nibbles will be swapped in music_process_channels_tic */
	MOVB	channel_arpeggio(IX), A
	ANDB	$0xf, A
mcf_arp_pos_0:
	/* add the channel's midi note to the arpeggio note */
	/* double it to make it an offset into the fnum table */
	ADDB	channel_midi_note(IX), A
	ADDB	A, A
	/* add to tone lookup table address in hl */
	ADDB	L, A
	MOVB	A, L
	ADCB	H, A
	SUBB	L, A
	MOVB	A, H
	/* get frequency from table into de */
	MOVB	(HL), E
	INCW	HL
	MOVB	(HL), D
	RET
mcf_no_arp:
	/* get tone fnum in de */
	MOVB	channel_freq(IX), E
	MOVB	(channel_freq+1)(IX), D
	RET
	/* write to pitch registers for the specified channel */
	/* ix: channel */
	/* iy: state */
music_update_pitch_registers:
	PUSHW	BC
	/* check which type of channel we're looking at */
	MOVB	channel_type(IX), A
	ORB	A, A
	JNE	music_update_pitch_is_opll
	/* check if this is the noise channel (need to shift the 3 by 5 as subchannel is pre-shifted) */
	MOVB	channel_subchannel(IX), A
	CMPB	$(3<<5), A
	JNE	mup_sn_square_channel
	/* we're in a noise channel */
	/* check whether it's pitched or fixed */
	MOVB	music_state_noise_mode(IY), A
	ANDB	$0x3, A
	CMPB	$0x3, A
	JNE	mup_sn_fixed_noise_channel
	/* we're in a pitched noise channel */
	/* we want to write to the last square channel's pitch instead */
	MOVB	$(0x2<<5), C
	JMP	mup_sn_pitched_noise_channel
	/* for a regular square channel we update this channel's pitch */
mup_sn_square_channel:
	/* get channel number (pre-shifted into correct position) */
	MOVB	channel_subchannel(IX), C
	/* for pitched noise it uses channel 3's pitch */
mup_sn_pitched_noise_channel:
	/* get note fnum in de */
	MOVW	$sn_tone_lookup<>(SB), HL
	CALL	music_calc_fnum
	/* store tone data in channel struct */
	MOVB	E, channel_freq(IX)
	MOVB	D, (channel_freq+1)(IX)
	/* prepare note value for writing to chip */
	/* isolate lower nibble */
	MOVB	E, A
	ANDB	$0xf, A
	/* set latch bit */
	ORB	$0x80, A
	/* combine with channel number */
	ORB	C, A
	/* output first byte of tone data */
	MOVB	channel_port(IX), C
	OUTB	A, (C)
	/* get upper four bits of lower byte of fnum */
	/* or with lower two bits of upper byte of fnum */
	MOVB	E, A
	ANDB	$0xf0, A
	ORB	D, A
	/* rotate them into place */
	RLCA
	RLCA
	RLCA
	RLCA
	/* output second byte of tone data */
	OUTB	A, (C)
	/* done */
	JMP	music_update_pitch_done
	/* pitch not based on channel 3 */
mup_sn_fixed_noise_channel:
	/* get midi number */
	MOVB	channel_midi_note(IX), A
	/* mod 12 */
fixed_noise_mod_12:
	SUBB	$12, A
	JCC	fixed_noise_mod_12
	/* restrict to 0-2 */
	ADDB	$12, A
	ANDB	$0x3, A
	MOVB	A, C
	/* actual value should be 2 minus this value */
	MOVB	$2, A
	SUBB	C, A
	ANDB	$0x3, A
	MOVB	A, C
	/* clear bottom 2 bits of current noise mode */
	/* and or with new value */
	MOVB	music_state_noise_mode(IY), A
	ORB	C, A
	/* update chip */
	MOVB	channel_port(IX), C
	OUTB	A, (C)
	/* done */
	JMP	music_update_pitch_done
music_update_pitch_is_opll:
	/* don't update pitch for drum channels */
	CMPB	$CHAN_OPLL_DRUMS, A
	JEQ	music_update_pitch_done
	/* get note fnum in de */
	MOVW	$fm_tone_lookup<>(SB), HL
	CALL	music_calc_fnum
	/* get f-number register to write to for this channel */
	MOVB	channel_subchannel(IX), A
	ADDB	$0x10, A
	MOVB	A, C
	OUTB	A, $OPLL_REG_PORT
	/* lower 8 bits of f number */
	MOVB	E, A
	OUTB	A, $OPLL_DATA_PORT
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	/* store for later */
	MOVB	A, channel_freq(IX)
	/* get octave + key on register to write to for this channel */
	/* by adding to base_reg from earlier */
	MOVB	C, A
	ADDB	$0x10, A
	OUTB	A, $OPLL_REG_PORT
	/* get octave and 9th bit of f number */
	MOVB	D, A
	/* store for later */
	MOVB	A, (channel_freq+1)(IX)
	/* set key on bit and write */
	ANDB	$0xf, A
	ORB	$0x10, A
	OUTB	A, $OPLL_DATA_PORT
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	BYTE	$0x00
	JMP	music_update_pitch_done
music_update_pitch_done:
	/* reset pitch_changed flag */
	RES	$CHAN_FLAG_BIT_PITCH_CHANGED, channel_flags(IX)
	POPW	BC
	RET
