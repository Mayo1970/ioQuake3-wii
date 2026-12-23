#include "cg_local.h"

void fn_8c038a04(int clientNum, int sound)
{
    int i, num;

    if (!cgs.localCg[clientNum]) {
        return;
    }
    if (!sound) {
        sound = cgs.clientinfo[clientNum].lcdIcon;
    }
    num = cgs.localCg[clientNum]->localNum;
    for (i = 0; i < MAX_SPLIT; i++) {
        if (dc_cl.localNums[i] == num) {
            DC_ShowLcdIcon(i, sound);
        }
    }
}

void fn_8c038ae4(const char *str)
{
    char *s;

    if (dc_cl.numLocalClients > 1) {
        return;
    }
    Q_strncpyz(g_client->centerPrint, str, sizeof(g_client->centerPrint));
    g_client->centerPrintTime = g_client->time + 3000;
    g_client->centerPrintY = 120;
    g_client->centerPrintFont = &g_8c10d820;
    g_client->centerPrintLines = 1;
    g_client->centerPrintFlags = 0;
    g_client->centerPrintColor = 0xa0a0a0ff;
    g_client->centerPrintColor2 = 0xa0a0a000;
    s = g_client->centerPrint;
    while (*s) {
        if (*s == '\n') {
            g_client->centerPrintLines++;
        }
        s++;
    }
}

void CG_ScanForCrosshairEntity(void)
{
    trace_t trace;
    vec3_t start, end;
    int content;

    VectorCopy(g_client->refdef.vieworg, start);
    VectorMA(start, 8192, g_client->refdef.viewaxis[0], end);
    CG_Trace(&trace, start, vec3_origin, vec3_origin, end, g_client->snap->ps.clientNum, 0x2000001);
    if (trace.entityNum >= MAX_SPLIT) {
        return;
    }
    content = trap_CM_PointContents(trace.endpos, 0);
    if (content & 64) {
        return;
    }
    if (cg_entities[trace.entityNum].currentState.powerups & 16) {
        return;
    }
    g_client->crosshairClientNum = trace.entityNum;
    g_client->crosshairClientTime = g_client->time + 1000;
}

void CG_Draw3DModel(int x, int y, int w, int h, qhandle_t model, qhandle_t skin, vec3_t origin, vec3_t angles)
{
    refdef_t refdef;
    refEntity_t ent;

    memset(&refdef, 0, sizeof(refdef));
    memset(&ent, 0, sizeof(ent));
    AnglesToAxis(angles, ent.axis);
    VectorCopy(origin, ent.origin);
    ent.hModel = model;
    ent.customSkin = skin;
    ent.renderfx = 64;
    refdef.rdflags = 1;
    AxisClear(refdef.viewaxis);
    refdef.fov_x = 30;
    refdef.fov_y = 30;
    refdef.x = x;
    refdef.y = y;
    refdef.width = w;
    refdef.height = h;
    refdef.time = g_client->time;
    trap_R_ClearScene();
    trap_R_AddRefEntityToScene(&ent);
    trap_R_AddLightToScene(vec3_origin, 500, 1, 1, 1);
    DC_RenderScene(&refdef);
}

void CG_DrawHead(int x, int y, int w, int h, int clientNum, vec3_t headAngles)
{
    clientInfo_t *ci;
    vec3_t origin;
    vec3_t mins, maxs;

    ci = &cgs.clientinfo[clientNum];
    if (!ci->infoValid) {
        return;
    }
    trap_R_ModelBounds(ci->headModel, mins, maxs);
    origin[0] = (maxs[2] - mins[2]) * (0.7 / 0.268);
    origin[1] = 0.5 * (mins[1] + maxs[1]);
    origin[2] = -0.5 * (mins[2] + maxs[2]);
    VectorAdd(origin, ci->headOffset, origin);
    CG_Draw3DModel(x, y, w, h, ci->headModel, ci->headSkin, origin, headAngles);
}

void CG_DrawFlagModel(int x, int y, int w, int h, int team)
{
    qhandle_t cm;
    vec3_t origin, angles;
    vec3_t mins, maxs;

    cm = team == TEAM_RED ? cgs.redFlagModel : cgs.blueFlagModel;
    trap_R_ModelBounds(cm, mins, maxs);
    origin[0] = (maxs[2] - mins[2]) * (0.7 / 0.268);
    origin[1] = 0.5 * (mins[1] + maxs[1]);
    origin[2] = -0.5 * (mins[2] + maxs[2]);
    angles[0] = angles[2] = 0;
    angles[1] = 60 * sin(1.0f * g_client->time / 2000);
    CG_Draw3DModel(x, y, w, h, cm, 0, origin, angles);
}

