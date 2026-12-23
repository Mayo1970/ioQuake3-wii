#include "ui_local.h"

// ui_title.c; the DC SEGA splash, the intro scene with three player models and the title menu.

static void fn_8c0af8fe(void);
static int fn_8c0af8ea(int player, int key);
static int fn_8c0b0320(void *m, void *item, int down, int key);
static void fn_8c0b03f0(void *item, int focus);
static int fn_8c0b0884(void *item, int key);
static void fn_8c0b08e0(void);
static int fn_8c0b0c94(int player, int key);
static void fn_8c0b0d18(int arg);

playerInfo_t g_8c525cd8;
playerInfo_t g_8c525fd8;
playerInfo_t g_8c5262d8;
refdef_t g_8c5265d8;
static int g_8c526748;
static int g_8c52674c;
static int g_8c526750;
static int g_8c526754;
static int g_8c526758;
static int g_8c52675c;
static int g_8c526760;
static int g_8c526764[5];
static int g_8c52677c;
static float g_8c526780;
static int g_8c526788;
static int g_8c52678c;
static int g_8c526790;
static int g_8c526794;
static int g_8c526798;
static int g_8c52679c;
static int g_8c5267a0;
static int g_8c5267a4;
static int g_8c5267a8;
static int g_8c5267ac;
static int g_8c5267b0;
static int g_8c5267b4;
static int g_8c5267b8[3];

static qhandle_t dc_tubeShader;

static shaderinfo_t g_8c10d930[] = {
    { &dc_tubeShader, "dc_tube" },
    { &g_8c525cc4, "bracket1" },
    { &g_8c525cc8, "bracket2" },
    { &g_8c525c60, "ui/bracket1_layer" },
    { &g_8c525c64, "ui/bracket2_layer" },
    { &g_8c526748, "quake3banner1a" },
    { &g_8c52674c, "quake3banner1b" },
    { &g_8c526750, "ui/quake3_text1" },
    { &g_8c525cd0, "newlogo" },
    { &g_8c526754, "arena_a" },
    { &g_8c526758, "arena_r" },
    { &g_8c52675c, "arena_e" },
    { &g_8c526760, "arena_n" },
    { NULL, NULL }
};
static char *g_8c10d998[] = { "SINGLE PLAYER", "MULTI PLAYER", "INTERNET GAME", "QUIT GAME", "SETUP" };
static item_t g_8c10d9ac = { 105, 100, 320, 0, 0, fn_8c0b0884, fn_8c0b0320, fn_8c0b03f0 };
static void *g_8c10d9cc[] = { &g_8c10d9ac };
menu_t g_8c10d9d0 = { 1, 1, g_8c10d9cc, fn_8c0b0d18, fn_8c0b08e0, fn_8c0b0c94 };
static menu_t g_8c10d9fc = { 0, 0, NULL, NULL, fn_8c0af8fe, fn_8c0af8ea };
static int g_8c10da28[] = { 3, 1, 4, 0, 2 };

static void fn_8c0af8b0(int arg)
{
    if (!g_8c526788) {
        g_8c526788 = 3000;
    } else if (g_8c526788 < 0) {
        fn_8c0ae69c(1, -1);
    }
}

static int fn_8c0af8ea(int player, int key)
{
    if (g_8c526788 > 0 && key) {
        g_8c526788 = 1;
    }
    return 0;
}

static void fn_8c0af8fe(void)
{
    fn_8c0af296(64, 112, 512, 256, -1, g_8c525cd4);
    if (g_8c526788 > 0 && uis.realtime - g_8c10d9fc.time >= g_8c526788) {
        g_8c526788 = -1;
        fn_8c0a8732(1, fn_8c0af8b0, 0);
    }
}

