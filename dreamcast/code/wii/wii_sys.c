// System layer for the Wii: files, time, network names, memory, and the video entry points.
#include <gccore.h>
#include <ogc/lwp_watchdog.h>
#include <ogc/mutex.h>
#include <wiiuse/wpad.h>
#include <malloc.h>
#include <netdb.h>
#include <sys/stat.h>
#include <dirent.h>
#include <time.h>

#include "wii_net.h"
#include "../qcommon/q_shared.h"
#include "../qcommon/qcommon.h"
#include "../renderercommon/tr_types.h"
#include "zlib.h"
#include "../qcommon/ioapi.h"

#include "wii_glimp.h"
#include "wii_input.h"
#include "wii_snd.h"
#include "wii_sys.h"

#ifdef WII_DEBUG
FILE *wii_diag_fp;
#endif

void Sys_Init(void)
{
}

void Sys_Quit(void)
{
    Wii_Input_Shutdown();
    Wii_Snd_Shutdown();
    Wii_GX_Shutdown();
    if (wii_poweroff_requested) {
        /* The power off request fails while the Wii Remotes are connected. */
        WPAD_Shutdown();
        SYS_ResetSystem(SYS_POWEROFF, 0, 0);
    }
    exit(0);
}

int Sys_Milliseconds(void)
{
    static u64 base;

    if (!base)
        base = gettime();
    return (int)ticks_to_millisecs(gettime() - base);
}

void Sys_Sleep(int msec)
{
    if (msec > 0) {
        usleep((useconds_t)msec * 1000);
    }
}

sysEvent_t Sys_GetEvent(void)
{
    sysEvent_t ev = { 0 };
    ev.evType = SE_NONE;
    return ev;
}

char *Sys_GetClipboardData(void)
{
    return NULL;
}

char *Sys_Cwd(void)
{
    static char cwd[MAX_OSPATH];
    getcwd(cwd, sizeof(cwd));
    return cwd;
}

qboolean Sys_RandomBytes(byte *string, int len)
{
    static unsigned int seed = 0;
    static qboolean seeded = qfalse;
    if (!seeded) {
        u64 ticks = gettime();
        time_t now = time(NULL);
        seed = (unsigned int)(ticks ^ (ticks >> 32) ^ (unsigned int)now);
        if (seed == 0) seed = 0x1;
        seeded = qtrue;
    }
    for (int i = 0; i < len; i++) {
        seed = seed * 1664525u + 1013904223u;
        string[i] = (byte)(seed >> 24);
    }
    return qtrue;
}

char *Sys_DefaultBasePath(void)     { return wii_dev_root; }
char *Sys_DefaultInstallPath(void)  { return wii_dev_root; }
char *Sys_DefaultHomePath(void)     { return wii_dev_root; }

char **Sys_ListFiles(const char *directory, const char *extension,
                     char *filter, int *numfiles, qboolean wantsubs)
{
    DIR           *dir;
    struct dirent *entry;
    int            nfiles = 0;
    int            nalloc = 64;
    char         **list;
    char           search[MAX_OSPATH];
    qboolean       dironly = wantsubs;
    struct stat    st;

    *numfiles = 0;

    if (!extension)
        extension = "";

    if (extension[0] == '/' && extension[1] == '\0') {
        extension = "";
        dironly = qtrue;
    }

    dir = opendir(directory);
    if (!dir)
        return NULL;

    list = (char **)Z_Malloc(nalloc * sizeof(char *));

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.')
            continue;

        snprintf(search, sizeof(search), "%s/%s", directory, entry->d_name);
        if (stat(search, &st) != 0)
            continue;
        if ((dironly && !S_ISDIR(st.st_mode)) ||
            (!dironly && S_ISDIR(st.st_mode)))
            continue;

        if (filter) {
            if (!Com_FilterPath(filter, entry->d_name, qfalse))
                continue;
        } else if (extension[0]) {
            size_t nlen = strlen(entry->d_name);
            size_t elen = strlen(extension);
            if (nlen < elen ||
                Q_stricmp(entry->d_name + nlen - elen, extension) != 0)
                continue;
        }

        if (nfiles + 1 >= nalloc) {
            char **newlist;
            nalloc *= 2;
            newlist = (char **)Z_Malloc(nalloc * sizeof(char *));
            memcpy(newlist, list, nfiles * sizeof(char *));
            Z_Free(list);
            list = newlist;
        }
        list[nfiles++] = CopyString(entry->d_name);
    }
    closedir(dir);

    list[nfiles] = NULL;
    *numfiles = nfiles;
    return list;
}

