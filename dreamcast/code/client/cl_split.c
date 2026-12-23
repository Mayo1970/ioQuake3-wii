// Split screen for the Dreamcast modules: up to four local players, each with its own connection
// to the local server. The cvars port0-port4 give the player slot of each input device.
#include "client.h"

#ifdef USE_SPLITSCREEN

void CL_CheckForResend( void );
extern cvar_t	*sv_maxclients;

static clientActive_t		localActive[MAX_LOCAL_CLIENTS];
static clientConnection_t	localConn[MAX_LOCAL_CLIENTS];
static char					localInfo[MAX_LOCAL_CLIENTS][MAX_INFO_STRING];
static int					localSlot[MAX_LOCAL_CLIENTS];
static int					deviceLocal[MAX_LOCAL_DEVICES];

clientActive_t		*cl_activePtr = localActive;
clientConnection_t	*cl_connPtr = localConn;
int			cl_local;
int			cl_numLocals = 1;
qboolean	cl_deviceIdle;
int			cl_menuLocal;

void CL_SetLocal( int local ) {
	if ( local < 0 || local >= cl_numLocals ) {
		local = 0;
	}
	cl_local = local;
	cl_activePtr = &localActive[local];
	cl_connPtr = &localConn[local];
}

void CL_SetDevice( int device ) {
	cl_deviceIdle = deviceLocal[device] < 0;
	CL_SetLocal( deviceLocal[device] );
}

// qtrue if the device controls the current local player
qboolean CL_DeviceIsLocal( int device ) {
	return deviceLocal[device] == cl_local;
}

int CL_KeyDevice( int key ) {
	if ( key >= K_PAD1_A && key <= K_PAD3_LAST ) {
		return 2 + ( key - K_PAD1_A ) / PAD_NUM_KEYS;
	}
	if ( ( key >= K_PAD0_A && key <= K_PAD0_TOUCHPAD ) || ( key >= K_JOY1 && key <= K_JOY32 ) ) {
		return 1;
	}
	return 0;
}

int CL_LocalSlot( void ) {
	return localSlot[cl_local];
}

int CL_LocalQport( void ) {
	return ( Cvar_VariableIntegerValue( "net_qport" ) + cl_local ) & 0xffff;
}

// As on the console, a slot number at the end of a cvar name gives the value for that player.
const char *CL_LocalUserinfo( void ) {
	static char	info[MAX_INFO_STRING];
	char		base[MAX_INFO_STRING];
	char		key[BIG_INFO_KEY], value[BIG_INFO_VALUE];
	const char	*p = base;
	int			slot = CL_LocalSlot();

	Q_strncpyz( base, Cvar_InfoString( CVAR_USERINFO ), sizeof( base ) );
	Q_strncpyz( info, base, sizeof( info ) );
	if ( cl_numLocals == 1 && !slot ) {
		return info;
	}

	while ( slot ) {
		Info_NextPair( &p, key, value );
		if ( !key[0] ) {
			break;
		}
		Cvar_VariableStringBuffer( va( "%s%d", key, slot ), value, sizeof( value ) );
		if ( value[0] ) {
			Info_SetValueForKey( info, key, value );
		}
	}
	Info_SetValueForKey( info, "client", va( "%d", slot ) );
	if ( cl_local ) {
		Info_RemoveKey( info, "cl_voipProtocol" );
	}
	return info;
}

// The userinfo flag does not cover the cvars of the other slots, so this compares the text.
void CL_CheckLocalUserinfo( void ) {
	const char	*info = CL_LocalUserinfo();

	if ( strcmp( info, localInfo[cl_local] ) ) {
		Q_strncpyz( localInfo[cl_local], info, sizeof( localInfo[0] ) );
		CL_AddReliableCommand( va( "userinfo \"%s\"", info ), qfalse );
	}
}

cvar_t *CL_LocalCvar( cvar_t *var ) {
	int		slot = CL_LocalSlot();

	return slot ? Cvar_Get( va( "%s%d", var->name, slot ), var->string, 0 ) : var;
}

// Runs a command for one player: local <slot> <command>
static void CL_Local_f( void ) {
	char	text[MAX_STRING_CHARS];
	char	*s = text;
	int		i, local = cl_local;
	int		slot = atoi( Cmd_Argv( 1 ) );

	if ( Cmd_Argc() < 3 ) {
		Com_Printf( "Usage: local <slot> <command>\n" );
		return;
	}

	// Cmd_ArgsFrom removes the quotes, so this skips the first two words of the original text
	Q_strncpyz( text, Cmd_Cmd(), sizeof( text ) );
	for ( i = 0 ; i < 2 ; i++ ) {
		while ( *s && *s <= ' ' ) {
			s++;
		}
		while ( *s > ' ' ) {
			s++;
		}
	}

	for ( i = 0 ; i < cl_numLocals ; i++ ) {
		if ( localSlot[i] == slot ) {
			CL_SetLocal( i );
			Cmd_ExecuteString( s );
			CL_SetLocal( local );
			return;
		}
	}
}

void CL_SplitInit( void ) {
	Cmd_AddCommand( "local", CL_Local_f );
	Cvar_Get( "cl_localClients", "1", CVAR_ROM );
}

