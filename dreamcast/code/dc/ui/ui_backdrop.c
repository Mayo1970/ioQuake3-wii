#include "ui_local.h"

// ui_backdrop.c; the DC menu backgrounds: pulsing character layers, the dark variant and the circuit scene.

typedef struct {
    int x;
    int y;
    int w;
    int h;
    int *shader;
} layer_t;

static int g_8c526ba4;
static int g_8c526ba8;
static int g_8c526bac;
static int g_8c526bb0;
static int g_8c526bb4;
static int g_8c526bb8;
static int g_8c526bbc;
static int g_8c526bc0;
static int g_8c526bc4;
static int g_8c526bc8;
static int g_8c526bcc;
static int g_8c526bd0;
static int g_8c526bd4;
static int g_8c526bd8;
static int g_8c526bdc;
static int g_8c526be0;
static int g_8c526be4;
static int g_8c526be8;
static int g_8c526bec[2];
static int g_8c526bf4;

static layer_t g_8c10f108[] = {
    { 0, 29, 602, 422, &g_8c526ba4 },
    { -30, 24, 418, 456, &g_8c526bb0 },
    { 0, 40, 399, 440, &g_8c526bc0 },
    { 0, 43, 402, 433, &g_8c526bc4 },
    { 0, 54, 494, 432, &g_8c526bc8 }
};
static layer_t g_8c10f16c[] = {
    { 13, 11, 184, 457, &g_8c526bb4 },
    { 17, 25, 206, 429, &g_8c526bd4 }
};
static layer_t g_8c10f194[] = {
    { 181, 18, 459, 443, &g_8c526bb8 },
    { 260, 43, 403, 434, &g_8c526bac },
    { 78, 35, 562, 409, &g_8c526bcc },
    { 0, 9, 640, 462, &g_8c526bbc },
    { 224, 40, 427, 440, &g_8c526bd0 }
};
static layer_t g_8c10f1f8[] = {
    { 317, 90, 324, 391, &g_8c526ba8 }
};
static shaderinfo_t g_8c10f20c[] = {
    { &g_8c526ba4, "uimajor" },
    { &g_8c526ba8, "uisarge01" },
    { &g_8c526bac, "uisarge02" },
    { &g_8c526bb0, "uistripe01" },
    { &g_8c526bb4, "uislash03" },
    { &g_8c526bb8, "uivisor01" },
    { &g_8c526bbc, "uivisor02" },
    { &g_8c526bc0, "uipatriot" },
    { &g_8c526bc4, "uianarki" },
    { &g_8c526bc8, "uiwrack" },
    { &g_8c526bcc, "uitankjr" },
    { &g_8c526bd0, "uiklesk" },
    { &g_8c526bd4, "uicrash" },
    { NULL, NULL }
};
static shaderinfo_t g_8c10f27c[] = {
    { &g_8c526bd8, "uibfg" },
    { &g_8c526be4, "uimachine" },
    { &g_8c526be0, "uirocket" },
    { &g_8c526bdc, "uirail" },
    { NULL, NULL }
};
static float g_8c10f2a4[] = { 1.5708f, 4.7123895f, 3.1415899f, 0 };
static int g_8c10f2b4[] = { 1, 1, 1, 1 };
static polyVert_t g_8c10f2c4[] = {
    { { 1024, 1024, 175 }, { 0, 1 }, { 0, 0, 0, 255 } },
    { { 8, 1024, 175 }, { 0, 0 }, { 0x88, 0x88, 0xff, 0xff } },
    { { 8, -1024, 175 }, { 1, 0 }, { 0x88, 0x88, 0xff, 0xff } },
    { { 1024, -1024, 175 }, { 1, 1 }, { 0, 0, 0, 255 } }
};
static polyVert_t g_8c10f324[] = {
    { { 8, 1024, -175 }, { 0, 0 }, { 0x88, 0x88, 0xff, 0xff } },
    { { 1024, 1024, -175 }, { 0, 1 }, { 0, 0, 0, 255 } },
    { { 1024, -1024, -175 }, { 1, 1 }, { 0, 0, 0, 255 } },
    { { 8, -1024, -175 }, { 1, 0 }, { 0x88, 0x88, 0xff, 0xff } }
};

