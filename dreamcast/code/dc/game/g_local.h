/* g_local.h; Dreamcast game module, with the shared types and syscalls of ioquake3. */
#ifndef DC_G_LOCAL_H
#define DC_G_LOCAL_H

#include "../../qcommon/q_shared.h"
#include "../shared/dc_public.h"
#include "../../game/g_public.h"

#define MAX_FILEPATH 144

#define BODY_QUEUE_SIZE 8
#define FRAMETIME 100
#define INTERMISSION_DELAY_TIME 2000
#define EVENT_VALID_MSEC 300
#define CARNAGE_REWARD_TIME 3000
#define REWARD_SPRITE_TIME 2000
#define MAX_SPAWN_VARS 64
#define MAX_SPAWN_VARS_CHARS 4096

#define FL_GODMODE 0x00000010
#define FL_NOTARGET 0x00000020
#define FL_TEAMSLAVE 0x00000400
#define FL_NO_KNOCKBACK 0x00000800
#define FL_DROPPED_ITEM 0x00001000
#define FL_NO_BOTS 0x00002000
#define FL_NO_HUMANS 0x00004000

#define DAMAGE_RADIUS 0x00000001
#define DAMAGE_NO_ARMOR 0x00000002
#define DAMAGE_NO_KNOCKBACK 0x00000008
#define DAMAGE_NO_PROTECTION 0x00000020

/* Dreamcast dmflags cheat bits; they never apply to bots. */
#define DF_DC_ARMOR 0x10000
#define DF_DC_HANDICAP 0x20000
#define DF_DC_ALL_WEAPONS 0x40000
#define DF_DC_POWERUPS 0x80000
#define DF_DC_INFINITE_AMMO 0x100000

#define FOFS(x) ((size_t)&(((gentity_t *)0)->x))

typedef enum {
    CON_DISCONNECTED,
    CON_CONNECTING,
    CON_CONNECTED
} clientConnected_t;

typedef enum {
    SPECTATOR_NOT,
    SPECTATOR_FREE,
    SPECTATOR_FOLLOW,
    SPECTATOR_SCOREBOARD
} spectatorState_t;

typedef enum {
    TEAM_BEGIN,
    TEAM_ACTIVE
} playerTeamStateState_t;

typedef enum {
    MOVER_POS1,
    MOVER_POS2,
    MOVER_1TO2,
    MOVER_2TO1
} moverState_t;

typedef struct gentity_s gentity_t;
typedef struct gclient_s gclient_t;

struct gentity_s {
    entityState_t s;
    entityShared_t r;
    /* The server only knows the two fields above. */
    gclient_t *client;
    qboolean inuse;
    char *classname;
    int spawnflags;
    qboolean neverFree;
    int flags;
    char *model;
    char *model2;
    int freetime;
    int eventTime;
    qboolean freeAfterEvent;
    qboolean unlinkAfterEvent;
    qboolean physicsObject;
    float physicsBounce;
    int clipmask;
    moverState_t moverState;
    int soundPos1;
    int sound1to2;
    int sound2to1;
    int soundPos2;
    int soundLoop;
    gentity_t *parent;
    gentity_t *nextTrain;
    gentity_t *prevTrain;
    vec3_t pos1, pos2;
    char *message;
    int timestamp;
    float angle;
    char *target;
    char *targetname;
    char *team;
    gentity_t *target_ent;
    float speed;
    vec3_t movedir;
    int nextthink;
    void (*think)(gentity_t *self);
    void (*reached)(gentity_t *self);
    void (*blocked)(gentity_t *self, gentity_t *other);
    void (*touch)(gentity_t *self, gentity_t *other, trace_t *trace);
    void (*use)(gentity_t *self, gentity_t *other, gentity_t *activator);
    void (*pain)(gentity_t *self, gentity_t *attacker, int damage);
    void (*die)(gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int mod);
    int pain_debounce_time;
    int fly_sound_debounce_time;
    int last_move_time;
    int health;
    qboolean takedamage;
    int damage;
    int splashDamage;
    int splashRadius;
    int methodOfDeath;
    int splashMethodOfDeath;
    int count;
    gentity_t *chain;
    gentity_t *enemy;
    gentity_t *activator;
    gentity_t *teamchain;
    gentity_t *teammaster;
    int watertype;
    int waterlevel;
    int noise_index;
    float wait;
    float random;
    gitem_t *item;
    qboolean botDelayBegin;
};

typedef struct {
    playerTeamStateState_t state;
    int location;
    int captures;
    int basedefense;
    int carrierdefense;
    int flagrecovery;
    int fragcarrier;
    int assists;
    float lasthurtcarrier;
    float lastreturnedflag;
    float flagsince;
    float lastfraggedcarrier;
} playerTeamState_t;

typedef struct {
    clientConnected_t connected;
    usercmd_t cmd;
    qboolean localClient;
    qboolean initialSpawn;
    qboolean predictItemPickup;
    char netname[36];
    int maxHealth;
    int enterTime;
    playerTeamState_t teamState;
    int voteCount;
    int clientValue; /* the "client" userinfo key of a local client; name unknown */
} clientPersistant_t;

