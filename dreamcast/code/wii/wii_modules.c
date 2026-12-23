// The Dreamcast qagame, cgame and ui, which the Makefile links into the executable.
// A mod directory can still bring its own QVMs.
#include "../qcommon/q_shared.h"
#include "../qcommon/qcommon.h"

#include <stdlib.h>

#define DECLARE_MODULE(mod) \
    intptr_t QDECL vmMain_##mod(int, int, int, int, int, int, int, int, int, int, int, int, int); \
    void dllEntry_##mod(intptr_t (QDECL *syscallptr)(intptr_t, ...)); \
    extern char wiimod_##mod##_data_start[], wiimod_##mod##_data_end[]; \
    extern char wiimod_##mod##_bss_start[], wiimod_##mod##_bss_end[]

DECLARE_MODULE(qagame);
DECLARE_MODULE(cgame);
DECLARE_MODULE(ui);

typedef struct {
    const char *name;
    vmMainProc vmMain;
    void (*dllEntry)(intptr_t (QDECL *syscallptr)(intptr_t, ...));
    char *data, *dataEnd, *bss, *bssEnd;
    void *savedData;
    qboolean active;
} wiiModule_t;

#define MODULE(mod) \
    { #mod, vmMain_##mod, dllEntry_##mod, wiimod_##mod##_data_start, wiimod_##mod##_data_end, \
      wiimod_##mod##_bss_start, wiimod_##mod##_bss_end }

static wiiModule_t modules[] = { MODULE(qagame), MODULE(cgame), MODULE(ui) };

static wiiModule_t *FindModule(const char *name)
{
    int i;

    for (i = 0; i < ARRAY_LEN(modules); i++) {
        if (!Q_stricmp(name, modules[i].name))
            return &modules[i];
    }
    return NULL;
}

qboolean Sys_WiiUseBuiltinModule(const char *name)
{
    return FindModule(name) && !Q_stricmp(FS_GetCurrentGameDir(), com_basegame->string);
}

/* A library starts from fresh globals each time it loads, and the game code relies on that. */
static qboolean ResetGlobals(wiiModule_t *module)
{
    size_t dataSize = module->dataEnd - module->data;
    size_t bssSize = module->bssEnd - module->bss;

    if (module->savedData) {
        Com_Memcpy(module->data, module->savedData, dataSize);
        Com_Memset(module->bss, 0, bssSize);
        return qtrue;
    }
    module->savedData = malloc(dataSize + 1);
    if (!module->savedData)
        return qfalse;
    Com_Memcpy(module->savedData, module->data, dataSize);
    Com_Printf("%s: data %d KB, bss %d KB\n", module->name, (int)(dataSize / 1024), (int)(bssSize / 1024));
    return qtrue;
}

void *QDECL Sys_LoadGameDll(const char *name, vmMainProc *entryPoint, intptr_t (QDECL *systemcalls)(intptr_t, ...))
{
    wiiModule_t *module = FindModule(name);

    if (!module || module->active)
        return NULL;
    if (!ResetGlobals(module))
        return NULL;
    module->active = qtrue;
    *entryPoint = module->vmMain;
    module->dllEntry(systemcalls);
    return module;
}

void Sys_UnloadDll(void *handle)
{
    wiiModule_t *module = handle;

    if (module)
        module->active = qfalse;
}
