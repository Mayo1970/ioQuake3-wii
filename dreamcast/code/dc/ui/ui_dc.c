// Connects the Dreamcast menus to the ioq3 module interface: keys, cvars, music, files and the connect screen.
#include "ui_local.h"

#define MASTER_NUMBER 1
#define DC_PROTOCOL 43
#define MOUSE_STEP 60
#define MAX_PLAYERS 4
#define MAX_DEVICES 5
#define KEY(id, q3) { id, q3 }

uiStatic_t uis;
vmCvar_t cl_paused, dmflags, cl_cheats, g_spSkill;
static vmCvar_t ui_debug, ui_return, ui_started, numGamepads;
int dc_menuPlayer;
// Player of each input device: 0 = keyboard and mouse, 1-4 = gamepads.
static int devicePlayer[MAX_DEVICES];
static int boundPads;
int g_8c10c734 = 5, g_8c10c738 = 1;
int g_8c5259e8, g_8c5259ec, g_8c5259f0, g_8c5259f8, g_8c2e1310;
float g_8c5259f4;
int g_8c51ecfc[4];
int g_8c109370[6] = { 2, 1, 4, 0, 3, 5 };

static glconfig_t glconfig;
static int pendingKey;
static int mouseX, mouseY;

static struct {
    vmCvar_t *cvar;
    char *name;
    char *def;
    int flags;
} cvarTable[] = {
    { &cl_paused, "cl_paused", "0", CVAR_ROM },
    { &dmflags, "dmflags", "0", CVAR_SERVERINFO },
    { &cl_cheats, "cl_cheats", "0", CVAR_ARCHIVE },
    { &g_spSkill, "g_spSkill", "2", CVAR_ARCHIVE | CVAR_LATCH },
    { &ui_debug, "ui_debug", "0", CVAR_TEMP },
    { &numGamepads, "in_numGamepads", "0", CVAR_ROM },
    // The engine loads the module again for each level, so these keep the state between loads.
    { &ui_return, "ui_dc_return", "0", CVAR_ROM },
    { &ui_started, "ui_dc_started", "0", CVAR_ROM },
};

static struct {
    char *name;
    char *def;
} playerCvars[] = {
    { "name0", "^7NONAME" }, { "model0", "sarge" }, { "color0", "4" }, { "handicap0", "100" }, { "sex0", "male" },
    { "crosshair0", "4" }, { "thirdperson0", "0" }, { "statusbar0", "1" }, { "messages0", "1" }, { "autoswitch0", "1" },
    { "run0", "1" }, { "joystickx0", "3" }, { "joysticky0", "3" }, { "mousex0", "20" }, { "mousey0", "20" }, { "invertmouse0", "0" },
};

// Player 0 settings and the engine cvars that they set.
enum { L_NAME, L_MODEL, L_COLOR, L_HANDICAP, L_SEX, L_RUN, L_JOYX, L_JOYY, L_MOUSEX, L_MOUSEY, L_INVERT, L_COUNT };
static struct {
    char *name;
    vmCvar_t vm;
    int count;
} links[L_COUNT] = {
    { "name0" }, { "model0" }, { "color0" }, { "handicap0" }, { "sex0" }, { "run0" },
    { "joystickx0" }, { "joysticky0" }, { "mousex0" }, { "mousey0" }, { "invertmouse0" }
};

// Input settings of players 2-4; the engine reads them as cl_run1, m_yaw1 and so on.
static struct {
    vmCvar_t vm[L_COUNT - L_RUN];
    int count[L_COUNT - L_RUN];
} playerInput[MAX_PLAYERS];

