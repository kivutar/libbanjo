	/* banjo sound driver */
	/* Joe Kennedy 2023 */
	/* see MODE_* definitions for indexes */
	/* e.g. MODE_FM == 1 == 9 channels */
DATA	banjo_mode_channel_counts<>+0(SB)/1, $0
DATA	banjo_mode_channel_counts<>+1(SB)/1, $9
DATA	banjo_mode_channel_counts<>+2(SB)/1, $4
DATA	banjo_mode_channel_counts<>+3(SB)/1, $13
DATA	banjo_mode_channel_counts<>+4(SB)/1, $8
DATA	banjo_mode_channel_counts<>+5(SB)/1, $11
DATA	banjo_mode_channel_counts<>+6(SB)/1, $0
DATA	banjo_mode_channel_counts<>+7(SB)/1, $15
GLOBL	banjo_mode_channel_counts<>(SB), RODATA, $8
_banjo_init:
	/* preserve the mode in variable and in c */
	MOVB	A, banjo_mode(SB)
	MOVB	A, C
	/* get the number of channels for this mode */
	MOVW	$banjo_mode_channel_counts<>(SB), HL
	ADDB	L, A
	MOVB	A, L
	ADCB	H, A
	SUBB	L, A
	MOVB	A, H
	/* store it in b */
	MOVB	(HL), B
	/* set up array of pointers to song channels */
	/* initialise pointers to channels */
	MOVW	$song_channels(SB), DE
	MOVW	$song_channel_ptrs<>(SB), HL
bi_song_channel_pointer_loop:
	/* write de to (hl) */
	MOVB	E, (HL)
	INCW	HL
	MOVB	D, (HL)
	INCW	HL
	/* move de to the next channel */
	MOVB	$sizeof_channel, A
	ADDB	E, A
	MOVB	A, E
	ADCB	D, A
	SUBB	E, A
	MOVB	A, D
	DJNZ	bi_song_channel_pointer_loop
	/* initialise queues */
	MOVB	$0xff, A
	MOVB	A, queue_sfx<>(SB)
	MOVB	A, queue_sfx_loop<>(SB)
	MOVB	A, queue_song<>(SB)
	MOVB	A, queue_song_loop<>(SB)
	/* no songs or sfx should be playing intially */
	MOVB	$0, A
	MOVB	A, song_playing<>(SB)
	MOVB	A, sfx_playing<>(SB)
	MOVB	A, sfx_priority<>(SB)
	/* assume the console is at 60hz by default */
	MOVB	$60, A
	MOVB	A, music_framerate<>(SB)
	/* mute channels depending on the mode */
	/* mode bit 0 == 1 means fm */
	BIT	$0, C
	JEQ	xc1
	CALL	music_mute_all_fm
xc1:
	/* mode bit 1 == 1 means sn */
	BIT	$1, C
	JEQ	xc2
	CALL	music_mute_all_sn
xc2:
	/* enable/disable the FM and SN depending on the mode */
	MOVB	C, A
	ANDB	$0x3, A
	OUTB	A, $AUDIO_CONTROL_PORT
	RET
_banjo_set_song_table:
	MOVW	HL, song_table_ptr<>(SB)
	RET
_banjo_set_sfx_table:
	MOVW	HL, sfx_table_ptr<>(SB)
	RET
_banjo_check_hardware:
	/* check for fm unit */
	/* get current state of control port and keep in d */
	INB	$AUDIO_CONTROL_PORT, A
	ANDB	$0x3, A
	MOVB	A, D
	/* 4 loops, testing values [3, 2, 1, 0] */
	MOVB	$4, B
	/* count of correct read/write matches */
	MOVB	$0, E
detect_fm_loop:
	/* output */
	MOVB	B, A
	DECB	A
	MOVB	A, C
	OUTB	A, $AUDIO_CONTROL_PORT
	/* and read it back */
	INB	$AUDIO_CONTROL_PORT, A
	ANDB	$0x3, A
	/* matched? */
	CMPB	C, A
	JNE	detect_fm_no_match
	/* increase count */
	INCB	E
detect_fm_no_match:
	DJNZ	detect_fm_loop
	/* output original control port state */
	MOVB	D, A
	OUTB	A, $AUDIO_CONTROL_PORT
	/* return 1 if the fm unit is present */
	/* count = 2 implies mark 3 with fm (0, 1 will match) */
	/* count = 4 implies sms with fm unit (0, 1, 2, 3 will match) */
	/* counts of 1 or 3 imply no unit */
	MOVB	E, A
	COMB	A
	ANDB	$0x1, A
	MOVB	A, banjo_fm_unit_present(SB)
	/* check for game gear mode */
	/* read from i/o port 0 */
	/* if there's anything in the lowest 6 bits, we're not in game gear mode */
	/* on sms 1 the port should read 0x78 which is the last byte of the  "in a, (c)" mpnl_instruction_check_done */
	/* on sms 2 the port should read 0xff */
	/* on game gear bits 0-5 should be empty and bits 6 and 7 depend on region and whether the start button is being held down */
	MOVB	$GAME_GEAR_PORT_0, C
	INB	(C), A
	/* isolate lower bits */
	ANDB	$0x3f, A
	JNE	bch_not_game_gear
	MOVB	$1, A
	JMP	bch_done
bch_not_game_gear:
	MOVB	$0, A
bch_done:
	MOVB	A, banjo_game_gear_mode(SB)
	/* check for Sega System E by seeing if there's 16kb of RAM */
	/* rather than 8kb with 0xe000 being a mirror of 0xc000 */
	MOVW	$banjo_system_e+8192(SB), DE
	MOVW	$banjo_system_e(SB), HL
	/* number of values to write for test */
	MOVB	$8, B
	/* number of matched mirror read/writes */
	MOVB	$0, C
bch_check_system_e:
	/* write b to (banjo_system_e) variable */
	MOVB	B, (HL)
	/* read (banjo_system_e variable  + 8192) and compare it */
	MOVB	(DE), A
	CMPB	(HL), A
	JEQ	bch_not_mirrored
	/* (banjo_system_e) write != (banjo_system_e variable  + 8192) read */
	INCB	C
bch_not_mirrored:
	DJNZ	bch_check_system_e
	/* c == 0 if all (banjo_system_e variable  + 8192) reads matched the (banjo_system_e) writes */
	MOVB	C, A
	ORB	A, A
	JEQ	bch_check_system_e_done
	MOVB	$1, A
bch_check_system_e_done:
	/* update variable with flag */
	MOVB	A, banjo_system_e(SB)
	RET
