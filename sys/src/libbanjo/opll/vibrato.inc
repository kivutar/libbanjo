	/* banjo sound driver */
	/* Joe Kennedy 2024 */
	/* include full opll code */
	/* ix: current channel */
	/* iy: music state */
	/* de: current channel.freq */
	/* outputs updated freq in de */
TEXT	music_update_vibrato_fm<>(SB), $0
	/* add counter_add to counter and update variable */
	/* ensure the value we load is between 0-15 by doing % 16 */
	MOVB	channel_vibrato_counter(IX), A
	ANDB	$0xf, A
	ADDB	channel_vibrato_counter_add(IX), A
	MOVB	A, channel_vibrato_counter(IX)
	/* is the new counter value < 16? if so, we're done for now */
	CMPB	$16, A
	JCS	muvib_done
	/* counter has "overflowed" */
	/* get amount to add by rotating top bits of counter into lowest bits */
	/* store in hl for now */
	RLCA
	RLCA
	RLCA
	RLCA
	ANDB	$0xf, A
	MOVB	A, L
	MOVB	$0, H
	/* get target vibrato amplitude into c */
	MOVB	channel_vibrato_target(IX), C
	/* check whether target is > VIBRATO_CENTRE to decide vibrato direction */
	MOVB	$VIBRATO_CENTRE, A
	CMPB	C, A
	JCC	mufmv_neg
	/* add to current frequency */
	XCHGW	DE, HL
	ADDW	DE, HL
	XCHGW	DE, HL
	/* add to current vibrato amplitude and save it */
	MOVB	channel_vibrato_current(IX), A
	ADDB	L, A
	MOVB	A, channel_vibrato_current(IX)
	/* check if current >= target */
	CMPB	C, A
	JCC	mufmv_target_reached
	JMP	muvib_done
mufmv_neg:
	/* subtract from current frequency */
	ORB	A, A
	XCHGW	DE, HL
	SBCW	DE, HL
	XCHGW	DE, HL
	/* sub from current vibrato amplitude and save it */
	MOVB	channel_vibrato_current(IX), A
	SUBB	L, A
	MOVB	A, channel_vibrato_current(IX)
	/* check if current <= target */
	CMPB	C, A
	JEQ	mufmv_target_reached
	JCS	mufmv_target_reached
	JMP	muvib_done
mufmv_target_reached:
	/* negate target amplitude around VIBRATO_CENTRE */
	MOVB	$(VIBRATO_CENTRE*2), A
	SUBB	C, A
	MOVB	A, channel_vibrato_target(IX)
	JMP	muvib_done
	/* don't include full opll code */
