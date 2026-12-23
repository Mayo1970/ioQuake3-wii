#include "ui_local.h"

// ui_select.c; the DC "SELECT PLAYERS" menu: four player columns with a model carousel each.

static menu_t g_8c109af4;

slot_t g_8c5209a8[4];
static modelentry_t g_8c520aa8[161];
static int g_8c5219c0;
static int g_8c5219c4;
static int g_8c5219c8;
static int g_8c5219cc;
static float g_8c5219d0;
static int g_8c5219d4;
int g_8c5219d8;

static void fn_8c0a3064(int i)
{
    slot_t *s;
    char buf[64];

    s = &g_8c5209a8[i];
    if (!s->bot) {
        sprintf(buf, "%s/%s", s->model, s->skin);
        trap_Cvar_Set(va("model%d", i), buf);
        trap_Cvar_Set(va("sex%d", i), g_8c109f48[s->sex]);
    } else {
        strcpy(g_8c51f124[i].name, s->name);
        strcpy(g_8c51f124[i].model, s->model);
        strcpy(g_8c51f124[i].skin, s->skin);
        g_8c51f124[i].skill = s->skill;
    }
}

static void fn_8c0a3112(int i)
{
    slot_t *s;
    int model;
    int skin;
    int ok;

    s = &g_8c5209a8[i];
    s->number = g_8c525c18[i];
    if (g_8c51ecfc[i]) {
        s->bot = 0;
        ok = fn_8c0a521a(Cvar_VariableString(va("model%d", i)), &model, &skin);
        if (!ok) {
            fn_8c0a521a("sarge/default", &model, &skin);
        }
        s->model = g_8c109f54[model].model;
        s->skin = g_8c109f54[model].skins[skin];
        s->sex = g_8c109f54[model].sex;
        fn_8c0af84c(Cvar_VariableString(va("name%d", i)), 32, 8, s->text);
    } else {
        s->bot = 1;
        s->skill = g_8c51f124[i].skill;
        s->name = g_8c51f124[i].name;
        s->model = g_8c51f124[i].model;
        s->skin = g_8c51f124[i].skin;
        fn_8c0af84c(s->name, 32, 8, s->text);
    }
    s->shader = 0;
}

static void fn_8c0a3250(int *red, int *blue)
{
    int i;

    *red = 0;
    *blue = 0;
    for (i = 0; i < 3; i++) {
        if (!Q_stricmp("red", g_8c5209a8[i].skin)) {
            (*red)++;
        } else if (!Q_stricmp("blue", g_8c5209a8[i].skin)) {
            (*blue)++;
        }
    }
}

static void fn_8c0a32ba(int *count)
{
    int i;

    *count = 0;
    for (i = 0; i < 3; i++) {
        if (g_8c5209a8[i].bot) {
            if (!Q_stricmp(g_8c5209a8[i].name, "OFF")) {
                continue;
            }
        }
        (*count)++;
    }
}

static void fn_8c0a330e(int i)
{
    slot_t *s;
    modelentry_t *m;
    int n;

    s = &g_8c5209a8[i];
    m = &g_8c520aa8[g_8c5219c4];
    s->name = m->name;
    s->model = m->model;
    s->skin = m->skin;
    s->sex = m->sex;
    s->shader = 0;
    n = i;
    if (s->bot) {
        fn_8c0af84c(s->name, 32, 8, s->text);
    }
    fn_8c0a3064(n);
}

static void fn_8c0a3398(int sel)
{
    slot_t *s;
    int red;
    int blue;
    int count;
    int ok;
    char buf[64];

    if (sel < -1) {
        sel = -1;
    } else if (sel > 4) {
        sel = 4;
    }
    g_8c5219c8 = sel;
    if (sel < 0 || sel > 3) {
        fn_8c0ae9b4(-1);
    } else {
        s = &g_8c5209a8[sel];
        if (s->bot) {
            fn_8c0ae9b4(-1);
        } else {
            fn_8c0ae9b4(1 << sel);
        }
        if (g_8c5219d8 == 0) {
            g_8c5219d4 = 0;
        } else if (g_8c5219d8 == 1) {
            switch (sel) {
            case 0:
            case 1:
            case 2:
                g_8c5219d4 = 0;
                break;
            case 3:
                fn_8c0a32ba(&count);
                if (count == 1) {
                    g_8c5219d4 = 4;
                } else {
                    g_8c5219d4 = 0;
                }
                break;
            }
        } else if (g_8c5219d8 == 3 || g_8c5219d8 == 4) {
            switch (sel) {
            case 0:
            case 1:
            case 2:
                g_8c5219d4 = 3;
                break;
            case 3:
                fn_8c0a3250(&red, &blue);
                if (!red) {
                    g_8c5219d4 = 1;
                } else if (!blue) {
                    g_8c5219d4 = 2;
                } else {
                    g_8c5219d4 = 3;
                }
                break;
            }
        }
        sprintf(buf, "%s/%s", s->model, s->skin);
        if (s->bot) {
            g_8c5219c0 = fn_8c0a163e(g_8c520aa8, g_8c5219d4);
            ok = fn_8c0a1568(s->name, buf, g_8c520aa8, g_8c5219c0, &g_8c5219c4);
        } else {
            g_8c5219c0 = fn_8c0a51a0(g_8c520aa8, g_8c5219d4);
            ok = fn_8c0a5072(buf, g_8c520aa8, g_8c5219c0, &g_8c5219c4);
        }
        if (!ok) {
            g_8c5219c4 = 0;
        }
        fn_8c0a330e(sel);
        g_8c5219d0 = 0;
    }
}