void CG_DrawStatusBarHead(int x, int y)
{
    vec3_t angles;
    float size, stretch;
    float frac;
    float s, c;

    VectorClear(angles);
    if (g_client->damageTime && g_client->time - g_client->damageTime < 500) {
        frac = (g_client->time - g_client->damageTime) / 500;
        size = 75 * (1.5 - frac * 0.5);
        stretch = size - 75;
        x -= stretch * 0.5 + g_client->damageX * stretch * 0.5;
        g_client->headStartYaw = 180 + g_client->damageX * 45;
        s = sin((crandom() * 32767) * (2 * M_PI / 65536)); c = cos((crandom() * 32767) * (2 * M_PI / 65536));
        g_client->headEndYaw = 180 + 20 * c;
        g_client->headEndPitch = 5 * s;
        g_client->headStartTime = g_client->time;
        g_client->headEndTime = g_client->time + 100 + random() * 2000;
    } else {
        if (g_client->time >= g_client->headEndTime) {
            g_client->headStartYaw = g_client->headEndYaw;
            g_client->headStartPitch = g_client->headEndPitch;
            g_client->headStartTime = g_client->headEndTime;
            g_client->headEndTime = g_client->time + 100 + random() * 2000;
            s = sin((crandom() * 32767) * (2 * M_PI / 65536)); c = cos((crandom() * 32767) * (2 * M_PI / 65536));
            g_client->headEndYaw = 180 + 20 * c;
            g_client->headEndPitch = 5 * s;
        }
        size = 75;
    }
    if (g_client->headStartTime > g_client->time) {
        g_client->headStartTime = g_client->time;
    }
    frac = (g_client->time - g_client->headStartTime) / (float)(g_client->headEndTime - g_client->headStartTime);
    frac = frac * frac * (3 - 2 * frac);
    angles[1] = g_client->headStartYaw + (g_client->headEndYaw - g_client->headStartYaw) * frac;
    angles[0] = g_client->headStartPitch + (g_client->headEndPitch - g_client->headStartPitch) * frac;
    CG_DrawHead(x, y - size, size, size, g_client->snap->ps.clientNum, angles);
}

void fn_8c0392c8(int x, int y, int clientNum, float alpha)
{
    clientInfo_t *ci;
    const char *s;
    char name[32];
    int color, color2;

    ci = &cgs.clientinfo[clientNum];
    if (!ci->infoValid) {
        return;
    }
    s = fn_8c040c34(CS_PLAYERS + clientNum);
    fn_8c0af84c(Info_ValueForKey(s, "n"), 32, 11, name);
    color = (int)(alpha * 255) | 0xffffff00;
    if (0) {
        color = color | 0xffffff00;
    }
    color2 = (int)(alpha * 255) | 0xa0a0a000;
    if (x < 320) {
        fn_8c0af304(x, y, 52, 52, color, 0xffffff00, ci->modelIcon);
        fn_8c0aef24(x, y + 52, &g_8c10d6e0, color2, 515, name);
    } else {
        fn_8c0af304(x - 52, y, 52, 52, color, 0xffffff00, ci->modelIcon);
        fn_8c0aef24(x, y + 52, &g_8c10d6e0, color2, 517, name);
    }
}

void CG_DrawAttacker(void)
{
    int clientNum;
    float alpha;

    if (!g_client->attackerTime) {
        return;
    }
    if (g_client->predictedPlayerState.stats[0] <= 0) {
        return;
    }
    clientNum = g_client->predictedPlayerState.persistant[PERS_ATTACKER];
    if (clientNum < 0 || clientNum >= MAX_SPLIT || clientNum == g_client->snap->ps.clientNum) {
        return;
    }
    if (g_client->time <= g_client->attackerTime) {
        alpha = 1.0;
    } else {
        alpha = 1.0 - (g_client->time - g_client->attackerTime) * 0.0025;
        if (alpha <= 0) {
            g_client->attackerTime = 0;
            return;
        }
    }
    fn_8c0392c8(620, 40, clientNum, alpha);
}

void CG_DrawCrosshairNames(void)
{
    float alpha;

    if (!g_client->drawCrosshair->integer) {
        return;
    }
    if (g_client->renderingThirdPerson) {
        return;
    }
    CG_ScanForCrosshairEntity();
    if (!g_client->crosshairClientTime) {
        return;
    }
    if (g_client->time <= g_client->crosshairClientTime) {
        alpha = 1.0;
    } else {
        alpha = 1.0 - (g_client->time - g_client->crosshairClientTime) * 0.0025;
        if (alpha <= 0) {
            g_client->crosshairClientTime = 0;
            return;
        }
    }
    fn_8c0392c8(20, 40, g_client->crosshairClientNum, alpha);
}

void CG_DrawReward(void)
{
    float alpha;
    int y, color;
    int i, x;

    if (!g_client->rewardTime) {
        return;
    }
    if (g_client->time <= g_client->rewardTime) {
        alpha = 1.0;
    } else {
        alpha = 1.0 - (g_client->time - g_client->rewardTime) * 0.0025;
        if (alpha <= 0) {
            g_client->rewardTime = 0;
            fn_8c038a04(g_client->snap->ps.clientNum, 0);
            return;
        }
    }
    y = alpha * 80;
    color = (int)(alpha * 160) | 0xffffff00;
    if (g_client->rewardCount < 5) {
        x = 320 - g_client->rewardCount * 48 / 2;
        for (i = 0; i < g_client->rewardCount; i++) {
            fn_8c0af2bc(x, y, 48, 48, color, g_client->rewardShader);
            x += 48;
        }
    } else {
        fn_8c0af2bc(296, y, 48, 48, color, g_client->rewardShader);
        fn_8c0aef24(359, y + 15, &g_8c10d6e0, color, 3, "X");
        fn_8c0aef24(379, y + 10, &g_8c10d7f8, color, 3, va("%d", g_client->rewardCount));
    }
    if (g_client->rewardSound) {
        fn_8c038a04(g_client->snap->ps.clientNum, g_client->rewardSound);
        g_client->rewardSound = 0;
    }
}

