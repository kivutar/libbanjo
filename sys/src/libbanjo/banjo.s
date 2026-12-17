/*
 * banjo sound driver by Joe Kennedy (furnace's banjo export),
 * with every mode in one library: 15 channels, the opll and
 * the song and sfx queues.  the .inc files are its parts.
 */

#include "dat.h"

GLOBL	music_framerate<>(SB), $1
GLOBL	queue_sfx<>(SB), $1
GLOBL	queue_song<>(SB), $1
GLOBL	queue_sfx_loop<>(SB), $1
GLOBL	queue_song_loop<>(SB), $1
GLOBL	banjo_fm_unit_present(SB), $1
GLOBL	banjo_game_gear_mode(SB), $1
GLOBL	banjo_system_e(SB), $1
GLOBL	banjo_mode(SB), $1
GLOBL	song_playing<>(SB), $1
GLOBL	song_state(SB), $sizeof_music_state
GLOBL	song_channels(SB), $(sizeof_channel*CHANNEL_COUNT)
GLOBL	song_channel_ptrs<>(SB), $(2*CHANNEL_COUNT)
GLOBL	sfx_playing<>(SB), $1
GLOBL	sfx_priority<>(SB), $1
GLOBL	sfx_state(SB), $sizeof_music_state
GLOBL	sfx_channel(SB), $sizeof_channel
GLOBL	song_table_ptr<>(SB), $2
GLOBL	sfx_table_ptr<>(SB), $2
GLOBL	fm_drum_note_ons<>(SB), $1
GLOBL	fm_drum_volumes<>(SB), $3

/*
 * the c functions: their arguments from the stack to
 * the registers of the parts.
 */
TEXT	banjo_check_hardware(SB), $0
	JMP	_banjo_check_hardware

TEXT	banjo_init(SB), $0
	POPW	BC
	POPW	HL
	PUSHW	HL
	PUSHW	BC
	MOVB	L, A
	JMP	_banjo_init

TEXT	banjo_update(SB), $0
	JMP	_banjo_update

TEXT	banjo_queue_song(SB), $0
	POPW	BC
	POPW	HL
	PUSHW	HL
	PUSHW	BC
	MOVB	L, A
	JMP	_banjo_queue_song

TEXT	banjo_queue_sfx(SB), $0
	POPW	BC
	POPW	HL
	PUSHW	HL
	PUSHW	BC
	MOVB	L, A
	JMP	_banjo_queue_sfx

TEXT	banjo_queue_song_loop_mode(SB), $0
	POPW	BC
	POPW	HL
	PUSHW	HL
	PUSHW	BC
	MOVB	L, A
	JMP	_banjo_queue_song_loop_mode

TEXT	banjo_queue_sfx_loop_mode(SB), $0
	POPW	BC
	POPW	HL
	PUSHW	HL
	PUSHW	BC
	MOVB	L, A
	JMP	_banjo_queue_sfx_loop_mode

TEXT	banjo_set_song_table(SB), $0
	POPW	BC
	POPW	HL
	PUSHW	HL
	PUSHW	BC
	JMP	_banjo_set_song_table

TEXT	banjo_set_sfx_table(SB), $0
	POPW	BC
	POPW	HL
	PUSHW	HL
	PUSHW	BC
	JMP	_banjo_set_sfx_table

TEXT	banjo_play_song(SB), $0
	POPW	BC
	POPW	HL
	POPW	DE
	PUSHW	DE
	PUSHW	HL
	PUSHW	BC
	MOVB	E, D
	JMP	_banjo_play_song

TEXT	banjo_play_sfx(SB), $0
	POPW	BC
	POPW	HL
	POPW	DE
	PUSHW	DE
	PUSHW	HL
	PUSHW	BC
	MOVB	E, D
	JMP	_banjo_play_sfx

TEXT	banjo_update_song(SB), $0
	JMP	_banjo_update_song

TEXT	banjo_update_sfx(SB), $0
	JMP	_banjo_update_sfx

TEXT	banjo_song_stop(SB), $0
	JMP	_banjo_song_stop

TEXT	banjo_sfx_stop(SB), $0
	JMP	_banjo_sfx_stop

TEXT	banjo_mute_song_channel(SB), $0
	POPW	BC
	POPW	HL
	PUSHW	HL
	PUSHW	BC
	MOVB	L, A
	JMP	_banjo_mute_song_channel

TEXT	banjo_unmute_song_channel(SB), $0
	POPW	BC
	POPW	HL
	PUSHW	HL
	PUSHW	BC
	MOVB	L, A
	JMP	_banjo_unmute_song_channel

#include "arpeggio.inc"
#include "instrument_change.inc"
#include "music_init.inc"
#include "music_play.inc"
#include "music_queue.inc"
#include "music_stop.inc"
#include "music_update.inc"
#include "mute_unmute.inc"
#include "pitch_slide.inc"
#include "process_channels_tic.inc"
#include "process_new_line.inc"
#include "update_pitch_registers.inc"
#include "vibrato.inc"
#include "volume_macro.inc"
#include "opll/drum_tables.inc"
#include "opll/note_on_off.inc"
#include "opll/pitch_slide.inc"
#include "opll/vibrato.inc"
#include "opll/volume_change.inc"
#include "opll/fnums_fm.inc"
#include "sn/note_on_off.inc"
#include "sn/pitch_slide.inc"
#include "sn/vibrato.inc"
#include "sn/volume_change.inc"
#include "sn/fnums_sn.inc"