void fn_8c0af974(void)
{
    vec3_t angles;
    vec3_t org;
    float t;
    float x;
    float a;
    float d;

    g_8c5259f0 = uis.realtime * 0.7f;
    g_8c5265d8.time = uis.realtime;
    t = (uis.realtime - g_8c10d9d0.time) * 0.00059999998f;
    if (t > 0) {
        if (t < 1.0f) {
            x = -500.0f + 575.0f * t;
            if (x > -250.0f && !g_8c5267b0) {
                trap_S_StartLocalSound(g_8c5267b4, CHAN_LOCAL_SOUND);
                g_8c5267b0 = 1;
            }
        } else {
            x = 75.0f;
            g_8c525cd8.chat = 0;
            g_8c525fd8.chat = 0;
            g_8c5262d8.chat = 0;
        }
        a = 30.0f + (uis.realtime - g_8c10d9d0.time) * 0.00024999999f;
        g_8c5265d8.vieworg[0] = -(x * cos(a));
        g_8c5265d8.vieworg[1] = -(x * sin(a));
        angles[1] = a * 57.295781f;
        angles[0] = -5.0f;
        angles[2] = 0;
        AnglesToAxis(angles, g_8c5265d8.viewaxis);

        d = g_8c525cd8.origin[0] * g_8c5265d8.viewaxis[0][0] + g_8c525cd8.origin[1] * g_8c5265d8.viewaxis[0][1] + g_8c525cd8.origin[2] * g_8c5265d8.viewaxis[0][2];
        if (d < -19.0f && (g_8c52678c < 0 || !g_8c526798)) {
            if (!g_8c525cd8.chat) {
                trap_S_StartLocalSound(g_8c525cd8.sounds[1], CHAN_LOCAL_SOUND);
            }
            if (g_8c52678c < 0) {
                g_8c52678c = g_8c525cd8.weapon + 1;
                if (g_8c52678c > 9) {
                    g_8c52678c = 2;
                }
                UI_PlayerInfo_SetInfo(&g_8c525cd8, 22, 11, NULL, NULL, g_8c52678c, 0);
            } else {
                g_8c526798 = 1;
                if (!g_8c525cd8.chat) {
                    trap_S_StartLocalSound(g_8c525cd8.sounds[0], CHAN_LOCAL_SOUND);
                }
                UI_PlayerInfo_SetInfo(&g_8c525cd8, 22, 6, NULL, NULL, -1, 0);
            }
        } else if (d > 0 && g_8c52678c > 0 && g_8c526798) {
            g_8c5267a4 ^= 1;
            if (g_8c5267a4) {
                g_8c52678c = -1;
            } else {
                g_8c526798 = 0;
            }
        }
        d = g_8c525fd8.origin[0] * g_8c5265d8.viewaxis[0][0] + g_8c525fd8.origin[1] * g_8c5265d8.viewaxis[0][1] + g_8c525fd8.origin[2] * g_8c5265d8.viewaxis[0][2];
        if (d < -19.0f && (g_8c526790 < 0 || !g_8c52679c)) {
            if (!g_8c525fd8.chat) {
                trap_S_StartLocalSound(g_8c525fd8.sounds[1], CHAN_LOCAL_SOUND);
            }
            if (g_8c526790 < 0) {
                g_8c526790 = g_8c525fd8.weapon + 1;
                if (g_8c526790 > 9) {
                    g_8c526790 = 2;
                }
                UI_PlayerInfo_SetInfo(&g_8c525fd8, 22, 11, NULL, NULL, g_8c526790, 0);
            } else {
                g_8c52679c = 1;
                if (!g_8c525fd8.chat) {
                    trap_S_StartLocalSound(g_8c525fd8.sounds[0], CHAN_LOCAL_SOUND);
                }
                UI_PlayerInfo_SetInfo(&g_8c525fd8, 22, 6, NULL, NULL, -1, 0);
            }
        } else if (d > 0 && g_8c526790 > 0 && g_8c52679c) {
            g_8c5267a8 ^= 1;
            if (g_8c5267a8) {
                g_8c526790 = -1;
            } else {
                g_8c52679c = 0;
            }
        }
        d = g_8c5262d8.origin[0] * g_8c5265d8.viewaxis[0][0] + g_8c5262d8.origin[1] * g_8c5265d8.viewaxis[0][1] + g_8c5262d8.origin[2] * g_8c5265d8.viewaxis[0][2];
        if (d < -19.0f && (g_8c526794 < 0 || !g_8c5267a0)) {
            if (!g_8c5262d8.chat) {
                trap_S_StartLocalSound(g_8c5262d8.sounds[1], CHAN_LOCAL_SOUND);
            }
            if (g_8c526794 < 0) {
                g_8c526794 = g_8c5262d8.weapon + 1;
                if (g_8c526794 > 9) {
                    g_8c526794 = 2;
                }
                UI_PlayerInfo_SetInfo(&g_8c5262d8, 22, 11, NULL, NULL, g_8c526794, 0);
            } else {
                g_8c5267a0 = 1;
                if (!g_8c5262d8.chat) {
                    trap_S_StartLocalSound(g_8c5262d8.sounds[0], CHAN_LOCAL_SOUND);
                }
                UI_PlayerInfo_SetInfo(&g_8c5262d8, 22, 6, NULL, NULL, -1, 0);
            }
        } else if (d > 0 && g_8c526794 > 0 && g_8c5267a0) {
            g_8c5267ac ^= 1;
            if (g_8c5267ac) {
                g_8c526794 = -1;
            } else {
                g_8c5267a0 = 0;
            }
        }
        trap_R_ClearScene();
        UI_DrawPlayer(&g_8c525cd8);
        UI_DrawPlayer(&g_8c525fd8);
        UI_DrawPlayer(&g_8c5262d8);
        org[0] = g_8c5265d8.vieworg[0] * 2.0f;
        org[1] = g_8c5265d8.vieworg[1] * 2.0f;
        org[2] = -50.0f;
        trap_R_AddLightToScene(org, 650.0f, 1.0f, 1.0f, 1.0f);
        DC_RenderScene(&g_8c5265d8);
    }
}