void fn_8c0b637c(void)
{
    int i;
    int n;
    float a;
    float f;
    int k;
    unsigned int color;
    layer_t *l;
    float x;
    float c;
    float w;

    fn_8c0af296(0, 0, 640, 480, 0xffffffff, g_8c525ccc);
    for (i = 0; i < 4; i++) {
        a = uis.realtime * 0.0005f + g_8c10f2a4[i];
        f = sin(a) * 3;
        if (f <= -1) {
            if (g_8c10f2b4[i] > 0) {
                g_8c10f2b4[i] = -g_8c10f2b4[i];
            }
            continue;
        }
        if (f > 1) {
            f = 1;
        }
        if (g_8c10f2b4[i] < 0) {
            n = 1 - g_8c10f2b4[i];
            switch (i) {
            case 0:
                n = n % (sizeof(g_8c10f108) / sizeof(g_8c10f108[0]));
                break;
            case 1:
                n = n % (sizeof(g_8c10f16c) / sizeof(g_8c10f16c[0]));
                break;
            case 2:
                n = n % (sizeof(g_8c10f194) / sizeof(g_8c10f194[0]));
                break;
            case 3:
                n = n % (sizeof(g_8c10f1f8) / sizeof(g_8c10f1f8[0]));
                break;
            }
            g_8c10f2b4[i] = n + 1;
        }
        n = g_8c10f2b4[i] - 1;
        switch (i) {
        case 0:
            l = &g_8c10f108[n];
            break;
        case 1:
            l = &g_8c10f16c[n];
            break;
        case 2:
            l = &g_8c10f194[n];
            break;
        case 3:
            l = &g_8c10f1f8[n];
            break;
        }
        k = f * 64 + 64;
        color = k << 24 | k << 16 | k << 8 | 255;
        c = cos(a);
        if (c < 0) {
            f = 1.05f - f * 0.05f;
            if (f < 1) {
                f = 1;
            }
        } else {
            f = 1;
        }
        if (i < 2) {
            w = l->w * f;
            x = l->x;
        } else {
            w = l->w * f;
            x = l->x + l->w - w;
        }
        fn_8c0af296(x, l->y, w, l->h * f, color, *l->shader);
    }
}

void fn_8c0b65a4(void)
{
    int i;
    unsigned int c;
    unsigned int color;
    float tmp641;
    float f;

    fn_8c0af296(0, 0, 640, 480, 0x181830ff, g_8c525aa0);
    for (i = 0; i < 4; i++) {
        f = sin(g_8c10f2a4[i] + uis.realtime * 0.0005f) * 2 + 0.5f;
        if (f <= 0) {
            continue;
        }
        if (i & 2) {
            c = 0x202030ff;
        } else {
            c = 0x101010ff;
        }
        tmp641 = f;
        color = fn_8c0aed34(tmp641, 0, c);
        fn_8c0af296(0, 0, 640, 480, color, *g_8c10f27c[i].handle);
    }
}

void fn_8c0b6666(void)
{
    fn_8c0ae940(g_8c10f20c);
    fn_8c0ae940(g_8c10f27c);
    g_8c526be8 = trap_R_RegisterShaderNoMip("ui/circuit");
    g_8c525ccc = trap_R_RegisterShaderNoMip("splash1");
    g_8c526bec[0] = trap_S_RegisterSound("sound/misc/electric_01.adp", qfalse);
    g_8c526bec[1] = trap_S_RegisterSound("sound/misc/electric_02.adp", qfalse);
}

void fn_8c0b6728(void)
{
    refdef_t refdef;

    memset(&refdef, 0, sizeof(refdef));
    AxisClear(refdef.viewaxis);
    refdef.rdflags = 1;
    refdef.time = uis.realtime;
    refdef.width = 640;
    refdef.height = 480;
    refdef.fov_x = 90;
    refdef.fov_y = 73.74f;
    trap_R_ClearScene();
    trap_R_AddPolyToScene(g_8c526be8, 4, g_8c10f2c4);
    trap_R_AddPolyToScene(g_8c526be8, 4, g_8c10f324);
    DC_RenderScene(&refdef);
    if (uis.realtime > g_8c526bf4) {
        trap_S_StartLocalSound(g_8c526bec[rand() & 1], CHAN_LOCAL_SOUND);
        g_8c526bf4 = uis.realtime + rand() % 2500 + 1000;
    }
}
