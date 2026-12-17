	/* banjo sound driver */
	/* Joe Kennedy 2023 */
_banjo_update:
	PUSHW	IX
	PUSHW	IY
	/* check if a song is queued */
	MOVB	queue_song<>(SB), A
	CMPB	$0xff, A
	JNE	banjo_update_new_song
	/* song isn't queued, check if a song is playing */
	MOVB	song_playing<>(SB), A
	ORB	A, A
	JEQ	banjo_update_check_sfx
	/* if it is, run the updates */
	MOVW	$song_channels(SB), IX
	MOVW	$song_state(SB), IY
	CALL	music_update
	JMP	banjo_update_check_sfx
banjo_update_new_song:
	/* new song has been queued */
	CALL	music_handle_song_queue
banjo_update_check_sfx:
	/* check if an sfx is queued */
	MOVB	queue_sfx<>(SB), A
	CMPB	$0xff, A
	JNE	banjo_update_new_sfx
	/* sfx isn't queued, check if a sfx is playing */
	MOVB	sfx_playing<>(SB), A
	ORB	A, A
	JEQ	banjo_update_done
	/* if it is, run the updates */
	MOVW	$sfx_channel(SB), IX
	MOVW	$sfx_state(SB), IY
	CALL	music_update
	JMP	banjo_update_done
banjo_update_new_sfx:
	/* new sfx has been queued */
	CALL	music_handle_sfx_queue
banjo_update_done:
	POPW	IY
	POPW	IX
	RET
	/* update the song if one is playing */
_banjo_update_song:
	/* check if a song is playing */
	MOVB	song_playing<>(SB), A
	ORB	A, A
	JEQ	banjo_update_song_done
	PUSHW	IX
	PUSHW	IY
	/* if it is, run the updates */
	MOVW	$song_channels(SB), IX
	MOVW	$song_state(SB), IY
	CALL	music_update
	POPW	IY
	POPW	IX
banjo_update_song_done:
	RET
	/* update the sfx if one is playing */
_banjo_update_sfx:
	/* check if a sfx is playing */
	MOVB	sfx_playing<>(SB), A
	ORB	A, A
	JEQ	banjo_update_sfx_done
	PUSHW	IX
	PUSHW	IY
	/* if it is, run the updates */
	MOVW	$sfx_channel(SB), IX
	MOVW	$sfx_state(SB), IY
	CALL	music_update
	POPW	IY
	POPW	IX
banjo_update_sfx_done:
	RET
	/* update function to be called every frame */
	/* ix: channels */
	/* iy: music state */
music_update:
	/* switch bank to the one the song uses */
	MOVB	music_state_bank(IY), A
	MOVB	A, SLOT_2_BANK_CHANGE
	/* clear process new line flag */
	MOVB	$0, music_state_process_new_line(IY)
	/* inc subtic */
	INCB	music_state_subtic(IY)
	MOVB	music_state_subtic(IY), A
	/* check if subtic == time_base */
	CMPB	music_state_time_base(IY), A
	JNE	music_update_tics_done
	/* wrap subtic around to 0 */
	MOVB	$0, music_state_subtic(IY)
	/* move to next tic */
	INCB	music_state_tic(IY)
	MOVB	music_state_tic(IY), B
	/* check if even or odd row */
	BIT	$0, music_state_line(IY)
	JNE	mu_odd_row
	/* even row */
	MOVB	music_state_speed_1(IY), A
	JMP	mu_speed_set
mu_odd_row:
	/* odd row */
	MOVB	music_state_speed_2(IY), A
mu_speed_set:
	/* check if we need to move to the next line */
	CMPB	B, A
	JNE	music_update_tics_done
	/* reset tic count */
	MOVB	$0, music_state_tic(IY)
	/* move to next line */
	INCB	music_state_line(IY)
	/* signal that we need to process the next line */
	MOVB	$1, music_state_process_new_line(IY)
	/* check if we need to move to the next pattern */
	MOVB	music_state_pattern_length(IY), A
	CMPB	music_state_line(IY), A
	JNE	music_update_tics_done
	/* reset line count */
	MOVB	$0, music_state_line(IY)
	/* move to next pattern in order */
	INCB	music_state_order(IY)
	/* check if we've reached the last order */
	MOVB	music_state_orders_length(IY), A
	CMPB	music_state_order(IY), A
	JNE	music_update_not_last_order
	/* looping back to order 0 */
	MOVB	$0, music_state_order(IY)
	/* check whether this music is sfx or not */
	MOVB	music_state_sfx_channel(IY), A
	CMPB	$0xff, A
	JEQ	mu_not_sfx
	/* check if this music is looping or not */
	MOVB	music_state_loop(IY), A
	ORB	A, A
	JEQ	mu_sfx_no_loop