static void fn_8c0afe48(void)
{
    vec3_t viewAngles;
    vec3_t moveAngles;
    int n;
    int m;
    int i;
    int j;

    n = fn_8c0ac804();
    m = fn_8c0ac882(0);
    if (g_8c525cd8.id != m || g_8c525fd8.id != m || g_8c5262d8.id != m) {
        n++;
    }
    if (n) {
        memset(&g_8c525cd8, 0, sizeof(playerInfo_t));
        memset(&g_8c525fd8, 0, sizeof(playerInfo_t));
        memset(&g_8c5262d8, 0, sizeof(playerInfo_t));
        for (i = 0; i < 3; i++) {
            g_8c5267b8[i] = rand() % 32;
            for (j = 0; j < i; j++) {
                if (g_8c5267b8[i] == g_8c5267b8[j]) {
                    i--;
                    break;
                }
            }
        }
        fn_8c0ac882(1);
        UI_PlayerInfo_SetModel(&g_8c525cd8, Info_ValueForKey(dc_botInfos[g_8c5267b8[0]], "model"));
        UI_PlayerInfo_SetModel(&g_8c525fd8, Info_ValueForKey(dc_botInfos[g_8c5267b8[1]], "model"));
        UI_PlayerInfo_SetModel(&g_8c5262d8, Info_ValueForKey(dc_botInfos[g_8c5267b8[2]], "model"));
        g_8c5267b4 = trap_S_RegisterSound("sound/items/poweruprespawn.adp", qfalse);
    }
    memset(&g_8c5265d8, 0, sizeof(refdef_t));
    AxisClear(g_8c5265d8.viewaxis);
    g_8c5265d8.rdflags = 1;
    g_8c5265d8.width = 640;
    g_8c5265d8.height = 480;
    g_8c5265d8.fov_x = 90.0f;
    g_8c5265d8.fov_y = 73.74f;
    viewAngles[0] = viewAngles[1] = viewAngles[2] = 0;
    moveAngles[0] = moveAngles[1] = moveAngles[2] = 0;
    viewAngles[1] = 60.0f;
    UI_PlayerInfo_SetInfo(&g_8c525cd8, 22, 11, viewAngles, moveAngles, 0, 0);
    UI_PlayerInfo_SetInfo(&g_8c525cd8, 22, 11, NULL, NULL, 2, 0);
    g_8c525cd8.origin[0] = 10.0f;
    g_8c525cd8.origin[1] = 17.3205f;
    g_8c525cd8.origin[2] = 0;
    viewAngles[1] = 180.0f;
    UI_PlayerInfo_SetInfo(&g_8c525fd8, 22, 11, viewAngles, moveAngles, 0, 0);
    UI_PlayerInfo_SetInfo(&g_8c525fd8, 22, 11, NULL, NULL, 2, 0);
    g_8c525fd8.origin[0] = -20.0f;
    g_8c525fd8.origin[1] = 0;
    g_8c525fd8.origin[2] = 0;
    viewAngles[1] = 300.0f;
    UI_PlayerInfo_SetInfo(&g_8c5262d8, 22, 11, viewAngles, moveAngles, 0, 0);
    UI_PlayerInfo_SetInfo(&g_8c5262d8, 22, 11, NULL, NULL, 2, 0);
    g_8c5262d8.origin[0] = 10.0f;
    g_8c5262d8.origin[1] = -17.3205f;
    g_8c5262d8.origin[2] = 0;
    g_8c52678c = -1;
    g_8c526790 = -1;
    g_8c526794 = -1;
    g_8c526798 = 1;
    g_8c52679c = 1;
    g_8c5267a0 = 1;
    g_8c5267a4 = 1;
    g_8c5267a8 = 1;
    g_8c5267ac = 1;
    g_8c525cd8.chat = 1;
    g_8c525fd8.chat = 1;
    g_8c5262d8.chat = 1;
    g_8c5267b0 = 0;
}

