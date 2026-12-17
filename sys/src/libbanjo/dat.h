/* the constants of banjo (defines_sdas.inc) */

#define	NOTE_ON	0x0
#define	NOTE_OFF	0x1
#define	INSTRUMENT_CHANGE	0x2
#define	VOLUME_CHANGE	0x3
#define	FM_DRUM	0x4
#define	SN_NOISE_MODE	0x5
#define	SLIDE_UP	0x6
#define	SLIDE_DOWN	0x7
#define	SLIDE_PORTA	0x8
#define	SLIDE_OFF	0x9
#define	ARPEGGIO	0xa
#define	ARPEGGIO_OFF	0xb
#define	VIBRATO	0xc
#define	VIBRATO_OFF	0xd
#define	LEGATO_ON	0xe
#define	LEGATO_OFF	0xf
#define	GAME_GEAR_PAN	0x10
#define	END_LINE	0x80
#define	GAME_GEAR_PORT_0	0x0
#define	GAME_GEAR_PAN_PORT	0x6
#define	SN76489_PORT	0x7f
#define	SN76489_2_PORT	0x7b
#define	OPLL_REG_PORT	0xf0
#define	OPLL_DATA_PORT	0xf1
#define	AUDIO_CONTROL_PORT	0xf2
#define	CHAN_SN76489	0x0
#define	CHAN_OPLL	0x1
#define	CHAN_OPLL_DRUMS	0x2
#define	SLIDE_TYPE_NONE	0x0
#define	SLIDE_TYPE_UP	0x1
#define	SLIDE_TYPE_DOWN	0x2
#define	SLIDE_TYPE_PORTA	0x3
#define	CHAN_FLAG_MUTED	0x1
#define	CHAN_FLAG_NOTE_ON	0x2
#define	CHAN_FLAG_LEGATO	0x4
#define	CHAN_FLAG_PITCH_CHANGED	0x8
#define	CHAN_FLAG_VOLUME_MACRO	0x10
#define	CHAN_FLAG_VIBRATO	0x20
#define	CHAN_FLAG_ARPEGGIO	0x40
#define	CHAN_FLAG_SLIDE	0x80
#define	CHAN_FLAG_BIT_MUTED	0x0
#define	CHAN_FLAG_BIT_NOTE_ON	0x1
#define	CHAN_FLAG_BIT_LEGATO	0x2
#define	CHAN_FLAG_BIT_PITCH_CHANGED	0x3
#define	CHAN_FLAG_BIT_VOLUME_MACRO	0x4
#define	CHAN_FLAG_BIT_VIBRATO	0x5
#define	CHAN_FLAG_BIT_ARPEGGIO	0x6
#define	CHAN_FLAG_BIT_SLIDE	0x7
#define	BANJO_MAGIC_BYTE	0xba
#define	SLOT_2_BANK_CHANGE	0xffff
#define	MODE_FM	0x1
#define	MODE_SN	0x2
#define	MODE_SN_FM	0x3
#define	MODE_FM_DRUMS	0x5
#define	MODE_DUAL_SN	0x4	/* 6 in defines_sdas.inc, 4 in banjo.h and the channel counts */
#define	MODE_SN_FM_DRUMS	0x7
#define	VIBRATO_CENTRE	0x40
#define	instrument_volume_macro_len	0
#define	instrument_volume_macro_loop	1
#define	instrument_volume_macro_ptr	2
#define	instrument_fm_preset	4
#define	instrument_fm_patch	5
#define	instrument_padding	13
#define	sizeof_instrument	15
#define	channel_flags	0	/* 1: muted - 2: note on - 4: legato - 8: pitch changed */
#define	channel_type	1	/* type of chip */
#define	channel_subchannel	2	/* channel number within the chip */
#define	channel_port	3	/* output port for multiples of SN chip */
#define	channel_freq	4	/* current fnum/tone of the voice */
#define	channel_target_freq	6	/* target fnum/tone used for portamento */
#define	channel_volume	8
#define	channel_midi_note	9
#define	channel_instrument_num	10
#define	channel_slide_amount	11	/* how much to add/subtract per tic */
#define	channel_slide_type	12	/* type of slide (up/down/portamento) */
#define	channel_vibrato_current	13
#define	channel_vibrato_target	14
#define	channel_vibrato_counter	15
#define	channel_vibrato_counter_add	16
#define	channel_arpeggio_pos	17
#define	channel_arpeggio	18
#define	channel_order_table_ptr	19	/* pointer to the current order */
#define	channel_pattern_ptr	21	/* pointer to the current pattern */
#define	channel_line_wait	23	/* wait for this many lines */
#define	channel_volume_macro_len	24
#define	channel_volume_macro_pos	25
#define	channel_volume_macro_loop	26
#define	channel_volume_macro_ptr	27
#define	channel_fm_patch_shifted	29
#define	channel_fm_drum_trigger	30
#define	channel_fm_drum_volume_mask	31
#define	sizeof_channel	32
#define	music_state_magic_byte	0
#define	music_state_bank	1
#define	music_state_channel_count	2
#define	music_state_loop	3
#define	music_state_sfx_channel	4
#define	music_state_has_sn	5
#define	music_state_has_fm	6
#define	music_state_has_fm_drums	7
#define	music_state_time_base	8
#define	music_state_speed_1	9
#define	music_state_speed_2	10
#define	music_state_pattern_length	11
#define	music_state_orders_length	12
#define	music_state_instrument_ptrs	13
#define	music_state_order_ptrs	15
#define	music_state_subtic	17
#define	music_state_tic	18
#define	music_state_line	19
#define	music_state_order	20
#define	music_state_process_new_line	21
#define	music_state_noise_mode	22
#define	music_state_panning	23
#define	music_state_channel_types	24
#define	sizeof_music_state	56
#define	CHANNEL_COUNT	15	/* every mode */

/* GLOBL flag: read only data, in rom (zc z.out.h) */
#define	RODATA	4
