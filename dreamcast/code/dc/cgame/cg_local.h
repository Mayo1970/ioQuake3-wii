// Shared declarations of the Dreamcast cgame. Without split screen, slot 0 of the arrays is in use.
#ifndef DC_CG_LOCAL_H
#define DC_CG_LOCAL_H

#include "../../qcommon/q_shared.h"
#include "../../renderercommon/tr_types.h"
#include "../shared/dc_public.h"
#include "../../cgame/cg_public.h"
#include "cg_traps.h"
#include "../shared/dc_draw.h"
#include "cg_types.h"

#define SinCos(deg, s, c) ((s) = sin(DEG2RAD(deg)), (c) = cos(DEG2RAD(deg)))
#define DEBUGNAME(x) if (cg_debugEvents->integer) { Com_Printf(x "\n"); }

typedef struct { const char *cmd; void (*function)(void); } consoleCommand_t;

typedef struct {
    int state;
    int *ptr;
    cvar_t *rumble;
} dcLocal_t;

// The parts of the Dreamcast client state that cgame reads directly.
typedef struct {
    int keyCatchers;
    int levelStart;
    int framecount;
    int time;
    int connectPacketCount;
    int demoPlayback;
    int splitScreen;
    int serverId;
    int localNums[MAX_SPLIT];
    int numLocalClients;
    dcLocal_t local[MAX_SPLIT];
    gameState_t gameState;
} dcClient_t;

extern dcClient_t dc_cl;
extern cg_t *g_client;
extern cgs_t cgs;
// ioq3 sends each player its own snapshots, so each view needs its own entities.
extern int dc_view;
extern int dc_viewClient[MAX_SPLIT];
extern centity_t dc_viewEntities[MAX_SPLIT][MAX_GENTITIES];
#define cg_entities dc_viewEntities[dc_view]
extern weaponInfo_t cg_weapons[MAX_WEAPONS];
extern itemInfo_t cg_items[MAX_ITEMS];
extern scores_t cg_scores;
extern int g_8c232bdc;
extern int cg_shadowsOn, cg_addMarks, cg_flag54, cg_simpleItems, cg_flag5c, cg_flag60;
extern cvar_t *cg_errorDecay, *cg_nopredict, *cg_showmiss, *cg_predictItems, *cg_blood;
extern cvar_t *cg_synchronousClients, *cg_debugEvents, *cl_paused;

#include "cg_protos.h"

void DC_StartSound(vec3_t origin, int entityNum, int channel, sfxHandle_t sfx);
void DC_StartLocalSound(sfxHandle_t sfx, int channel);
void DC_AddLoopingSound(int entityNum, const vec3_t origin, const vec3_t velocity, sfxHandle_t sfx);
void DC_UpdateEntityPosition(int entityNum, const vec3_t origin);
#ifndef DC_CG_SOUND
#define trap_S_StartSound DC_StartSound
#define trap_S_StartLocalSound DC_StartLocalSound
#define trap_S_AddLoopingSound DC_AddLoopingSound
#define trap_S_UpdateEntityPosition DC_UpdateEntityPosition
#endif

void QDECL Com_DPrintf(const char *fmt, ...) Q_PRINTF_FUNC(1, 2);
void *DC_Alloc(int size);
cvar_t *DC_Cvar(const char *name, const char *def, int flags);
void DC_BindClient(int localNum, int clientNum, cg_t *cg);
int DC_ReadFile(const char *name, void **buffer);
int DC_LoadLcdIcon(const char *name, int flags);
void DC_ShowLcdIcon(int port, int icon);
void DC_Rumble(int port, int type);
void DC_DrawChat(void);
void DC_LoadingStep(void);
void DC_StartMusic(int track);
void DC_StopMusic(void);
int DC_PlayingTrack(void);
qboolean DC_GetServerCommand(int num);
void DC_RenderScene(const refdef_t *fd);
qboolean DC_ViewHidden(void);
qboolean DC_FullView(void);
qboolean DC_ConsoleCommand(void);
#define DC_RegisterSound(name) trap_S_RegisterSound(name, qfalse)
#define DC_RegisterModel(name, lod) trap_R_RegisterModel(name)
#endif
