	/* banjo sound driver */
	/* Joe Kennedy 2024 */
music_update_volume_macro:
	/* get current pointer to volume macro into hl */
	MOVB	channel_volume_macro_ptr(IX), L
	MOVB	(channel_volume_macro_ptr+1)(IX), H
	/* check if we've reached the end of the macro and do nothing if we have */
	MOVB	channel_volume_macro_pos(IX), A
	MOVB	channel_volume_macro_len(IX), C
	CMPB	C, A
	JNE	mpct_volume_macro_continue
	/* if loop == 0xff there's no loop so we're done */
	MOVB	channel_volume_macro_loop(IX), A
	CMPB	$0xff, A
	JNE	xr17
	RET
xr17:
	/* keep loop value to subtract in c */
	MOVB	A, C
	/* store new volume macro position */
	MOVB	channel_volume_macro_pos(IX), A
	SUBB	C, A
	MOVB	A, channel_volume_macro_pos(IX)
	/* get lower byte of volume macro pointer in a */
	MOVB	L, A
	/* subtract loop point from current pointer */
	/* to get new volume_macro_ptr */
	SUBB	C, A
	MOVB	A, L
	MOVB	H, A
	SBCB	$0, A
	MOVB	A, H
mpct_volume_macro_continue:
	/* load new volume level into d */
	MOVB	(HL), D
	/* check channel type */
	MOVB	channel_type(IX), A
	/* TODO: apply volume macro to drums */
	CMPB	$CHAN_OPLL_DRUMS, A
	JEQ	mpct_volume_macro_done
	/* set SN channel volume */
	CMPB	$CHAN_SN76489, A
	JNE	mpct_opll_channel
	/* add channel volume and macro volume together */
	MOVB	channel_volume(IX), A
	ANDB	$0xf, A
	ADDB	D, A
	CMPB	$0x10, A
	JCS	mpct_sn_macro_add_done
	/* max out volume value at 0xf */
	MOVB	$0x0f, A
mpct_sn_macro_add_done:
	/* get channel (pre-shifted into correct position) */
	ORB	channel_subchannel(IX), A
	/* set latch and volume bit */
	ORB	$0x90, A
	/* load the port into c */
	MOVB	channel_port(IX), C
	/* update chip */
	OUTB	A, (C)
	JMP	mpct_volume_macro_done
	/* set OPLL channel volume */
mpct_opll_channel:
	CMPB	$CHAN_OPLL, A
	JNE	mpct_volume_macro_done
	/* choose volume register */
	MOVB	channel_subchannel(IX), A
	ADDB	$0x30, A
	OUTB	A, $OPLL_REG_PORT
	/* add channel volume and macro volume together */
	MOVB	channel_volume(IX), A
	ANDB	$0xf, A
	ADDB	D, A
	CMPB	$0x10, A
	JCS	mpct_fm_macro_add_done
	/* max out volume value at 0xf */
	MOVB	$0x0f, A
mpct_fm_macro_add_done:
	/* get current patch which is the upper nibble of the volume reg */
	/* and combine with new volume level */
	ORB	channel_fm_patch_shifted(IX), A
	/* write new value */
	OUTB	A, $OPLL_DATA_PORT
mpct_volume_macro_done:
	/* move volume macro position along and save it */
	INCB	channel_volume_macro_pos(IX)
	/* move volume macro pointer along and save it */
	INCW	HL
	MOVB	L, channel_volume_macro_ptr(IX)
	MOVB	H, (channel_volume_macro_ptr+1)(IX)
	RET
