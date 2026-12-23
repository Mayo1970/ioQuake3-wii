// Connects the Dreamcast cgame to the ioq3 module interface; the console called the engine directly.
#include "cg_local.h"

#define DC_POOL_SIZE (MAX_SPLIT * PAD(sizeof(cg_t), 16))
#define DC_MAX_CVARS 48
#define LOADING_STEPS 14.0f

dcClient_t dc_cl;
cg_t *g_client;
cgs_t cgs;
centity_t dc_viewEntities[MAX_SPLIT][MAX_GENTITIES];
int dc_view;
int dc_viewClient[MAX_SPLIT];
weaponInfo_t cg_weapons[MAX_WEAPONS];
itemInfo_t cg_items[MAX_ITEMS];
scores_t cg_scores;
int g_8c232bdc;
int cg_shadowsOn, cg_addMarks, cg_flag54, cg_simpleItems, cg_flag5c, cg_flag60;
cvar_t *cg_errorDecay, *cg_nopredict, *cg_showmiss, *cg_predictItems, *cg_blood;
cvar_t *cg_synchronousClients, *cg_debugEvents, *cl_paused;
static cvar_t *cg_overlay, *cg_debug;

static glconfig_t glconfig;
static intptr_t pool[DC_POOL_SIZE / sizeof(intptr_t)];
static int poolUsed;
static int loadingSteps, levelshot;
static int menuView = -1;

// The engine fills this table before CG_INIT when more than one player is local.
static struct { int slot, clientNum, messageNum, commandSequence; } split[MAX_SPLIT];
static int numSplit;
static gameState_t splitState;

static struct { cvar_t cv; vmCvar_t vm; } cvars[DC_MAX_CVARS];
static int numCvars;

void trap_Error(const char *fmt) Q_NO_RETURN;

void QDECL Com_Error(int level, const char *fmt, ...)
{
    va_list ap;
    char text[1024];

    va_start(ap, fmt);
    Q_vsnprintf(text, sizeof(text), fmt, ap);
    va_end(ap);
    trap_Error(text);
}

void QDECL Com_Printf(const char *fmt, ...)
{
    va_list ap;
    char text[1024];

    va_start(ap, fmt);
    Q_vsnprintf(text, sizeof(text), fmt, ap);
    va_end(ap);
    trap_Print(text);
}

void QDECL Com_DPrintf(const char *fmt, ...)
{
    va_list ap;
    char text[1024];

    if (!cg_debug || !cg_debug->integer) {
        return;
    }
    va_start(ap, fmt);
    Q_vsnprintf(text, sizeof(text), fmt, ap);
    va_end(ap);
    trap_Print(text);
}

void *DC_Alloc(int size)
{
    void *p;

    size = PAD(size, 16);
    if (poolUsed + size > DC_POOL_SIZE) {
        Com_Error(ERR_DROP, "DC_Alloc: out of memory");
    }
    p = (byte *)pool + poolUsed;
    poolUsed += size;
    memset(p, 0, size);
    return p;
}

static void SyncCvar(int i)
{
    cvars[i].cv.integer = cvars[i].vm.integer;
    cvars[i].cv.value = cvars[i].vm.value;
    cvars[i].cv.string = cvars[i].vm.string;
}

cvar_t *DC_Cvar(const char *name, const char *def, int flags)
{
    int i = numCvars++;

    if (i >= DC_MAX_CVARS) {
        Com_Error(ERR_DROP, "DC_Cvar: too many cvars");
    }
    trap_Cvar_Register(&cvars[i].vm, name, def, flags);
    SyncCvar(i);
    return &cvars[i].cv;
}

void RegisterCvars(void)
{
    numCvars = 0;
    cg_overlay = DC_Cvar("cg_overlay", "1", 0);
    cg_debug = DC_Cvar("cg_debug", "0", 0);
    cg_debugEvents = DC_Cvar("cg_debugevents", "0", 0);
    cg_errorDecay = DC_Cvar("cg_errordecay", "100", 0);
    cg_nopredict = DC_Cvar("cg_nopredict", "0", 0);
    cg_showmiss = DC_Cvar("cg_showmiss", "0", 0);
    cg_predictItems = DC_Cvar("cg_predictItems", "1", 0);
    cg_blood = DC_Cvar("com_blood", "1", CVAR_ARCHIVE);
    cg_synchronousClients = DC_Cvar("g_synchronousClients", "0", CVAR_SYSTEMINFO);
    cl_paused = DC_Cvar("cl_paused", "0", CVAR_ROM);
    dc_cl.local[0].rumble = dc_cl.local[1].rumble = dc_cl.local[2].rumble = dc_cl.local[3].rumble = DC_Cvar("cl_rumble", "0", CVAR_ARCHIVE);
}

