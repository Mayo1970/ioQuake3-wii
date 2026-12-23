// Start of the Wii program: storage, video mode, network and controllers, then the engine loop.
static unsigned char mainStack[512 * 1024] __attribute__((aligned(8)));
/* crt0 takes the main stack from this symbol; the engine needs more than the libogc default. */
void *__ppc_main_sp __attribute__((section(".sdata"))) = &mainStack[sizeof(mainStack)];

#include <gccore.h>
#include <dvm.h>
#include <sdcard/wiisd_io.h>
#include <ogc/usbstorage.h>
#include <wiiuse/wpad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "wii_net.h"
#include "../qcommon/q_shared.h"
#include "../qcommon/qcommon.h"
#include "wii_glimp.h"
#include "wii_input.h"
#include "wii_sys.h"

void Com_WriteConfiguration(void);

#define FAT_CACHE_PAGES         4
#define FAT_SECTORS_PER_PAGE    64
#define VIDEO_PROMPT_SECONDS    10

/* "usb:/quake3" when the SD card has no data, as on a Wii Mini. */
char wii_dev_root[32] = "sd:/quake3";
qboolean wii_poweroff_requested;

static void *consoleBuffer;
/* Interrupt callbacks only set these; the main loop does the shutdown. */
static volatile qboolean powerPressed, resetPressed;

void *Wii_Console_GetFramebuffer(void)
{
    return consoleBuffer;
}

static void PowerCallback(void)
{
    powerPressed = qtrue;
}

static void ResetCallback(u32 irq, void *ctx)
{
    resetPressed = qtrue;
}

static void Halt(const char *message)
{
    printf("\n  %s\n", message);
    while (!resetPressed && !powerPressed)
        VIDEO_WaitVSync();
    exit(1);
}

static void InitConsole(void)
{
    GXRModeObj *mode;
    void *buffer;

    VIDEO_Init();
    mode = VIDEO_GetPreferredMode(NULL);
    buffer = SYS_AllocateFramebuffer(mode);
    if (!buffer)
        exit(1);
    consoleBuffer = MEM_K0_TO_K1(buffer);
    console_init(consoleBuffer, 20, 20, mode->fbWidth, mode->xfbHeight, mode->fbWidth * VI_DISPLAY_PIX_SZ);
    VIDEO_Configure(mode);
    VIDEO_SetNextFramebuffer(consoleBuffer);
    VIDEO_SetBlack(FALSE);
    VIDEO_Flush();
    VIDEO_WaitVSync();
    if (mode->viTVMode & VI_NON_INTERLACE)
        VIDEO_WaitVSync();
}

/* An unused volume is unmounted again, because each FAT cache costs memory. */
static qboolean Mount(const char *device, const DISC_INTERFACE *disc, int attempts)
{
    char root[sizeof(wii_dev_root)];

    snprintf(root, sizeof(root), "%s:/quake3", device);
    while (!dvmProbeMountDiscIface(device, (DISC_INTERFACE *)disc, FAT_CACHE_PAGES, FAT_SECTORS_PER_PAGE)) {
        if (--attempts <= 0)
            return qfalse;
        usleep(150000);
    }
    if (chdir(root)) {
        dvmUnmountVolume(device);
        return qfalse;
    }
    strcpy(wii_dev_root, root);
    return qtrue;
}

static int VideoPromptChoice(void)
{
    static qboolean classicReady;
    WPADData *data;
    u32 gc, wiimote = 0, expansion = WPAD_EXP_NONE;

    PAD_ScanPads();
    gc = PAD_ButtonsDown(PAD_CHAN0);
    WPAD_ScanPads();
    WPAD_Probe(WPAD_CHAN_0, &expansion);
    data = WPAD_Data(WPAD_CHAN_0);
    if (data && data->err == WPAD_ERR_NONE)
        wiimote = data->btns_d;

    /* The Classic Controller reports no buttons until the format is set again. */
    if (expansion == WPAD_EXP_CLASSIC && !classicReady) {
        classicReady = qtrue;
        WPAD_SetDataFormat(WPAD_CHAN_0, WPAD_FMT_BTNS_ACC_IR);
    }

    if ((gc & PAD_BUTTON_UP) || (wiimote & (WPAD_BUTTON_UP | WPAD_CLASSIC_BUTTON_UP)))
        return 0;
    if ((gc & PAD_BUTTON_LEFT) || (wiimote & (WPAD_BUTTON_LEFT | WPAD_CLASSIC_BUTTON_LEFT)))
        return 1;
    if ((gc & PAD_BUTTON_RIGHT) || (wiimote & (WPAD_BUTTON_RIGHT | WPAD_CLASSIC_BUTTON_RIGHT)))
        return 2;
    return -1;
}