void CG_DrawCenterString(void)
{
    char linebuffer[128];
    font_t local;
    char *start;
    char *s;
    unsigned int l;
    int color;
    float y;
    float height;
    float spacing;
    font_t *font;
    float frac;
    char c;

    if (g_client->centerPrintTime <= g_client->time) {
        return;
    }
    frac = (g_client->centerPrintTime - g_client->time) * 0.0025;
    if (frac < 0) {
        frac = 0;
    } else if (frac > 1) {
        frac = 1;
    }
    color = fn_8c0aed34(frac, g_client->centerPrintColor2, g_client->centerPrintColor);
    height = g_client->centerPrintFont->scaleY * g_client->centerPrintFont->height;
    spacing = height * 0.2f;
    y = g_client->centerPrintY;
    if (g_client->centerPrintFlags & 1) {
        font = &local;
        memcpy(font, g_client->centerPrintFont, sizeof(local));
        frac += 0.25;
        font->scaleX *= frac;
        font->scaleY *= frac;
        y += 0.5f * ((1 - frac) * height);
    } else {
        font = g_client->centerPrintFont;
    }
    start = g_client->centerPrint;
    frac = height + spacing;
    while (1) {
        s = start;
        l = 0;
        for (;;) {
            c = *s;
            if (!c || c == '\n') {
                break;
            }
            l++;
            s++;
        }
        if (!l) {
            return;
        }
if (0) { return; } if (l > 127) {
            l = 127;
        }
        fn_8c0af84c(start, l + 1, 31, linebuffer);
        fn_8c0aef24(320, y, font, color, 521, linebuffer);
        if (!c) {
            return;
        }
        start = s + 1;
        y += frac;
    }
}


void CG_DrawCrosshair(void)
{
    float w, h;
    float f;

    if (g_client->drawCrosshair->integer && !g_client->renderingThirdPerson) {
        f = 32;
        w = f;
        h = f;
        f = g_client->time - g_client->itemPickupBlendTime;
        if (f < 200) {
            f = 1 + f * 0.005;
            w *= f;
            h *= f;
        }
        fn_8c0af2bc(g_client->refdef.x + 0.5 * (g_client->refdef.width - w), g_client->refdef.y + 0.5 * (g_client->refdef.height - h), w, h, -1, cgs.crosshairShader[g_client->drawCrosshair->integer - 1]);
    }
}



void fn_8c039924(void)
{
    if (cgs.gametype == 2) {
        return;
    }
    fn_8c0460cc();
    if (g_client->messages->integer && dc_cl.numLocalClients == 1) {
        DC_DrawChat();
    }
}

typedef struct { qhandle_t x; } one_t;

void trap_S_StartLocalSound(int sfx, int channel);
int sprintf(char *s, const char *format, ...);

void CG_DrawWarmupPlayers(void)
{
    int i;
    clientInfo_t *ci1, *ci2;

    if (g_client->warmup < 0) {
        fn_8c0aef24(320, 40, &g_8c10d2f8, 0xff7700ff, 25, "WAITING FOR PLAYERS");
        g_client->warmupCount = 0;
        return;
    }
    ci1 = NULL;
    ci2 = NULL;
    for (i = 0; i < cgs.maxclients; i++) {
        if (cgs.clientinfo[i].infoValid && cgs.clientinfo[i].team == 0) {
            if (!ci1) {
                ci1 = &cgs.clientinfo[i];
            } else {
                ci2 = &cgs.clientinfo[i];
                break;
            }
        }
    }
    if (ci1 && ci2) {
        fn_8c0aef24(270, 40, &g_8c10d280, 0xd0d0d0ff, 517, ci1->name);
        fn_8c0aef24(320, 42, &g_8c10d4d8, 0xff7700ff, 24, "VS");
        fn_8c0aef24(370, 40, &g_8c10d280, 0xd0d0d0ff, 515, ci2->name);
    }
}

void CG_DrawWarmup(void)
{
    int sec;

    sec = g_client->warmup;
    if (sec <= 0) {
        return;
    }
    sec = (sec - g_client->time) / 1000;
    if (sec < 0) {
        sec = 0;
    }
    fn_8c0aef24(320, 94, &g_8c10d118, 0xd0d000ff, 9, "STARTS IN:");
    if (sec == g_client->warmupCount) {
        return;
    }
    g_client->warmupCount = sec;
    switch (sec) {
    case 0:
        trap_S_StartLocalSound(cgs.count1Sound, 7);
        break;
    case 1:
        trap_S_StartLocalSound(cgs.count2Sound, 7);
        break;
    case 2:
        trap_S_StartLocalSound(cgs.count3Sound, 7);
        break;
    }
    sprintf(g_client->centerPrint, "%d", sec + 1);
    g_client->centerPrintTime = g_client->time + 1000;
    g_client->centerPrintY = 128;
    g_client->centerPrintFont = &g_8c10d2a8;
    g_client->centerPrintLines = 1;
    if (sec <= 2) {
        g_client->centerPrintFlags = 1;
        g_client->centerPrintColor = 0xffff00ff;
        g_client->centerPrintColor2 = 0xff000000;
    } else {
        g_client->centerPrintFlags = 0;
        g_client->centerPrintColor = 0xffff0040;
        g_client->centerPrintColor2 = 0xffff0040;
    }
}