static void fn_8c0b0260(int arg)
{
    DC_StopMusic();
    switch (g_8c52677c) {
    case 0:
        fn_8c09d02a();
        break;
    case 1:
        if (DC_CanSplit()) {
            fn_8c09ce2a();
            break;
        }
        memset(g_8c51ecfc, 0, sizeof(g_8c51ecfc));
        g_8c51ecfc[0] = 1;
        fn_8c0a3fe4();
        break;
    case 2:
        fn_8c0b4384();
        break;
    case 3:
        trap_Cmd_ExecuteText(EXEC_APPEND, "quit\n");
        return;
    case 4:
        fn_8c0a9b04(0, 0);
        break;
    }
    fn_8c0a8732(2, NULL, 0);
}

static int fn_8c0b0320(void *m, void *item, int down, int key)
{
    (void)m;
    (void)item;
    (void)down;
    if (!g_8c526780) {
        switch (key) {
        case 208:
        case 200:
        case 183:
        case 131:
        case 166:
        case 212:
            g_8c52677c--;
            if (g_8c52677c < 0) {
                g_8c52677c = 4;
            }
            g_8c526780 = -22.0f;
            fn_8c0ae612(g_8c525c74);
            return 1;
        case 209:
        case 201:
        case 184:
        case 132:
        case 172:
        case 213:
            g_8c52677c++;
            if (g_8c52677c > 4) {
                g_8c52677c = 0;
            }
            g_8c526780 = 22.0f;
            fn_8c0ae612(g_8c525c74);
            return 1;
        }
    }
    return 0;
}

