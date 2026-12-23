#include "ui_local.h"

// ui_alert.c; the connection alert screen and the pop-up list menu.

static void fn_8c09fd50(void);
static int fn_8c09fe06(int player, int key);

static int g_8c51f0e8;

static menu_t g_8c109434 = { 0, 0, NULL, NULL, fn_8c09fd50, fn_8c09fe06 };

int g_8c51f0ec;
static listmenu_t *g_8c51f0f0[8];
static listmenu_t *g_8c51f110;
static listmenu_t *g_8c51f114;

static void fn_8c09fd50(void)
{
    char *s;

    if (g_8c51f0e8) {
        fn_8c0af296(0, 0, 640, 480, -1, g_8c51f0e8);
    }
    fn_8c0aef24(320, 55, &g_8c10d578, 0x400000ff, 24, "ALERT");
    fn_8c0aef24(320, 55, &g_8c10d550, 255, 8, "ALERT");
    switch (g_8c525be4) {
    case 7:
        s = "SERVER NOT RESPONDING.";
        break;
    case 6:
        s = "DISCONNECTED FROM SERVER.";
        break;
    case 8:
        s = "SERVER FAILURE.";
        break;
    case 14:
        s = "CANCELED CONNECTION.";
        break;
    }
    fn_8c0aef24(320, 180, &g_8c10d1e0, 0xff7700ff, 9, s);
    fn_8c0aef24(320, 220, &g_8c10d1e0, 0xff7700ff, 137, "CONNECTION CLOSED.");
    fn_8c0aef24(320, 420, &g_8c10d1e0, 0x88ffff, 25, "PRESS ANY KEY");
}

static int fn_8c09fe06(int player, int key)
{
    int sound;

    if (key && uis.realtime - g_8c109434.time > 1000) {
        fn_8c0a8732(3, fn_8c0a858c, 0);
        sound = g_8c525c70;
    } else {
        sound = 0;
    }
    return sound;
}

void fn_8c09fea0(void)
{
    g_8c51f0e8 = trap_R_RegisterShaderNoMip("loading/loading3");
    fn_8c0ae7a0(&g_8c109434, 1);
}

void fn_8c09fecc(int x, int y, int w, int h, char *text)
{
    dcQuad_t q;
    dcPoint_t v[16];
    int shader;

    q.c[0] = q.c[1] = q.c[2] = q.c[3] = 0x66ff80;
    q.s[0] = 0;
    q.t[0] = 0;
    q.s[1] = 0;
    q.t[1] = 0;
    q.s[2] = 0;
    q.t[2] = 0;
    q.t[3] = q.s[3] = 0;
    q.x[0] = x + 25;
    q.y[0] = y - 25;
    q.x[1] = x + w - 25;
    q.y[1] = q.y[0];
    q.x[2] = x + w;
    q.y[2] = y;
    q.x[3] = x;
    q.y[3] = y;
    shader = g_8c525aa0;
    fn_8c07ca24(&q, shader);

    v[0].s = v[5].s = 0;
    v[1].s = v[2].s = 1;
    v[3].s = (float)(w - 25) / w;
    v[4].s = 1 - v[3].s;
    v[0].t = v[1].t = 0;
    v[2].t = v[5].t = 1 - 25.0f / h;
    v[3].t = v[4].t = 1;
    v[0].x = v[5].x = x;
    v[1].x = v[2].x = x + w;
    v[3].x = x + w - 25;
    v[4].x = x + 25;
    v[0].y = v[1].y = y;
    v[2].y = v[5].y = y + h;
    v[3].y = v[4].y = y + h + 25;
    fn_8c07cc90(v, 6, g_8c525be0, 0xc0c0c0b0);

    v[0].x = x + 25;
    v[0].y = y - 25;
    v[1].x = x + w - 25;
    v[1].y = v[0].y;
    v[2].x = x + w;
    v[2].y = y;
    v[3].x = x;
    v[3].y = y;
    v[4].x = v[0].x;
    v[4].y = v[0].y;
    v[5].x = x;
    v[5].y = y;
    v[6].x = x;
    v[6].y = y + h;
    v[7].x = x + 25;
    v[7].y = y + h + 25;
    v[8].x = x + w - 25;
    v[8].y = v[7].y;
    v[9].x = x + w;
    v[9].y = v[6].y;
    v[10].x = v[9].x;
    v[10].y = y;
    fn_8c07ce6e(v, 11, 0xa0, 1.5f);

    fn_8c0aef24(x + w / 2, y - 18, &g_8c10d258, 255, 8, text);
}

