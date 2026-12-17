	/* banjo sound driver */
	/* Joe Kennedy 2024 */
music_update_arpeggio:
	/* flag that we need to update the pitch */
	SET	$CHAN_FLAG_BIT_PITCH_CHANGED, channel_flags(IX)
	/* move arpeggio pos along */
	/* check whether arp_pos == 3 */
	MOVB	channel_arpeggio_pos(IX), A
	INCB	A
	CMPB	$3, A
	JNE	mpct_inc_arp_pos
	/* if it's 3, reset arpeggio position to 0 */
	MOVB	$0, channel_arpeggio_pos(IX)
	RET
	/* it's < 3 */
mpct_inc_arp_pos:
	/* update arp position */
	MOVB	A, channel_arpeggio_pos(IX)
	/* rotate the nibbles of the arpeggio to alternate */
	/* the note offset between tics */
	MOVB	channel_arpeggio(IX), A
	RRCA
	RRCA
	RRCA
	RRCA
	MOVB	A, channel_arpeggio(IX)
	RET
