// Plays the Sofdec movies of the disc. cl_cin.c also has RoQ, which no Dreamcast movie uses,
// and its 3 MB of buffers do not fit in MEM1.
#include "../client/client.h"
#include "../client/snd_local.h"
#include "../client/cl_sfd.h"

#define MOVIE_MAX_STEP  100     // msec; a slow decoder delays the movie, and does not stop the picture

extern int s_soundtime;
int CL_ScaledMilliseconds(void);

static struct {
    fileHandle_t file;
    sfd_t       *sfd;
    e_status     status;
    int          x, y, width, height;
    int          movieTime, lastTime;
    qboolean     system, silent, looping, holdAtEnd;
} movie = { .status = FMV_EOF };

static void CloseMovie(void)
{
    char next[MAX_CVAR_VALUE_STRING];
    qboolean system = movie.system;

    if (movie.sfd)
        SFD_Close(movie.sfd);
    if (movie.file)
        FS_FCloseFile(movie.file);
    Com_Memset(&movie, 0, sizeof(movie));
    movie.status = FMV_EOF;

    if (system) {
        clc.state = CA_DISCONNECTED;
        // a later map command can change nextmap, so this reads it now
        Cvar_VariableStringBuffer("nextmap", next, sizeof(next));
        if (next[0]) {
            Cbuf_ExecuteText(EXEC_APPEND, va("%s\n", next));
            Cvar_Set("nextmap", "");
        }
    }
}

int CIN_PlayCinematic(const char *arg0, int xpos, int ypos, int width, int height, int bits)
{
    char name[MAX_OSPATH];
    int texWidth, texHeight;

    if (!strchr(arg0, '/') && !strchr(arg0, '\\'))
        Com_sprintf(name, sizeof(name), "video/%s", arg0);
    else
        Q_strncpyz(name, arg0, sizeof(name));
    if ((bits & CIN_shader) || !COM_CompareExtension(name, ".sfd") || movie.sfd)
        return -1;

    if (FS_FOpenFileRead(name, &movie.file, qtrue) <= 0) {
        movie.file = 0;
        return -1;
    }
    movie.sfd = SFD_Open(movie.file, &texWidth, &texHeight);
    if (!movie.sfd) {
        Com_Printf("%s is not a movie\n", name);
        CloseMovie();
        return -1;
    }
    movie.system = (bits & CIN_system) != 0;
    movie.silent = (bits & CIN_silent) != 0;
    movie.looping = (bits & CIN_loop) != 0;
    movie.holdAtEnd = (bits & CIN_hold) != 0;
    movie.status = FMV_PLAY;
    movie.lastTime = CL_ScaledMilliseconds();
    CIN_SetExtents(0, xpos, ypos, width, height);

    if (movie.system) {
        if (uivm)
            VM_Call(uivm, UI_SET_ACTIVE_MENU, UIMENU_NONE);
        clc.state = CA_CINEMATIC;
    }
    Con_Close();
    if (!movie.silent)
        s_rawend[0] = s_soundtime;
    return 0;
}

e_status CIN_StopCinematic(int handle)
{
    if (!handle && movie.sfd && (!movie.system || clc.state == CA_CINEMATIC))
        CloseMovie();
    return FMV_EOF;
}

e_status CIN_RunCinematic(int handle)
{
    qboolean dirty;
    int now, unused;

    if (handle || movie.status != FMV_PLAY)
        return handle ? FMV_EOF : movie.status;
    if (movie.system && clc.state != CA_CINEMATIC)
        return movie.status;

    now = CL_ScaledMilliseconds();
    movie.movieTime += Com_Clamp(0, MOVIE_MAX_STEP, now - movie.lastTime);
    movie.lastTime = now;
    if (SFD_Run(movie.sfd, movie.movieTime, movie.silent, NULL, &dirty))
        return movie.status;

    if (movie.holdAtEnd) {
        movie.status = FMV_IDLE;
        return movie.status;
    }
    if (movie.looping) {
        SFD_Close(movie.sfd);
        FS_Seek(movie.file, 0, FS_SEEK_SET);
        movie.sfd = SFD_Open(movie.file, &unused, &unused);
        movie.movieTime = 0;
        if (movie.sfd)
            return movie.status;
    }
    CloseMovie();
    return FMV_EOF;
}

void CIN_DrawCinematic(int handle)
{
    float x = movie.x, y = movie.y, w = movie.width, h = movie.height;

    if (handle || !movie.sfd)
        return;
    SCR_AdjustFrom640(&x, &y, &w, &h);
    GXBE_DrawMovie(x, y, w, h);
}

void CIN_SetExtents(int handle, int x, int y, int w, int h)
{
    movie.x = x;
    movie.y = y;
    movie.width = w;
    movie.height = h;
}

void CIN_SetLooping(int handle, qboolean loop)
{
    movie.looping = loop;
}

void CIN_UploadCinematic(int handle) {}

void CIN_CloseAllVideos(void)
{
    if (movie.sfd)
        CloseMovie();
}

void SCR_DrawCinematic(void)
{
    if (movie.system)
        CIN_DrawCinematic(0);
}

void SCR_RunCinematic(void)
{
    if (movie.system)
        CIN_RunCinematic(0);
}

void SCR_StopCinematic(void)
{
    if (movie.system) {
        CIN_StopCinematic(0);
        S_StopAllSounds();
    }
}

void CL_PlayCinematic_f(void)
{
    const char *mode = Cmd_Argv(2);
    int bits = CIN_system;

    if (clc.state == CA_CINEMATIC)
        SCR_StopCinematic();
    if (mode[0] == '1')
        bits |= CIN_hold;
    else if (mode[0] == '2')
        bits |= CIN_loop;
    S_StopAllSounds();
    if (CIN_PlayCinematic(Cmd_Argv(1), 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, bits) >= 0)
        SCR_RunCinematic();
}

qboolean CL_VideoRecording(void) { return qfalse; }
qboolean CL_OpenAVIForWriting(const char *filename) { return qfalse; }
qboolean CL_CloseAVI(void) { return qfalse; }
void CL_TakeVideoFrame(void) {}
void CL_WriteAVIVideoFrame(const byte *data, int size) {}
void CL_WriteAVIAudioFrame(const byte *data, int size) {}