// Reads the device slots, and prepares the connection of each player except the first.
void CL_SplitBegin( void ) {
	int		device, slot, i;
	// the server applies a new limit after this point
	int		maxClients = sv_maxclients->latchedString ? atoi( sv_maxclients->latchedString ) : sv_maxclients->integer;
	int		maxLocals = Com_Clamp( 1, MAX_LOCAL_CLIENTS, maxClients );
	int		slots[MAX_LOCAL_DEVICES];

	cl_numLocals = 0;
	for ( device = 0 ; device < MAX_LOCAL_DEVICES ; device++ ) {
		slots[device] = Cvar_VariableIntegerValue( va( "port%d", device ) );
		deviceLocal[device] = -1;
	}
	for ( slot = 0 ; slot < MAX_LOCAL_CLIENTS && cl_numLocals < maxLocals ; slot++ ) {
		qboolean	used = qfalse;

		for ( device = 0 ; device < MAX_LOCAL_DEVICES ; device++ ) {
			if ( slots[device] == slot ) {
				deviceLocal[device] = cl_numLocals;
				used = qtrue;
			}
		}
		if ( used ) {
			localSlot[cl_numLocals++] = slot;
		}
	}
	if ( !cl_numLocals ) {
		localSlot[0] = 0;
		cl_numLocals = 1;
	}
	if ( cl_numLocals == 1 ) {
		Com_Memset( deviceLocal, 0, sizeof( deviceLocal ) );
	}
	Cvar_Set( "cl_localClients", va( "%d", cl_numLocals ) );

	// player 1 connects first, so it gets the first client number
	CL_SetLocal( 0 );
	CL_CheckForResend();
	for ( i = 1 ; i < cl_numLocals ; i++ ) {
		CL_SetLocal( i );
		CL_ClearState();
		Com_Memset( &clc, 0, sizeof( clc ) );
		Q_strncpyz( clc.servername, "localhost", sizeof( clc.servername ) );
		clc.state = CA_CHALLENGING;
		clc.connectTime = -99999;
		clc.serverAddress.type = NA_LOOPBACK;
		clc.serverAddress.port = i;
		CL_CheckForResend();
	}
	CL_SetLocal( 0 );
}

void CL_SplitEnd( void ) {
	int		i;

	for ( i = 1 ; i < cl_numLocals ; i++ ) {
		CL_SetLocal( i );
		if ( clc.state >= CA_CONNECTED ) {
			CL_AddReliableCommand( "disconnect", qtrue );
			CL_WritePacket();
			CL_WritePacket();
			CL_WritePacket();
		}
		CL_ClearState();
		Com_Memset( &clc, 0, sizeof( clc ) );
		clc.state = CA_DISCONNECTED;
	}
	if ( cl_numLocals > 1 ) {
		CL_ClearLocalKeys();
	}
	cl_numLocals = 1;
	cl_menuLocal = 0;
	CL_SetLocal( 0 );
	Com_Memset( localSlot, 0, sizeof( localSlot ) );
	Com_Memset( localInfo, 0, sizeof( localInfo ) );
	Com_Memset( deviceLocal, 0, sizeof( deviceLocal ) );
	Cvar_Set( "cl_localClients", "1" );
}

// The players stay connected when the local server changes the map.
void CL_SplitMapLoading( void ) {
	int		i;

	for ( i = 1 ; i < cl_numLocals ; i++ ) {
		CL_SetLocal( i );
		if ( clc.state >= CA_CONNECTED ) {
			clc.state = CA_CONNECTED;
		}
		Com_Memset( &cl.gameState, 0, sizeof( cl.gameState ) );
		clc.lastPacketSentTime = -9999;
	}
	CL_SetLocal( 0 );
}

qboolean CL_SplitReady( void ) {
	int		i;

	if ( cl_numLocals == 1 ) {
		return qtrue;
	}
	for ( i = 0 ; i < cl_numLocals ; i++ ) {
		if ( localConn[i].state < CA_CONNECTED || !localActive[i].gameState.dataCount
			|| localActive[i].serverId != localActive[0].serverId ) {
			return qfalse;
		}
	}
	return qtrue;
}

// Sets the state of all players, and makes the first one current.
void CL_SplitSetState( connstate_t state ) {
	int		i;

	for ( i = 0 ; i < cl_numLocals ; i++ ) {
		localConn[i].state = state;
	}
	CL_SetLocal( 0 );
}

void CL_SplitInitCGame( void ) {
	int		i, num;

	if ( cl_numLocals == 1 && !localSlot[0] ) {
		return;
	}
	CL_SplitSetState( CA_LOADING );
	for ( i = 0 ; i < cl_numLocals ; i++ ) {
		CL_SetLocal( i );
		num = SV_LocalClientNum( i );
		if ( num < 0 ) {
			Com_Error( ERR_DROP, "CL_SplitInitCGame: player %d is not on the server", i + 1 );
		}
		clc.clientNum = num;
		VM_Call( cgvm, CG_SPLIT_CLIENT, i, localSlot[i], num, clc.serverMessageSequence, clc.lastExecutedServerCommand );
	}
	CL_SetLocal( 0 );
}

#endif