static const struct { int dc, q3; } keyMap[] = {
    KEY(9, K_TAB), KEY(13, K_ENTER), KEY(27, K_ESCAPE), KEY(32, K_SPACE), KEY(127, K_BACKSPACE), KEY(128, K_CAPSLOCK), KEY(130, K_PAUSE),
    KEY(131, K_UPARROW), KEY(132, K_DOWNARROW), KEY(133, K_LEFTARROW), KEY(134, K_RIGHTARROW),
    KEY(135, K_ALT), KEY(136, K_CTRL), KEY(137, K_SHIFT),
    KEY(138, K_INS), KEY(139, K_DEL), KEY(140, K_PGDN), KEY(141, K_PGUP), KEY(142, K_HOME), KEY(143, K_END),
    KEY(144, K_SCROLLOCK), KEY(145, K_PRINT),
    KEY(149, K_F1), KEY(150, K_F2), KEY(151, K_F3), KEY(152, K_F4), KEY(153, K_F5), KEY(154, K_F6),
    KEY(155, K_F7), KEY(156, K_F8), KEY(157, K_F9), KEY(158, K_F10), KEY(159, K_F11), KEY(160, K_F12),
    KEY(165, K_KP_HOME), KEY(166, K_KP_UPARROW), KEY(167, K_KP_PGUP), KEY(168, K_KP_LEFTARROW), KEY(169, K_KP_5),
    KEY(170, K_KP_RIGHTARROW), KEY(171, K_KP_END), KEY(172, K_KP_DOWNARROW), KEY(173, K_KP_PGDN), KEY(174, K_KP_ENTER),
    KEY(175, K_KP_INS), KEY(176, K_KP_DEL), KEY(177, K_KP_SLASH), KEY(178, K_KP_MINUS), KEY(179, K_KP_PLUS),
    KEY(180, K_KP_NUMLOCK), KEY(181, K_KP_STAR),
    KEY(183, K_PAD0_DPAD_UP), KEY(184, K_PAD0_DPAD_DOWN), KEY(185, K_PAD0_DPAD_LEFT), KEY(186, K_PAD0_DPAD_RIGHT),
    // The second pad of the console controller is the right stick.
    KEY(187, K_PAD0_RIGHTSTICK_UP), KEY(188, K_PAD0_RIGHTSTICK_DOWN), KEY(189, K_PAD0_RIGHTSTICK_LEFT), KEY(190, K_PAD0_RIGHTSTICK_RIGHT),
    KEY(191, K_PAD0_A), KEY(192, K_PAD0_B), KEY(193, K_PAD0_LEFTSHOULDER), KEY(194, K_PAD0_RIGHTSHOULDER),
    KEY(195, K_PAD0_X), KEY(196, K_PAD0_Y), KEY(197, K_PAD0_BACK), KEY(198, K_PAD0_LEFTTRIGGER), KEY(199, K_PAD0_RIGHTTRIGGER),
    KEY(200, K_PAD0_LEFTSTICK_UP), KEY(201, K_PAD0_LEFTSTICK_DOWN), KEY(202, K_PAD0_LEFTSTICK_LEFT), KEY(203, K_PAD0_LEFTSTICK_RIGHT),
    // The console counts the right mouse button as the third one.
    KEY(204, K_PAD0_START), KEY(205, K_MOUSE1), KEY(206, K_MOUSE3), KEY(207, K_MOUSE2), KEY(212, K_MWHEELUP), KEY(213, K_MWHEELDOWN),
};

static const struct { char *name; int key; } keyNames[] = {
    { "TAB", 9 }, { "ENTER", 13 }, { "ESCAPE", 27 }, { "SPACE", 32 }, { "BACKSPACE", 127 },
    { "UPARROW", 131 }, { "DOWNARROW", 132 }, { "LEFTARROW", 133 }, { "RIGHTARROW", 134 },
    { "ALT", 135 }, { "CTRL", 136 }, { "SHIFT", 137 }, { "INS", 138 }, { "DEL", 139 },
    { "PGDN", 140 }, { "PGUP", 141 }, { "HOME", 142 }, { "END", 143 },
    { "PAD_UP", 183 }, { "PAD_DOWN", 184 }, { "PAD_LEFT", 185 }, { "PAD_RIGHT", 186 },
    { "PAD_UP2", 187 }, { "PAD_DOWN2", 188 }, { "PAD_LEFT2", 189 }, { "PAD_RIGHT2", 190 },
    { "BUTTON_A", 191 }, { "BUTTON_B", 192 }, { "BUTTON_C", 193 }, { "BUTTON_D", 194 },
    { "BUTTON_X", 195 }, { "BUTTON_Y", 196 }, { "BUTTON_Z", 197 },
    { "TRIGGER_LEFT", 198 }, { "TRIGGER_RIGHT", 199 },
    { "JOYSTICK_UP", 200 }, { "JOYSTICK_DOWN", 201 }, { "JOYSTICK_LEFT", 202 }, { "JOYSTICK_RIGHT", 203 },
    { "MOUSE1", 205 }, { "MOUSE2", 206 }, { "MOUSE3", 207 }, { "WHEELUP", 212 }, { "WHEELDOWN", 213 },
};