void fn_8c039baa(void)
{
    int black;
    int sec;
    int color;
    const char *s;

    if (dc_cl.demoPlayback) {
        fn_8c0aef24(320, 40, &g_8c10d438, 0x8888ffff, 24, "DEMO MODE");
        CG_DrawCrosshairNames();
        CG_DrawAttacker();
        return;
    }
    if (cgs.voteTime) {
        if (cgs.voteModified) {
            cgs.voteModified = 0;
            trap_S_StartLocalSound(cgs.talkSound, 6);
        }
        sec = (30000 - (g_client->time - cgs.voteTime)) / 1000;
        if (sec < 0) {
            sec = 0;
        }
        fn_8c0aef24(320, 40, &g_8c10d708, 0xff7700ff, 25, va("VOTE: %d", sec));
        fn_8c0aef24(320, 60, &g_8c10d708, 0xa0a0a0ff, 9, cgs.voteString);
        fn_8c0aef24(320, 80, &g_8c10d708, 0xa0a0a0ff, 9, va("NO:%d YES:%d", cgs.voteNo, cgs.voteYes));
    }
    black = 255;
    if (g_client->snap->ps.persistant[3] == 3) {
        fn_8c0af39c(0, 394, 320, 46, 0, -1, g_8c525aa0);
        fn_8c0af39c(320, 394, 320, 46, -1, 0, g_8c525aa0);
        fn_8c0aef24(320, 398, &g_8c10d0c8, black, 8, "SPECTATOR");
        s = cgs.gametype == 1 ? "WAITING TO PLAY" : "PRESS START TO PLAY";
        fn_8c0aef24(320, 426, &g_8c10d0a0, black, 8, s);
        if (cgs.gametype == 1) {
            CG_DrawWarmupPlayers();
            CG_DrawWarmup();
        }
    } else if (g_client->snap->ps.pm_flags & 4096) {
        fn_8c0af39c(0, 40, 320, 46, 0, -1, g_8c525aa0);
        fn_8c0af39c(320, 40, 320, 46, -1, 0, g_8c525aa0);
        fn_8c0aef24(320, 42, &g_8c10d0a0, black, 8, "FOLLOWING");
        if (cgs.clientinfo[g_client->snap->ps.clientNum].team == 1) {
            color = 0xc00000ff;
        } else if (cgs.clientinfo[g_client->snap->ps.clientNum].team == 2) {
            color = 0xc0ff;
        } else {
            color = black;
        }
        fn_8c0aef24(320, 62, &g_8c10d0c8, color, 1560, cgs.clientinfo[g_client->snap->ps.clientNum].name);
        CG_DrawWarmup();
    } else if (g_client->warmup) {
        CG_DrawWarmupPlayers();
        CG_DrawWarmup();
    }
    if (dc_cl.numLocalClients == 1) {
        CG_DrawCrosshairNames();
        CG_DrawAttacker();
        if (g_client->messages->integer) {
            DC_DrawChat();
        }
    }
}

static lagometer_t lagometers[MAX_SPLIT];
#define lagometer lagometers[dc_view]



void CG_DrawDisconnect(void)
{
    usercmd_t cmd;

    if (dc_cl.connectPacketCount) {
        return;
    }
    if (dc_cl.demoPlayback) {
        return;
    }
    trap_GetUserCmd(trap_GetCurrentCmdNumber() - 63, &cmd);
    if (cmd.serverTime <= g_client->snap->ps.commandTime || cmd.serverTime > g_client->time) {
        return;
    }
    fn_8c0af2bc(0, 110, 640, 70, 0x101010c0, g_8c525aa0);
    fn_8c0aef24(320, 120, &g_8c10d1b8, 0xff7700ff, 24, "CONNECTION");
    fn_8c0aef24(320, 150, &g_8c10d1b8, 0xff7700ff, 24, "INTERRUPTED!");
    g_client->centerPrintTime = 0;
}

void CG_DrawLagometer(int x, int y, int w, int h)
{
    int a, i;
    float v;
    float mid, range;
    float vscale;

    fn_8c0af2bc(x, y, w, h, 0x101010ff, g_8c525aa0);
    range = h / 3;
    mid = y + range;
    vscale = range / 300;
    for (a = 0; a < w; a++) {
        i = (lagometer.frameCount - 1 - a) & 127;
        v = lagometer.frameSamples[i];
        v *= vscale;
        if (v > 0) {
            if (v > range) {
                v = range;
            }
            fn_8c0af2bc(x + w - a, mid - v, 1, v, 0xffff00ff, g_8c525aa0);
        } else if (v < 0) {
            v = -v;
            if (v > range) {
                v = range;
            }
            fn_8c0af2bc(x + w - a, mid, 1, v, 0xffff, g_8c525aa0);
        }
    }
    range = h / 2;
    a = 0;
    vscale = range / 900;
    mid = y + h;
    y = mid - range;
    for (; a < w; a++) {
        i = (lagometer.snapshotCount - 1 - a) & 127;
        v = lagometer.snapshotSamples[i];
        if (v > 0) {
            if (lagometer.snapshotFlags[i] & 1) {
                h = 0xffff00ff;
            } else {
                h = 0xff00ff;
            }
            v = v * vscale;
            if (v > range) {
                v = range;
            }
            fn_8c0af2bc(x + w - a, mid - v, 1, v, h, g_8c525aa0);
        } else if (v < 0) {
            fn_8c0af2bc(x + w - a, y, 1, range, 0xff0000ff, g_8c525aa0);
        }
    }
}

