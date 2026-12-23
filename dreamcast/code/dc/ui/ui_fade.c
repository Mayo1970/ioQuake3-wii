#include "ui_local.h"

// DC screen fade: a menu layer that draws a fading quad and then calls back.

static void (*fadeFunc)(int arg);
static int fadeMode;
static int fadeArg;
static float fadeSpeed;

static void Fade_Draw(void);

static menu_t fadeMenu = { 0, 0, NULL, NULL, Fade_Draw };

void fn_8c0a858c(int arg)
{
    trap_Cmd_ExecuteText(EXEC_APPEND, "disconnect\n");
}

static void Fade_Draw(void)
{
    float t;
    float vol;
    float s0;
    float s1;
    int color;
    qhandle_t shader;

    if (fadeMenu.depth > 0) {
        g_8c525b44[fadeMenu.depth - 1]->draw();
    }

    t = (uis.realtime - fadeMenu.time) * fadeSpeed;

    if (fadeMode == 3) {
        if (t <= 1) {
            color = fn_8c0aed34(t, -1, 0xff606000);
            s0 = 0.5f - t * 0.5f;
            s1 = t * 0.5f + 0.5f;
        } else {
            color = fn_8c0aed34(t - 1, 0xff606000, 0);
            s0 = 0 - (t - 1) * 1.0f;
            s1 = (t - 1) * 1.0f + 1;
        }
        shader = g_8c525be8;
        vol = 1 - t * 0.5f;
    } else if (fadeMode == 1) {
        s0 = s1 = 0;
        color = fn_8c0aed34(t, 0, 255);
        shader = g_8c525aa0;
        vol = 1 - t;
    } else {
        s0 = s1 = 0;
        color = fn_8c0aed34(t, 255, 0);
        shader = g_8c525aa0;
        vol = t;
    }

    fn_8c07c7ec(0, 0, 640, 480, s0, s0, s1, s1, color, shader);

    if ((fadeMode == 3 && t > 2.1f) || (fadeMode != 3 && t > 1.1f)) {
        fn_8c0ae69c(1, -1);
        if (vol <= 0) {
            DC_StopMusic();
        }
        if (fadeFunc) {
            fadeFunc(fadeArg);
        }
    }
}

void fn_8c0a8732(int mode, void (*func)(int arg), int arg)
{
    fadeMode = mode;
    fadeFunc = func;
    fadeArg = arg;
    if (fadeMode == 3) {
        fadeSpeed = 0.001f;
    } else {
        fadeSpeed = 0.002f;
    }
    fn_8c0ae7a0(&fadeMenu, 1);
}
