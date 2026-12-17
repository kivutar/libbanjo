	/* banjo sound driver */
	/* Joe Kennedy 2023 */
	/* hl: pointer to music data */
	/* d: loop mode */
_banjo_play_song:
	/* try to ensure we're playing valid data */
	MOVB	(HL), A
	CMPB	$BANJO_MAGIC_BYTE, A
	JEQ	xr3
	RET
xr3:
	/* get channnel count */
	/* abort if it's > CHANNEL_COUNT */
	INCW	HL
	INCW	HL
	MOVB	$CHANNEL_COUNT, A
	CMPB	(HL), A
	JCC	xr4
	RET
xr4:
	/* move pointer back */
	DECW	HL
	DECW	HL
	/* mark song as playing */
	MOVB	$1, A
	MOVB	A, song_playing<>(SB)
	/* loop mode into b */
	MOVB	D, B
	PUSHW	IY
	PUSHW	IX
	MOVW	$song_channels(SB), IX
	MOVW	$song_state(SB), IY
	CALL	music_play
	POPW	IX
	POPW	IY
	RET
	/* hl: pointer to music data */
	/* d: loop mode */
_banjo_play_sfx:
	/* try to ensure we're playing valid data */
	MOVB	(HL), A
	CMPB	$BANJO_MAGIC_BYTE, A
	JEQ	xr5
	RET
xr5:
	/* mark sfx as playing */
	MOVB	$1, A
	MOVB	A, sfx_playing<>(SB)
	/* loop mode into b */
	MOVB	D, B
	PUSHW	IY
	PUSHW	IX
	MOVW	$sfx_channel(SB), IX
	MOVW	$sfx_state(SB), IY
	CALL	music_play
	POPW	IX
	POPW	IY
	RET
	/* b: loop mode */
	/* c: bank */
	/* ix: channels */
	/* iy: state */
	/* hl: pointer to music data */
music_play:
	PUSHW	BC
	/* change bank */
	MOVB	C, A
	MOVB	A, SLOT_2_BANK_CHANGE
	/* copy over song header */
	/* at the end of the song header is the 32-byte channel types array */
	/* don't copy that just yet */
	MOVB	$(sizeof_music_state-32), B
	/* put music state header address into de */
	PUSHW	IY
	POPW	DE
music_play_copy_header:
	MOVB	(HL), A
	MOVB	A, (DE)
	INCW	HL
	INCW	DE
	DJNZ	music_play_copy_header
	/* copy over channel types array */
	/* but only for the active channels */
	MOVB	music_state_channel_count(IY), A
	ADDB	A, A
	MOVB	A, B
music_play_copy_channel_types:
	MOVB	(HL), A
	MOVB	A, (DE)
	INCW	HL
	INCW	DE
	DJNZ	music_play_copy_channel_types
	POPW	BC
	/* store song bank in music state */
	MOVB	C, music_state_bank(IY)
	/* check if the loop mode has been overwritten */
	MOVB	B, A
	CMPB	$0xff, A
	JEQ	mp_loop_mode_unchanged
	MOVB	A, music_state_loop(IY)
mp_loop_mode_unchanged:
	/* init song position variables */
	/* check if we need to adjust the playback speeds from ntsc -> pal */
	MOVB	music_framerate<>(SB), A
	CMPB	$60, A
	JEQ	music_play_same_speed
	/* subtract 1 from speed 1 and speed 2 to roughly match playback */
	/* playing back on pal rather than ntsc */
	MOVB	music_state_speed_1(IY), A
	DECB	A
	MOVB	A, music_state_speed_1(IY)
	MOVB	music_state_speed_2(IY), A
	DECB	A
	MOVB	A, music_state_speed_2(IY)
music_play_same_speed:
	/* preserve channel data pointer */
	PUSHW	IX
	/* point hl at the order_ptrs in the music_state */
	PUSHW	IY
	POPW	HL
	MOVW	$music_state_order_ptrs, BC
	ADDW	BC, HL
	/* point hl at the first channel's order pointer */
	MOVB	(HL), A
	INCW	HL
	MOVB	(HL), H
	MOVB	A, L
	/* init channel data */
	MOVB	music_state_channel_count(IY), A
	MOVB	A, B
