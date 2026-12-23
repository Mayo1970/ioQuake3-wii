#include "ui_local.h"

// DC setup hub: a carousel of four icons (player, controls, sound, exit); the console also had the VMU.

typedef struct {
    int width;
    int height;
    int *shader;
} icon_t;

static shaderinfo_t g_8c10c510[11];
static item_t g_8c10c570;
static item_t g_8c10c590;
static item_t g_8c10c5b0;
static item_t g_8c10c5f0;
static helpbox_t g_8c10c610;
static menu_t g_8c10c668;
static char *g_8c10c694[4];
static char *g_8c10c6a8[4];
static icon_t g_8c10c6bc[4];
static int g_8c10c6f8[4];

static int g_8c522eac;
static float g_8c522eb0;
static int g_8c522eb4;

static int fn_8c0a96c0(item_t *item, int key)
{
    int next;
    char *help;

    if (g_8c522eb0) {
        return -1;
    }
    next = -1;
    help = NULL;
    switch (item->id) {
    case 100:
        if (key == 103) {
            help = g_8c10c6a8[3];
            next = 104;
        } else if (key == 104) {
            help = g_8c10c6a8[1];
            next = 101;
        } else if (key == 100) {
            fn_8c0a5722(g_8c522eb4, g_8c522eac);
        }
        break;
    case 101:
        if (key == 103) {
            help = g_8c10c6a8[0];
            next = 100;
        } else if (key == 104) {
            help = g_8c10c6a8[2];
            next = 102;
        } else if (key == 100) {
            fn_8c0a84e8(g_8c522eb4);
        }
        break;
    case 102:
        if (key == 103) {
            help = g_8c10c6a8[1];
            next = 101;
        } else if (key == 104) {
            help = g_8c10c6a8[3];
            next = 104;
        } else if (key == 100) {
            fn_8c0a9588();
        }
        break;
    case 104:
        if (key == 103) {
            help = g_8c10c6a8[2];
            next = 102;
        } else if (key == 104) {
            help = g_8c10c6a8[0];
            next = 100;
        } else if (key == 100) {
            fn_8c0ae69c(0, -1);
        }
        break;
    }
    if (key == 103) {
        g_8c522eb0 = 1.5707963f;
    } else if (key == 104) {
        g_8c522eb0 = -1.5707963f;
    }
    if (help) {
        g_8c10c610.text = help;
        fn_8c0ada14(&g_8c10c610);
    }
    return next;
}

static void fn_8c0a981c(void)
{
    float fx;
    float a;
    int color;
    float w;
    float h;
    int *p;
    float scale;
    float y;
    int i;
    float base;
    float x;
    float fy;
    float c;
    float z;

    fn_8c0b65a4();
    fn_8c0ae408(85, 95, 89, 290, 470, 90, "SETUP");
    fn_8c0adee0(va("PLAYER %d", g_8c522eb4 + 1));
    if (g_8c522eb0 > 0) {
        g_8c522eb0 -= uis.frametime * 0.003f;
        if (g_8c522eb0 < 0) {
            g_8c522eb0 = 0;
        }
    } else if (g_8c522eb0 < 0) {
        g_8c522eb0 += uis.frametime * 0.003f;
        if (g_8c522eb0 > 0) {
            g_8c522eb0 = 0;
        }
    }
    base = g_8c10c668.cursor * 90 * 0.0174532765f + g_8c522eb0 + 1.5707949995f;
    for (p = g_8c10c6f8; p < &g_8c10c6f8[4]; p++) {
        i = (g_8c10c668.cursor + *p) % 4;
        a = i * 90 * 0.0174532765f - base;
        c = cos(a) * 200;
        z = sin(a) * 200 + 500;
        w = g_8c10c6bc[i].width;
        h = g_8c10c6bc[i].height;
        scale = 1.0f / z;
        fx = scale * (c - w / 2);
        fy = h / 2 * scale;
        h = h * scale;
        w = w * scale;
        h *= 320;
        w = w * 320;
        x = 320 + 320 * fx;
        y = 220 - fy * 240;
        color = fn_8c0aed34(scale * 270, 0, -1);
        fn_8c0af296(x, y, w, h, color, *g_8c10c6bc[i].shader);
    }
    if (!g_8c522eb0) {
        c = sin(uis.realtime * 0.0133333331f) * 0.15f + 0.85f;
        color = fn_8c0aed34(c, 0, 0xff770070);
        fn_8c0af296(201, 186, 38, 107, color, g_8c525b84);
        fn_8c0af296(401, 186, 38, 107, color, g_8c525b88);
        fn_8c0aef24(320, 350, &g_8c10d118, 0xff7700ff, 24, g_8c10c694[g_8c10c668.cursor]);
    }
    fn_8c0adf18(&g_8c10c668);
}