void CG_AddLagometerFrameInfo(void)
{
    int offset;

    if (!(dc_cl.keyCatchers & 2)) {
        return;
    }
    offset = g_client->time - g_client->latestSnapshotTime;
    lagometer.frameSamples[lagometer.frameCount & 127] = offset;
    lagometer.frameCount++;
}

void CG_AddLagometerSnapshotInfo(snapshot_t *snap)
{
    if (!(dc_cl.keyCatchers & 2)) {
        return;
    }
    if (!snap) {
        lagometer.snapshotSamples[lagometer.snapshotCount & 127] = -1;
        lagometer.snapshotCount++;
        return;
    }
    lagometer.snapshotSamples[lagometer.snapshotCount & 127] = snap->ping;
    lagometer.snapshotFlags[lagometer.snapshotCount & 127] = snap->snapFlags;
    lagometer.snapshotCount++;
}



static const dcPoint_t timerPanel[8] = {
    { 270, 423 }, { 275, 418 }, { 364, 418 }, { 369, 423 }, { 369, 445 }, { 359, 455 }, { 280, 455 }, { 270, 445 }
};

void CG_DrawStatusBar(void)
{
    vec3_t angles;
    playerState_t *ps;
    vec3_t origin;
    qhandle_t armorModel;
    char scoreA[8];
    char scoreB[8];
    int sorted[16];
    int s1;
    float c;
    float s;
    centity_t *cent;
    int team;
    int i;
    int active;
    int value;
    int s2;
    int v;
    int v2;
    int color;
    int flags;
    qhandle_t model;
    qhandle_t shader;
    float fade;
    int y;
    gitem_t *item;
    int left;

    if (!g_client->statusbar->integer) {
        return;
    }
    CG_DrawStatusBarHead(283, 420);
    ps = &g_client->snap->ps;
    cent = &cg_entities[ps->clientNum];
    team = ps->persistant[3];
    active = 0;
    for (i = 0; i < 16; i++) {
        left = ps->powerups[i] - g_client->time;
        if (left >= 0 && i != 8 && i != 7) {
            sorted[active++] = i;
        }
    }
    fn_8c0af43c(19, 408, 142, 47, 0x10101080);
    fn_8c0af43c(167, 408, 97, 47, 0x10101080);
    fn_8c0af43c(376, 408, 97, 47, 0x10101080);
    if (active) {
        color = 0x101010c0;
    } else {
        color = 0x10101080;
    }
    fn_8c0af43c(479, 408, 142, 47, color);
    if (team == 1) {
        color = 0x500000c0;
    } else if (team == 2) {
        color = 0x50c0;
    } else {
        color = 0x101010c0;
    }
    fn_8c07cc90(timerPanel, 8, g_8c525aa0, color);
    fn_8c07c7ec(355, 370, 256, 64, 0, 0, 1, 1, -96, cgs.statusShader);
    fn_8c07c7ec(29, 370, 256, 64, 1, 0, 0, 1, -96, cgs.statusShader);

    s1 = cgs.scores1;
    s2 = cgs.scores2;
    if (cgs.gametype >= 3) {
        if (s1 > 99) {
            v = 99;
        } else if (s1 < -99) {
            v = -99;
        } else {
            v = s1;
        }
        sprintf(scoreA, "%d", v);
        if (s2 > 99) {
            v = 99;
        } else if (s2 < -99) {
            v = -99;
        } else {
            v = s2;
        }
        sprintf(scoreB, "%d", v);
        if (s1 >= s2) {
            if (team == 1) {
                fn_8c0af2bc(26, 415, 64, 32, 0x40000080, g_8c525aa0);
                fn_8c0af4e6(26, 415, 64, 32, 0xff8888c0);
            } else if (team == 2) {
                fn_8c0af2bc(90, 415, 64, 32, 0x4080, g_8c525aa0);
                fn_8c0af4e6(90, 415, 64, 32, 0x8888ffc0);
            }
            fn_8c0aef24(82, 426, &g_8c10d140, 0xcc4444c0, 4, scoreA);
            fn_8c0aef24(98, 426, &g_8c10d140, 0x8888ffc0, 2, scoreB);
        } else {
            if (team == 1) {
                fn_8c0af2bc(90, 415, 64, 32, 0x40000080, g_8c525aa0);
                fn_8c0af4e6(90, 415, 64, 32, 0xff8888c0);
            } else if (team == 2) {
                fn_8c0af2bc(26, 415, 64, 32, 0x4080, g_8c525aa0);
                fn_8c0af4e6(29, 415, 64, 32, 0x8888ffc0);
            }
            fn_8c0aef24(82, 426, &g_8c10d140, 0x8888ffc0, 4, scoreB);
            fn_8c0aef24(98, 426, &g_8c10d140, 0xcc4444c0, 2, scoreA);
        }
    } else {
        team = ps->persistant[0];
        if (team != s1) {
            s2 = team;
        }
        if (s1 > 99) {
            v = 99;
        } else if (s1 < -99) {
            v = -99;
        } else {
            v = s1;
        }
        sprintf(scoreA, "%d", v);
        if (s2 > 99) {
            v = 99;
        } else if (s2 < -99) {
            v = -99;
        } else {
            v = s2;
        }
        sprintf(scoreB, "%d", v);
        if (s1 != -9999) {
            if (team == s1) {
                fn_8c0af2bc(26, 417, 64, 30, 0x4060, g_8c525aa0);
                fn_8c0af4e6(26, 417, 64, 30, 0x8888ff60);
                color = 0x8888ffa0;
            } else {
                color = 0x707070ff;
            }
            fn_8c0aef24(82, 426, &g_8c10d140, color, 4, scoreA);
        }
        if (s2 != -9999) {
            if (team == s2 && team != s1) {
                fn_8c0af2bc(90, 417, 64, 30, 0x4060, g_8c525aa0);
                fn_8c0af4e6(90, 417, 64, 30, 0x8888ff60);
                color = 0x8888ffa0;
            } else {
                color = 0x707070ff;
            }
            fn_8c0aef24(98, 426, &g_8c10d140, color, 2, scoreB);
        }
    }

    if (cent->currentState.weapon) {
        value = ps->ammo[cent->currentState.weapon];
        if (value >= 0) {
            if (g_client->predictedPlayerState.weaponstate == 3 && g_client->predictedPlayerState.weaponTime > 100) {
                color = 0x88ff80;
            } else if (value > 0) {
                color = 0x88ffff;
            } else {
                color = 0xff7700ff;
            }
            if (g_client->lowAmmoWarning) {
                flags = 24;
            } else {
                flags = 8;
            }
            if (value > 999) {
                value = 999;
            }
            fn_8c0aef24(217, 379, &g_8c10d2d0, color, flags, va("%d", value));
        }
        model = cg_weapons[cent->currentState.weapon].ammoModel;
    } else {
        model = 0;
    }

    value = ps->stats[0];
    if (value > 999) {
        value = 999;
    } else if (value < -99) {
        value = -99;
    }
    if (value > ps->stats[6]) {
        color = 0xc0c0c0ff;
    } else {
        color = 0xff7700ff;
    }
    if (value < 25) {
        flags = 24;
    } else {
        flags = 8;
    }
    fn_8c0aef24(320, 426, &g_8c10d2f8, color, flags, va("%d", value));

    value = ps->stats[3];
    if (value > 0) {
        if (value > 999) {
            value = 999;
        }
        fn_8c0aef24(423, 379, &g_8c10d2d0, 0x88ffff, 8, va("%d", value));
        armorModel = cgs.armorModel;
    } else {
        armorModel = 0;
    }

    if (active) {
        i = sorted[(g_client->time >> 11) % active];
        if ((item = BG_FindItemForPowerup(i))) {
            fade = (ps->powerups[i] - g_client->time) * 0.001f;
            if (fade > 99) {
                fade = 99;
            }
            value = fade;
            if (fade > 5) {
                color = 0xc0c0c0ff;
                flags = 8;
            } else {
                color = (int)((fade - value) * 255) | 0xffffff00;
                flags = 136;
            }
            fn_8c0aef24(523, 422, &g_8c10d2f8, 0xff7700ff, flags, va("%d", value));
            fn_8c0af2bc(555, 408, 48, 48, color, cg_items[item - bg_itemlist].icon);
        }
    }

    if (g_client->itemPickupTime) {
        v2 = g_client->itemPickup;
        if (v2) {
        if (g_client->time <= g_client->itemPickupTime) {
            fade = 1.0f;
        } else {
            fade = 1.0f - (g_client->time - g_client->itemPickupTime) * 0.0025f;
            if (!(fade > 0)) {
                g_client->itemPickupTime = 0;
                fade = 0;
            }
        }
        fn_8c0af2bc(20, 332, 48, 48, (int)(fade * 160) | 0xffffff00, cg_items[v2].icon);
        fn_8c0aef24(76, 347, &g_8c10d6e0, (int)(fade * 255) | 0xa0a0a000, 2, bg_itemlist[v2].pickup_name);
    }
    }

    if (g_client->predictedPlayerState.powerups[7]) {
        shader = cgs.redFlagShader;
    } else if (g_client->predictedPlayerState.powerups[8]) {
        shader = cgs.blueFlagShader;
    } else {
        shader = 0;
    }
    y = 332;
    if (shader) {
        s = sin((g_client->time * 135.59502f) * (2 * M_PI / 65536)); c = cos((g_client->time * 135.59502f) * (2 * M_PI / 65536));
        color = fn_8c0aed34(0.5f * s + 0.5f, 0x808080a0, -96);
        fn_8c0af2bc(572, y, 48, 48, color, shader);
        y = 282;
    }
    shader = g_client->snap->ps.stats[1];
    if (shader) {
        fn_8c0af2bc(572, y, 48, 48, -96, cg_items[shader].icon);
    }

    VectorClear(angles);
    if (model) {
        s = sin((g_client->time * 10.430387f) * (2 * M_PI / 65536)); c = cos((g_client->time * 10.430387f) * (2 * M_PI / 65536));
        origin[0] = 70;
        origin[1] = 0;
        origin[2] = 0;
        angles[1] = 90 + 30 * s;
        CG_Draw3DModel(189, 405, 56, 56, model, 0, origin, angles);
    }
    if (armorModel) {
        origin[0] = 90;
        origin[1] = 0;
        origin[2] = -10;
        angles[1] = (g_client->time & 2047) * (360 / 2048.0f);
        CG_Draw3DModel(395, 405, 56, 56, armorModel, 0, origin, angles);
    }
}