// Index = binding number of the console engine.
static char *commands[] = {
    NULL, "centerview", "+moveup", "+movedown", "+left", "+right", "+forward", "+back", "+lookup", "+lookdown",
    "+strafe", "+moveleft", "+moveright", "+speed", "+attack", "+button2", "+button3", "weapnext", "weapprev", "+zoom",
    "weapon 1", "weapon 2", "weapon 3", "weapon 4", "weapon 5", "weapon 6", "weapon 7", "weapon 8", "weapon 9",
    "+scores", "messagemode", "messagemode2", "messagemode3", "messagemode4"
};

// Twin-stick layout for PC gamepads, not a console preset: { key, binding number }.
static const int padBinds[][2] = {
    { 200, 6 }, { 201, 7 }, { 202, 11 }, { 203, 12 }, { 187, 8 }, { 188, 9 }, { 189, 4 }, { 190, 5 },
    { 199, 14 }, { 198, 19 }, { 191, 2 }, { 192, 3 }, { 195, 15 }, { 193, 18 }, { 194, 17 },
    { 183, 17 }, { 184, 18 }, { 197, 29 }
};

void trap_Error(const char *string) Q_NO_RETURN;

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

    if (!ui_debug.integer) {
        return;
    }
    va_start(ap, fmt);
    Q_vsnprintf(text, sizeof(text), fmt, ap);
    va_end(ap);
    trap_Print(text);
}

char *Cvar_VariableString(const char *name)
{
    static char text[4][MAX_CVAR_VALUE_STRING];
    static int n;

    n = (n + 1) & 3;
    trap_Cvar_VariableStringBuffer(name, text[n], sizeof(text[n]));
    return text[n];
}

char *Cmd_Argv(int arg)
{
    static char text[MAX_STRING_CHARS];

    trap_Argv(arg, text, sizeof(text));
    return text;
}

int UI_ReadFile(const char *name, char **buffer)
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

void DC_RenderScene(const refdef_t *fd)
{
    refdef_t r = *fd;

    r.x = fd->x * glconfig.vidWidth / 640;
    r.y = fd->y * glconfig.vidHeight / 480;
    r.width = fd->width * glconfig.vidWidth / 640;
    r.height = fd->height * glconfig.vidHeight / 480;
    trap_R_RenderScene(&r);
}

void DC_Draw3DModel(int x, int y, int w, int h, qhandle_t model, qhandle_t skin, vec3_t origin, vec3_t angles)
{
    refdef_t fd;
    refEntity_t ent;

    memset(&fd, 0, sizeof(fd));
    memset(&ent, 0, sizeof(ent));
    AnglesToAxis(angles, ent.axis);
    VectorCopy(origin, ent.origin);
    ent.hModel = model;
    ent.customSkin = skin;
    ent.renderfx = RF_NOSHADOW;
    fd.rdflags = RDF_NOWORLDMODEL;
    AxisClear(fd.viewaxis);
    fd.fov_x = fd.fov_y = 30;
    fd.x = x;
    fd.y = y;
    fd.width = w;
    fd.height = h;
    fd.time = uis.realtime;
    trap_R_ClearScene();
    trap_R_AddRefEntityToScene(&ent);
    trap_R_AddLightToScene(vec3_origin, 500, 1, 1, 1);
    DC_RenderScene(&fd);
}

static int KeyToEngine(int key)
{
    int i;

    for (i = 0; i < ARRAY_LEN(keyMap); i++) {
        if (keyMap[i].dc == key) {
            return keyMap[i].q3;
        }
    }
    return key > 32 && key < 127 ? key : -1;
}

static int KeyFromEngine(int key)
{
    int i;

    for (i = 0; i < ARRAY_LEN(keyMap); i++) {
        if (keyMap[i].q3 == key) {
            return keyMap[i].dc;
        }
    }
    return key > 32 && key < 127 ? key : 0;
}

static int NumPads(void)
{
    return Com_Clamp(0, MAX_DEVICES - 1, numGamepads.integer);
}

static qboolean IsSplit(void)
{
    return trap_Cvar_VariableValue("cl_localClients") > 1;
}

qboolean DC_CanSplit(void)
{
    return NumPads() > 0;
}