music_play_channel_data:
	MOVB	$0, A
	/* default to not muted */
	/* default legato off and note off */
	/* default pitch to not require updating */
	MOVB	A, channel_flags(IX)
	/* default volume */
	MOVB	A, channel_volume(IX)
	/* default slide variables to 0 */
	MOVB	A, channel_slide_amount(IX)
	MOVB	A, channel_slide_type(IX)
	/* default volume macro length to 0 */
	MOVB	A, channel_volume_macro_len(IX)
	/* default line wait to 0 */
	MOVB	A, channel_line_wait(IX)
	/* default arpeggios to 0 */
	MOVB	A, channel_arpeggio(IX)
	/* default vibrato_current and vibrato_target to VIBRATO_CENTRE (equivalent to 0 vibrato) */
	MOVB	$VIBRATO_CENTRE, channel_vibrato_target(IX)
	MOVB	$VIBRATO_CENTRE, channel_vibrato_current(IX)
	/* the following variables are initialised to 0xff */
	MOVB	$0xff, A
	/* default arpeggios off with arpeggio_pos = 0xff */
	MOVB	A, channel_arpeggio_pos(IX)
	/* default instrument to no instrument (0xff) */
	MOVB	A, channel_instrument_num(IX)
	/* initialise freq to 0xffff */
	MOVB	A, channel_freq(IX)
	MOVB	A, (channel_freq+1)(IX)
	/* init pointer to order table for this channel */
	/* get pointer to order data in de */
	MOVB	(HL), E
	MOVB	E, channel_order_table_ptr(IX)
	INCW	HL
	MOVB	(HL), D
	MOVB	D, (channel_order_table_ptr+1)(IX)
	INCW	HL
	/* init address of first pattern in channel */
	MOVB	(DE), A
	MOVB	A, channel_pattern_ptr(IX)
	INCW	DE
	MOVB	(DE), A
	MOVB	A, (channel_pattern_ptr+1)(IX)
	/* move to next channel */
	MOVW	$sizeof_channel, DE
	ADDW	DE, IX
	DJNZ	music_play_channel_data
	/* restore channel data pointer */
	POPW	IX
	/* init channel type data */
	/* preserve channel data pointer */
	PUSHW	IX
	/* point hl at channel_types */
	PUSHW	IY
	POPW	HL
	MOVW	$music_state_channel_types, BC
	ADDW	BC, HL
	/* go through each channel and set its channel type */
	MOVB	music_state_channel_count(IY), B
music_play_channel_types:
	/* temp set fm patch to 15 */
	MOVB	$0xf0, A
	MOVB	A, channel_fm_patch_shifted(IX)
	/* type of channel (sn/fm/fm drums) */
	MOVB	(HL), A
	MOVB	A, channel_type(IX)
	INCW	HL
	/* subchannel within chip */
	/* e.g. if there's sn and fm, this would be 0 for the first channels */
	/* of both the sn and fm chips */
	/* if this is an SN channel, we pre-shift it to save work later */
	CMPB	$CHAN_SN76489, A
	MOVB	(HL), A
	JNE	mpct_dont_shift_subchannel
	/* keep subchannel around in c */
	MOVB	A, C
	/* if the upper nibble isn't empty, we're writing to the second SN chip */
	ANDB	$0xf0, A
	JEQ	mpct_sn_chip_1
	MOVB	$SN76489_2_PORT, A
	JMP	mpct_sn_chip_2
mpct_sn_chip_1:
	MOVB	$SN76489_PORT, A
mpct_sn_chip_2:
	/* store the port number */
	MOVB	A, channel_port(IX)
	/* restore subchannel, clean up the upper nibble and preshift it */
	MOVB	C, A
	ANDB	$0xf, A
	RRCA
	RRCA
	RRCA
	/* preserve shifted subchannel in c */
	MOVB	A, C
	/* set default channel volume */
	ORB	$0x90, A
	MOVB	A, channel_volume(IX)
	/* restore shifted subchannel */
	MOVB	C, A
mpct_dont_shift_subchannel:
	MOVB	A, channel_subchannel(IX)
	INCW	HL
	/* set fnum/octave/volume registers and drum trigger byte for drum tracks */
	MOVB	channel_type(IX), A
	CMPB	$CHAN_OPLL_DRUMS, A
	JNE	music_play_channel_types_next_channel
	/* get subchannel # and store for later */
	MOVB	channel_subchannel(IX), A
	MOVB	A, C
	/* look up whether volume should be shifted */
	MOVW	$fm_drum_volume_masks<>(SB), DE
	MOVB	C, A
	ADDB	E, A
	MOVB	A, E
	ADCB	D, A
	SUBB	E, A
	MOVB	A, D
	MOVB	(DE), A
	/* store */
	MOVB	A, channel_fm_drum_volume_mask(IX)
	/* look up base for fnum/octave/volume registers */
	MOVW	$fm_drum_pitch_registers<>(SB), DE
	MOVB	C, A
	ADDB	E, A
	MOVB	A, E
	ADCB	D, A
	SUBB	E, A
	MOVB	A, D
	MOVB	(DE), A
	/* store it in channel.port */
	MOVB	A, channel_port(IX)
	/* look up trigger byte */
	MOVW	$fm_drum_triggers<>(SB), DE
	MOVB	C, A
	ADDB	E, A
	MOVB	A, E
	ADCB	D, A
	SUBB	E, A
	MOVB	A, D
	MOVB	(DE), A
	/* store trigger */
	MOVB	A, channel_fm_drum_trigger(IX)