void Sys_FreeFileList(char **list)
{
    if (!list)
        return;
    for (int i = 0; list[i]; i++)
        Z_Free(list[i]);
    Z_Free(list);
}

qboolean Sys_LowPhysicalMemory(void)
{
    return qtrue;
}

void Sys_Error(const char *error, ...)
{
    va_list ap;
    char msg[MAXPRINTMSG];

    va_start(ap, error);
    Q_vsnprintf(msg, sizeof(msg), error, ap);
    va_end(ap);
    wii_diag_sync("Sys_Error: %s\n", msg);

    /* The renderer can be off, so this goes to the text console of the start screen. */
    printf("\x1b[2J\n\n  ERROR: %s\n\n  Press START or HOME.\n", msg);
    VIDEO_SetNextFramebuffer(Wii_Console_GetFramebuffer());
    VIDEO_SetBlack(FALSE);
    VIDEO_Flush();
    for (;;) {
        PAD_ScanPads();
        WPAD_ScanPads();
        if ((PAD_ButtonsDown(PAD_CHAN0) & PAD_BUTTON_START) || (WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_HOME))
            exit(1);
        VIDEO_WaitVSync();
    }
}

void Sys_Print(const char *msg)
{
#ifdef WII_DEBUG
    SYS_Report("%s", msg);
#endif
}

cpuFeatures_t Sys_GetProcessorFeatures(void)
{
    return (cpuFeatures_t)0;
}

void GLimp_Init(qboolean fixedFunction)
{
    extern glconfig_t glConfig;
    GXRModeObj *mode;

    /* A vid_restart frees the command buffer of GX, so this starts GX again. */
    if (!Wii_GX_Init())
        Com_Error(ERR_FATAL, "GLimp_Init: Wii_GX_Init failed");
    QGL_Init();
    mode = Wii_GX_GetRMode();

    glConfig.vidWidth = mode->fbWidth;
    glConfig.vidHeight = WII_GX_LOGICAL_HEIGHT;
    glConfig.windowAspect = (float)glConfig.vidWidth / glConfig.vidHeight;
    glConfig.colorBits = 24;
    glConfig.depthBits = 24;
    glConfig.stencilBits = 0;
    glConfig.deviceSupportsGamma = qfalse;
    glConfig.textureCompression = TC_NONE;
    glConfig.textureEnvAddAvailable = qtrue;
    Q_strncpyz(glConfig.renderer_string, "GX", sizeof(glConfig.renderer_string));
    Q_strncpyz(glConfig.vendor_string, "Nintendo", sizeof(glConfig.vendor_string));
    Q_strncpyz(glConfig.version_string, "GX 1.0", sizeof(glConfig.version_string));
    Q_strncpyz(glConfig.extensions_string, "GL_ARB_multitexture GL_EXT_compiled_vertex_array",
        sizeof(glConfig.extensions_string));
}

void GLimp_Shutdown(void)
{
    /* The file system still works here, but not later in the exit sequence. */
    Wii_Input_SaveBinds();
    Wii_GX_Shutdown();
}

void GLimp_EndFrame(void)
{
    Wii_GX_EndFrame();
}

void GLimp_SetGamma(unsigned char red[256],
                    unsigned char green[256],
                    unsigned char blue[256])
{
    (void)red; (void)green; (void)blue;
}

void GLimp_Minimize(void)
{
}

void GLimp_LogComment(char *comment)
{
}

void Sys_SetEnv(const char *name, const char *value)
{ if (value) setenv(name, value, 1); else unsetenv(name); }