// These cvars have one copy per local player, as on the console.
void DC_BindClient(int localNum, int clientNum, cg_t *cg)
{
    cg->localNum = localNum;
    cg->drawCrosshair = DC_Cvar(va("crosshair%d", localNum), "4", CVAR_ARCHIVE);
    cg->thirdPerson = DC_Cvar(va("thirdperson%d", localNum), "0", CVAR_ARCHIVE);
    cg->statusbar = DC_Cvar(va("statusbar%d", localNum), "1", CVAR_ARCHIVE);
    cg->messages = DC_Cvar(va("messages%d", localNum), "1", CVAR_ARCHIVE);
    cg->autoswitch = DC_Cvar(va("autoswitch%d", localNum), "1", CVAR_ARCHIVE);
}

int DC_ReadFile(const char *name, void **buffer)
{
    static char text[32768];
    fileHandle_t f;
    int len = trap_FS_FOpenFile(name, &f, FS_READ);

    *buffer = NULL;
    if (!f) {
        return -1;
    }
    if (len >= (int)sizeof(text)) {
        trap_FS_FCloseFile(f);
        return -1;
    }
    trap_FS_Read(text, len, f);
    trap_FS_FCloseFile(f);
    text[len] = 0;
    *buffer = text;
    return len;
}

// The memory card screen and the rumble pack have no PC counterpart.
int DC_LoadLcdIcon(const char *name, int flags)
{
    return 1;
}

void DC_ShowLcdIcon(int port, int icon)
{
}

void DC_Rumble(int port, int type)
{
}

// ioq3 draws chat itself with con_notifytime.
void DC_DrawChat(void)
{
}

void DC_LoadingStep(void)
{
    loadingSteps++;
    trap_UpdateScreen();
}

static void DrawLoading(void)
{
    // The console counted 64 steps, but most of them were in the engine; these are only the cgame's.
    float frac = MIN(loadingSteps / LOADING_STEPS, 1.0f);

    if (!levelshot) {
        const char *map = Info_ValueForKey(fn_8c040c34(CS_SERVERINFO), "mapname");

        levelshot = trap_R_RegisterShaderNoMip(va("loading/%s", map));
        if (!levelshot) {
            levelshot = trap_R_RegisterShaderNoMip("loading/loading3");
        }
    }
    fn_8c0af2bc(0, 0, 640, 480, 0xffffffff, levelshot);
    fn_8c0aef24(400, 410, &g_8c10d118, 0x70d8ff, 2, "Loading...");
    fn_8c0af2bc(400, 433, 224, 12, 0x262626ff, g_8c525aa0);
    fn_8c0af2bc(400, 433, frac * 224.0f, 12, 0x70d8ff, g_8c525aa0);
    fn_8c0af4e6(400, 433, 224, 12, 0xa0a0a0ff);
}

// Disc audio tracks 4-19 are the music; the extractor writes them as music/trackNN.wav.
void DC_StartMusic(int track)
{
    if (track <= 0) {
        DC_StopMusic();
        return;
    }
    track = (track - 1) % 16 + 1;
    if (track == DC_PlayingTrack()) {
        return;
    }
    trap_Cvar_Set("dc_track", va("%d", track));
    trap_S_StartBackgroundTrack(va("music/track%02d.wav", track), va("music/track%02d.wav", track));
}

void DC_StopMusic(void)
{
    if (DC_PlayingTrack()) {
        trap_Cvar_Set("dc_track", "0");
        trap_S_StopBackgroundTrack();
    }
}

// A cvar, because the sound menu of the ui can also change the track.
int DC_PlayingTrack(void)
{
    char track[8];

    trap_Cvar_VariableStringBuffer("dc_track", track, sizeof(track));
    return atoi(track);
}

qboolean DC_GetServerCommand(int num)
{
    if (!trap_GetServerCommand(num)) {
        return qfalse;
    }
    if (!strcmp(GetArg(0), "cs")) {
        trap_GetGameState(&dc_cl.gameState);
    }
    return qtrue;
}

// cgame works in 640x480; wider screens get more side view instead of a stretched world.
void DC_RenderScene(const refdef_t *fd)
{
    refdef_t r = *fd;

    DC_ScaleRect(&r.x, &r.y, &r.width, &r.height);
    if (!(fd->rdflags & RDF_NOWORLDMODEL) && r.width * 3 > r.height * 4) {
        // A view of half the height keeps the side view of the window, and shows less up and down.
        float aspect = (float)r.width / r.height;
        float wide = MIN(aspect, MAX((float)glconfig.vidWidth / glconfig.vidHeight, 4.0f / 3.0f));
        float t = tan(DEG2RAD(fd->fov_y) * 0.5f) * wide;

        r.fov_x = RAD2DEG(atan(t)) * 2.0f;
        if (wide < aspect) {
            r.fov_y = RAD2DEG(atan(t / aspect)) * 2.0f;
        }
    }
    trap_R_RenderScene(&r);
}

static void SetView(int view)
{
    dc_view = view > 0 && view < dc_cl.numLocalClients ? view : 0;
    g_client = cgs.localCg[dc_viewClient[dc_view]];
}

// While a menu is open, only the view of its player is on the screen, as on the console.
qboolean DC_ViewHidden(void)
{
    return menuView >= 0 && menuView != dc_view;
}