static void fn_8c0b03f0(void *item, int focus)
{
    int y;
    int i;
    int n;
    int style;
    unsigned int color;
    float sx;
    float sy;

    (void)item;
    (void)focus;
    y = g_8c10d9ac.y;
    fn_8c0ae34c(113, y, 75, 80, 414, 16544);
    if (g_8c526780 > 0) {
        g_8c526780 -= uis.frametime * 0.09999999f;
        if (g_8c526780 < 0) {
            g_8c526780 = 0;
        }
    } else if (g_8c526780 < 0) {
        g_8c526780 += uis.frametime * 0.09999999f;
        if (g_8c526780 > 0) {
            g_8c526780 = 0;
        }
    }
    fn_8c0af64c(0, y + 13, 640, 57);
    y += g_8c526780 - 9.0f;
    for (i = 0; i < 5; i++) {
        n = (g_8c52677c + i + 3) % 5;
        if ((i == 2 && !g_8c526780) || (i == 1 && g_8c526780 > 0) || (i == 3 && g_8c526780 < 0)) {
            color = 0xff7700ff;
            style = 25;
            y -= g_8c10d0a0.scaleY * 0.149999995f / 2.0f;
            sx = g_8c10d0a0.scaleX;
            sy = g_8c10d0a0.scaleY;
            g_8c10d0a0.scaleX *= 1.15f;
            g_8c10d0a0.scaleY *= 1.15f;
        } else {
            color = 0x808080ff;
            style = 9;
        }
        fn_8c0aef24(g_8c10d9ac.x, y, &g_8c10d0a0, color, style, g_8c10d998[n]);
        if (style & 16) {
            g_8c10d0a0.scaleX = sx;
            g_8c10d0a0.scaleY = sy;
        }
        y += 22;
}
    fn_8c0af64c(0, 0, 0, 0);
}

static int fn_8c0b0884(void *item, int key)
{
    (void)item;
    if (key != 100) {
        return 0;
    }
    fn_8c0ae612(g_8c525c70);
    fn_8c0a8732(1, fn_8c0b0260, 0);
    return -1;
}

// The one surface of maps/p_tube.bsp, a cone around the camera; an ioq3 ui module cannot load a world.
// ioq3 polys have no normals, so the environment and turb coordinates of the shader are made here.
static void fn_title_tube(void)
{
    static const float ctrl[9][2] = { { 0, -128 }, { 128, -128 }, { 128, 0 }, { 128, 128 }, { 0, 128 },
        { -128, 128 }, { -128, 0 }, { -128, -128 }, { 0, -128 } };
    static const vec3_t view = { -3600.0f, 128.0f, 128.0f };
    vec3_t ring[33];
    vec3_t face[32];
    polyVert_t verts[2][33];
    polyVert_t tri[3];
    refdef_t rd;
    vec3_t apex;
    vec3_t a;
    vec3_t b;
    vec3_t normal;
    vec3_t viewer;
    const float *c;
    const float *xyz;
    float now;
    float d;
    float f;
    int i;
    int j;

    VectorSet(apex, 4032.0f, 128.0f, 128.0f);
    for (i = 0; i <= 32; i++) {
        j = i == 32 ? 3 : i / 8;
        f = i / 8.0f - j;
        c = ctrl[j * 2];
        ring[i][0] = -4032.0f;
        ring[i][1] = 128.0f + (1 - f) * (1 - f) * c[0] + 2 * f * (1 - f) * c[2] + f * f * c[4];
        ring[i][2] = 128.0f + (1 - f) * (1 - f) * c[1] + 2 * f * (1 - f) * c[3] + f * f * c[5];
    }
    for (i = 0; i < 32; i++) {
        VectorSubtract(ring[i], apex, a);
        VectorSubtract(ring[i + 1], apex, b);
        CrossProduct(a, b, face[i]);
        VectorNormalize(face[i]);
    }
    now = uis.realtime * 0.001f * 0.5f;
    memset(verts, 0xff, sizeof(verts));
    for (i = 0; i <= 32; i++) {
        VectorAdd(face[i % 32], face[(i + 31) % 32], normal);
        VectorNormalize(normal);
        for (j = 0; j < 2; j++) {
            xyz = j ? apex : ring[i];
            VectorSubtract(view, xyz, viewer);
            VectorNormalize(viewer);
            d = 2 * DotProduct(normal, viewer);
            verts[j][i].st[0] = 1.0f + (normal[1] * d - viewer[1])
                + 0.25f * sin(((xyz[0] + xyz[2]) / 1024.0f + now) * 2 * M_PI);
            verts[j][i].st[1] = 1.0f - (normal[2] * d - viewer[2])
                + 0.25f * sin((xyz[1] / 1024.0f + now) * 2 * M_PI);
            // Quarter size: ioq3 cuts scenes without a world at 2048 units.
            VectorSubtract(xyz, view, a);
            VectorScale(a, 0.25f, verts[j][i].xyz);
        }
    }

    memset(&rd, 0, sizeof(rd));
    AxisClear(rd.viewaxis);
    rd.rdflags = RDF_NOWORLDMODEL;
    rd.time = uis.realtime;
    rd.width = 640;
    rd.height = 480;
    rd.fov_x = 90.0f;
    rd.fov_y = 73.74f;
    trap_R_ClearScene();
    for (i = 0; i < 32; i++) {
        tri[0] = verts[0][i];
        tri[1] = verts[0][i + 1];
        tri[2] = verts[1][i + 1];
        trap_R_AddPolyToScene(dc_tubeShader, 3, tri);
    }
    DC_RenderScene(&rd);
}

