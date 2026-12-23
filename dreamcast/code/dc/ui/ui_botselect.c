#include "ui_local.h"

// ui_botselect.c; the DC CPU player setup menu (bot model list with a 3D preview and skill).

static item_t g_8c1097b4;
static item_t g_8c1097d4;
static item_t g_8c1097f4;
static helpbox_t g_8c109814;
static menu_t g_8c109860;
static char *g_8c10988c[3];
static char *g_8c109898[5];

botslot_t g_8c51f124[4];
modelentry_t g_8c51f1f4[161];
int g_8c52010c;
static int g_8c520110;
static int g_8c520114;
static char g_8c520118[32][16];
static int g_8c520318;
static refdef_t g_8c52031c;
static playerInfo_t g_8c52048c;
static char g_8c52078c[32];
static float g_8c5207ac;
static float g_8c5207b0;
static int g_8c5207b4;
static int g_8c5207b8;
static float g_8c5207bc;

int fn_8c0a1568(char *name, char *model, modelentry_t *list, int count, int *out)
{
    char mdl[64];
    char skin[64];
    char *p;
    int i;
    modelentry_t *e;

    strcpy(mdl, model);
    p = strstr(mdl, "/");
    if (p) {
        *p = 0;
        p++;
        strcpy(skin, p);
    } else {
        strcpy(skin, "default");
    }
    *out = -1;
    for (e = list, i = 0; i < count; i++, e++) {
        if (!Q_stricmp(e->name, name) && !Q_stricmp(e->model, mdl) && !Q_stricmp(e->skin, skin)) {
            *out = i;
            break;
        }
    }
    if (*out < 0) {
        for (e = list, i = 0; i < count; i++, e++) {
            if (!Q_stricmp(e->model, mdl)) {
                *out = i;
                break;
            }
        }
    }
    return *out >= 0;
}

int fn_8c0a163e(modelentry_t *list, int mode)
{
    int i;
    int j;
    int n;
    int index;
    int skin;
    int k;

    if (mode == 0 || mode == 3) {
        list->name = "OFF";
        list->model = "none";
        list->skin = "none";
        list->icon = 0;
        list->sex = 0;
        list++;
        n = 1;
    } else {
        n = 0;
    }
    for (i = 0; i < 32; i++) {
        index = 0;
        skin = 0;
        fn_8c0a521a(Info_ValueForKey(dc_botInfos[i], "model"), &index, &skin);
        strcpy(g_8c520118[i], Info_ValueForKey(dc_botInfos[i], "name"));
        for (j = 0; j < 3; j++) {
            if ((mode == 1 && j != 1) || (mode == 2 && j != 2) || (mode == 3 && j == 0)
                || (mode == 0 && j != 0) || (mode == 4 && j != 0)) {
                continue;
            }
            if (!j) {
                k = skin;
            } else {
                k = j;
            }
            list->name = g_8c520118[i];
            list->model = g_8c109f54[index].model;
            list->skin = g_8c109f54[index].skins[k];
            list->icon = 0;
            list->sex = 0;
            list++;
            n++;
        }
    }
    return n;
}

static void fn_8c0a178c(int slot)
{
    strcpy(g_8c51f124[slot].name, g_8c51f1f4[g_8c5207b4].name);
    strcpy(g_8c51f124[slot].model, g_8c51f1f4[g_8c5207b4].model);
    strcpy(g_8c51f124[slot].skin, g_8c51f1f4[g_8c5207b4].skin);
    g_8c51f124[slot].skill = g_8c520318;
}

static void fn_8c0a1830(void)
{
    g_8c5207b0 = 0.5f;
    memset(&g_8c52031c, 0, sizeof(g_8c52031c));
    g_8c52031c.rdflags = 1;
    g_8c52031c.x = -140;
    g_8c52031c.y = 0;
    g_8c52031c.width = 640;
    g_8c52031c.height = 480;
    g_8c52031c.fov_x = 90;
    g_8c52031c.fov_y = 73.74f;
}