// The device menu has room for four devices. With four gamepads, the keyboard goes with the first one.
int DC_DeviceType(int device)
{
    if (NumPads() < MAX_DEVICES - 1) {
        if (!device) {
            return 2;
        }
        device--;
    }
    return device < NumPads() ? 1 : 0;
}

static void SetPort(int port, int player, qboolean save)
{
    devicePlayer[port] = player;
    if (save) {
        trap_Cvar_SetValue(va("port%d", port), player);
    }
}

void DC_ResetDevices(int player, qboolean save)
{
    int i;

    for (i = 0; i < MAX_DEVICES; i++) {
        SetPort(i, player, save);
    }
}

void DC_SetDevicePlayer(int device, int player, qboolean save)
{
    if (NumPads() == MAX_DEVICES - 1) {
        if (!device) {
            SetPort(0, player, save);
        }
        device++;
    }
    SetPort(device, player, save);
}

// A device without a player works for the first player, so it can close a menu that it opened.
static int EventPlayer(int port)
{
    int i, first = MAX_PLAYERS;

    if (devicePlayer[port] >= 0) {
        return devicePlayer[port];
    }
    for (i = 0; i < MAX_DEVICES; i++) {
        if (devicePlayer[i] >= 0 && devicePlayer[i] < first) {
            first = devicePlayer[i];
        }
    }
    return first == MAX_PLAYERS ? 0 : first;
}

void DC_PlayerCommand(const char *text)
{
    trap_Cmd_ExecuteText(EXEC_APPEND, IsSplit() ? va("local %d %s", dc_menuPlayer, text) : text);
}

// Each player binds only the keys of its own devices.
static int PlayerKey(int player, int key)
{
    int i;

    key = KeyToEngine(key);
    if (key >= K_PAD0_A && key <= K_PAD0_TOUCHPAD) {
        for (i = 1; i < MAX_DEVICES; i++) {
            if (devicePlayer[i] == player) {
                return PAD_KEY(key, i - 1);
            }
        }
        return -1;
    }
    return devicePlayer[0] == player ? key : -1;
}

static void BindPads(void)
{
    char text[256];
    int pad, i;

    for (pad = boundPads; pad < NumPads(); pad++) {
        for (i = K_PAD0_A; i <= K_PAD0_TOUCHPAD; i++) {
            trap_Key_GetBindingBuf(PAD_KEY(i, pad), text, sizeof(text));
            if (text[0]) {
                break;
            }
        }
        if (i <= K_PAD0_TOUCHPAD) {
            continue;
        }
        for (i = 0; i < ARRAY_LEN(padBinds); i++) {
            trap_Key_SetBinding(PAD_KEY(KeyToEngine(padBinds[i][0]), pad), commands[padBinds[i][1]]);
        }
    }
    boundPads = MAX(boundPads, NumPads());
}

int DC_GetBinding(int player, int key)
{
    char text[256];
    int i;

    key = PlayerKey(player, key);
    if (key < 0) {
        return 0;
    }
    trap_Key_GetBindingBuf(key, text, sizeof(text));
    for (i = 1; i < ARRAY_LEN(commands); i++) {
        if (!Q_stricmp(text, commands[i])) {
            return i;
        }
    }
    return 0;
}

// Binds of other commands (console, screenshot) are not in the menu, so a clear must keep them.
void DC_SetBinding(int player, int key, int id)
{
    int q3 = PlayerKey(player, key);

    if (q3 >= 0 && (id || DC_GetBinding(player, key))) {
        trap_Key_SetBinding(q3, id ? commands[id] : "");
    }
}

int DC_StringToKeynum(const char *name)
{
    int i;

    if (!name[0]) {
        return -1;
    }
    if (!name[1]) {
        return name[0];
    }
    for (i = 0; i < ARRAY_LEN(keyNames); i++) {
        if (!Q_stricmp(name, keyNames[i].name)) {
            return keyNames[i].key;
        }
    }
    return -1;
}

// cgame starts music too, so the track number is in a cvar that both modules set.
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
    trap_Cvar_SetValue("dc_track", track);
    trap_S_StartBackgroundTrack(va("music/track%02d.wav", track), va("music/track%02d.wav", track));
}

void DC_StopMusic(void)
{
    trap_Cvar_Set("dc_track", "0");
    trap_S_StopBackgroundTrack();
}

int DC_PlayingTrack(void)
{
    return trap_Cvar_VariableValue("dc_track");
}

