	/* banjo sound driver */
	/* Joe Kennedy 2024 */
	/* SN Pitch Slides */
	/* slide type == 1, upward slide */
TEXT	music_update_sn_pitch_slide_upward<>(SB), $0
	/* sub slide_amount from freq */
	MOVB	channel_slide_amount(IX), L
	MOVB	$0, H
	XCHGW	DE, HL
	SBCW	DE, HL
	/* if carry, de has gone < 0, so cap the pitch */
	JCC	mu_sn_psu_done
	MOVW	$10, HL
	/* done */
mu_sn_psu_done:
	XCHGW	DE, HL
	JMP	music_update_pitch_slide_done
	/* slide type == 2, downward slide */
TEXT	music_update_sn_pitch_slide_downward<>(SB), $0
	/* add slide_amount to freq */
	MOVB	channel_slide_amount(IX), L
	MOVB	$0, H
	ADDW	DE, HL
	/* check if h < 1024 so has gone beyond the bottom pitch */
	MOVB	H, A
	CMPB	$4, A
	JCS	mu_sn_psd_done
	/* cap pitch */
	MOVW	$1017, HL
	/* done */
mu_sn_psd_done:
	XCHGW	DE, HL
	JMP	music_update_pitch_slide_done
	/* handle SN chip portamento */
	/* ix: current channel */
	/* iy: music state */
	/* de: current channel.freq */
	/* outputs updated freq in de */
TEXT	music_update_sn_portamento<>(SB), $0
	/* get target_freq in hl */
	MOVB	channel_target_freq(IX), L
	MOVB	(channel_target_freq+1)(IX), H
	/* subtract current freq from target_freq */
	SBCW	DE, HL
	JEQ	musn_porta_end_portamento
	JCS	musn_porta_current_higher
musn_porta_current_lower:
	/* get target_freq back into hl */
	ADDW	DE, HL
	/* add slide amount to freq */
	MOVB	channel_slide_amount(IX), A
	ADDB	E, A
	MOVB	A, E
	ADCB	D, A
	SUBB	E, A
	MOVB	A, D
	/* check if we've passed target_freq */
	/* if z then freq == target and we're done */
	/* if c then freq > target and we're done */
	/* if nc then we carry on next loop */
	SBCW	DE, HL
	JEQ	musn_porta_end_portamento
	JCS	musn_porta_end_portamento
	JCC	musn_porta_done
musn_porta_current_higher:
	/* get target_freq back into hl */
	ADDW	DE, HL
	/* sub slide amount from freq */
	MOVB	E, A
	SUBB	channel_slide_amount(IX), A
	MOVB	A, E
	MOVB	D, A
	SBCB	$0, A
	MOVB	A, D
	/* check if we've passed target_freq */
	/* if z then freq == target and we're done */
	/* if nc then freq < target and we're done */
	/* if nc then we carry on next loop */
	SBCW	DE, HL
	JEQ	musn_porta_end_portamento
	JCC	musn_porta_end_portamento
	JCS	musn_porta_done
musn_porta_end_portamento:
	/* restore target_freq into hl */
	/* exhange target_freq into de */
	ADDW	DE, HL
	XCHGW	DE, HL
	/* cancel the portamento */
	MOVB	$0, A
	MOVB	A, channel_slide_type(IX)
musn_porta_done:
	JMP	music_update_pitch_slide_done
