// Dreamcast 2D drawing and fonts, shared by the DC cgame and ui modules.
#include "../../qcommon/q_shared.h"
#include "../../renderercommon/tr_types.h"
#include "dc_draw.h"

qhandle_t g_8c525aa0, g_8c525ca0, g_8c525ca4, g_8c525ca8, g_8c525cac;
int dc_2dTime;
static float scaleX, scaleY, offsetX, offsetY;
static int windowW, windowH;
static int g_8c525cb0, g_8c525cb4, g_8c525cb8, g_8c525cbc, g_8c525cc0;

int g_8c10ca00[][3] = {
    { 0, 0, 15 },
    { 26, 224, 10 },
    { 141, 224, 21 },
    { 227, 0, 25 },
    { 218, 140, 32 },
    { 206, 112, 31 },
    { 167, 112, 29 },
    { 70, 224, 10 },
    { 7, 196, 11 },
    { 22, 196, 11 },
    { 178, 28, 25 },
    { 179, 56, 25 },
    { 117, 224, 10 },
    { 225, 56, 22 },
    { 5, 224, 10 },
    { 204, 0, 11 },
    { 99, 168, 32 },
    { 218, 168, 16 },
    { 9, 140, 32 },
    { 42, 140, 32 },
    { 75, 140, 32 },
    { 108, 140, 32 },
    { 141, 140, 32 },
    { 0, 168, 32 },
    { 33, 168, 32 },
    { 66, 168, 32 },
    { 48, 224, 10 },
    { 91, 224, 10 },
    { 93, 196, 29 },
    { 225, 28, 23 },
    { 126, 196, 29 },
    { 180, 140, 32 },
    { 147, 168, 28 },
    { 0, 0, 32 },
    { 33, 0, 32 },
    { 66, 0, 32 },
    { 99, 0, 32 },
    { 132, 0, 32 },
    { 0, 28, 32 },
    { 33, 28, 32 },
    { 66, 28, 32 },
    { 239, 168, 12 },
    { 104, 28, 32 },
    { 137, 28, 32 },
    { 0, 56, 32 },
    { 33, 56, 32 },
    { 66, 56, 32 },
    { 99, 56, 32 },
    { 132, 56, 32 },
    { 0, 84, 32 },
    { 33, 84, 32 },
    { 66, 84, 32 },
    { 99, 84, 32 },
    { 132, 84, 32 },
    { 0, 112, 32 },
    { 33, 112, 32 },
    { 202, 196, 26 },
    { 86, 112, 32 },
    { 119, 112, 32 },
    { 162, 196, 14 },
    { 184, 0, 11 },
    { 184, 196, 14 },
    { 188, 168, 20 },
    { 171, 84, 32 },
    { 167, 0, 10 },
    { 43, 196, 17 },
    { 181, 224, 10 },
    { 67, 196, 14 },
    { 221, 84, 30 },
};