void DC_GetConfigString(int index, char *buf, int size)
{
    if (!trap_GetConfigString(index, buf, size)) {
        buf[0] = 0;
    }
}

int DC_GameType(void)
{
    char info[MAX_INFO_STRING];

    DC_GetConfigString(CS_SERVERINFO, info, sizeof(info));
    return atoi(Info_ValueForKey(info, "g_gametype"));
}

qboolean DC_IsLocalServer(void)
{
    return trap_Cvar_VariableValue("sv_running") != 0;
}

// Page that the main menu opens after the game: 2 = level menu, 8 = server list, others = title.
void DC_SetReturn(int page)
{
    trap_Cvar_SetValue("ui_dc_return", page);
}

void DC_QueryMaster(void)
{
    trap_Cmd_ExecuteText(EXEC_APPEND, va("globalservers %d %d empty full\n", MASTER_NUMBER, DC_PROTOCOL));
}

#ifdef GEKKO
#define JOY_SPEED 0.0061f   // a full stick turns 200 degrees per second at the middle of the slider
#else
#define JOY_SPEED 0.022f
#endif

static void SetJoystick(const char *suffix, vmCvar_t *joyx, vmCvar_t *joyy)
{
    trap_Cvar_SetValue(va("j_yaw%s", suffix), -JOY_SPEED * joyx->value / 3);
    trap_Cvar_SetValue(va("j_pitch%s", suffix), JOY_SPEED * joyy->value / 3);
}

static void SetInput(const char *suffix, vmCvar_t *run, vmCvar_t *joyx, vmCvar_t *joyy, vmCvar_t *mousex, vmCvar_t *mousey, vmCvar_t *invert)
{
    trap_Cvar_SetValue(va("cl_run%s", suffix), run->integer);
    trap_Cvar_SetValue(va("m_yaw%s", suffix), 0.022f * mousex->value / 20);
    trap_Cvar_SetValue(va("m_pitch%s", suffix), (invert->integer ? -0.022f : 0.022f) * mousey->value / 20);
    SetJoystick(suffix, joyx, joyy);
}

static void ApplyPlayerInput(qboolean all)
{
    int player, i;

    for (player = 1; player < MAX_PLAYERS; player++) {
        vmCvar_t *vm = playerInput[player].vm;
        qboolean changed = all;

        for (i = 0; i < L_COUNT - L_RUN; i++) {
            trap_Cvar_Update(&vm[i]);
            if (vm[i].modificationCount != playerInput[player].count[i]) {
                playerInput[player].count[i] = vm[i].modificationCount;
                changed = qtrue;
            }
        }
        if (changed) {
            SetInput(va("%d", player), &vm[0], &vm[1], &vm[2], &vm[3], &vm[4], &vm[5]);
        }
    }
}

static void ApplyLinks(qboolean all)
{
    int i;
    qboolean input = qfalse;

    ApplyPlayerInput(all);

    for (i = 0; i < L_COUNT; i++) {
        trap_Cvar_Update(&links[i].vm);
        if (!all && links[i].vm.modificationCount == links[i].count) {
            continue;
        }
        links[i].count = links[i].vm.modificationCount;
        if (i <= L_SEX) {
            char name[16];

            Q_strncpyz(name, links[i].name, sizeof(name));
            name[strlen(name) - 1] = 0;
            trap_Cvar_Set(name, links[i].vm.string);
        } else {
            input = qtrue;
        }
    }
    // At startup the engine keeps the input settings of its own config.
    if (input && !all) {
        SetInput("", &links[L_RUN].vm, &links[L_JOYX].vm, &links[L_JOYY].vm, &links[L_MOUSEX].vm, &links[L_MOUSEY].vm, &links[L_INVERT].vm);
    }
#ifdef GEKKO
    // Old configs hold a stick speed that is too high, so the slider sets it at each start.
    if (all) {
        SetJoystick("", &links[L_JOYX].vm, &links[L_JOYY].vm);
    }
#endif
}

static char *PlayerCvar(const char *name, int player)
{
    return va("%.*s%d", (int)strlen(name) - 1, name, player);
}