static void fn_8c0a1870(void)
{
    int index;
    int skin;
    int found;
    char model[64];
    modelentry_t *e;

    e = &g_8c51f1f4[g_8c5207b4];
    sprintf(model, "%s/%s", e->model, e->skin);
    fn_8c0a178c(g_8c520110);
    if (!Q_stricmp(model, g_8c52078c)) {
        return;
    }
    strcpy(g_8c52078c, model);
    found = fn_8c0a521a(model, &index, &skin);
    if (!found) {
        g_8c5207ac = 0;
        return;
    }
    g_8c5207ac = g_8c109f54[index].scale;
    fn_8c0ac804();
    fn_8c0ac882(1);
    UI_PlayerInfo_SetModel(&g_8c52048c, model);
    UI_PlayerInfo_SetInfo(&g_8c52048c, 14, 11, 0, 0, 2, 0);
}

static void fn_8c0a1998(int slot)
{
    botslot_t *s;
    char *p;
    int found;

    s = &g_8c51f124[slot];
    g_8c520318 = s->skill;
    p = va("%s/%s", s->model, s->skin);
    found = fn_8c0a1568(s->name, p, g_8c51f1f4, g_8c52010c, &g_8c5207b4);
    if (!found) {
        g_8c5207b4 = 0;
    }
    g_8c5207b8 = (g_8c52010c + g_8c5207b4 - 3) % g_8c52010c;
    g_8c52078c[0] = '\0';
    fn_8c0a1870();
}

static void fn_8c0a19fe(void)
{
    float angle;
    float dist;
    float angles[3];
    float org[3];

    if (!g_8c5207ac) {
        fn_8c0af296(70, 110, 220, 200, 0xffffff, g_8c525cd0);
        return;
    }
    if (uis.keyDown[201]) {
        g_8c5207b0 -= uis.frametime * 0.00125f;
        if (g_8c5207b0 < 0) {
            g_8c5207b0 = 0;
        }
    } else if (uis.keyDown[200]) {
        g_8c5207b0 += uis.frametime * 0.00125f;
        if (g_8c5207b0 > 1) {
            g_8c5207b0 = 1;
        }
    }
    g_8c5259f0 = uis.realtime * 0.4f;
    g_8c52031c.time = g_8c5259f0;
    angle = (uis.realtime - g_8c109860.time) * 0.0005f + 1.57f;
    dist = -(g_8c5207ac * 58);
    g_8c52031c.vieworg[0] = dist * cos(angle);
    g_8c52031c.vieworg[1] = dist * sin(angle);
    g_8c52031c.vieworg[2] = g_8c5207b0 * 55 + -15;
    angles[1] = angle * 57.2957802f;
    angles[0] = g_8c5207b0 * 45 + -15;
    angles[2] = 0;
    AnglesToAxis(angles, g_8c52031c.viewaxis);
    trap_R_ClearScene();
    UI_DrawPlayer(&g_8c52048c);
    org[0] = g_8c52031c.vieworg[0] * 2;
    org[1] = g_8c52031c.vieworg[1] * 2;
    org[2] = g_8c52031c.vieworg[2] * 5;
    trap_R_AddLightToScene(org, 800, 1, 1, 1);
    DC_RenderScene(&g_8c52031c);
}

static int fn_8c0a1c3c(void *m, item_t *item, int down, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)down;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 133:
    case 168:
        g_8c520318 = (g_8c520318 + 4) % 5;
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    case 211:
    case 205:
    case 186:
    case 134:
    case 170:
    case 191:
    case 13:
        g_8c520318 = (g_8c520318 + 1) % 5;
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    }
    return ret;
}

static void fn_8c0a1cba(item_t *item, int focus)
{
    int x;
    int y;
    int color;
    int style;

    x = item->x;
    y = item->y;
    fn_8c0ae34c(x - 110, y, 40, 32, 220, 0x40008020);
    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    fn_8c0aef24(x, y + 5, &g_8c10d708, color, 8, g_8c109898[g_8c520318]);
    if (focus) {
        fn_8c0aef24(x, y + 6, &g_8c10d708, 0xff7700ff, 24, "\002       \003");
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 0x707070ff;
        style = 8;
    }
    fn_8c0aef24(x, y - 20, &g_8c10d6e0, color, style, "SKILL:");
}