int g_8c10cd3c[][3] = {
    { 235, 222, 20 },
    { 216, 191, 17 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 170, 191, 25 },
    { 197, 191, 17 },
    { 235, 222, 20 },
    { 129, 191, 40 },
    { 6, 160, 20 },
    { 28, 160, 40 },
    { 69, 160, 40 },
    { 110, 160, 40 },
    { 151, 160, 40 },
    { 192, 160, 40 },
    { 6, 191, 40 },
    { 47, 191, 40 },
    { 88, 191, 40 },
    { 235, 191, 17 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 6, 5, 40 },
    { 47, 5, 39 },
    { 88, 5, 39 },
    { 129, 5, 39 },
    { 170, 5, 40 },
    { 6, 36, 40 },
    { 47, 36, 40 },
    { 88, 36, 40 },
    { 129, 36, 17 },
    { 148, 36, 40 },
    { 189, 36, 40 },
    { 6, 67, 39 },
    { 47, 67, 39 },
    { 88, 67, 40 },
    { 129, 67, 40 },
    { 170, 67, 40 },
    { 6, 98, 40 },
    { 47, 98, 40 },
    { 88, 98, 40 },
    { 129, 98, 39 },
    { 170, 98, 40 },
    { 6, 129, 39 },
    { 47, 129, 39 },
    { 88, 129, 28 },
    { 119, 129, 39 },
    { 160, 129, 40 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
    { 235, 222, 20 },
};

font_t g_8c10d078 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 1.34375f, 1.0f, 4, 0.00390625f, 4, 5, 0, 28 };
font_t g_8c10d0a0 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.59125f, 0.44f, 4, 0.00390625f, 2, 2, 0, 28 };
font_t g_8c10d0c8 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 1.209375f, 0.9f, 4, 0.00390625f, 1, 1, 0, 28 };
font_t g_8c10d0f0 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.671875f, 0.5f, 4, 0.00390625f, 3, 3, 0, 28 };
font_t g_8c10d118 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.80624992f, 0.6f, 4, 0.00390625f, 3, 3, 0, 28 };
font_t g_8c10d140 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.5f, 0.5f, 4, 0.00390625f, 3, 3, 0, 28 };
font_t g_8c10d168 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.80624992f, 0.5f, 4, 0.00390625f, 3, 3, 0, 28 };
font_t g_8c10d190 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 1.2765625f, 0.95f, 4, 0.00390625f, 4, 5, 0, 28 };
font_t g_8c10d1b8 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 1.075f, 0.8f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d1e0 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.671875f, 0.7f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d208 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.671875f, 1.5f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d230 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.5375f, 1.2f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d258 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.5375f, 0.5f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d280 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.8f, 1.5f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d2a8 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 2.0f, 2.0f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d2d0 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.7f, 0.6f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d2f8 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.8f, 0.8f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d320 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.6f, 0.6f, 4, 0.00390625f, 3, 3, 0, 28 };
font_t g_8c10d348 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 1.2f, 1.5f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d370 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.6f, 1.2f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d398 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 1.2f, 1.2f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d3c0 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.6f, 1.0f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d3e8 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 1.0f, 1.0f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d410 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 1.6f, 1.6f, -10, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d438 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 1.6f, 1.6f, -10, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d460 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 1.4f, 1.4f, -10, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d488 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 1.4f, 1.4f, -10, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d4b0 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 0.8f, 1.2f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d4d8 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 0.8f, 1.2f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d500 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 0.6f, 1.0f, -4, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d528 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 0.6f, 1.0f, -4, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d550 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 2.0f, 2.0f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d578 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 2.0f, 2.0f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d5a0 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 1.0f, 1.0f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d5c8 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 1.0f, 1.0f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d5f0 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 1.2f, 1.2f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d618 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 1.2f, 1.2f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d640 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 0.75f, 2.0f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d668 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 0.75f, 2.0f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d690 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 1.0f, 1.5f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d6b8 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 1.0f, 1.5f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d6e0 = { NULL, &g_8c525ca4, 1.0f, 1.0f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d708 = { NULL, &g_8c525ca4, 1.2f, 1.2f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d730 = { NULL, &g_8c525ca4, 0.8f, 0.9f, 1, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d758 = { NULL, &g_8c525ca4, 0.93f, 1.0f, 1, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d780 = { NULL, &g_8c525ca4, 0.8f, 1.0f, 1, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d7a8 = { NULL, &g_8c525ca4, 1.0f, 1.4f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d7d0 = { NULL, &g_8c525ca4, 2.0f, 2.0f, 1, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d7f8 = { NULL, &g_8c525ca4, 1.5f, 1.5f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d820 = { NULL, &g_8c525ca4, 1.2f, 1.4f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d848 = { NULL, &g_8c525ca4, 1.2f, 1.0f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d870 = { NULL, &g_8c525ca4, 1.2f, 1.2f, -8, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d898 = { NULL, &g_8c525ca4, 3.0f, 3.0f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d8c0 = { NULL, &g_8c525ca4, 0.5f, 1.2f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d8e8 = { NULL, &g_8c525ca4, 1.0f, 1.0f, 0, 0.00390625f, 1, 1, 16, 16 };

unsigned int g_8c10d910[] = { 0x666666ff, 0xcc3333ff, 0x22cc22ff, 0xcccc22ff, 0x4c4cffff, 0x8888ffff, 0xcc33ccff, 0xa0a0a0ff };

// The rectangle is in fractions of the window; all 640x480 coordinates go into it.
void DC_SetViewport(float x, float y, float w, float h)
{
    offsetX = x * windowW;
    offsetY = y * windowH;
    scaleX = w * windowW / 640.0f;
    scaleY = h * windowH / 480.0f;
}

void DC_ScaleRect(int *x, int *y, int *w, int *h)
{
    *x = offsetX + *x * scaleX;
    *y = offsetY + *y * scaleY;
    *w = *w * scaleX;
    *h = *h * scaleY;
}

void DC_InitDraw(const glconfig_t *gl)
{
    windowW = gl->vidWidth;
    windowH = gl->vidHeight;
    DC_SetViewport(0, 0, 1, 1);
    g_8c525ca0 = trap_R_RegisterShaderNoMip("font1");
    g_8c525ca4 = trap_R_RegisterShaderNoMip("font2");
    g_8c525ca8 = trap_R_RegisterShaderNoMip("font4");
    g_8c525cac = trap_R_RegisterShaderNoMip("font4glow");
    g_8c525aa0 = trap_R_RegisterShaderNoMip("white");
}

static void SetColor(unsigned int c)
{
    vec4_t v;

    v[0] = ((c >> 24) & 255) / 255.0f;
    v[1] = ((c >> 16) & 255) / 255.0f;
    v[2] = ((c >> 8) & 255) / 255.0f;
    v[3] = (c & 255) / 255.0f;
    trap_R_SetColor(v);
}

void fn_8c07c7ec(float x, float y, float w, float h, float s1, float t1, float s2, float t2, unsigned int color, qhandle_t shader)
{
    SetColor(color);
    trap_R_DrawStretchPic(offsetX + x * scaleX, offsetY + y * scaleY, w * scaleX, h * scaleY, s1, t1, s2, t2, shader);
    trap_R_SetColor(NULL);
}

static unsigned int MixColor(unsigned int a, unsigned int b, float f)
{
    unsigned int r = 0;
    int i;

    for (i = 0; i < 32; i += 8) {
        int ca = (a >> i) & 255, cb = (b >> i) & 255;

        r |= (unsigned int)(int)(ca + (cb - ca) * f) << i;
    }
    return r;
}

// Modules have no 2D gradient call, so strips stand in for the vertex colors.
void fn_8c07ca24(const dcQuad_t *p, qhandle_t shader)
{
    qboolean across = p->c[0] != p->c[1];
    float w = p->x[1] - p->x[0], h = p->y[2] - p->y[1];
    int i, n = 32;

    for (i = 0; i < n; i++) {
        float a = (float)i / n, b = (float)(i + 1) / n;
        unsigned int c = MixColor(p->c[0], p->c[2], (a + b) * 0.5f);

        if (across) {
            fn_8c07c7ec(p->x[0] + w * a, p->y[0], w / n, h, a, 0, b, 1, c, shader);
        } else {
            fn_8c07c7ec(p->x[0], p->y[0] + h * a, w, h / n, 0, a, 1, b, c, shader);
        }
    }
}

// Convex 2D polygon, filled row by row for the same reason.
void fn_8c07cc90(const dcPoint_t *p, int n, qhandle_t shader, unsigned int color)
{
    int i, y, top, bottom;

    if (n < 3) {
        return;
    }
    top = bottom = p[0].y;
    for (i = 1; i < n; i++) {
        top = MIN(top, p[i].y);
        bottom = MAX(bottom, p[i].y);
    }
    for (y = top; y < bottom; y++) {
        float l = 1e6f, r = -1e6f, m = y + 0.5f;

        for (i = 0; i < n; i++) {
            const dcPoint_t *a = &p[i], *b = &p[(i + 1) % n];

            if ((a->y <= m) != (b->y <= m)) {
                float x = a->x + (b->x - a->x) * (m - a->y) / (b->y - a->y);

                l = MIN(l, x);
                r = MAX(r, x);
            }
        }
        if (r > l) {
            fn_8c07c7ec(l, y, r - l, 1, 0, 0, 1, 1, color, shader);
        }
    }
}

void fn_8c07ce6e(const dcPoint_t *p, int n, unsigned int color, float width)
{
    int i, j;

    for (i = 0; i < n - 1; i++) {
        float dx = p[i + 1].x - p[i].x, dy = p[i + 1].y - p[i].y;
        int steps = MAX(1, (int)MAX(fabs(dx), fabs(dy)));

        if (!dx || !dy) {
            fn_8c07c7ec(MIN(p[i].x, p[i + 1].x), MIN(p[i].y, p[i + 1].y), MAX(fabs(dx), width), MAX(fabs(dy), width), 0, 0, 1, 1, color, g_8c525aa0);
            continue;
        }
        for (j = 0; j < steps; j++) {
            fn_8c07c7ec(p[i].x + dx * j / steps, p[i].y + dy * j / steps, width, width, 0, 0, 1, 1, color, g_8c525aa0);
        }
    }
}

unsigned int fn_8c0aed34(float t, unsigned int a, unsigned int b)
{
    unsigned char c[4];
    unsigned char *p;
    int i;
    int ca, cb;

    if (t <= 0) {
        return a;
    }
    else if (t >= 1) {
        return b;
    }
    p = c;
    for (i = 0; i < 4; i++) {
        ca = a & 0xff;
        cb = b & 0xff;
        *p++ = ca + (cb - ca) * t;
        a >>= 8;
        b >>= 8;
    }
    return c[0] | c[1] << 8 | c[2] << 16 | (unsigned int)c[3] << 24;
}

void fn_8c0aed98(int x, int y, int w, int h, float s0, float t0, float s1, float t1, unsigned int color, int shader)
{
    int x1;
    int y1;
    int x2;
    int y2;

    if (!g_8c525cb0) {
        fn_8c07c7ec(x, y, w, h, s0, t0, s1, t1, color, shader);
        return;
    }
    x1 = x;
    y1 = y;
    x2 = x + w - 1;
    y2 = y + h - 1;
    if (x1 > g_8c525cbc || x2 < g_8c525cb4 || y1 > g_8c525cc0 || y2 < g_8c525cb8) {
        return;
    }
    if (x1 < g_8c525cb4) {
        s0 = s0 + (s1 - s0) * ((float)(g_8c525cb4 - x1) / (float)(x2 - x1 + 1));
        x1 = g_8c525cb4;
    }
    if (x2 > g_8c525cbc) {
        s1 = s0 + (s1 - s0) * ((float)(g_8c525cbc - x1) / (float)(x2 - x1 + 1));
        x2 = g_8c525cbc;
    }
    if (y1 < g_8c525cb8) {
        t0 = t0 + (t1 - t0) * ((float)(g_8c525cb8 - y1) / (float)(y2 - y1 + 1));
        y1 = g_8c525cb8;
    }
    if (y2 > g_8c525cc0) {
        t1 = t0 + (t1 - t0) * ((float)(g_8c525cc0 - y1) / (float)(y2 - y1 + 1));
        y2 = g_8c525cc0;
    }
    fn_8c07c7ec(x1, y1, x2 - x1 + 1, y2 - y1 + 1, s0, t0, s1, t1, color, shader);
}

void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, const char *text)
{
    int code;
    int blink;
    unsigned int base;
    unsigned int draw;
    unsigned int shadow;
    int codes;
    int hidden;
    unsigned char rgba[4];
    float a;
    float fx;
    float cw;
    float tx;
    float ty;
    float tw;
    float th;
    float s0;
    float t0;
    float s1;
    float t1;
    int *glyph;
    int h;
    float fh;
    int iw;
    int idx;
    int n;
    char c;

    blink = (dc_2dTime / 200) & 1;
    if (color) {
        if ((style & 128) && blink) {
            return;
        }
        if (style & 16) {
            a = 0.75f + sin(dc_2dTime * 0.013333333f) * 0.25f;
            rgba[0] = color;
            rgba[1] = ((color >> 8) & 255) * a;
            rgba[2] = ((color >> 16) & 255) * a;
            rgba[3] = ((color >> 24) & 255) * a;
            draw = rgba[0] | rgba[1] << 8 | rgba[2] << 16 | (unsigned int)rgba[3] << 24;
        } else {
            draw = color;
        }
        shadow = draw & 255;
    } else {
        draw = 0xa0a0a0ff;
        shadow = draw & 255;
    }
    base = draw;
    if (style & 4) {
        x -= fn_8c0af67e(font, text, style);
    } else if (style & 8) {
        x -= fn_8c0af67e(font, text, style) / 2;
    }
    hidden = 0;
    fx = x;
    codes = style & 0x300;
    for (;;) {
        c = *text++;
        if (!c) {
            break;
        }
        if (codes == 0x200 && c == '^' && *text) {
            n = *text++;
            if (n != '^') {
                if (!(style & 1024)) {
                    if (n == '/') {
                        draw = base;
                    } else if (n >= '0' && n <= '?') {
                        idx = n;
                        idx -= '0';
                        draw = (g_8c10d910[idx & 7] & 0xffffff00) | (color & 255);
                        code = idx;
                        hidden = blink && (code & 8);
                    }
                }
                continue;
            }
        }
        if (style & 64) {
            c = '*';
        }
        if (font->glyphs) {
            if (c >= 'a' && c <= 'z') {
                c -= 32;
            }
            if (c >= 33 && c <= 96) {
                idx = c - 32;
            } else if (c >= 123 && c <= 126) {
                idx = c - 58;
            } else {
                c = ' ';
                idx = 0;
            }
            glyph = font->glyphs[idx];
            tx = glyph[0];
            ty = glyph[1];
            tw = glyph[2];
            th = font->height;
        } else {
            tw = font->width;
            th = font->height;
            tx = (c & 15) * tw;
            ty = (c >> 4) * th;
        }
        cw = tw * font->scaleX;
        if (style & 256) {
            n = *text++;
            if (!(style & 1024)) {
                if ((signed char)n == -1) {
                    draw = base;
                } else {
                    draw = (g_8c10d910[n & 7] & 0xffffff00) | (color & 255);
                    hidden = blink && (n & 8);
                }
            }
        }
        if (!(hidden || c == ' ')) {
            fh = th * font->scaleY;
            s0 = tx * font->texscale;
            t0 = ty * font->texscale;
            s1 = (tx + tw) * font->texscale;
            t1 = (ty + th) * font->texscale;
            h = fh;
            iw = (int)cw;
            if (style & 1) {
                fn_8c0aed98(fx + font->shadowx, y + font->shadowy, iw, h, s0, t0, s1, t1, shadow, *font->shader);
            }
            fn_8c0aed98(fx, y, iw, h, s0, t0, s1, t1, draw, *font->shader);
        }
        fx += cw + font->spacing;
    }
}

void fn_8c0af2bc(int x, int y, int w, int h, unsigned int color, int shader)
{
    fn_8c07c7ec(x, y, w, h, 0, 0, 1, 1, color, shader);
}

void fn_8c0af304(int x, int y, int w, int h, unsigned int c1, unsigned int c2, int shader)
{
    dcQuad_t p;

    p.c[0] = p.c[1] = c1;
    p.c[2] = p.c[3] = c2;
    p.s[0] = 0;
    p.t[0] = 0;
    p.s[1] = 1;
    p.t[1] = 0;
    p.s[2] = 1;
    p.t[2] = 1;
    p.s[3] = 0;
    p.t[3] = 1;
    p.x[0] = x;
    p.y[0] = y;
    p.x[1] = x + w;
    p.y[1] = y;
    p.x[2] = x + w;
    p.y[2] = y + h;
    p.x[3] = x;
    p.y[3] = y + h;
    fn_8c07ca24(&p, shader);
}

void fn_8c0af39c(int x, int y, int w, int h, unsigned int c1, unsigned int c2, int shader)
{
    dcQuad_t p;

    p.c[0] = p.c[3] = c1;
    p.c[1] = p.c[2] = c2;
    p.s[0] = 0;
    p.t[0] = 0;
    p.s[1] = 1;
    p.t[1] = 0;
    p.s[2] = 1;
    p.t[2] = 1;
    p.s[3] = 0;
    p.t[3] = 1;
    p.x[0] = x;
    p.y[0] = y;
    p.x[1] = x + w;
    p.y[1] = y;
    p.x[2] = x + w;
    p.y[2] = y + h;
    p.x[3] = x;
    p.y[3] = y + h;
    fn_8c07ca24(&p, shader);
}

void fn_8c0af43c(int x, int y, int w, int h, unsigned int color)
{
    dcPoint_t p[8];

    memset(p, 0, sizeof(p));
    p[0].x = p[7].x = x;
    p[1].x = p[6].x = x + 10;
    p[2].x = p[5].x = x + w - 10;
    p[3].x = p[4].x = x + w;
    p[1].y = p[2].y = y;
    p[0].y = p[3].y = y + 10;
    p[7].y = p[4].y = y + h - 10;
    p[6].y = p[5].y = y + h;
    fn_8c07cc90(p, 8, g_8c525aa0, color);
}

void fn_8c0af4e6(int x, int y, int w, int h, unsigned int color)
{
    if (g_8c525cb0) {
        fn_8c0aed98(x, y, w, 1, 0, 0, 0, 0, color, g_8c525aa0);
        fn_8c0aed98(x, y, 1, h, 0, 0, 0, 0, color, g_8c525aa0);
        fn_8c0aed98(x, y + h - 1, w, 1, 0, 0, 0, 0, color, g_8c525aa0);
        fn_8c0aed98(x + w - 1, y, 1, h, 0, 0, 0, 0, color, g_8c525aa0);
    } else {
        fn_8c07c7ec(x, y, w, 1, 0, 0, 0, 0, color, g_8c525aa0);
        fn_8c07c7ec(x, y, 1, h, 0, 0, 0, 0, color, g_8c525aa0);
        fn_8c07c7ec(x, y + h - 1, w, 1, 0, 0, 0, 0, color, g_8c525aa0);
        fn_8c07c7ec(x + w - 1, y, 1, h, 0, 0, 0, 0, color, g_8c525aa0);
    }
}

void fn_8c0af64c(int x, int y, int w, int h)
{
    if (!w && !h) {
        g_8c525cb0 = 0;
    } else {
        g_8c525cb0 = 1;
        g_8c525cb4 = x;
        g_8c525cb8 = y;
        g_8c525cbc = x + w - 1;
        g_8c525cc0 = y + h - 1;
    }
}

int fn_8c0af67e(font_t *font, const char *text, int style)
{
    float w;
    int codes;
    int idx;
    char c;

    w = 0;
    codes = style & 512;
    for (;;) {
        c = *text++;
        if (!c) {
            break;
        }
        if (style & 256) {
            text++;
        } else if (codes && c == '^' && *text) {
            c = *text++;
            if (c != '^') {
                continue;
            }
        }
        if (font->glyphs) {
            if (c >= 'a' && c <= 'z') {
                c -= 32;
            }
            if (c >= 32 && c <= 96) {
                idx = c - 32;
            } else if (c >= 123 && c <= 126) {
                idx = c - 58;
            } else {
                idx = 0;
            }
            w += font->glyphs[idx][2] * font->scaleX + font->spacing;
        } else {
            w += font->width * font->scaleX + font->spacing;
        }
    }
    if (w) {
        w -= font->spacing;
    }
    return w;
}

void fn_8c0af84c(const char *text, int size, char n, char *out)
{
    int c;

    while (size > 1 && n > 0) {
        c = *text++;
        if (!c) {
            break;
        }
        if (c == '^') {
            c = *text++;
            if (!c) {
                break;
            }
            if (size < 3) {
                break;
            }
            *out++ = '^';
            *out++ = c;
            size -= 2;
            if (c == '^') {
                n--;
            }
        } else {
            *out++ = c;
            size--;
            n--;
        }
    }
    if (size) {
        *out = 0;
    }
}

// Fields hold 16-bit characters with the color in the high byte.
void fn_8c0af764(const short *src, int size, int n, int colors, char *out)
{
    int cur = -1;

    for (; size > 1 && n > 0 && *src; n--) {
        int c = *src++;
        int col = (c >> 8) & 15;

        if (colors) {
            if (col != cur) {
                if (size < 4) {
                    break;
                }
                cur = col;
                *out++ = '^';
                *out++ = cur + '0';
                size -= 2;
            }
            if ((c & 255) == '^') {
                if (size < 3) {
                    break;
                }
                *out++ = '^';
                size--;
            }
        }
        *out++ = c;
        size--;
    }
    if (size > 0) {
        *out = 0;
    }
}

int fn_8c0af7e4(const char *text, int size, int colors, short *out)
{
    int col = 7, left = size;

    while (left > 1 && *text) {
        int c = (unsigned char)*text++;

        if (colors && c == '^') {
            c = (unsigned char)*text;
            if (!c) {
                break;
            }
            text++;
            if (c != '^') {
                if (c >= '/' && c <= '?') {
                    col = c - '0';
                }
                continue;
            }
        }
        *out++ = (col << 8) | c;
        left--;
    }
    if (left) {
        *out = 0;
    }
    return size - left;
}

// Copies text without colors and unprintable characters.
char *fn_8c06bdd4(const char *in, int size, char *out)
{
    char *d = out;

    while (*in == ' ' || (*in == '^' && in[1] && in[1] != '^')) {
        in += *in == ' ' ? 1 : 2;
    }
    while (size > 1 && *in) {
        int c = *in++;

        if (c == '^') {
            c = *in;
            if (!c) {
                break;
            }
            in++;
            if (c != '^') {
                continue;
            }
        }
        if (c >= ' ' && c <= '~') {
            *d++ = c;
            size--;
        }
    }
    if (size > 0) {
        *d = 0;
    }
    return out;
}