static void fn_8c0b08e0(void)
{
    unsigned int c[5];
    unsigned int v;
    int i;
    int y;
    float t;

    fn_title_tube();
    fn_8c0af296(13, 28, 613, 84, 0xcc0000cc, g_8c526750);
    fn_8c0af64c(13, 28, 601, 75);
    fn_8c0af296(0, 18, 640, 70, 0xaa0000ff, g_8c526748);
    fn_8c0af296(0, 58, 640, 70, 0xaa0000ff, g_8c52674c);
    fn_8c0af64c(0, 0, 0, 0);
    for (i = 0; i < 5; i++) {
        t = (uis.realtime - g_8c10d9d0.time - g_8c526764[i]) * 0.00099999996f;
        c[i] = fn_8c0aed34(t, 0, 0x55303000);
    }
    fn_8c0af296(100, 105, 57, 48, c[0], g_8c526754);
    fn_8c0af296(200, 105, 57, 48, c[1], g_8c526758);
    fn_8c0af296(300, 105, 57, 48, c[2], g_8c52675c);
    fn_8c0af296(400, 105, 57, 48, c[3], g_8c526760);
    fn_8c0af296(500, 105, 57, 48, c[4], g_8c526754);
    fn_8c0af974();
    t = (uis.realtime - g_8c10d9d0.time - 1000) * 0.0029999999f;
    if (t <= 0) {
        v = 140;
    } else {
        v = 100.0f + sin(t + 1.5707963f) * 40.0f;
    }
    fn_8c0af296(79, 33, 481, 414, (v << 24) | (v << 16) | (v << 8) | 0xff, g_8c525cd0);
    t = (uis.realtime - g_8c10d9d0.time - 1800) * 0.0039999998f;
    if (t < 0) {
        y = 0;
    } else if (t > 1.0f) {
        y = 120;
    } else {
        y = t * 120.0f;
    }
    g_8c10d9ac.y = 480 - y;
    fn_8c0adf18(&g_8c10d9d0);
    t = 1.0f - (uis.realtime - g_8c10d9d0.time) * 0.00099999996f;
    if (t > 0) {
        fn_8c0af296(0, 0, 640, 480, t * 255.0f, g_8c525aa0);
    }
}

static int fn_8c0b0c94(int player, int key)
{
    if (uis.realtime - g_8c10d9d0.time < 1000) {
        return 0;
    }
    return fn_8c0ae092(&g_8c10d9d0, player, key);
}

static void fn_8c0b0d18(int arg)
{
    int i;

    fn_8c0ae940(g_8c10d930);
    fn_8c0afe48();
    for (i = 0; i < 5; i++) {
        g_8c526764[g_8c10da28[i]] = i * 300;
    }
    DC_StartMusic(10);
}

void fn_8c0b0d74(int a)
{
    g_8c52677c = 1;
    DC_ResetDevices(0, qtrue);
    fn_8c0ae7a0(&g_8c10d9d0, a);
}

void fn_8c0b0dea(void)
{
    g_8c525cd4 = trap_R_RegisterShaderNoMip("ui/pr_sega");
    g_8c526788 = 0;
    fn_8c0ae7a0(&g_8c10d9fc, 1);
    fn_8c0a8732(2, fn_8c0af8b0, 0);
}
