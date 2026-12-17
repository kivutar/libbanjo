#pragma	lib	"libbanjo.a"
#pragma	src	"/sys/src/libbanjo"

/*
 * banjo sound driver (Joe Kennedy): plays the songs and sound
 * effects furnace exports for the sn76489 and the opll.
 * one library for every mode, with the queues: banjo_update
 * maps the bank of the song or sfx in slot 2.
 */

enum
{
	/* the commands of a pattern */
	NOTE_ON		= 0x00,
	NOTE_OFF	= 0x01,
	INSTRUMENT_CHANGE	= 0x02,
	VOLUME_CHANGE	= 0x03,
	FM_DRUM		= 0x04,
	SN_NOISE_MODE	= 0x05,
	SLIDE_UP	= 0x06,
	SLIDE_DOWN	= 0x07,
	SLIDE_PORTA	= 0x08,
	SLIDE_OFF	= 0x09,
	ARPEGGIO	= 0x0a,
	ARPEGGIO_OFF	= 0x0b,
	VIBRATO		= 0x0c,
	VIBRATO_OFF	= 0x0d,
	LEGATO_ON	= 0x0e,
	LEGATO_OFF	= 0x0f,
	GAME_GEAR_PAN	= 0x10,
	END_LINE	= 0x80,

	MODE_FM		= 1,
	MODE_SN		= 2,
	MODE_SN_FM	= 3,
	MODE_DUAL_SN	= 4,
	MODE_FM_DRUMS	= 5,
	MODE_SN_FM_DRUMS	= 7,

	CHAN_FLAG_MUTED	= 0x01,
	CHAN_FLAG_NOTE_ON	= 0x02,
	CHAN_FLAG_LEGATO	= 0x04,
	CHAN_FLAG_PITCH_CHANGE	= 0x08,
	CHAN_FLAG_VOLUME_MACRO	= 0x10,
	CHAN_FLAG_VIBRATO	= 0x20,
	CHAN_FLAG_ARPEGGIO	= 0x40,
	CHAN_FLAG_SLIDE	= 0x80,
};

/* the song and sfx tables */
#define	SFX_DEF(sfx, bank, priority)	{ priority, bank, &sfx }
#define	SONG_DEF(song, bank)	{ 0, bank, &song }

typedef struct instrument_t instrument_t;
typedef struct song_data_t song_data_t;
typedef struct channel_t channel_t;
typedef struct song_t song_t;

struct instrument_t
{
	uchar	volume_macro_len;
	uchar	volume_macro_loop;
	uchar	*volume_macro_ptr;
	uchar	fm_preset;
	uchar	fm_patch[8];
};

struct song_data_t
{
	uchar	magic_byte;
	uchar	bank;
	uchar	channel_count;
	uchar	loop;
	uchar	sfx_channel;
	uchar	has_sn;
	uchar	has_fm;
	uchar	has_fm_drums;
	uchar	time_base;
	uchar	speed_1;
	uchar	speed_2;
	uchar	pattern_length;
	uchar	orders_length;
	instrument_t	**instrument_pointers;
	uchar	***order_pointers;
	uchar	subtic;
	uchar	tic;
	uchar	line;
	uchar	order;
	uchar	process_new_line;
	uchar	noise_mode;
	uchar	panning;
	uchar	channel_types[32];
};

struct channel_t
{
	uchar	flags;
	uchar	type;
	uchar	subchannel;
	uchar	port;
	uint	freq;
	uint	target_freq;
	uchar	volume;
	uchar	midi_note;
	uchar	instrument_num;
	uchar	slide_amount;
	uchar	slide_type;
	uchar	vibrato_current;
	uchar	vibrato_target;
	uchar	vibrato_counter;
	uchar	vibrato_counter_add;
	uchar	arpeggio_pos;
	uchar	arpeggio;
	uint	order_table_ptr;
	uint	pattern_ptr;
	uchar	line_wait;
	uchar	volume_macro_len;
	uchar	volume_macro_pos;
	uchar	volume_macro_loop;
	uint	volume_macro_ptr;
	uchar	fm_patch_shifted;
	uchar	fm_drum_trigger;
	uchar	fm_drum_volume_mask;
};

struct song_t
{
	uchar	priority;
	uchar	bank;
	song_data_t	*song;
};

extern	uchar	banjo_mode;
extern	uchar	banjo_fm_unit_present;
extern	uchar	banjo_game_gear_mode;
extern	uchar	banjo_system_e;
extern	song_data_t	song_state;
extern	channel_t	song_channels[];
extern	song_data_t	sfx_state;
extern	channel_t	sfx_channel;

void	banjo_check_hardware(void);
void	banjo_init(uchar);
void	banjo_update(void);
void	banjo_queue_song(uchar);
void	banjo_queue_sfx(uchar);
void	banjo_queue_song_loop_mode(uchar);
void	banjo_queue_sfx_loop_mode(uchar);
void	banjo_set_song_table(song_t*);
void	banjo_set_sfx_table(song_t*);
void	banjo_play_song(song_data_t*, uchar);
void	banjo_play_sfx(song_data_t*, uchar);
void	banjo_update_song(void);
void	banjo_update_sfx(void);
void	banjo_song_stop(void);
void	banjo_sfx_stop(void);
void	banjo_mute_song_channel(uchar);
void	banjo_unmute_song_channel(uchar);
