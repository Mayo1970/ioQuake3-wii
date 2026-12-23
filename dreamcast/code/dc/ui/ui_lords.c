#include "ui_local.h"

// ui_lords.c; the DC "ARENA LORDS" ending: player model, credits, flying titles; the maze on the VMU has no PC version.

typedef struct {
    int y;
    font_t *font;
    int color;
    int style;
    char *text;
} credit_t;

typedef struct {
    int start;
    int x;
    int y;
    int type;
    int color;
} flyer_t;

static int g_8c51ec24;
static int g_8c51ec28;
static int g_8c51ec2c;
static int g_8c51ec30;
static int g_8c51ec34;
static flyer_t g_8c51ec54[2];
static int g_8c51ec7c;

static int g_8c1085dc[] = { 0xff80ffc0, 0x40ff40c0, 0x4040ffc0, 0xff7700c0, 0xffe040c0, 0x8888ffc0 };

static shaderinfo_t g_8c1085f4[] = {
    { &g_8c525b0c, "button3_left0" },
    { &g_8c525b10, "button3_left1" },
    { &g_8c51ec30, "arenalords" },
    { &g_8c51ec24, "ui/end/winner" },
    { &g_8c51ec28, "ui/end/champion" },
    { &g_8c51ec2c, "ui/end/victory" },
    { &g_8c51ec34, "swirl" },
    { NULL, NULL }
};

static bitmap_t g_8c108644 = { { 104, 100, 90, 400, 1, (itemEvent_t)fn_8c09932c, 0, (itemDraw_t)fn_8c099232 }, 171, 72, &g_8c525b0c, &g_8c525b10 };
static void *g_8c1086a4[] = { &g_8c108644 };
static menu_t g_8c1086ac = { 1, 1, g_8c1086a4, fn_8c099480, fn_8c0993a4, fn_8c0993f4 };

static polyVert_t g_8c1086d8[4] = {
    { { 64, -64, -25 }, { 0, 1 }, { 0x60, 0x60, 0x60, 0x60 } },
    { { -64, -64, -25 }, { 0, 0 }, { 0x60, 0x60, 0x60, 0x60 } },
    { { -64, 64, -25 }, { 1, 0 }, { 0x60, 0x60, 0x60, 0x60 } },
    { { 64, 64, -25 }, { 1, 1 }, { 0x60, 0x60, 0x60, 0x60 } }
};