void fn_8c03ac8c(void)
{
    int sorted[16];
    float c;
    float s;
    playerState_t *ps;
    centity_t *cent;
    int team;
    int i, active;
    int value, sec, holdable;
    int color, flags;
    qhandle_t shader;
    gitem_t *item;
    float fade;
    int y;
    int left;

    if (!g_client->statusbar->integer) {
        return;
    }
    ps = &g_client->snap->ps;
    cent = &cg_entities[ps->clientNum];
    team = ps->persistant[3];
    if (g_client->itemPickupTime) {
        sec = g_client->itemPickup;
        if (sec) {
        if (g_client->time <= g_client->itemPickupTime) {
            fade = 1.0f;
        } else {
            fade = 1.0f - (g_client->time - g_client->itemPickupTime) * 0.0025f;
            if (!(fade > 0)) {
                g_client->itemPickupTime = 0;
                fade = 0;
            }
        }
        fn_8c0af2bc(20, 410, 48, 48, (int)(fade * 160) | 0xffffff00, cg_items[sec].icon);
    }
    }

    if (cent->currentState.weapon) {
        fn_8c0af43c(88, 408, 140, 55, 0x101010c0);
        value = ps->ammo[cent->currentState.weapon];
        if (value >= 0) {
            if (g_client->predictedPlayerState.weaponstate == 3 && g_client->predictedPlayerState.weaponTime > 100) {
                color = 0x88ff80;
            } else if (value > 0) {
                color = 0x88ffff;
            } else {
                color = 0xff7700ff;
            }
            if (g_client->lowAmmoWarning) {
                flags = 24;
            } else {
                flags = 8;
            }
            if (value > 999) {
                value = 999;
            }
            fn_8c0aef24(180, 420, &g_8c10d370, color, flags, va("%d", value));
        }
        fn_8c0af2bc(94, 410, 48, 48, -96, cg_weapons[cent->currentState.weapon].ammoIcon);
    }

    if (team == 1) {
        color = 0x500000c0;
    } else if (team == 2) {
        color = 0x50c0;
    } else {
        color = 0x101010c0;
    }
    fn_8c0af43c(239, 408, 162, 55, color);

    value = ps->stats[0];
    if (value > 999) {
        value = 999;
    } else if (value < -99) {
        value = -99;
    }
    if (value > ps->stats[6]) {
        color = 0xc0c0c0ff;
    } else {
        color = 0xff7700ff;
    }
    if (value < 25) {
        flags = 24;
    } else {
        flags = 8;
    }
    fn_8c0aef24(345, 420, &g_8c10d370, color, flags, va("%d", value));

    value = ps->stats[3];
    if (value > 0) {
        fn_8c0af43c(412, 408, 140, 55, 0x101010c0);
        if (value > 999) {
            value = 999;
        }
        fn_8c0aef24(504, 420, &g_8c10d370, 0x88ffff, 8, va("%d", value));
        fn_8c0af2bc(418, 410, 48, 48, -96, cgs.armorIcon);
    }

    active = 0;
    for (i = 0; i < 16; i++) {
        left = ps->powerups[i] - g_client->time;
        if (left >= 0 && i != 8 && i != 7) {
            sorted[active++] = i;
        }
    }
    if (active) {
        i = sorted[(g_client->time >> 11) % active];
        item = BG_FindItemForPowerup(i);
        if (item) {
            fade = (ps->powerups[i] - g_client->time) * 0.001f;
            if (fade > 99) {
                fade = 99;
            }
            sec = fade;
            if (fade > 5) {
                color = 0xc0c0c0ff;
                flags = 8;
            } else {
                color = (int)((fade - sec) * 255) | 0xffffff00;
                flags = 136;
            }
            fn_8c0aef24(600, 372, &g_8c10d370, 0xff7700ff, flags, va("%d", sec));
            fn_8c0af2bc(576, 410, 48, 48, color, cg_items[item - bg_itemlist].icon);
        }
        y = 310;
    } else {
        y = 410;
    }

    if (g_client->predictedPlayerState.powerups[7]) {
        shader = cgs.redFlagShader;
    } else if (g_client->predictedPlayerState.powerups[8]) {
        shader = cgs.blueFlagShader;
    } else {
        shader = 0;
    }
    if (shader) {
        s = sin((g_client->time * 135.59502f) * (2 * M_PI / 65536)); c = cos((g_client->time * 135.59502f) * (2 * M_PI / 65536));
        color = fn_8c0aed34(0.5f * s + 0.5f, 0x808080a0, -96);
        fn_8c0af2bc(576, y, 48, 48, color, shader);
        y = y - 52;
    }
    holdable = g_client->snap->ps.stats[1];
    if (holdable) {
        fn_8c0af2bc(576, y, 48, 48, -96, cg_items[holdable].icon);
    }
    CG_DrawStatusBarHead(240, 465);
}

