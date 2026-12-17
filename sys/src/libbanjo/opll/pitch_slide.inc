	/* banjo sound driver */
	/* Joe Kennedy 2024 */
	/* include full opll code */
	/* OPLL Pitch slides */
	/* slide type == 1, upward slide */
TEXT	music_update_fm_pitch_slide_upward<>(SB), $0
	/* add slide_amount to lower byte */
	MOVB	E, A
	ADDB	channel_slide_amount(IX), A
	MOVB	A, E
	/* add carry to upper byte */
	ADCB	D, A
	SUBB	E, A
	MOVB	A, D
	/* we want to check if fnum > 325 */
	/* isolate bit 8 of fnum */
	ANDB	$0x1, A
	/* combine with low byte of fnum - we don't care about the lowest bit */
	ORB	E, A
	/* rotate so a now contains top 8 bits of the 9-bit fnum */
	RRCA
	/* a now contains the fnum / 2 */
	/* check if a > (325 / 2) */
	CMPB	$162, A
	JCS	music_update_pitch_slide_done
	/* a already contains half of the fnum so we can load that into e */
	MOVB	A, E
	/* clear upper bit of fnum (lowest bit of d) and add 1 to block */
	MOVB	D, A
	ANDB	$0xfe, A
	ADDB	$0x2, A
	MOVB	A, D
	/* has block overflowed? */
	ANDB	$0xf0, A
	JEQ	music_update_pitch_slide_done
	/* cap pitch */
	MOVW	$3990, DE
	JMP	music_update_pitch_slide_done
	/* slide type == 2, downward slide */
TEXT	music_update_fm_pitch_slide_downward<>(SB), $0
	/* sub slide_amount from lower byte */
	MOVB	E, A
	SUBB	channel_slide_amount(IX), A
	MOVB	A, E
	/* sub carry from upper byte */
	MOVB	D, A
	SBCB	E, A
	ADDB	E, A
	MOVB	A, D
	/* isolate bit 8 of fnum */
	ANDB	$0x1, A
	/* combine with low byte of fnum - we don't care about the lowest bit */
	ORB	E, A
	/* rotate so a now contains top 8 bits of the 9-bit fnum */
	RRCA
	/* a now contains the fnum / 2 */
	/* check if a < (120 / 2) */
	CMPB	$60, A
	JCC	music_update_pitch_slide_done
	/* double the fnum */
	SHLB	$1, E
	SHLB	$1, E
	/* subtract 1 from the block */
	MOVB	D, A
	ANDB	$0xfe, A
	SUBB	$0x2, A
	MOVB	A, D
	/* has block underflowed? */
	JCC	music_update_pitch_slide_done
	/* if it has, cap pitch */
	MOVW	$110, DE
	JMP	music_update_pitch_slide_done
	/* handle OPLL portamento */
	/* note that as the ranges of fnums we're using for the notes C to B span from */
	/* C = 172 to B = 325 */
	/* we need to move to the next octave when we go too far above/below those fnums */
	/* otherwise we'll never hit the target_freq's combination of octave and fnum */
	/* ix: current channel */
	/* iy: music state */
	/* de: current channel.freq */
	/* outputs updated freq in de */
TEXT	music_update_fm_portamento<>(SB), $0
	/* get target_freq in hl */
	MOVB	channel_target_freq(IX), L
	MOVB	(channel_target_freq+1)(IX), H
	/* subtract current freq from target_freq */
	SBCW	DE, HL
	JEQ	mufm_porta_end_portamento
	JCS	mufm_porta_current_higher
mufm_porta_current_lower:
	/* get target_freq back into hl */
	ADDW	DE, HL
	/* add slide amount to freq */
	MOVB	channel_slide_amount(IX), A
	ADDB	E, A
	MOVB	A, E
	ADCB	D, A
	SUBB	E, A
	MOVB	A, D
	/* check if fnum > (fnum for note B) + leeway */
	/* if it is, we need to inc the octave and half the fnum */
	/* if bit 0 of d isn't set, the fnum is < 256 */
	BIT	$0, D
	JEQ	mufm_porta_lower_octave_ok
	/* check if the lower byte makes the full fnum > 352 */
	MOVB	E, A
	CMPB	$(352-256), A
	JCC	mufm_porta_lower_octave_ok
	/* halve the fnum */
	/* or-ing in the 256 bit from the upper byte as a 128 bit */
	SHRB	$1, A
	ORB	$0x80, A
	MOVB	A, E
	/* clear the 256 bit from the fnum in the upper byte */
	MOVB	D, A
	ANDB	$0xfe, A
	/* add 1 to the octave */
	ADDB	$0x2, A
	MOVB	A, D
mufm_porta_lower_octave_ok:
	/* check if we've passed target_freq */
	/* if z then freq == target and we're done */
	/* if c then freq > target and we're done */
	/* if nc then we carry on next loop */
	SBCW	DE, HL
	JEQ	mufm_porta_end_portamento
	JCS	mufm_porta_end_portamento
	JCC	mufm_porta_done
mufm_porta_current_higher:
	/* get target_freq back into hl */
	ADDW	DE, HL
	/* sub slide amount from freq */
	MOVB	E, A
	SUBB	channel_slide_amount(IX), A
	MOVB	A, E
	MOVB	D, A
	SBCB	$0, A
	MOVB	A, D
	/* check if fnum < (fnum for note C) - some leeway */
	/* if it is, we need to dec the octave and double the fnum */
	/* if bit 0 of d is set, the fnum is > 256 */
	BIT	$0, D
	JNE	mufm_porta_higher_octave_ok
	/* check the lower byte */
	MOVB	E, A
	CMPB	$160, A
	JCC	mufm_porta_higher_octave_ok
	/* double the fnum */
	ADDB	A, A
	MOVB	A, E
	ADCB	D, A
	SUBB	E, A
	/* subtract 1 from the octave */
	SUBB	$0x2, A
	MOVB	A, D
mufm_porta_higher_octave_ok:
	/* check if we've passed target_freq */
	/* if z then freq == target and we're done */
	/* if nc then freq < target and we're done */
	/* if nc then we carry on next loop */
	SBCW	DE, HL
	JEQ	mufm_porta_end_portamento
	JCC	mufm_porta_end_portamento
	JCS	mufm_porta_done
mufm_porta_end_portamento:
	/* restore target_freq into hl */
	/* exhange target_freq into de */
	ADDW	DE, HL
	XCHGW	DE, HL
	/* cancel the portamento */
	MOVB	$0, A
	MOVB	A, channel_slide_type(IX)
mufm_porta_done:
	JMP	music_update_pitch_slide_done
	/* don't include full opll code */