typedef struct {
    team_t sessionTeam;
    int spectatorTime;
    spectatorState_t spectatorState;
    int spectatorClient;
    int wins, losses;
} clientSession_t;

struct gclient_s {
    playerState_t ps;
    clientPersistant_t pers;
    clientSession_t sess;
    qboolean readyToExit;
    qboolean noclip;
    int lastCmdTime;
    int buttons;
    int oldbuttons;
    int latched_buttons;
    int damage_armor;
    int damage_blood;
    int damage_knockback;
    vec3_t damage_from;
    qboolean damage_fromWorld;
    int accurateCount;
    int lastkilled_client;
    int lasthurt_client;
    int lasthurt_mod;
    int respawnTime;
    int inactivityTime;
    qboolean inactivityWarning;
    int rewardTime;
    int airOutTime;
    int lastKillTime;
    qboolean fireHeld;
    gentity_t *hook;
    int timeResidual;
};

typedef struct {
    gclient_t *clients;
    gentity_t *gentities;
    int gentitySize;
    int num_entities;
    int warmupTime;
    fileHandle_t logFile;
    int maxclients;
    int framenum;
    int time;
    int previousTime;
    int startTime;
    int teamScores[TEAM_NUM_TEAMS];
    int lastTeamLocationTime;
    qboolean newSession;
    qboolean restarted;
    int numConnectedClients;
    int numNonSpectatorClients;
    int numPlayingClients;
    int sortedClients[MAX_CLIENTS];
    int follow1, follow2;
    int snd_fry;
    int warmupModificationCount;
    char voteString[MAX_STRING_CHARS];
    int voteTime;
    int voteYes;
    int voteNo;
    int numVotingClients;
    qboolean spawning;
    int numSpawnVars;
    char *spawnVars[MAX_SPAWN_VARS][2];
    int numSpawnVarChars;
    char spawnVarChars[MAX_SPAWN_VARS_CHARS];
    int intermissionQueued;
    int intermissiontime;
    char *changemap;
    qboolean readyToExit;
    int exitTime;
    vec3_t intermission_origin;
    vec3_t intermission_angle;
    qboolean locationLinked;
    gentity_t *locationHead;
    int bodyQueIndex;
    gentity_t *bodyQue[BODY_QUEUE_SIZE];
} level_locals_t;

typedef struct bot_settings_s {
    char characterfile[MAX_FILEPATH];
    int skill;
    char team[MAX_FILEPATH];
} bot_settings_t;

extern level_locals_t level;
extern gentity_t g_entities[MAX_GENTITIES];
extern int g_warmupDone;

extern vmCvar_t g_gametype;
extern vmCvar_t g_cheats;
extern vmCvar_t g_maxclients;
extern vmCvar_t g_maxGameClients;
extern vmCvar_t g_restarted;
extern vmCvar_t g_dmflags;
extern vmCvar_t g_fraglimit;
extern vmCvar_t g_timelimit;
extern vmCvar_t g_capturelimit;
extern vmCvar_t g_friendlyFire;
extern vmCvar_t g_password;
extern vmCvar_t g_gravity;
extern vmCvar_t g_speed;
extern vmCvar_t g_knockback;
extern vmCvar_t g_quadfactor;
extern vmCvar_t g_forcerespawn;
extern vmCvar_t g_inactivity;
extern vmCvar_t g_debugMove;
extern vmCvar_t g_debugAlloc;
extern vmCvar_t g_debugDamage;
extern vmCvar_t g_weaponRespawn;
extern vmCvar_t g_synchronousClients;
extern vmCvar_t g_motd;
extern vmCvar_t g_warmup;
extern vmCvar_t g_blood;
extern vmCvar_t g_allowVote;
extern vmCvar_t g_spSkill;
extern vmCvar_t g_spScores1;
extern vmCvar_t g_spScores2;
extern vmCvar_t g_spScores3;
extern vmCvar_t g_spScores4;
extern vmCvar_t g_spScores5;
extern vmCvar_t g_spAwards;
extern vmCvar_t g_localClients;

extern qboolean itemRegistered[MAX_ITEMS];

/* g_dcutil.c */
void QDECL G_Printf(const char *fmt, ...) Q_PRINTF_FUNC(1, 2);
void QDECL G_DPrintf(const char *fmt, ...) Q_PRINTF_FUNC(1, 2);
void *G_Alloc(int size);
void *BotAllocState(int size);
char *Q_StripColors(const char *in, int size, char *out);
char *Cvar_VariableString(const char *name);
void Cvar_SetValue(const char *name, float value);
void Cbuf_AddText(const char *text);

/* ai_main.c */
int BotAISetup(int restart);
int BotAIShutdown(int restart);
int BotAILoadMap(int restart);
int BotAISetupClient(int client, bot_settings_t *settings);
int BotAIShutdownClient(int client);
int BotAIStartFrame(int time);

#include "g_protos.h"
#include "g_traps.h"

#endif