static credit_t g_8c108738[] = {
    { 365, &g_8c10d3e8, 0x8888ffff, 17, "CONGRATULATIONS" },
    { 55, &g_8c10d2f8, 0xa0a0a0ff, 513, "" },
    { 50, &g_8c10d2f8, 0xc0c0c0ff, 1, "YOU ARE AN ARENA LORD." },
    { 250, &g_8c10d2f8, 0xc0c0c0ff, 1, "THERE IS YET ANOTHER" },
    { 35, &g_8c10d2f8, 0xc0c0c0ff, 1, "CHALLENGE." },
    { 70, &g_8c10d2f8, 0xc0c0c0ff, 1, "ITS REWARD WILL BRING" },
    { 35, &g_8c10d2f8, 0xc0c0c0ff, 1, "YOU GREAT STRENGTH AND" },
    { 35, &g_8c10d2f8, 0xc0c0c0ff, 1, "POWER." },
    { 70, &g_8c10d2f8, 0xc0c0c0ff, 1, "YOUR VMU WILL BE" },
    { 35, &g_8c10d2f8, 0xc0c0c0ff, 1, "YOUR GUIDE." },
    { 250, &g_8c10d3c0, 0xc0c0c0ff, 1, "id Software is:" },
    { 50, &g_8c10d708, 0x8888ffff, 1, "PROGRAMMING" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "John Carmack, Robert A. Duffy," },
    { 20, &g_8c10d708, 0xc0c0c0ff, 1, "Jim Dose" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "ART" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Adrian Carmack, Kevin Cloud," },
    { 20, &g_8c10d708, 0xc0c0c0ff, 1, "Kenneth Scott, Seneca Menard" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "GAME DESIGNER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Graeme Devine" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "LEVEL DESIGN" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Tim Willits, Christian Antkow," },
    { 20, &g_8c10d708, 0xc0c0c0ff, 1, "Paul Jaquays" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "CEO" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Todd Hollenshead" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "DIRECTOR OF BUSINESS DEVELOPMENT" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Marty Stratton" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "OFFICE MANAGER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Donna Jackson" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "DEVELOPMENT ASSISTANT" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Eric Webb" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "BOT AI" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Jan Paul van Waveren" },
    { 250, &g_8c10d3c0, 0xc0c0c0ff, 1, "Raster Productions" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "PROGRAMMING" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Aaron Seeler" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "ART" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Won Choi" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "LEVEL DESIGN" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Martin Kaai Cluney" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "ORIGINAL DREAMCAST MUSIC" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Razor" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "ADDITIONAL LEVEL DESIGN" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "William Joseph" },
    { 250, &g_8c10d3c0, 0xc0c0c0ff, 1, "Sega of America Dreamcast" },
    { 50, &g_8c10d708, 0x8888ffff, 1, "SENIOR PRODUCER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Scott Hawkins" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "NETWORK PRODUCER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Jeff Hedges" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "PRODUCT MANAGER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Rob Alvarez" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "ASSISTANT PRODUCT MANAGER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Cord Smith" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "PROJECT COORDINATOR" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Frank Viloria" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "LEAD TESTER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Chris Meyer" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "LEAD NETWORK TESTER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Darren Nagtalon" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "ASSISTANT LEAD TESTERS" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Keehwan Her, Jordan Romaidis" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "DEVELOPER SUPPORT" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Gary Lake, David Rudolph," },
    { 20, &g_8c10d708, 0xc0c0c0ff, 1, "Sammy Tabikh" },
    { 250, &g_8c10d3c0, 0xc0c0c0ff, 1, "Activision" },
    { 50, &g_8c10d708, 0x8888ffff, 1, "EXECUTIVE PRODUCER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Jonathan Knight" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "ASSISTANT PRODUCER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Steve Rosenthal" },
    { 250, &g_8c10d7f8, 0xa0a0a0ff, 1, "QUAKE III ARENA" },
    { 25, &g_8c10d7f8, 0xa0a0a0ff, 1, "DEVELOPED BY" },
    { 25, &g_8c10d7f8, 0xa0a0a0ff, 1, "ID SOFTWARE, INC." },
    { 25, &g_8c10d7f8, 0xa0a0a0ff, 1, "WWW.IDSOFTWARE.COM" },
    { 75, &g_8c10d7f8, 0xa0a0a0ff, 1, "DREAMCAST EDITION BY" },
    { 25, &g_8c10d7f8, 0xa0a0a0ff, 1, "RASTER PRODUCTIONS, LLC." },
    { 25, &g_8c10d7f8, 0xa0a0a0ff, 1, "WWW.RASTERPRODUCTIONS.COM" }
};

void fn_8c098698(void)
{
    int i;
    int n;
    int y;
    int t;
    unsigned int color;
    float f;
    credit_t *c;

    if (!g_8c51ec7c) {
        return;
    }
    t = (uis.realtime - g_8c51ec7c) * 0.025f;
    y = -t;
    n = sizeof(g_8c108738) / sizeof(g_8c108738[0]);
    for (i = 0; i < n; i++) {
        c = &g_8c108738[i];
        y += c->y;
        if (y <= 0) {
            continue;
        } else if (y >= 480) {
            break;
        }
        f = (y - 240) * 1.0f / 125;
        f = 1.0f - f * f;
        color = fn_8c0aed34(f, c->color & 0xffffff00, c->color);
        if ((unsigned char)color) {
            fn_8c0aef24(320, y, c->font, color, c->style | 8, c->text);
        }
    }
    if (y <= 0) {
        g_8c51ec7c = uis.realtime;
    }
}

void fn_8c098760(void)
{
    unsigned int i;
    flyer_t *f;
    float t;
    float c;
    int x;
    int color;
    int w;
    int shader;

    f = g_8c51ec54;
    for (i = 0; i < sizeof(g_8c51ec54) / sizeof(g_8c51ec54[0]); i++, f++) {
        t = (uis.realtime - f->start) * 0.0002f;
        if (t <= 0) {
            continue;
        } else if (t > 1.0f) {
            f->x = rand() % 600 + 20;
            f->y = (g_8c51ec54[i ^ 1].y + ((rand() & 1) + 1) * 120) % 480;
            f->start = uis.realtime + rand() * 1.0f / 32767 * 2000 + 1000;
            f->color = g_8c1085dc[rand() % 6];
            f->type = rand() % 3;
            continue;
        }
        c = cos(t * 2 * M_PI + M_PI);
        x = f->x - (uis.realtime - f->start) * 0.1f;
        color = fn_8c0aed34(c * 0.5f + 0.5f, f->color & 0xffffff00, f->color);
        if (f->type == 0) {
            shader = g_8c51ec2c;
            w = 568;
        } else if (f->type == 1) {
            shader = g_8c51ec28;
            w = 682;
        } else {
            shader = g_8c51ec24;
            w = 527;
        }
        fn_8c0af296(x, f->y, w, 119, color, shader);
    }
}

void fn_8c098958(int side)
{
    int i;
    int n;
    int offset;
    int x;
    int y;
    modelentry_t *m;

    offset = (int)(uis.realtime * 0.04f) / 96 % g_8c52010c;
    n = (int)(uis.realtime * 0.04f) % 96;
    if (!side) {
        x = 0;
        y = n - 96;
        offset = -offset;
    } else {
        x = 544;
        y = -n;
    }
    for (i = 0; i < 6; i++) {
        m = &g_8c51f1f4[(i + offset + g_8c52010c) % g_8c52010c];
        fn_8c0af296(x, y, 96, 96, 0xffffff50, m->icon);
        y += 98;
    }
}

void fn_8c098a88(void)
{
    int head;
    int skin;
    char model[64];
    vec3_t angles;

    trap_Cvar_VariableStringBuffer("model0", model, sizeof(model));
    if (!fn_8c0a521a(model, &head, &skin)) {
        strcpy(model, "sarge");
        head = 0;
        skin = 0;
    }
    fn_8c0ac804();
    fn_8c0ac882(1);
    memset(&g_8c521b74, 0, sizeof(g_8c521b74));
    UI_PlayerInfo_SetModel(&g_8c521b74, model);
    UI_PlayerInfo_SetInfo(&g_8c521b74, 22, 11, NULL, NULL, 2, 0);
    memset(&g_8c521a04, 0, sizeof(g_8c521a04));
    g_8c521a04.rdflags = 1;
    g_8c521a04.x = 0;
    g_8c521a04.y = 0;
    g_8c521a04.width = 640;
    g_8c521a04.height = 480;
    g_8c521a04.fov_x = 90;
    g_8c521a04.fov_y = 73.74f;
    g_8c521a04.vieworg[0] = g_8c109f54[head].scale * 70;
    g_8c521a04.vieworg[1] = 0;
    g_8c521a04.vieworg[2] = 10;
    angles[1] = 180;
    angles[0] = 0;
    angles[2] = 0;
    AnglesToAxis(angles, g_8c521a04.viewaxis);
    g_8c108738[1].text = Cvar_VariableString("name0");
}

void fn_8c098bfc(void)
{
    float org[6];

    g_8c5259f0 = uis.realtime * 0.7f;
    g_8c521a04.time = uis.realtime;
    trap_R_ClearScene();
    trap_R_AddPolyToScene(g_8c51ec34, 4, g_8c1086d8);
    UI_DrawPlayer(&g_8c521b74);
    org[0] = g_8c521a04.vieworg[0] * 2;
    org[1] = g_8c521a04.vieworg[1] * 2;
    org[2] = g_8c521a04.vieworg[2] * 5;
    trap_R_AddLightToScene(org, 800, 1, 1, 1);
    DC_RenderScene(&g_8c521a04);
}

void fn_8c098c8a(int mode)
{
    switch (mode) {
    case 2:
        g_8c51ec7c = uis.realtime;
        break;
    case 3:
        fn_8c0ae69c(1, -1);
        break;
    }
}

void fn_8c098d18(void)
{
    fn_8c0ae612(g_8c525c78);
    fn_8c0a8732(1, fn_8c098c8a, 3);
}

void fn_8c099232(bitmap_t *b, int focus)
{
    int color;
    int style;

    if (focus) {
        color = fn_8c0aed34(sin(uis.realtime * 0.013333333f) * 0.5f + 0.5f, 0x808080ff, -1);
        fn_8c0af296(b->generic.x, b->generic.y, b->w, b->h, color, *b->focusshader);
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 255;
        style = 8;
    }
    fn_8c0af296(b->generic.x, b->generic.y, b->w, b->h, -1, *b->shader);
    fn_8c0aef24(b->generic.x + 84, b->generic.y + 30, &g_8c10d0a0, color, style, "BACK");
}

int fn_8c09932c(item_t *item, int key)
{
    if (key == 100) {
        fn_8c098d18();
    }
    return -1;
}

void fn_8c0993a4(void)
{
    fn_8c098760();
    fn_8c0af296(27, 0, 586, 356, -1, g_8c51ec30);
    fn_8c098bfc();
    fn_8c098958(0);
    fn_8c098958(1);
    fn_8c098698();
    fn_8c0adee0("ARENA LORDS");
    fn_8c0adf18(&g_8c1086ac);
}

int fn_8c0993f4(int player, int key)
{
    switch (key) {
    case 202:
    case 203:
    case 201:
    case 200:
        return 0;
    case 207:
    case 192:
    case 27:
        fn_8c098d18();
        return 0;
    }
    return fn_8c0ae092(&g_8c1086ac, player, key);
}

void fn_8c099480(int arg)
{
    g_8c51ec7c = 0;
    fn_8c0a8732(2, fn_8c098c8a, 2);
    DC_StartMusic(15);
}

void fn_8c09952a(void)
{
    int i;
    modelentry_t *m;

    fn_8c0ae940(g_8c1085f4);
    fn_8c098a88();
    g_8c52010c = fn_8c0a163e(g_8c51f1f4, 4);
    for (i = 0, m = g_8c51f1f4; i < g_8c52010c; i++, m++) {
        if (!m->icon) {
            m->icon = trap_R_RegisterShaderNoMip(va("models/players/%s/icon_%s", m->model, m->skin));
        }
    }
    fn_8c0ae7a0(&g_8c1086ac, 0);
}