static void fn_8c0a011a(listmenu_t *m)
{
    for (;;) {
        if (m->cursor == m->count && m->count > 4) {
            m->cursor = m->top + 4;
        } else {
            m->cursor = (m->cursor + m->count) % (m->count + 1);
        }
        if (m->cursor == m->count) break;
        if (!m->items[m->cursor].disabled) break;
    }
    if (m->top > m->cursor) {
        m->top = m->cursor;
    }
}

static void fn_8c0a0170(listmenu_t *m)
{
    for (;;) {
        if (m->cursor == m->count) {
            m->cursor = m->top;
        } else {
            m->cursor = (m->cursor + 1) % (m->count + 1);
        }
        if (m->cursor == m->count) break;
        if (!m->items[m->cursor].disabled) break;
    }
    if (m->cursor < m->count && m->top < m->cursor - 4) {
        m->top = m->cursor - 4;
    } else if (m->cursor == m->count && m->top < m->cursor - 5) {
        m->top = m->cursor - 5;
    }
}

void fn_8c0a0202(listmenu_t *m)
{
    if (g_8c51f0ec >= 1) {
        g_8c51f114 = g_8c51f0f0[g_8c51f0ec - 1];
        g_8c51f114->closetime = uis.realtime;
    } else {
        g_8c51f114 = NULL;
    }
    g_8c51f110 = m;
    if (m) {
        m->top = 0;
        m->cursor = 0;
        m->opentime = uis.realtime;
        for (;;) {
            if (!m->items[m->cursor].disabled) break;
            m->cursor = (m->cursor + 1) % (m->count + 1);
            if (m->cursor == m->count) break;
        }
        if (m->cursor < m->count && m->top < m->cursor - 4) {
            m->top = m->cursor - 4;
        }
        g_8c51f0f0[g_8c51f0ec++] = m;
    }
    fn_8c0ae612(g_8c525c70);
}

void fn_8c0a029a(void)
{
    if (!g_8c51f110 && !g_8c51f114) {
        if (g_8c51f0ec >= 1) {
            g_8c51f110 = g_8c51f0f0[g_8c51f0ec - 1];
            g_8c51f110->opentime = uis.realtime;
        }
    } else {
        if (g_8c51f0ec >= 1) {
            g_8c51f110 = g_8c51f0f0[g_8c51f0ec - 1];
            g_8c51f110->closetime = uis.realtime;
        } else {
            g_8c51f110 = NULL;
        }
        if (g_8c51f0ec >= 2) {
            g_8c51f114 = g_8c51f0f0[g_8c51f0ec - 2];
            g_8c51f114->opentime = uis.realtime;
        } else {
            g_8c51f114 = NULL;
        }
        g_8c51f0ec--;
    }
    fn_8c0ae612(g_8c525c78);
}

void fn_8c0a0348(void)
{
    fn_8c0a029a();
    g_8c51f114 = NULL;
    g_8c51f0ec = 0;
}

static int fn_8c0a0370(listmenu_t *m, int down, int key)
{
    switch (key) {
    case 9:
        if (uis.keyDown[137]) {
            fn_8c0a011a(m);
        } else {
            fn_8c0a0170(m);
        }
        fn_8c0ae612(g_8c525c74);
        break;
    case 208:
    case 200:
    case 183:
    case 131:
    case 166:
    case 212:
        fn_8c0a011a(m);
        fn_8c0ae612(g_8c525c74);
        break;
    case 209:
    case 201:
    case 184:
    case 132:
    case 172:
    case 213:
        fn_8c0a0170(m);
        fn_8c0ae612(g_8c525c74);
        break;
    case 205:
    case 191:
    case 13:
        if (m->cursor == m->count) {
            fn_8c0a029a();
        } else if (m->callback) {
            m->callback(m);
        }
        break;
    case 207:
    case 204:
    case 192:
    case 27:
        fn_8c0a029a();
        break;
    }
    return 1;
}