char    *Sys_ConsoleInput(void)                         { return NULL; }
void     Sys_InitPIDFile(const char *d)                 { (void)d; }
void     Sys_RemovePIDFile(const char *d)               { (void)d; }
qboolean Sys_DllExtension(const char *n)                { return strstr(n, DLL_EXT) ? qtrue : qfalse; }
qboolean Sys_OpenFolderInFileManager(const char *p, qboolean c) { (void)p;(void)c; return qfalse; }
qboolean Sys_Mkdir(const char *p)               { return (mkdir(p,0755)==0 || errno==EEXIST) ? qtrue : qfalse; }
FILE    *Sys_FOpen(const char *p, const char *m)        { return fopen(p,m); }
FILE    *Sys_Mkfifo(const char *p)                      { (void)p; return NULL; }

char *Sys_DefaultHomeConfigPath(void) { return wii_dev_root; }
char *Sys_DefaultHomeDataPath(void)   { return wii_dev_root; }
char *Sys_DefaultHomeStatePath(void)  { return wii_dev_root; }
char *Sys_SteamPath(void)             { return ""; }
char *Sys_GogPath(void)               { return ""; }
char *Sys_MicrosoftStorePath(void)    { return ""; }



void Sys_GLimpInit(void)     { }
void Sys_GLimpSafeInit(void) { }

void IN_Init(void *windowData) { (void)windowData; }
void IN_Shutdown(void)         { }
void IN_Restart(void)          { }
void IN_Frame(void)            { Wii_Input_Frame(); }

int getaddrinfo(const char *node, const char *service,
                const struct addrinfo *hints, struct addrinfo **res)
{
    struct addrinfo *ai;
    struct sockaddr_in *sin;
    int family = hints ? hints->ai_family : AF_INET;
    (void)service;

    if (family != AF_INET && family != AF_UNSPEC)
        return EAI_FAMILY;

    ai = (struct addrinfo *)calloc(1, sizeof(struct addrinfo) + sizeof(struct sockaddr_in));
    if (!ai) return EAI_MEMORY;

    sin = (struct sockaddr_in *)(ai + 1);
    sin->sin_family = AF_INET;

    if (!node || !node[0]) {
        sin->sin_addr.s_addr = INADDR_ANY;
    } else if (inet_aton(node, &sin->sin_addr)) {
    } else {
        struct hostent *he = net_gethostbyname(node);
        if (!he || !he->h_addr_list || !he->h_addr_list[0]) {
            free(ai);
            return EAI_NONAME;
        }
        memcpy(&sin->sin_addr, he->h_addr_list[0], he->h_length);
    }

    ai->ai_family   = AF_INET;
    ai->ai_socktype = hints ? hints->ai_socktype : SOCK_DGRAM;
    ai->ai_addrlen  = sizeof(struct sockaddr_in);
    ai->ai_addr     = (struct sockaddr *)sin;
    *res = ai;
    return 0;
}
void freeaddrinfo(struct addrinfo *ai)
{
    struct addrinfo *next;
    while (ai) { next = ai->ai_next; free(ai); ai = next; }
}
const char *gai_strerror(int e)
{
    switch (e) {
    case 0:           return "Success";
    case EAI_FAMILY:  return "Address family not supported";
    case EAI_MEMORY:  return "Out of memory";
    case EAI_NONAME:  return "Name or service not known";
    default:          return "Resolver error";
    }
}
int getnameinfo(const struct sockaddr *sa, socklen_t sl,
                char *h, socklen_t hl,
                char *sv, socklen_t svl, int f)
{
    (void)sl; (void)sv; (void)svl; (void)f;
    if (sa->sa_family == AF_INET && h && hl > 0) {
        const struct sockaddr_in *sin = (const struct sockaddr_in *)sa;
        if (inet_ntop(AF_INET, &sin->sin_addr, h, hl))
            return 0;
    }
    if (h && hl > 0) h[0] = '\0';
    return EAI_FAMILY;
}
int gethostname(char *n,size_t l)      { if(n&&l>0)n[0]='\0'; return 0; }

const struct in6_addr in6addr_any = {{ 0 }};