qboolean DC_FullView(void)
{
    return dc_cl.numLocalClients == 1 || menuView >= 0;
}

static void SetQuadrant(int slot)
{
    DC_SetViewport((slot & 1) * 0.5f, (slot >> 1) * 0.5f, 0.5f, 0.5f);
}

static void DrawView(int view, int serverTime)
{
    int i, used = 0;

    SetView(view);
    if (DC_FullView()) {
        DC_SetViewport(0, 0, 1, 1);
    } else if (dc_cl.numLocalClients == 2) {
        DC_SetViewport(0, dc_view * 0.5f, 1, 0.5f);
    } else {
        SetQuadrant(g_client->localNum);
    }
    if (dc_cl.numLocalClients > 1 && !DC_ViewHidden()) {
        fn_8c0af2bc(0, 0, 640, 480, 0x000000ff, g_8c525aa0);
    }
    if (!dc_view) {
        trap_S_ClearLoopingSounds(qfalse);
    }
    CG_DrawActiveFrame(dc_viewClient[dc_view], serverTime);

    // Three players leave one part free, and the scores go there.
    if (dc_cl.numLocalClients == 3 && dc_view == 2 && menuView < 0) {
        for (i = 0; i < 3; i++) {
            used |= 1 << split[i].slot;
        }
        for (i = 0; used & (1 << i); i++) {
        }
        SetQuadrant(i);
        fn_8c046300();
    }
}

static void UpdateClientState(int serverTime, qboolean demoPlayback)
{
    int i, now = trap_Milliseconds();

    for (i = 0; i < numCvars; i++) {
        trap_Cvar_Update(&cvars[i].vm);
        SyncCvar(i);
    }
    dc_cl.time = now;
    dc_cl.framecount++;
    dc_cl.demoPlayback = demoPlayback;
    dc_cl.keyCatchers = trap_Key_GetCatcher();
    dc_cl.connectPacketCount = 0;
    dc_2dTime = now;
}

static void InitClient(int serverMessageNum, int serverCommandSequence)
{
    int i;

    if (!numSplit) {
        numSplit = 1;
        split[0].messageNum = serverMessageNum;
        split[0].commandSequence = serverCommandSequence;
        trap_GetGameState(&splitState);
    }
    memset(&dc_cl, 0, sizeof(dc_cl));
    poolUsed = 0;
    trap_Cvar_Set("dc_track", "0");
    loadingSteps = levelshot = 0;
    dc_cl.numLocalClients = numSplit;
    dc_cl.splitScreen = numSplit > 1;
    for (i = 0; i < MAX_SPLIT; i++) {
        dc_cl.localNums[i] = i < numSplit ? split[i].slot : -1;
        dc_viewClient[i] = i < numSplit && numSplit > 1 ? split[i].clientNum : 0;
    }
    for (i = 0; i < numSplit; i++) {
        dc_cl.local[split[i].slot].state = CA_ACTIVE;
        dc_cl.local[split[i].slot].ptr = &dc_cl.serverId;
    }
    dc_cl.levelStart = dc_cl.time = dc_2dTime = trap_Milliseconds();
    trap_GetGlconfig(&glconfig);
    dc_cl.gameState = splitState;
    RegisterCvars();
    DC_InitDraw(&glconfig);
    CG_Init();
    for (i = 0; i < numSplit; i++) {
        fn_8c040e78(dc_viewClient[i], split[i].messageNum, split[i].commandSequence);
    }
    trap_S_ClearLoopingSounds(qtrue);
    fn_8c040c68();
}

Q_EXPORT intptr_t vmMain(int command, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11)
{
    switch (command) {
    case CG_SPLIT_CLIENT:
        split[arg0].slot = arg1;
        split[arg0].clientNum = arg2;
        split[arg0].messageNum = arg3;
        split[arg0].commandSequence = arg4;
        numSplit = arg0 + 1;
        // The last player connects last, so its state has all the others.
        trap_GetGameState(&splitState);
        return 0;
    case CG_INIT:
        InitClient(arg0, arg1);
        return 0;
    case CG_SHUTDOWN:
        DC_StopMusic();
        return 0;
    case CG_CONSOLE_COMMAND:
        if (g_client) {
            SetView(arg0);
        }
        return DC_ConsoleCommand();
    case CG_DRAW_ACTIVE_FRAME:
        UpdateClientState(arg0, arg2);
        // ioq3 also asks for frames while CG_Init loads the level.
        if (cgs.loading || !cgs.localCg[dc_viewClient[0]]) {
            DrawLoading();
            return 0;
        }
        menuView = arg4;
        DrawView(arg3, arg0);
        return 0;
    case CG_CROSSHAIR_PLAYER:
        return g_client ? fn_8c03fb5a() : -1;
    case CG_LAST_ATTACKER:
        return g_client && g_client->snap ? fn_8c03fb72() : -1;
    case CG_KEY_EVENT:
    case CG_MOUSE_EVENT:
    case CG_EVENT_HANDLING:
        return 0;
    default:
        Com_Error(ERR_DROP, "vmMain: unknown command %i", command);
    }
    return -1;
}