mu_sfx_loop:
	/* return to start */
	CALL	music_reset_channels_order_and_pattern
	JMP	music_update_tics_done
mu_sfx_no_loop:
	/* done playing */
	MOVB	$0, A
	MOVB	A, sfx_playing<>(SB)
	/* update priority variable */
	MOVB	A, sfx_priority<>(SB)
	/* mute sfx channel */
	PUSHW	IX
	POPW	HL
	CALL	music_mute_channel
	/* unmute song channel */
	MOVB	music_state_sfx_channel(IY), A
	CALL	_banjo_unmute_song_channel
	RET
	/* if not, return to first order and pattern */
mu_not_sfx:
	/* check if this music is looping or not */
	MOVB	music_state_loop(IY), A
	ORB	A, A
	JEQ	mu_song_no_loop
mu_song_loop:
	/* return to start */
	CALL	music_reset_channels_order_and_pattern
	JMP	music_update_tics_done
mu_song_no_loop:
	/* done playing */
	MOVB	$0, A
	MOVB	A, song_playing<>(SB)
	/* mute channels */
	CALL	music_mute_all_fm
	CALL	music_mute_all_sn
	RET
music_update_not_last_order:
	/* update pattern to next in order */
	CALL	music_update_channels_order_and_pattern
music_update_tics_done:
	/* new line reached */
	/* preserve ix as it points to the first channel */
	PUSHW	IX
	MOVB	music_state_process_new_line(IY), A
	ORB	A, A
	JEQ	xc11
	CALL	music_process_new_line
xc11:
	POPW	IX
	/* clear process new line flag */
	MOVB	$0, music_state_process_new_line(IY)
	/* process next tic (macros etc) */
	CALL	music_process_channels_tic
	RET
	/* reset all the channels' order and pattern pointers */
	/* to the first order and pattern */
	/* ix: channels */
	/* iy: state */
music_reset_channels_order_and_pattern:
	PUSHW	IX
	/* get pointer to order_ptrs in hl */
	MOVB	music_state_order_ptrs(IY), L
	MOVB	(music_state_order_ptrs+1)(IY), H
	/* loop through all channels */
	MOVB	music_state_channel_count(IY), B
mrcoap_loop:
	/* get address of first order into de */
	/* and update it in the channel */
	MOVB	(HL), E
	MOVB	E, channel_order_table_ptr(IX)
	INCW	HL
	MOVB	(HL), D
	MOVB	D, (channel_order_table_ptr+1)(IX)
	INCW	HL
	/* using the order pointer, get the address */
	/* of the first pattern and update the channel */
	MOVB	(DE), A
	MOVB	A, channel_pattern_ptr(IX)
	INCW	DE
	MOVB	(DE), A
	MOVB	A, (channel_pattern_ptr+1)(IX)
	/* set line_wait = 0 for channel */
	MOVB	$0, channel_line_wait(IX)
	/* move along to next channel */
	MOVW	$sizeof_channel, DE
	ADDW	DE, IX
	DJNZ	mrcoap_loop
	POPW	IX
	RET
	/* move the order pointer along by one and update the pattern pointer */
	/* to the pattern specified by the new order */
	/* * relies on the channel struct being .order_table_ptr followed by .pattern_ptr */
	/* ix: channels */
	/* iy: state */
music_update_channels_order_and_pattern:
	MOVB	music_state_channel_count(IY), B
	/* get channel pointer into hl */
	PUSHW	IX
	POPW	HL
	/* move it along to order_table_ptr */
	MOVW	$channel_order_table_ptr, DE
	ADDW	DE, HL
mucoap_loop:
	/* get order pointer in de */
	MOVB	(HL), E
	INCW	HL
	MOVB	(HL), D
	DECW	HL
	/* advance to next order in table */
	INCW	DE
	INCW	DE
	/* store new order pointer in channel.order_table_ptr */
	MOVB	E, (HL)
	INCW	HL
	MOVB	D, (HL)
	INCW	HL
	/* get pattern pointer from (de) and store it in channel.pattern_ptr */
	MOVB	(DE), A
	MOVB	A, (HL)
	INCW	HL
	INCW	DE
	MOVB	(DE), A
	MOVB	A, (HL)
	/* set line_wait = 0 for channel */
	INCW	HL
	MOVB	$0, (HL)
	/* move to next channel */
	MOVW	$(sizeof_channel-4), DE
	ADDW	DE, HL
	DJNZ	mucoap_loop
	RET