static void InitMenus(void)
{
    int i, player;

    memset(&uis, 0, sizeof(uis));
    uis.startTime = uis.realtime = trap_Milliseconds();
    for (i = 0; i < ARRAY_LEN(cvarTable); i++) {
        trap_Cvar_Register(cvarTable[i].cvar, cvarTable[i].name, cvarTable[i].def, cvarTable[i].flags);
    }
    for (i = 0; i < ARRAY_LEN(playerCvars); i++) {
        for (player = 0; player < MAX_PLAYERS; player++) {
            trap_Cvar_Create(PlayerCvar(playerCvars[i].name, player), playerCvars[i].def, CVAR_ARCHIVE);
        }
    }
    trap_Cvar_Create("color", "4", CVAR_USERINFO | CVAR_ARCHIVE);
    for (i = 0; i < MAX_DEVICES; i++) {
        trap_Cvar_Create(va("port%d", i), "0", 0);
        devicePlayer[i] = Com_Clamp(-1, MAX_PLAYERS - 1, trap_Cvar_VariableValue(va("port%d", i)));
    }
    trap_Cvar_Create("dc_track", "0", CVAR_ROM);
    trap_Cvar_Set("dc_track", "0");
    for (i = 0; i < L_COUNT; i++) {
        trap_Cvar_Register(&links[i].vm, links[i].name, "", CVAR_ARCHIVE);
    }
    for (player = 1; player < MAX_PLAYERS; player++) {
        for (i = L_RUN; i < L_COUNT; i++) {
            trap_Cvar_Register(&playerInput[player].vm[i - L_RUN], PlayerCvar(links[i].name, player), "", CVAR_ARCHIVE);
        }
    }
    ApplyLinks(qtrue);
    trap_GetGlconfig(&glconfig);
    DC_InitDraw(&glconfig);
    fn_8c0ae972();
    fn_8c0a821c();
}

static void OpenMain(void)
{
    trap_Cvar_Update(&ui_return);
    trap_Cvar_Update(&ui_started);
    g_8c2e1310 = ui_return.integer == 8 ? 8 : 0;
    g_8c5219d8 = ui_return.integer == 2 ? 2 : 0;
    g_8c525cd4 = ui_started.integer;
    trap_Cvar_Set("ui_dc_return", "0");
    trap_Cvar_Set("ui_dc_started", "1");
    fn_8c0aea14(1, -1);
    g_8c2e1310 = 0;
}

static void KeyEvent(int key, qboolean down)
{
    int dc, port = 0;

    // The console sent the typed character and its key together; the engine sends the key first.
    if (key & K_CHAR_FLAG) {
        key &= ~K_CHAR_FLAG;
        if (pendingKey && key > 32 && key < 127) {
            fn_8c0ae618(EventPlayer(0), key, pendingKey);
        }
        pendingKey = 0;
        return;
    }
    if (key >= K_PAD1_A && key <= K_PAD3_LAST) {
        port = 2 + (key - K_PAD1_A) / PAD_NUM_KEYS;
        key = K_PAD0_A + (key - K_PAD1_A) % PAD_NUM_KEYS;
    } else if (key >= K_PAD0_A && key <= K_PAD0_TOUCHPAD) {
        port = 1;
    }
    dc = KeyFromEngine(key);
    if (!dc) {
        return;
    }
    uis.keyDown[dc] = down;
    if (!down) {
        return;
    }
    pendingKey = 0;
    if (dc > 32 && dc < 127 && !uis.keyDown[136]) {
        pendingKey = dc;
        return;
    }
    fn_8c0ae618(EventPlayer(port), dc, dc);
}

// As on the console, mouse movement steps through the items.
static void MouseEvent(int dx, int dy)
{
    int key = 0;

    mouseX += dx;
    mouseY += dy;
    if (abs(mouseY) > MOUSE_STEP) {
        key = mouseY > 0 ? 209 : 208;
    } else if (abs(mouseX) > MOUSE_STEP) {
        key = mouseX > 0 ? 211 : 210;
    }
    if (key) {
        mouseX = mouseY = 0;
        fn_8c0ae618(EventPlayer(0), key, key);
    }
}

static void Refresh(int time)
{
    int i;

    uis.frametime = time - uis.realtime;
    uis.realtime = dc_2dTime = time;
    for (i = 0; i < ARRAY_LEN(cvarTable); i++) {
        trap_Cvar_Update(cvarTable[i].cvar);
    }
    BindPads();
    ApplyLinks(qfalse);
    if (trap_Key_GetCatcher() & KEYCATCH_UI) {
        // The console cleared the frame; here old pixels stay where a menu draws nothing.
        if (g_8c525be4 == 1) {
            fn_8c0af296(0, 0, 640, 480, 0x000000ff, g_8c525aa0);
        }
        fn_8c0ae846();
    }
}