void fn_8c03b234(void)
{
    int sorted[16];
    float c;
    float s;
    playerState_t *ps;
    centity_t *cent;
    int team;
    int i, active;
    int value, sec, holdable;
    int color, flags;
    qhandle_t shader;
    gitem_t *item;
    float fade;
    int y;
    int left;

    if (!g_client->statusbar->integer) {
        return;
    }
    ps = &g_client->snap->ps;
    cent = &cg_entities[ps->clientNum];
    team = ps->persistant[3];
    if (g_client->itemPickupTime) {
        sec = g_client->itemPickup;
        if (sec) {
        if (g_client->time <= g_client->itemPickupTime) {
            fade = 1.0f;
        } else {
            fade = 1.0f - (g_client->time - g_client->itemPickupTime) * 0.0025f;
            if (!(fade > 0)) {
                g_client->itemPickupTime = 0;
                fade = 0;
            }
        }
        fn_8c0af2bc(20, 410, 48, 48, (int)(fade * 160) | 0xffffff00, cg_items[sec].icon);
    }
    }

    if (cent->currentState.weapon) {
        fn_8c0af43c(88, 408, 140, 55, 0x101010c0);
        value = ps->ammo[cent->currentState.weapon];
        if (value >= 0) {
            if (g_client->predictedPlayerState.weaponstate == 3 && g_client->predictedPlayerState.weaponTime > 100) {
                color = 0x88ff80;
            } else if (value > 0) {
                color = 0x88ffff;
            } else {
                color = 0xff7700ff;
            }
            if (g_client->lowAmmoWarning) {
                flags = 24;
            } else {
                flags = 8;
            }
            if (value > 999) {
                value = 999;
            }
            fn_8c0aef24(158, 420, &g_8c10d398, color, flags, va("%d", value));
        }
    }

    if (team == 1) {
        color = 0x500000c0;
    } else if (team == 2) {
        color = 0x50c0;
    } else {
        color = 0x101010c0;
    }
    fn_8c0af43c(239, 408, 162, 55, color);

    value = ps->stats[0];
    if (value > 999) {
        value = 999;
    } else if (value < -99) {
        value = -99;
    }
    if (value > ps->stats[0]) {
        color = 0xc0c0c0ff;
    } else {
        color = 0xff7700ff;
    }
    if (value < 25) {
        flags = 24;
    } else {
        flags = 8;
    }
    fn_8c0aef24(320, 420, &g_8c10d398, color, flags, va("%d", value));

    value = ps->stats[3];
    if (value > 0) {
        fn_8c0af43c(412, 408, 140, 55, 0x101010c0);
        if (value > 999) {
            value = 999;
        }
        fn_8c0aef24(482, 420, &g_8c10d398, 0x88ffff, 8, va("%d", value));
    }

    active = 0;
    for (i = 0; i < 16; i++) {
        left = ps->powerups[i] - g_client->time;
        if (left >= 0 && i != 8 && i != 7) {
            sorted[active++] = i;
        }
    }
    if (active) {
        i = sorted[(g_client->time >> 11) % active];
        item = BG_FindItemForPowerup(i);
        if (item) {
            fade = (ps->powerups[i] - g_client->time) * 0.001f;
            if (fade > 99) {
                fade = 99;
            }
            sec = fade;
            if (fade > 5) {
                color = 0xc0c0c0ff;
                flags = 8;
            } else {
                color = (int)((fade - sec) * 255) | 0xffffff00;
                flags = 136;
            }
            fn_8c0aef24(600, 372, &g_8c10d398, 0xff7700ff, flags, va("%d", sec));
            fn_8c0af2bc(576, 410, 48, 48, color, cg_items[item - bg_itemlist].icon);
        }
        y = 310;
    } else {
        y = 410;
    }

    if (g_client->predictedPlayerState.powerups[7]) {
        shader = cgs.redFlagShader;
    } else if (g_client->predictedPlayerState.powerups[8]) {
        shader = cgs.blueFlagShader;
    } else {
        shader = 0;
    }
    if (shader) {
        s = sin((g_client->time * 135.59502f) * (2 * M_PI / 65536)); c = cos((g_client->time * 135.59502f) * (2 * M_PI / 65536));
        color = fn_8c0aed34(0.5f * s + 0.5f, 0x808080a0, -96);
        fn_8c0af2bc(576, y, 48, 48, color, shader);
        y -= 52;
    }
    holdable = g_client->snap->ps.stats[1];
    if (holdable) {
        fn_8c0af2bc(576, y, 48, 48, -96, cg_items[holdable].icon);
    }
}


extern cvar_t *cl_paused;
void CG_DrawWeaponSelect(void);

void CG_Draw2D(void)
{
    if (g_client->snap->ps.pm_type == 5) {
        fn_8c039924();
        return;
    }
    if (cl_paused->integer) {
        if (dc_cl.numLocalClients > 1) {
            fn_8c0aef24(320, 40, &g_8c10d438, 0x8888ffff, 24, va("PLAYER %d", g_client->localNum + 1));
        }
        return;
    }
    fn_8c039baa();
    if (g_client->snap->ps.persistant[3] == 3) {
        CG_DrawCrosshair();
    } else if (g_client->snap->ps.stats[0] > 0) {
        CG_DrawCrosshair();
        CG_DrawReward();
        CG_DrawWeaponSelect();
        if (dc_cl.numLocalClients == 1) {
            CG_DrawStatusBar();
        } else if (dc_cl.numLocalClients == 2) {
            fn_8c03ac8c();
        } else if (dc_cl.numLocalClients >= 3) {
            fn_8c03b234();
        }
    }
    if (!fn_8c0460cc()) {
        CG_DrawCenterString();
    }
    CG_DrawDisconnect();
}
