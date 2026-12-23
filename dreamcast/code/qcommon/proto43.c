// Copyright (C) 1999-2005 Id Software, Inc. and the ioquake3 and ioEF contributors. GPLv2 or later.
// Protocol 43 of Quake III Arena 1.16n and the Dreamcast version, ported from Lilium Arena Classic.

#include "q_shared.h"
#include "qcommon.h"

#ifdef USE_PROTOCOL_43

#define PVECTOR_BITS	5
#define PVECTOR_BYTES	8
#define PVECTOR_NUM	( ( 1 << PVECTOR_BITS ) - 1 )

#define FLOAT_INT_BITS	13
#define FLOAT_INT_BIAS	( 1 << ( FLOAT_INT_BITS - 1 ) )

#define SCRAMBLE_START	6
#define SCRAMBLE_MAX	1400

typedef struct {
	size_t	offset;
	int		bits;		// 0 = float
} field43_t;

// Common change masks, from quake3.exe 1.16n at offset 0xB691C.
static const byte pVectors[PVECTOR_NUM][PVECTOR_BYTES] =
{
	{0x60, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x60, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0xe1, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00},
	{0x60, 0x80, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00},
	{0xe0, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0xe0, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00},
	{0x40, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x20, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x60, 0x80, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
	{0xed, 0x07, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00},
	{0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0xed, 0x07, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00},
	{0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0xe0, 0xc0, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00},
	{0x60, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00},
	{0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0xe1, 0x00, 0x00, 0x00, 0x04, 0x20, 0x00, 0x00},
	{0xe1, 0x00, 0xc0, 0x01, 0x20, 0x20, 0x00, 0x00},
	{0xe0, 0xc0, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
	{0x60, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x40, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x60, 0xc0, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
	{0x60, 0xc0, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00},
	{0x60, 0x80, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00},
	{0x60, 0x80, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00},
	{0xe0, 0x80, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00},
	{0x20, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x60, 0x80, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00},
};

#define NETF(x) offsetof(entityState_t, x)
#define PSF(x) offsetof(playerState_t, x)

static const field43_t entityFields[] =
{
	{ NETF(eType), 8 },
	{ NETF(eFlags), 16 },
	{ NETF(pos.trType), 8 },
	{ NETF(pos.trTime), 32 },
	{ NETF(pos.trDuration), 32 },
	{ NETF(pos.trBase[0]), 0 },
	{ NETF(pos.trBase[1]), 0 },
	{ NETF(pos.trBase[2]), 0 },
	{ NETF(pos.trDelta[0]), 0 },
	{ NETF(pos.trDelta[1]), 0 },
	{ NETF(pos.trDelta[2]), 0 },
	{ NETF(apos.trType), 8 },
	{ NETF(apos.trTime), 32 },
	{ NETF(apos.trDuration), 32 },
	{ NETF(apos.trBase[0]), 0 },
	{ NETF(apos.trBase[1]), 0 },
	{ NETF(apos.trBase[2]), 0 },
	{ NETF(apos.trDelta[0]), 0 },
	{ NETF(apos.trDelta[1]), 0 },
	{ NETF(apos.trDelta[2]), 0 },
	{ NETF(time), 32 },
	{ NETF(time2), 32 },
	{ NETF(origin[0]), 0 },
	{ NETF(origin[1]), 0 },
	{ NETF(origin[2]), 0 },
	{ NETF(origin2[0]), 0 },
	{ NETF(origin2[1]), 0 },
	{ NETF(origin2[2]), 0 },
	{ NETF(angles[0]), 0 },
	{ NETF(angles[1]), 0 },
	{ NETF(angles[2]), 0 },
	{ NETF(angles2[0]), 0 },
	{ NETF(angles2[1]), 0 },
	{ NETF(angles2[2]), 0 },
	{ NETF(otherEntityNum), GENTITYNUM_BITS },
	{ NETF(otherEntityNum2), GENTITYNUM_BITS },
	{ NETF(groundEntityNum), GENTITYNUM_BITS },
	{ NETF(loopSound), 8 },
	{ NETF(constantLight), 32 },
	{ NETF(modelindex), 8 },
	{ NETF(modelindex2), 8 },
	{ NETF(frame), 16 },
	{ NETF(clientNum), 8 },
	{ NETF(solid), 24 },
	{ NETF(event), 10 },
	{ NETF(eventParm), 8 },
	{ NETF(powerups), 16 },
	{ NETF(weapon), 8 },
	{ NETF(legsAnim), 8 },
	{ NETF(torsoAnim), 8 },
};

static const field43_t playerFields[] =
{
	{ PSF(commandTime), 32 },
	{ PSF(pm_type), 8 },
	{ PSF(bobCycle), 8 },
	{ PSF(pm_flags), 16 },
	{ PSF(pm_time), -16 },
	{ PSF(origin[0]), 0 },
	{ PSF(origin[1]), 0 },
	{ PSF(origin[2]), 0 },
	{ PSF(velocity[0]), 0 },
	{ PSF(velocity[1]), 0 },
	{ PSF(velocity[2]), 0 },
	{ PSF(weaponTime), -16 },
	{ PSF(gravity), 16 },
	{ PSF(speed), 16 },
	{ PSF(delta_angles[0]), 16 },
	{ PSF(delta_angles[1]), 16 },
	{ PSF(delta_angles[2]), 16 },
	{ PSF(groundEntityNum), GENTITYNUM_BITS },
	{ PSF(legsTimer), 8 },
	{ PSF(torsoTimer), 12 },
	{ PSF(legsAnim), 8 },
	{ PSF(torsoAnim), 8 },
	{ PSF(movementDir), 4 },
	{ PSF(eFlags), 16 },
	{ PSF(eventSequence), 16 },
	{ PSF(events[0]), 8 },
	{ PSF(events[1]), 8 },
	{ PSF(eventParms[0]), 8 },
	{ PSF(eventParms[1]), 8 },
	{ PSF(externalEvent), 8 },
	{ PSF(externalEventParm), 8 },
	{ PSF(clientNum), 8 },
	{ PSF(weapon), 5 },
	{ PSF(weaponstate), 4 },
	{ PSF(viewangles[0]), 0 },
	{ PSF(viewangles[1]), 0 },
	{ PSF(viewangles[2]), 0 },
	{ PSF(viewheight), -8 },
	{ PSF(damageEvent), 8 },
	{ PSF(damageYaw), 8 },
	{ PSF(damagePitch), 8 },
	{ PSF(damageCount), 8 },
	{ PSF(grapplePoint[0]), 0 },
	{ PSF(grapplePoint[1]), 0 },
	{ PSF(grapplePoint[2]), 0 },
};

#undef NETF
#undef PSF

/*
=================
Bits. Protocol 43 has no Huffman coding.
=================
*/
void MSG43_WriteBits( msg_t *msg, int value, int bits ) {
	unsigned int	v = value;

	if ( msg->bit + bits > msg->maxsize << 3 ) {
		msg->overflowed = qtrue;
		return;
	}

	while ( bits > 0 ) {
		int shift = msg->bit & 7;
		int count = MIN( 8 - shift, bits );
		byte *b = &msg->data[msg->bit >> 3];

		*b = ( *b & ( ( 1 << shift ) - 1 ) ) | ( ( v & ( ( 1 << count ) - 1 ) ) << shift );
		v >>= count;
		bits -= count;
		msg->bit += count;
	}

	msg->cursize = ( msg->bit + 7 ) >> 3;
}

int MSG43_ReadBits( msg_t *msg, int bits ) {
	unsigned int	value = 0;
	int				done = 0;

	if ( msg->bit + bits > msg->cursize << 3 ) {
		msg->readcount = msg->cursize + 1;
		return 0;
	}

	while ( done < bits ) {
		int shift = msg->bit & 7;
		int count = MIN( 8 - shift, bits - done );

		value |= (unsigned int)( ( msg->data[msg->bit >> 3] >> shift ) & ( ( 1 << count ) - 1 ) ) << done;
		done += count;
		msg->bit += count;
	}

	msg->readcount = ( msg->bit + 7 ) >> 3;
	return value;
}

// Strings and data start on a whole byte, and one more byte is skipped after a partial one.
void MSG43_AlignWrite( msg_t *msg ) {
	if ( !( msg->bit & 7 ) ) {
		return;
	}
	if ( msg->cursize >= msg->maxsize ) {
		msg->overflowed = qtrue;
		return;
	}
	msg->data[msg->cursize++] = 0;
	msg->bit = msg->cursize << 3;
}

void MSG43_AlignRead( msg_t *msg ) {
	if ( msg->bit & 7 ) {
		msg->bit = ++msg->readcount << 3;
	}
}

/*
=================
usercmd_t
=================
*/
static void WriteDelta( msg_t *msg, int oldV, int newV, int bits ) {
	if ( oldV == newV ) {
		MSG_WriteBits( msg, 0, 1 );
		return;
	}
	MSG_WriteBits( msg, 1, 1 );
	MSG_WriteBits( msg, newV, bits );
}

static int ReadDelta( msg_t *msg, int oldV, int bits ) {
	return MSG_ReadBits( msg, 1 ) ? MSG_ReadBits( msg, bits ) : oldV;
}

static signed char ReadDeltaMove( msg_t *msg, int oldV ) {
	signed char move = ReadDelta( msg, oldV, 8 );

	return move == -128 ? -127 : move;
}

void MSG43_WriteDeltaUsercmd( msg_t *msg, usercmd_t *from, usercmd_t *to ) {
	unsigned int delta = to->serverTime - from->serverTime;

	if ( delta < 256 ) {
		MSG_WriteBits( msg, 1, 1 );
		MSG_WriteBits( msg, delta, 8 );
	} else {
		MSG_WriteBits( msg, 0, 1 );
		MSG_WriteBits( msg, to->serverTime, 32 );
	}
	WriteDelta( msg, from->angles[0], to->angles[0], 16 );
	WriteDelta( msg, from->angles[1], to->angles[1], 16 );
	WriteDelta( msg, from->angles[2], to->angles[2], 16 );
	WriteDelta( msg, from->forwardmove, to->forwardmove, 8 );
	WriteDelta( msg, from->rightmove, to->rightmove, 8 );
	WriteDelta( msg, from->upmove, to->upmove, 8 );
	WriteDelta( msg, from->buttons & 0xff, to->buttons & 0xff, 8 );
	WriteDelta( msg, from->weapon, to->weapon, 8 );
}

void MSG43_ReadDeltaUsercmd( msg_t *msg, usercmd_t *from, usercmd_t *to ) {
	if ( MSG_ReadBits( msg, 1 ) ) {
		to->serverTime = from->serverTime + MSG_ReadBits( msg, 8 );
	} else {
		to->serverTime = MSG_ReadBits( msg, 32 );
	}
	to->angles[0] = ReadDelta( msg, from->angles[0], 16 );
	to->angles[1] = ReadDelta( msg, from->angles[1], 16 );
	to->angles[2] = ReadDelta( msg, from->angles[2], 16 );
	to->forwardmove = ReadDeltaMove( msg, from->forwardmove );
	to->rightmove = ReadDeltaMove( msg, from->rightmove );
	to->upmove = ReadDeltaMove( msg, from->upmove );
	to->buttons = ReadDelta( msg, from->buttons, 8 );
	to->weapon = ReadDelta( msg, from->weapon, 8 );
}

/*
=================
Fields
=================
*/
static void WriteField( msg_t *msg, const int *value, int bits ) {
	float	f;
	int		trunc;

	if ( bits ) {
		MSG_WriteBits( msg, *value, bits );
		return;
	}

	f = *(const float *)value;
	trunc = (int)f;
	if ( trunc == f && trunc + FLOAT_INT_BIAS >= 0 && trunc + FLOAT_INT_BIAS < ( 1 << FLOAT_INT_BITS ) ) {
		MSG_WriteBits( msg, 0, 1 );
		MSG_WriteBits( msg, trunc + FLOAT_INT_BIAS, FLOAT_INT_BITS );
	} else {
		MSG_WriteBits( msg, 1, 1 );
		MSG_WriteBits( msg, *value, 32 );
	}
}

static void ReadField( msg_t *msg, int *value, int bits ) {
	if ( bits ) {
		*value = MSG_ReadBits( msg, bits );
	} else if ( MSG_ReadBits( msg, 1 ) ) {
		*value = MSG_ReadBits( msg, 32 );
	} else {
		*(float *)value = MSG_ReadBits( msg, FLOAT_INT_BITS ) - FLOAT_INT_BIAS;
	}
}

#define FIELD( state, field ) ( (int *)( (byte *)( state ) + ( field )->offset ) )

/*
=================
entityState_t

The changed fields are sent as a bit mask, or as the number of a common mask.
=================
*/
void MSG43_WriteDeltaEntity( msg_t *msg, entityState_t *from, entityState_t *to, qboolean force ) {
	const int	numFields = ARRAY_LEN( entityFields );
	byte		vector[PVECTOR_BYTES] = { 0 };
	qboolean	changed = qfalse;
	int			i, index;

	// a NULL to is a delta remove message
	if ( !to ) {
		if ( from ) {
			MSG_WriteBits( msg, from->number, GENTITYNUM_BITS );
			MSG_WriteBits( msg, 1, 1 );
		}
		return;
	}

	if ( to->number < 0 || to->number >= MAX_GENTITIES ) {
		Com_Error( ERR_FATAL, "MSG43_WriteDeltaEntity: Bad entity number: %i", to->number );
	}

	for ( i = 0 ; i < numFields ; i++ ) {
		if ( *FIELD( from, &entityFields[i] ) != *FIELD( to, &entityFields[i] ) ) {
			vector[i >> 3] |= 1 << ( i & 7 );
			changed = qtrue;
		}
	}

	if ( !changed && !force ) {
		return;
	}

	MSG_WriteBits( msg, to->number, GENTITYNUM_BITS );
	MSG_WriteBits( msg, 0, 1 );			// not removed
	MSG_WriteBits( msg, changed, 1 );
	if ( !changed ) {
		return;
	}

	for ( index = 0 ; index < PVECTOR_NUM ; index++ ) {
		if ( !memcmp( vector, pVectors[index], PVECTOR_BYTES ) ) {
			break;
		}
	}
	MSG_WriteBits( msg, index, PVECTOR_BITS );
	if ( index == PVECTOR_NUM ) {
		for ( i = 0 ; i < numFields ; i += 8 ) {
			MSG_WriteBits( msg, vector[i >> 3], MIN( 8, numFields - i ) );
		}
	}

	for ( i = 0 ; i < numFields ; i++ ) {
		if ( vector[i >> 3] & ( 1 << ( i & 7 ) ) ) {
			WriteField( msg, FIELD( to, &entityFields[i] ), entityFields[i].bits );
		}
	}
}

void MSG43_ReadDeltaEntity( msg_t *msg, entityState_t *from, entityState_t *to, int number ) {
	const int	numFields = ARRAY_LEN( entityFields );
	byte		read[PVECTOR_BYTES] = { 0 };
	const byte	*vector = read;
	int			i, index;

	if ( number < 0 || number >= MAX_GENTITIES ) {
		Com_Error( ERR_DROP, "Bad delta entity number: %i", number );
	}

	// check for a remove
	if ( MSG_ReadBits( msg, 1 ) ) {
		Com_Memset( to, 0, sizeof( *to ) );
		to->number = MAX_GENTITIES - 1;
		return;
	}

	// this also clears the fields that protocol 43 does not have
	*to = *from;
	to->number = number;

	if ( !MSG_ReadBits( msg, 1 ) ) {
		return;
	}

	index = MSG_ReadBits( msg, PVECTOR_BITS );
	if ( index == PVECTOR_NUM ) {
		for ( i = 0 ; i < numFields ; i += 8 ) {
			read[i >> 3] = MSG_ReadBits( msg, MIN( 8, numFields - i ) );
		}
	} else {
		vector = pVectors[index];
	}

	for ( i = 0 ; i < numFields ; i++ ) {
		if ( vector[i >> 3] & ( 1 << ( i & 7 ) ) ) {
			ReadField( msg, FIELD( to, &entityFields[i] ), entityFields[i].bits );
		}
	}
}

/*
=================
playerState_t
=================
*/
static void WriteArray( msg_t *msg, const int *from, const int *to, int bits ) {
	int i, mask = 0;

	for ( i = 0 ; i < 16 ; i++ ) {
		if ( from[i] != to[i] ) {
			mask |= 1 << i;
		}
	}

	MSG_WriteBits( msg, mask != 0, 1 );
	if ( !mask ) {
		return;
	}
	MSG_WriteBits( msg, mask, 16 );
	for ( i = 0 ; i < 16 ; i++ ) {
		if ( mask & ( 1 << i ) ) {
			MSG_WriteBits( msg, to[i], bits );
		}
	}
}

static void ReadArray( msg_t *msg, int *to, int bits ) {
	int i, mask;

	if ( !MSG_ReadBits( msg, 1 ) ) {
		return;
	}
	mask = MSG_ReadBits( msg, 16 );
	for ( i = 0 ; i < 16 ; i++ ) {
		if ( mask & ( 1 << i ) ) {
			to[i] = bits == 16 ? (short)MSG_ReadBits( msg, 16 ) : MSG_ReadBits( msg, bits );
		}
	}
}

void MSG43_WriteDeltaPlayerstate( msg_t *msg, playerState_t *from, playerState_t *to ) {
	static playerState_t	null;
	int						i;

	if ( !from ) {
		from = &null;
	}

	for ( i = 0 ; i < ARRAY_LEN( playerFields ) ; i++ ) {
		qboolean changed = *FIELD( from, &playerFields[i] ) != *FIELD( to, &playerFields[i] );

		MSG_WriteBits( msg, changed, 1 );
		if ( changed ) {
			WriteField( msg, FIELD( to, &playerFields[i] ), playerFields[i].bits );
		}
	}

	WriteArray( msg, from->stats, to->stats, 16 );
	WriteArray( msg, from->persistant, to->persistant, 16 );
	WriteArray( msg, from->ammo, to->ammo, 16 );
	WriteArray( msg, from->powerups, to->powerups, 32 );
}

void MSG43_ReadDeltaPlayerstate( msg_t *msg, playerState_t *from, playerState_t *to ) {
	int i;

	if ( from ) {
		*to = *from;
	} else {
		Com_Memset( to, 0, sizeof( *to ) );
	}

	for ( i = 0 ; i < ARRAY_LEN( playerFields ) ; i++ ) {
		if ( MSG_ReadBits( msg, 1 ) ) {
			ReadField( msg, FIELD( to, &playerFields[i] ), playerFields[i].bits );
		}
	}

	ReadArray( msg, to->stats, 16 );
	ReadArray( msg, to->persistant, 16 );
	ReadArray( msg, to->ammo, 16 );
	ReadArray( msg, to->powerups, 32 );
}

/*
=================
Packet scrambling. The seed comes from the sequence number and the packet size.
=================
*/
static int ScrambleSequence( const msg_t *msg, unsigned int *seq ) {
	unsigned int	seed, first;
	int				i, mask;

	Com_Memcpy( &first, msg->data, 4 );
	seed = ( (unsigned int)LittleLong( first ) * 3 ) ^ ( msg->cursize * 123 ) ^ 0x87243987;
	for ( i = 0 ; i < msg->cursize ; i++ ) {
		seed = 69069 * seed + 1;
		seq[i] = seed;
	}

	for ( mask = 1 ; mask < msg->cursize - SCRAMBLE_START ; mask = ( mask << 1 ) + 1 ) {
	}
	return mask >> 1;
}

static void SwapByte( msg_t *msg, int i, unsigned int seq, int mask ) {
	int		j = SCRAMBLE_START + ( seq & mask );
	byte	temp = msg->data[j];

	msg->data[j] = msg->data[i];
	msg->data[i] = temp;
}

void Netchan43_Scramble( msg_t *msg ) {
	unsigned int	seq[SCRAMBLE_MAX];
	int				i, mask;

	if ( msg->cursize <= SCRAMBLE_START || msg->cursize > SCRAMBLE_MAX ) {
		return;
	}

	mask = ScrambleSequence( msg, seq );
	for ( i = SCRAMBLE_START ; i < msg->cursize ; i++ ) {
		msg->data[i] ^= seq[i];
	}
	for ( i = SCRAMBLE_START ; i < msg->cursize ; i++ ) {
		SwapByte( msg, i, seq[i], mask );
	}
}

void Netchan43_UnScramble( msg_t *msg ) {
	unsigned int	seq[SCRAMBLE_MAX];
	int				i, mask;

	if ( msg->cursize <= SCRAMBLE_START || msg->cursize > SCRAMBLE_MAX ) {
		return;
	}

	mask = ScrambleSequence( msg, seq );
	for ( i = msg->cursize - 1 ; i >= SCRAMBLE_START ; i-- ) {
		SwapByte( msg, i, seq[i], mask );
	}
	for ( i = SCRAMBLE_START ; i < msg->cursize ; i++ ) {
		msg->data[i] ^= seq[i];
	}
}

#endif