static int fn_8c0a34fc(void *m, void *item, int down, int key)
{
    int ret;

    (void)m;
    (void)item;
    if (g_8c5219d0) {
        return 1;
    }
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        g_8c5219c4 = (g_8c5219c4 + g_8c5219c0 - 1) % g_8c5219c0;
        g_8c5219d0 = -56.0f;
        fn_8c0a330e(g_8c5219c8);
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        g_8c5219c4 = (g_8c5219c4 + 1) % g_8c5219c0;
        g_8c5219d0 = 56.0f;
        fn_8c0a330e(g_8c5219c8);
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    case 98:
    case 66:
    case 192:
    case 27:
    case 207:
        fn_8c0a3398(g_8c5219c8 - 1);
        if (g_8c5219c8 < 0) {
            fn_8c0ae69c(0, -1);
        } else {
            fn_8c0ae612(g_8c525c74);
        }
        ret = 1;
        break;
    case 97:
    case 65:
    case 191:
    case 13:
    case 174:
    case 205:
        fn_8c0a3398(g_8c5219c8 + 1);
        if (g_8c5219c8 == 4) {
            g_8c5219cc = uis.realtime + 500;
        }
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    case 121:
    case 89:
    case 196:
        if (!g_8c5209a8[g_8c5219c8].bot) {
            fn_8c0a9b04(g_8c5219c8, g_8c5219d4);
        } else {
            fn_8c0a23f4(down, g_8c5219c8, g_8c5219d4);
        }
        ret = 1;
        fn_8c0ae612(g_8c525c74);
    }
    return ret;
}

static void fn_8c0a3720(void *item, int focus)
{
    slot_t *s;
    modelentry_t *m;
    int i;
    int ix;
    unsigned int color;
    int j;
    int x;
    int k;
    int alpha;
    unsigned int c;

    (void)item;
    (void)focus;
    if (g_8c5219d0 > 0) {
        g_8c5219d0 -= uis.frametime * 0.5f;
        if (g_8c5219d0 < 0) {
            g_8c5219d0 = 0;
        }
    } else if (g_8c5219d0 < 0) {
        g_8c5219d0 += uis.frametime * 0.5f;
        if (g_8c5219d0 > 0) {
            g_8c5219d0 = 0;
        }
    }
    fn_8c0af296(0, 400, 640, 80, 0xaf38, g_8c525aa0);
    for (x = 0, s = g_8c5209a8, i = 0; i < 4; x += 160, i++, s++) {
        if (!s->shader) {
            s->shader = trap_R_RegisterShaderNoMip(va("models/players/%s/splash_%s", s->model, s->skin));
        }
        color = g_8c109b20[i][1];
        fn_8c0af304(x, 80, 160, 400, -1, 255, s->shader);
        if (i < g_8c5219c8) {
            alpha = 255;
        } else {
            alpha = 80;
        }
        fn_8c0af296(x + 35, 250, 90, 90, color | alpha, s->number);
        if (s->bot) {
            fn_8c0aef24(x + 80, 80, &g_8c10d618, color | 0xff, 8, "CPU");
            fn_8c0aef24(x + 80, 80, &g_8c10d5f0, 255, 8, "CPU");
        }
        if (i == g_8c5219c8) {
            fn_8c0aef24(x + 80, 365, &g_8c10d230, color | 0xff, 1544, s->text);
            fn_8c0af296(x + 28, 125, 103, 34, 0xffffffa0, g_8c525c44);
            fn_8c0af296(x + 28, 159, 103, 34, 0xffffffa0, g_8c525c38);
            fn_8c0af296(x + 28, 193, 103, 34, 0xffffffa0, g_8c525c3c);
            if (g_8c5219d0) {
                fn_8c0af64c(x, 0, 160, 480);
            }
            ix = x + g_8c5219d0 + -56.0f;
            for (j = -1; j < 4; j++, ix += 56) {
                if (!g_8c5219d0 && (j < 0 || j > 2)) {
                    continue;
                }
                k = (g_8c5219c4 + g_8c5219c0 + j - 1) % g_8c5219c0;
                m = &g_8c520aa8[k];
                if (!m->icon) {
                    m->icon = trap_R_RegisterShaderNoMip(va("models/players/%s/icon_%s", m->model, m->skin));
                }
                if (j == 1 && !g_8c5219d0) {
                    c = 0xffffffff;
                } else {
                    c = 0x666666ff;
                }
                fn_8c0af296(ix, 405, 48, 48, c, m->icon);
            }
            if (!g_8c5219d0) {
                c = fn_8c0aed34(0.85 + sin(uis.realtime * 0.013333333333) * 0.15, 0, color | 0x80);
                fn_8c0af296(x + 7, 405, 35, 48, c, g_8c525b84);
                fn_8c0af296(x + 119, 405, 35, 48, c, g_8c525b88);
                fn_8c0af296(x + 48, 397, 64, 64, c, g_8c525ba8);
            } else {
                fn_8c0af64c(0, 0, 0, 0);
            }
        } else if (i < g_8c5219c8) {
            fn_8c0aef24(x + 80, 365, &g_8c10d230, color | 0xff, 1544, s->text);
            fn_8c0aef24(x + 80, 410, &g_8c10d208, 0xffffffff, 8, "READY");
        } else {
            fn_8c0aef24(x + 80, 414, &g_8c10d230, color | 0xff, 1544, s->text);
        }
    }
}