/* The C library gives each file a 32 KB buffer, and the engine keeps about 200 paks open. */
#define PAK_BUFFER_SIZE 2048

static voidpf wii_fopen(voidpf opaque, const char *filename, int mode)
{
    FILE *f = fopen(filename, (mode & ZLIB_FILEFUNC_MODE_WRITE) ? "wb" : "rb");

    if (f)
        setvbuf(f, NULL, _IOFBF, PAK_BUFFER_SIZE);
    return f;
}
static uLong wii_fread(voidpf op, voidpf stream, void *buf, uLong size)
{ (void)op; return (uLong)fread(buf, 1, size, (FILE *)stream); }
static uLong wii_fwrite(voidpf op, voidpf stream, const void *buf, uLong size)
{ (void)op; return (uLong)fwrite(buf, 1, size, (FILE *)stream); }
static long  wii_ftell(voidpf op, voidpf stream)
{ (void)op; return ftell((FILE *)stream); }
static long  wii_fseek(voidpf op, voidpf stream, uLong offset, int origin)
{ (void)op; return fseek((FILE *)stream, (long)offset, origin); }
static int   wii_fclose(voidpf op, voidpf stream)
{ (void)op; return fclose((FILE *)stream); }
static int   wii_ferror(voidpf op, voidpf stream)
{ (void)op; return ferror((FILE *)stream); }

void fill_fopen_filefunc(zlib_filefunc_def *p)
{
    if (!p) return;
    p->zopen_file  = wii_fopen;
    p->zread_file  = wii_fread;
    p->zwrite_file = wii_fwrite;
    p->ztell_file  = wii_ftell;
    p->zseek_file  = wii_fseek;
    p->zclose_file = wii_fclose;
    p->zerror_file = wii_ferror;
    p->opaque      = NULL;
}

mode_t umask(mode_t mask) { (void)mask; return 0022; }

int ioctl(int fd, int request, ...)
{
    va_list ap;
    va_start(ap, request);
    void *arg = va_arg(ap, void *);
    va_end(ap);
    return net_ioctl(fd, request, arg);
}

/* What stays in MEM2 for malloc: zone, sound pool, textures and driver buffers. */
#define MEM2_RESERVE_MEGS   WII_HEAP_MEGS
#define HUNK_MAX_MEGS       40

static void *hunkMemory;
static size_t hunkSize;

int Wii_MEM2_Init(void)
{
    u8 *low = SYS_GetArena2Lo();
    u8 *high = SYS_GetArena2Hi();
    int megs = MIN((int)((high - low) >> 20) - MEM2_RESERVE_MEGS, HUNK_MAX_MEGS);

    /* The engine asks for a few more bytes to align the hunk. */
    hunkSize = ((size_t)megs << 20) + 4096;
    hunkMemory = high - hunkSize;
    SYS_SetArena2Hi(hunkMemory);
    return megs;
}

int Wii_ArenaFree(void)
{
    return ((char *)SYS_GetArena1Hi() - (char *)SYS_GetArena1Lo()) +
           ((char *)SYS_GetArena2Hi() - (char *)SYS_GetArena2Lo());
}

void *__real_calloc(size_t count, size_t size);

/* The hunk is the only calloc of this size, and malloc has no free block for it. */
void *__wrap_calloc(size_t count, size_t size)
{
    size_t total = count * size;
    void *memory = hunkMemory;

    if (total < 16 * 1024 * 1024 || total > hunkSize || !memory)
        return __real_calloc(count, size);
    hunkMemory = NULL;
    memset(memory, 0, total);
    return memory;
}

static mutex_t mallocMutex = LWP_MUTEX_NULL;

void Wii_InitMallocLock(void)
{
    if (mallocMutex == LWP_MUTEX_NULL)
        LWP_MutexInit(&mallocMutex, true);
}

void __wrap___malloc_lock(struct _reent *r)
{
    Wii_InitMallocLock();
    LWP_MutexLock(mallocMutex);
}

void __wrap___malloc_unlock(struct _reent *r)
{
    LWP_MutexUnlock(mallocMutex);
}