static void DrawWrapped(int y, unsigned int color, const char *text)
{
    char line[64];
    int n;

    while (*text) {
        for (n = 0; text[n] && text[n] != '\n' && n < 40; n++) {
        }
        if (text[n] && text[n] != '\n') {
            while (n > 1 && text[n] != ' ') {
                n--;
            }
        }
        Q_strncpyz(line, text, n + 1);
        fn_8c0aef24(320, y, &g_8c10d6e0, color, 8, line);
        text += n;
        while (*text == ' ' || *text == '\n') {
            text++;
        }
        y += 20;
    }
}

static void DrawConnectStep(int y, char *text, qboolean active, qboolean done)
{
    fn_8c0aef24(320, y, &g_8c10d6e0, active || done ? 0x8888ffff : 0x44447fff, 8, text);
    if (done) {
        fn_8c0aef24(485, y, &g_8c10d6e0, 0xff7700ff, 2, "OK");
    }
}

static void DrawConnectScreen(qboolean overlay)
{
    uiClientState_t cs;

    // cgame draws its own progress bar while the level loads.
    if (overlay) {
        return;
    }
    dc_2dTime = trap_Milliseconds();
    trap_GetClientState(&cs);
    fn_8c0af296(0, 0, 640, 480, 0xffffffff, trap_R_RegisterShaderNoMip("loading/loading3"));
    if (!Q_stricmp(cs.servername, "localhost")) {
        return;
    }
    fn_8c0aef24(320, 104, &g_8c10d6e0, 0x8888ffff, 8, "CONNECTING TO:");
    fn_8c0aef24(320, 124, &g_8c10d6e0, 0xa0a0a0ff, 8, va("%.32s", cs.servername));
    if (cs.messageString[0]) {
        DrawWrapped(190, 0xff4040ff, cs.messageString);
    } else {
        DrawConnectStep(170, "OPENING CONNECTION:  ", cs.connState == CA_CONNECTING, cs.connState > CA_CONNECTING);
        DrawConnectStep(190, "TESTING CONNECTION:  ", cs.connState == CA_CHALLENGING, cs.connState > CA_CHALLENGING);
        DrawConnectStep(210, "GETTING ARENA INFO:  ", cs.connState == CA_CONNECTED, cs.connState > CA_CONNECTED);
    }
    fn_8c0aef24(320, 390, &g_8c10d6e0, 0xa0a0a0ff, 8, "PRESS ESC TO CANCEL");
}

static qboolean ConsoleCommand(void)
{
    if (!Q_stricmp(Cmd_Argv(0), "ui_dc_vote")) {
        dc_menuPlayer = EventPlayer(0);
        fn_8c0aea14(10, 1 << dc_menuPlayer);
        return qtrue;
    }
    return fn_8c0ae5e0();
}

Q_EXPORT intptr_t vmMain(int command, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11)
{
    switch (command) {
    case UI_GETAPIVERSION:
        return UI_API_VERSION;
    case UI_INIT:
        InitMenus();
        return 0;
    case UI_SHUTDOWN:
        return 0;
    case UI_KEY_EVENT:
        KeyEvent(arg0, arg1);
        return 0;
    case UI_MOUSE_EVENT:
        MouseEvent(arg0, arg1);
        return 0;
    case UI_REFRESH:
        Refresh(arg0);
        return 0;
    case UI_IS_FULLSCREEN:
        return g_8c525be4 == 1;
    case UI_SET_ACTIVE_MENU:
        if (arg0 == UIMENU_MAIN || arg0 == UIMENU_NEED_CD || arg0 == UIMENU_BAD_CD_KEY) {
            OpenMain();
        } else if (arg0 == UIMENU_INGAME) {
            dc_menuPlayer = arg1 & (MAX_PLAYERS - 1);
            fn_8c0aea14(2, IsSplit() ? 1 << dc_menuPlayer : -1);
        } else if (arg0 == UIMENU_NONE) {
            fn_8c0aea14(0, 0);
        }
        return 0;
    case UI_CONSOLE_COMMAND:
        return ConsoleCommand();
    case UI_DRAW_CONNECT_SCREEN:
        DrawConnectScreen(arg0);
        return 0;
    case UI_HASUNIQUECDKEY:
        return qfalse;
    }
    return -1;
}