static void fn_8c0a9af0(int arg)
{
    fn_8c0ada14(&g_8c10c610);
    g_8c522eb0 = 0;
}

static shaderinfo_t g_8c10c510[11] = {
    { &g_8c525b24, "ui/back_layer02" },
    { &g_8c525b28, "ui/back_layer03" },
    { &g_8c525b04, "bracket_left" },
    { &g_8c525b08, "bracket_right" },
    { &g_8c525b70, "ui/setup/control" },
    { &g_8c525b74, "ui/setup/player" },
    { &g_8c525b78, "ui/setup/speaker" },
    { &g_8c525b7c, "ui/setup/exit" },
    { &g_8c525b84, "ui/setup/arrow_left" },
    { &g_8c525b88, "ui/setup/arrow_right" },
    { NULL, NULL }
};

static item_t g_8c10c570 = { 105, 100, 0, 0, 0, (itemEvent_t)fn_8c0a96c0, 0, NULL };
static item_t g_8c10c590 = { 105, 101, 0, 0, 0, (itemEvent_t)fn_8c0a96c0, 0, NULL };
static item_t g_8c10c5b0 = { 105, 102, 0, 0, 0, (itemEvent_t)fn_8c0a96c0, 0, NULL };
static item_t g_8c10c5f0 = { 105, 104, 0, 0, 0, (itemEvent_t)fn_8c0a96c0, 0, NULL };
static helpbox_t g_8c10c610 = { { 102, 105, 0, 415, 16 }, NULL, 0, 26 };
static void *g_8c10c64c[] = { &g_8c10c570, &g_8c10c590, &g_8c10c5b0, &g_8c10c5f0, &g_8c10c610, NULL };
static menu_t g_8c10c668 = { 1, 5, g_8c10c64c, fn_8c0a9af0, fn_8c0a981c };
static char *g_8c10c694[4] = { "PLAYER", "CONTROLS", "SOUND", "EXIT" };
static char *g_8c10c6a8[4] = {
    "^/PRESS ^1\023^/ OR ENTER TO SETUP YOUR CHARACTER'S ATTRIBUTES. ",
    "^/PRESS ^1\023^/ OR ENTER TO CUSTOMIZE YOUR CONTROLLER AND KEYBOARD SETTINGS. ",
    "^/PRESS ^1\023^/ OR ENTER TO SET THE AUDIO VOLUMES. ",
    "^/PRESS ^1\023^/ OR ENTER TO EXIT THE SETUP MENU. "
};
static icon_t g_8c10c6bc[4] = {
    { 87, 178, &g_8c525b74 },
    { 135, 142, &g_8c525b70 },
    { 125, 153, &g_8c525b78 },
    { 154, 143, &g_8c525b7c }
};
static int g_8c10c6f8[4] = { 2, 1, 3, 0 };

void fn_8c0a9b04(int player, int a)
{
    g_8c522eb4 = player;
    g_8c522eac = a;
    fn_8c0ae940(g_8c10c510);
    g_8c10c610.text = g_8c10c6a8[0];
    fn_8c0ae7a0(&g_8c10c668, 0);
}