music_play_channel_types_next_channel:
	MOVW	$sizeof_channel, DE
	ADDW	DE, IX
	DECB	B
	JNE	music_play_channel_types
	/* restore channel data pointer */
	POPW	IX
	/* for songs we should clear down all the channels and reset things */
	MOVB	music_state_sfx_channel(IY), A
	CMPB	$0xff, A
	JNE	music_play_is_sfx
	/* default sn noise to use ch3 tone and white noise */
	MOVB	$0xe7, A
	OUTB	A, $SN76489_PORT
	OUTB	A, $SN76489_2_PORT
	/* check if we're in game gear mode */
	MOVB	banjo_game_gear_mode(SB), A
	CMPB	$1, A
	JNE	mp_not_game_gear
	/* default all channels to center panning */
	MOVB	$0xff, A
	MOVB	A, music_state_panning(IY)
	OUTB	A, $GAME_GEAR_PAN_PORT
mp_not_game_gear:
	/* mute all sn channels */
	CALL	music_mute_all_sn
	/* init fm_drum_note_ons as no drums playing */
	MOVB	$0, A
	MOVB	A, fm_drum_note_ons<>(SB)
	/* max rhythm values */
	MOVB	$0x36, C
	MOVB	$3, B
music_play_fm_rhythm_vols:
	MOVB	C, A
	OUTB	A, $OPLL_REG_PORT
	MOVB	$0xff, A
	OUTB	A, $OPLL_DATA_PORT
	INCB	C
	/* delay after opll data write */
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	PUSHW	HL
	POPW	HL
	DJNZ	music_play_fm_rhythm_vols
	/* set up default rhythm instrument values */
	MOVB	music_state_has_fm_drums(IY), A
	ORB	A, A
	JEQ	xc6
	CALL	music_set_default_fm_drum_pitches
xc6:
	/* mute all fm channels */
	CALL	music_mute_all_fm
	/* unmute SN and FM */
	MOVB	$0x3, A
	OUTB	A, $AUDIO_CONTROL_PORT
	JMP	music_play_done
	/* for sfx we just need to mute a channel */
music_play_is_sfx:
	MOVB	$0x1, A
	MOVB	A, sfx_playing<>(SB)
	MOVB	music_state_sfx_channel(IY), A
	CALL	_banjo_mute_song_channel
music_play_done:
	/* play first line of track */
	CALL	music_process_new_line
	RET
banjo_song_rewind:
	/* check the song state to see if the first byte is the magic byte */
	MOVB	song_state+music_state_magic_byte(SB), A
	CMPB	$BANJO_MAGIC_BYTE, A
	JNE	bsrw_done
	MOVW	$song_channels(SB), IX
	MOVW	$song_state(SB), IY
	CALL	music_reset_channels_order_and_pattern
	MOVB	$0, A
	MOVB	A, music_state_tic(IY)
	MOVB	A, music_state_subtic(IY)
	MOVB	A, music_state_line(IY)
	MOVB	A, music_state_order(IY)
	MOVB	music_state_channel_count(IY), B
bsrw_channel_loop:
	MOVB	$0, A
	MOVB	$0, channel_flags(IX)
	MOVB	$0, channel_line_wait(IX)
	MOVW	$sizeof_channel, DE
	ADDW	DE, IX
	DJNZ	bsrw_channel_loop
bsrw_done:
	RET
	/* if there's a valid banjo song loaded, resume playback of it */
banjo_song_resume:
	/* check the song state to see if the first byte is the magic byte */
	MOVB	song_state+music_state_magic_byte(SB), A
	CMPB	$BANJO_MAGIC_BYTE, A
	JNE	bsr_no_valid_song
	/* resume playback */
	MOVB	$1, A
	MOVB	A, song_playing<>(SB)
bsr_no_valid_song:
	RET