static int fn_8c0a1d88(void *m, item_t *item, int down, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)down;
    if (g_8c5207bc) {
        return 1;
    }
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 133:
    case 168:
        g_8c5207b4 = (g_8c52010c + g_8c5207b4 - 1) % g_8c52010c;
        if (g_8c5207b4 == (g_8c52010c + g_8c5207b8 - 1) % g_8c52010c) {
            g_8c5207b8 = g_8c5207b4;
            g_8c5207bc = -50.0f;
        }
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    case 211:
    case 186:
    case 134:
    case 170:
        g_8c5207b4 = (g_8c5207b4 + 1) % g_8c52010c;
        if (g_8c5207b4 == (g_8c5207b8 + 7) % g_8c52010c) {
            g_8c5207b8 = (g_8c5207b8 + 1) % g_8c52010c;
            g_8c5207bc = 50.0f;
        }
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    case 208:
    case 209:
    case 131:
    case 166:
    case 132:
    case 172:
    case 183:
    case 184:
    case 212:
    case 213:
        fn_8c0a1870();
        break;
    case 205:
    case 191:
    case 13:
        fn_8c0a1870();
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    }
    return ret;
}

static void fn_8c0a1f36(item_t *item, int focus)
{
    int y;
    int cx;
    int i;
    int n;
    int color;
    modelentry_t *e;

    if (g_8c5207bc > 0) {
        g_8c5207bc -= uis.frametime * 0.4f;
        if (g_8c5207bc < 0) {
            g_8c5207bc = 0;
        }
    } else if (g_8c5207bc < 0) {
        g_8c5207bc += uis.frametime * 0.4f;
        if (g_8c5207bc > 0) {
            g_8c5207bc = 0;
        }
    }
    y = item->y;
    fn_8c0aef24(420, 120, &g_8c10d1b8, 0x6666ddff, 9, g_8c51f124[g_8c520110].name);
    fn_8c0ae34c(80, y, 64, 64, 480, 0x40008020);
    if (g_8c5207bc) {
        fn_8c0af64c(146, 0, 350, 480);
    }
    cx = g_8c5207bc + 96;
    for (i = -1; i < 8; i++, cx += 50) {
        if (!g_8c5207bc && (i < 0 || i > 6)) {
            continue;
        }
        n = (g_8c52010c + g_8c5207b8 + i) % g_8c52010c;
        if (n == g_8c5207b4 && !g_8c5207bc) {
            color = -1;
        } else {
            color = 0x404040ff;
        }
        e = &g_8c51f1f4[n];
        if (!e->icon) {
            e->icon = trap_R_RegisterShaderNoMip(va("models/players/%s/icon_%s", e->model, e->skin));
        }
        fn_8c0af296(cx, y + 8, 48, 48, color, e->icon);
    }
    if (g_8c5207bc) {
        fn_8c0af64c(0, 0, 0, 0);
    }
    if (focus) {
        fn_8c0aef24(110, y + 18, &g_8c10d7d0, 0x6666ddff, 18, "\002");
        fn_8c0aef24(500, y + 18, &g_8c10d7d0, 0x6666ddff, 18, "\003");
        color = fn_8c0aed34(sin(uis.realtime * 0.013333333f) * 0.15f + 0.85f, 0, 0x6666ddff);
    } else {
        color = 0x6666ddff;
    }
    if (!g_8c5207bc) {
        cx = (g_8c52010c + g_8c5207b4 - g_8c5207b8) % g_8c52010c * 50 + 146;
        fn_8c0af296(cx - 8, y, 64, 64, color, g_8c525ba8);
    }
}

static void fn_8c0a2200(void *item, int focus)
{
    int color;
    int style;

    (void)item;
    if (focus) {
        color = 0xc05900ff;
        style = 24;
    } else {
        color = 0x202020ff;
        style = 8;
    }
    fn_8c0aef24(g_8c1097d4.x, g_8c1097d4.y, &g_8c10d7a8, color, style, "\b\t\t\t\t\t\t\n");
    fn_8c0aef24(g_8c1097d4.x, g_8c1097d4.y, &g_8c10d7a8, 0xc0c0c0ff, 8, "\005\006\006\006\006\006\006\007");
    fn_8c0aef24(g_8c1097d4.x, g_8c1097d4.y + 2, &g_8c10d6e0, 0xc0c0c0ff, 8, "DONE");
}