static void fn_8c0a0480(listmenu_t *m)
{
    dcQuad_t q;
    dcPoint_t v[16];
    float frac;
    int shader;
    float fy;
    int x2;
    int h;
    int n;
    int x;
    int y;
    int i;
    int idx;
    int iy;
    unsigned int color;

    if (m->opentime) {
        frac = 1 - (uis.realtime - m->opentime) * 0.003f;
        if (frac < 0) {
            frac = 0;
            m->opentime = 0;
        }
    } else if (m->closetime) {
        frac = (uis.realtime - m->closetime) * 0.003f;
        if (frac > 1) {
            m->closetime = 0;
            if (m == g_8c51f114) {
                g_8c51f114 = NULL;
            } else if (m == g_8c51f110) {
                g_8c51f110 = NULL;
            }
            return;
        }
    } else {
        frac = 0;
    }

    n = m->count;
    if (n > 5) {
        n = 5;
    }
    x = 360 + frac * 280;
    h = (n - 1) * 20 + n * 16 + 60;
    y = 240 - h / 2;

    q.c[0] = q.c[1] = q.c[2] = q.c[3] = 0x66ff80;
    q.s[0] = 0;
    q.t[0] = 0;
    q.s[1] = 0;
    q.t[1] = 0;
    q.s[2] = 0;
    q.t[2] = 0;
    q.t[3] = q.s[3] = 0;
    q.x[0] = x + 25;
    q.y[0] = y - 25;
    q.x[1] = x + 280;
    q.y[1] = q.y[0];
    q.x[2] = q.x[1];
    q.y[2] = y;
    q.x[3] = x;
    q.y[3] = fy = y;
    shader = g_8c525aa0;
    fn_8c07ca24(&q, shader);

    v[0].s = v[1].s = v[2].s = v[3].s = v[4].s = v[5].s = 0;
    v[0].t = v[1].t = v[2].t = v[3].t = v[4].t = v[5].t = 0;
    v[0].x = v[5].x = x;
    x2 = x + 280;
    v[1].x = v[2].x = x2;
    v[3].x = x + 255;
    v[4].x = x + 25;
    v[1].y = y;
    v[0].y = y;
    v[2].y = v[5].y = y + h;
    v[3].y = v[4].y = y + h + 25;
    fn_8c07cc90(v, 6, g_8c525aa0, 0x101018d0);

    fn_8c0aef24(x + 140, y - 18, &g_8c10d258, 255, 8, m->title);

    iy = y + 20;
    for (i = 0; i < n; i++, iy += 36) {
        idx = m->top + i;
        if (!m->items[idx].disabled) {
            color = m->items[idx].color;
            if (!color) {
                color = 0x66ffff;
            }
            if (idx == m->cursor) {
                fn_8c0af39c(x + 26, iy - 6, 258, 24, color, color & 0xffffff00, g_8c525aa0);
                fn_8c0aef24(x, iy - 7, &g_8c10d7f8, color, 130, "\x03");
                color = 255;
            }
        } else {
            color = 0x303030ff;
        }
        fn_8c0aef24(x + 30, iy, &g_8c10d258, color, 2, m->items[idx].text);
    }

    x += 140;
    y += h - 8;
    if (m->cursor == m->count) {
        fn_8c0aef24(x, y - 6, &g_8c10d7f8, 0x66ffff, 8, "\x08\t\t\t\t\t\n");
        color = 255;
    } else {
        fn_8c0aef24(x, y - 6, &g_8c10d7f8, 0x66ffff, 8, "\x05\x06\x06\x06\x06\x06\x07");
        color = 0x66ffff;
    }
    fn_8c0aef24(x, y, &g_8c10d258, color, 8, "RETURN");
}

int fn_8c0a0810(void)
{
    if (!g_8c51f110 && !g_8c51f114 && !g_8c51f0ec) {
        return 0;
    }
    return 1;
}

void fn_8c0a0832(void)
{
    if (g_8c51f114) {
        fn_8c0a0480(g_8c51f114);
    }
    if (g_8c51f110) {
        fn_8c0a0480(g_8c51f110);
    }
}

int fn_8c0a0852(int down, int key)
{
    if (g_8c51f110 && !g_8c51f110->opentime && !g_8c51f110->closetime) {
        fn_8c0a0370(g_8c51f110, down, key);
    } else if (g_8c51f114 && !g_8c51f114->opentime && !g_8c51f114->closetime) {
        fn_8c0a0370(g_8c51f114, down, key);
    }
    return 0;
}

void fn_8c0a089a(void)
{
    g_8c51f110 = NULL;
    g_8c51f114 = NULL;
    g_8c51f0ec = 0;
}