static int fn_8c0a3b2c(int player, int key)
{
    if (g_8c5219cc) {
        return 0;
    }
    return fn_8c0ae092(&g_8c109af4, player, key);
}

static void fn_8c0a3b50(void)
{
    fn_8c0af296(0, 0, 640, 480, 0xffffffff, g_8c525ccc);
    fn_8c0adf18(&g_8c109af4);
    fn_8c0aef24(320, 35, &g_8c10d488, 0xc05900ff, 8, "SELECT PLAYERS");
    fn_8c0aef24(320, 35, &g_8c10d460, 255, 8, "SELECT PLAYERS");
    if (g_8c5219cc && g_8c5219cc < uis.realtime) {
        g_8c5219cc = 0;
        g_8c5219c8 = 3;
        fn_8c0a2e98();
    }
}

static void fn_8c0a3bc4(int arg)
{
    fn_8c0a3112(g_8c5219c8);
    fn_8c0a3398(g_8c5219c8);
}

static shaderinfo_t g_8c109a74[] = {
    { &g_8c525ba8, "select" },
    { &g_8c525c38, "ui/button_a" },
    { &g_8c525c3c, "ui/button_b" },
    { &g_8c525c44, "ui/button_y" },
    { &g_8c525b84, "ui/setup/arrow_left" },
    { &g_8c525b88, "ui/setup/arrow_right" },
    { &g_8c525c18[0], "ui/player_num01" },
    { &g_8c525c18[1], "ui/player_num02" },
    { &g_8c525c18[2], "ui/player_num03" },
    { &g_8c525c18[3], "ui/player_num04" },
    { NULL, NULL }
};

static item_t g_8c109acc = { 105, 100, 0, 0, 0, NULL, fn_8c0a34fc, (itemDraw_t)fn_8c0a3720 };
static void *g_8c109aec[] = { &g_8c109acc, NULL };
static menu_t g_8c109af4 = { 1, 1, g_8c109aec, fn_8c0a3bc4, fn_8c0a3b50, fn_8c0a3b2c };
unsigned int g_8c109b20[4][2] = {
    { 0x50101000, 0xc0303000 },
    { 0x50501000, 0xc0c03000 },
    { 0x20502000, 0x40c04000 },
    { 0x20205000, 0x4040c000 }
};

void fn_8c0a3c2c(void)
{
    int i;

    fn_8c0ae940(g_8c109a74);
    for (i = 0; i < 4; i++) {
        strcpy(g_8c51f124[i].name, "OFF");
        strcpy(g_8c51f124[i].model, "none");
        strcpy(g_8c51f124[i].skin, "none");
        g_8c51f124[i].skill = 1;
    }
    for (i = 0; i < 4; i++) {
        fn_8c0a3112(i);
    }
    for (i = 0; i < 4; i++) {
        fn_8c0a3398(i);
    }
    fn_8c0a3398(0);
    fn_8c0ae7a0(&g_8c109af4, 0);
}