static void fn_8c0a2258(void)
{
    fn_8c0b65a4();
    fn_8c0ae408(15, 80, 89, 320, 610, 90, NULL);
    fn_8c0adee0(va("CPU %d", g_8c520110 + 1));
    fn_8c0a19fe();
    fn_8c0adf18(&g_8c109860);
}

static int fn_8c0a229e(item_t *item, int key)
{
    int next;
    char *help;

    help = NULL;
    next = 0;
    switch (item->id) {
    case 100:
        if (key == 101) {
            help = g_8c10988c[2];
            next = 101;
        } else if (key == 102) {
            help = g_8c10988c[1];
            next = 102;
        }
        break;
    case 102:
        if (key == 101) {
            help = g_8c10988c[0];
            next = 100;
        } else if (key == 102) {
            help = g_8c10988c[2];
            next = 101;
        } else if (key == 100) {
            fn_8c0ae69c(0, -1);
        }
        break;
    case 101:
        if (key == 101) {
            help = g_8c10988c[1];
            next = 102;
        } else if (key == 102) {
            help = g_8c10988c[0];
            next = 100;
        }
        break;
    }
    if (help) {
        g_8c109814.text = help;
        fn_8c0ada14(&g_8c109814);
    }
    return next;
}

static int fn_8c0a2376(int player, int key)
{
    if (player == g_8c520114) {
        switch (key) {
        case 202:
        case 203:
        case 201:
        case 200:
            return 0;
        }
        return fn_8c0ae092(&g_8c109860, player, key);
    }
    return 0;
}

static void fn_8c0a23ba(void *m, int key)
{
    (void)m;
    if (key == 200) {
        fn_8c0a178c(g_8c520110);
    }
}

static shaderinfo_t g_8c109764[] = {
    { &g_8c525b24, "ui/back_layer02" },
    { &g_8c525b28, "ui/back_layer03" },
    { &g_8c525b04, "bracket_left" },
    { &g_8c525b08, "bracket_right" },
    { &g_8c525cc4, "bracket1" },
    { &g_8c525cc8, "bracket2" },
    { &g_8c525c60, "ui/bracket1_layer" },
    { &g_8c525c64, "ui/bracket2_layer" },
    { &g_8c525ba8, "select" },
    { NULL, NULL }
};

static item_t g_8c1097b4 = { 105, 100, 420, 190, 0, (itemEvent_t)fn_8c0a229e, (itemKey_t)fn_8c0a1c3c, (itemDraw_t)fn_8c0a1cba };
static item_t g_8c1097d4 = { 105, 102, 420, 255, 0, (itemEvent_t)fn_8c0a229e, NULL, fn_8c0a2200 };
static item_t g_8c1097f4 = { 105, 101, 0, 320, 0, (itemEvent_t)fn_8c0a229e, (itemKey_t)fn_8c0a1d88, (itemDraw_t)fn_8c0a1f36 };
static helpbox_t g_8c109814 = { { 102, 103, 0, 415, 16 }, NULL, 0, 26 };
static void *g_8c109850[] = { &g_8c1097b4, &g_8c1097d4, &g_8c1097f4, &g_8c109814 };
static menu_t g_8c109860 = { 1, 4, g_8c109850, NULL, fn_8c0a2258, fn_8c0a2376, fn_8c0a23ba };
static char *g_8c10988c[3] = {
    "^/USE ^1\023^/ OR \002\003 TO SET THE SKILL LEVEL. ",
    "^/RETURN TO PREVIOUS MENU. ",
    "^/USE \002\003 TO SCROLL THROUGH BOTS. PRESS ^1\023^/ OR ENTER TO PREVIEW. "
};
static char *g_8c109898[5] = { "EASY", "MEDIUM", "HARD", "EXPERT", "EXTREME" };

void fn_8c0a23f4(int player, int slot, int mode)
{
    g_8c520114 = player;
    g_8c520110 = slot;
    fn_8c0ae940(g_8c109764);
    g_8c52010c = fn_8c0a163e(g_8c51f1f4, mode);
    fn_8c0a1998(slot);
    g_8c109814.text = g_8c10988c[0];
    fn_8c0ada14(&g_8c109814);
    fn_8c0a1830();
    g_8c5207bc = 0;
    fn_8c0ae7a0(&g_8c109860, 0);
}