static void VideoPrompt(void)
{
    int start = Sys_Milliseconds();
    int left, choice;

    do {
        left = VIDEO_PROMPT_SECONDS - (Sys_Milliseconds() - start) / 1000;
        printf("\x1b[2J\x1b[1;1H\n  Select video mode (%d s):\n\n", left);
        printf("  UP    = Default\n  LEFT  = 240p (NTSC)\n  RIGHT = 264p (PAL)\n");
        VIDEO_WaitVSync();
        choice = VideoPromptChoice();
    } while (choice < 0 && left > 0);
    wii_video_mode_choice = MAX(choice, 0);
    printf("\x1b[2J\x1b[1;1H\n  Loading...\n");
}

/* The first values of the settings that q3config.cfg keeps; it runs after this. */
void Wii_SetDefaults(void)
{
    static const char *const defaults[][2] = {
        { "com_maxfps", WII_MAXFPS }, { "r_picmip", WII_PICMIP }, { "r_gamma", "1.3" }, { "r_flares", "0" },
        { "r_fastsky", "0" }, { "r_subdivisions", "20" }, { "r_simpleMipMaps", "0" }, { "r_drawSun", "0" },
        { "s_khz", "22" },
    };
    int i;

    for (i = 0; i < ARRAY_LEN(defaults); i++)
        Cbuf_ExecuteText(EXEC_NOW, va("seta %s %s\n", defaults[i][0], defaults[i][1]));
}

int main(int argc, char *argv[])
{
    static char commandLine[MAX_STRING_CHARS];
    int hunkMegs, networkError;

    InitConsole();
    SYS_SetPowerCallback(PowerCallback);
    SYS_SetResetCallback(ResetCallback);
    Wii_InitMallocLock();
    hunkMegs = Wii_MEM2_Init();

    if (!Mount("sd", &__io_wiisd, 1) && !Mount("usb", &__io_usbstorage, 20))
        Halt("There is no quake3 folder on the SD card or the USB drive. Press RESET.");
    wii_diag_sync("---- start, root %s, hunk %d MB\n", wii_dev_root, hunkMegs);

    Wii_Input_Init();
    VideoPrompt();
    networkError = Wii_Net_Init();
    wii_diag_sync("network: %d\n", networkError);
    Wii_Input_USBHIDInit();

    /* The engine reads at most 32 "+" tokens. */
    Com_sprintf(commandLine, sizeof(commandLine),
        "+set fs_basepath %s +set fs_homepath %s +set fs_steampath \"\" +set fs_gogpath \"\" "
        "+set com_basegame " WII_BASEGAME " +set com_hunkMegs %d +set com_zoneMegs 8 +set com_soundMegs 2 "
        "+set com_logfile 2 +set r_mode -1 +set r_primitives 2 +set pmove_fixed 1 +set sv_pure 0 "
        "+set net_port 27961",
        wii_dev_root, wii_dev_root, hunkMegs);

    if (!Wii_GX_Init())
        Halt("The video start failed. Press RESET.");
    Com_Init(commandLine);
    NET_Init();
    wii_diag_sync("engine started\n");

    while (!powerPressed && !resetPressed && !Wii_Input_HomePressed())
        Com_Frame();

    /* Com_Frame() saves a changed setting one frame later. */
    Com_WriteConfiguration();
    wii_poweroff_requested = powerPressed;
    Com_Quit_f();
    return 0;
}
