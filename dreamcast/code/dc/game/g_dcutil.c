/* g_dcutil.c; engine helpers that the Dreamcast game called directly, rebuilt on the ioquake3 syscalls. */
#include "g_local.h"

#define POOLSIZE (1024 * 1024)

static char memoryPool[POOLSIZE];
static int allocPoint;

void QDECL G_Printf(const char *fmt, ...) {
    va_list argptr;
    char text[1024];

    va_start(argptr, fmt);
    Q_vsnprintf(text, sizeof(text), fmt, argptr);
    va_end(argptr);
    trap_Print(text);
}

void QDECL G_DPrintf(const char *fmt, ...) {
    va_list argptr;
    char text[1024];

    if (!trap_Cvar_VariableIntegerValue("developer")) {
        return;
    }
    va_start(argptr, fmt);
    Q_vsnprintf(text, sizeof(text), fmt, argptr);
    va_end(argptr);
    trap_Print(text);
}

/* q_shared.c and the bg_ files link against these two. */
void QDECL Com_Error(int level, const char *error, ...) {
    va_list argptr;
    char text[1024];

    (void)level;
    va_start(argptr, error);
    Q_vsnprintf(text, sizeof(text), error, argptr);
    va_end(argptr);
    trap_Error(text);
}

void QDECL Com_Printf(const char *msg, ...) {
    va_list argptr;
    char text[1024];

    va_start(argptr, msg);
    Q_vsnprintf(text, sizeof(text), msg, argptr);
    va_end(argptr);
    trap_Print(text);
}

/* The module reloads on each map, so the pool is never freed. */
void *G_Alloc(int size) {
    char *p;

    size = PAD(size, 32);
    if (size < 0 || size > POOLSIZE - allocPoint) {
        G_Error("G_Alloc: failed on allocation of %i bytes", size);
    }
    p = &memoryPool[allocPoint];
    allocPoint += size;
    return p;
}

void *BotAllocState(int size) {
    void *p;

    p = G_Alloc(size);
    memset(p, 0, size);
    return p;
}

char *Q_StripColors(const char *in, int size, char *out) {
    const char *s;
    char *d;
    int c;
    int len;

    s = in;
    d = out;
    len = size;
    while (1) {
        c = *s;
        if (!c) {
            break;
        }
        if (c == Q_COLOR_ESCAPE && s[1] != 0) {
            if (s[1] != Q_COLOR_ESCAPE) {
                s += 2;
                continue;
            } else {
                break;
            }
        }
        if (c > ' ' && c < 127) {
            break;
        }
        s++;
    }

    while (len > 1) {
        c = *s++;
        if (!c) {
            break;
        }
        if (c == Q_COLOR_ESCAPE) {
            c = *s++;
            if (!c) {
                break;
            }
            if (c != Q_COLOR_ESCAPE) {
                continue;
            }
        }
        if (c >= ' ' && c <= '~') {
            *d++ = c;
            len--;
        }
    }
    if (len > 0) {
        *d = 0;
    }
    return out;
}

char *Cvar_VariableString(const char *name) {
    static char buf[2][MAX_CVAR_VALUE_STRING];
    static int index;

    index ^= 1;
    trap_Cvar_VariableStringBuffer(name, buf[index], sizeof(buf[index]));
    return buf[index];
}

void Cvar_SetValue(const char *name, float value) {
    if (value == (int)value) {
        trap_Cvar_Set(name, va("%i", (int)value));
    } else {
        trap_Cvar_Set(name, va("%f", value));
    }
}

void Cbuf_AddText(const char *text) {
    trap_SendConsoleCommand(EXEC_APPEND, text);
}
