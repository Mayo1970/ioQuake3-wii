// Dreamcast 2D drawing. Colors are 0xRRGGBBAA in a 640x480 space.
#ifndef DC_DRAW_H
#define DC_DRAW_H

typedef struct {
    int (*glyphs)[3];
    qhandle_t *shader;
    float scaleX;
    float scaleY;
    int spacing;
    float texscale;
    int shadowx;
    int shadowy;
    int width;
    int height;
} font_t;

typedef struct { float x[4], y[4], s[4], t[4]; unsigned int c[4]; } dcQuad_t;
typedef struct { int x, y; float s, t; } dcPoint_t;

qhandle_t trap_R_RegisterShaderNoMip(const char *name);
void trap_R_SetColor(const float *rgba);
void trap_R_DrawStretchPic(float x, float y, float w, float h, float s1, float t1, float s2, float t2, qhandle_t hShader);

extern qhandle_t g_8c525aa0, g_8c525ca0, g_8c525ca4, g_8c525ca8, g_8c525cac;
extern int dc_2dTime;
extern font_t g_8c10d078;
extern font_t g_8c10d0a0;
extern font_t g_8c10d0c8;
extern font_t g_8c10d0f0;
extern font_t g_8c10d118;
extern font_t g_8c10d140;
extern font_t g_8c10d168;
extern font_t g_8c10d190;
extern font_t g_8c10d1b8;
extern font_t g_8c10d1e0;
extern font_t g_8c10d208;
extern font_t g_8c10d230;
extern font_t g_8c10d258;
extern font_t g_8c10d280;
extern font_t g_8c10d2a8;
extern font_t g_8c10d2d0;
extern font_t g_8c10d2f8;
extern font_t g_8c10d320;
extern font_t g_8c10d348;
extern font_t g_8c10d370;
extern font_t g_8c10d398;
extern font_t g_8c10d3c0;
extern font_t g_8c10d3e8;
extern font_t g_8c10d410;
extern font_t g_8c10d438;
extern font_t g_8c10d460;
extern font_t g_8c10d488;
extern font_t g_8c10d4b0;
extern font_t g_8c10d4d8;
extern font_t g_8c10d500;
extern font_t g_8c10d528;
extern font_t g_8c10d550;
extern font_t g_8c10d578;
extern font_t g_8c10d5a0;
extern font_t g_8c10d5c8;
extern font_t g_8c10d5f0;
extern font_t g_8c10d618;
extern font_t g_8c10d640;
extern font_t g_8c10d668;
extern font_t g_8c10d690;
extern font_t g_8c10d6b8;
extern font_t g_8c10d6e0;
extern font_t g_8c10d708;
extern font_t g_8c10d730;
extern font_t g_8c10d758;
extern font_t g_8c10d780;
extern font_t g_8c10d7a8;
extern font_t g_8c10d7d0;
extern font_t g_8c10d7f8;
extern font_t g_8c10d820;
extern font_t g_8c10d848;
extern font_t g_8c10d870;
extern font_t g_8c10d898;
extern font_t g_8c10d8c0;
extern font_t g_8c10d8e8;

extern unsigned int g_8c10d910[];

// The console had two entry points for the same picture draw.
#define fn_8c0af296 fn_8c0af2bc

void DC_InitDraw(const glconfig_t *gl);
void DC_SetViewport(float x, float y, float w, float h);
void DC_ScaleRect(int *x, int *y, int *w, int *h);
void fn_8c07c7ec(float x, float y, float w, float h, float s1, float t1, float s2, float t2, unsigned int color, qhandle_t shader);
void fn_8c07ca24(const dcQuad_t *p, qhandle_t shader);
void fn_8c07cc90(const dcPoint_t *p, int n, qhandle_t shader, unsigned int color);
void fn_8c07ce6e(const dcPoint_t *p, int n, unsigned int color, float width);
unsigned int fn_8c0aed34(float t, unsigned int a, unsigned int b);
void fn_8c0aed98(int x, int y, int w, int h, float s0, float t0, float s1, float t1, unsigned int color, int shader);
void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, const char *text);
void fn_8c0af2bc(int x, int y, int w, int h, unsigned int color, int shader);
void fn_8c0af304(int x, int y, int w, int h, unsigned int c1, unsigned int c2, int shader);
void fn_8c0af39c(int x, int y, int w, int h, unsigned int c1, unsigned int c2, int shader);
void fn_8c0af43c(int x, int y, int w, int h, unsigned int color);
void fn_8c0af4e6(int x, int y, int w, int h, unsigned int color);
void fn_8c0af64c(int x, int y, int w, int h);
int fn_8c0af67e(font_t *font, const char *text, int style);
void fn_8c0af764(const short *src, int size, int n, int colors, char *out);
int fn_8c0af7e4(const char *text, int size, int colors, short *out);
char *fn_8c06bdd4(const char *in, int size, char *out);
void fn_8c0af84c(const char *text, int size, char n, char *out);
#endif
