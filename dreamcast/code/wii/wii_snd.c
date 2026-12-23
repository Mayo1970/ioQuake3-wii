// Sound output: ASND plays the mix buffer of snd_dma.c as one endless voice.
#include <asndlib.h>
#include <malloc.h>
#include <ogc/cache.h>
#include <string.h>

#include "wii_snd.h"
#include "../client/snd_local.h"

#define SND_VOICE   0
#define SND_FREQ    22050
#define SND_SAMPLES 2048    /* 93 ms */
#define SND_BYTES   (SND_SAMPLES * 2 * (int)sizeof(short))
#define ASND_RATE   48000

static u8 *buffer;
static qboolean asndStarted;

void Wii_Snd_Shutdown(void)
{
    SNDDMA_Shutdown();
    if (asndStarted)
        ASND_End();
    asndStarted = qfalse;
}

qboolean SNDDMA_Init(void)
{
    if (!asndStarted) {
        ASND_Init();
        ASND_Pause(0);
        asndStarted = qtrue;
    }
    if (!buffer)
        buffer = memalign(32, SND_BYTES);
    if (!buffer)
        return qfalse;
    memset(buffer, 0, SND_BYTES);
    DCFlushRange(buffer, SND_BYTES);

    dma.samplebits = 16;
    dma.isfloat = 0;
    dma.speed = SND_FREQ;
    dma.channels = 2;
    dma.samples = SND_SAMPLES * 2;
    dma.fullsamples = SND_SAMPLES;
    dma.submission_chunk = SND_SAMPLES / 2;
    dma.buffer = buffer;

    ASND_SetInfiniteVoice(SND_VOICE, VOICE_STEREO_16BIT, SND_FREQ, 0, buffer, SND_BYTES, 255, 255);
    return qtrue;
}

int SNDDMA_GetDMAPos(void)
{
    u64 frames;

    if (!buffer)
        return 0;
    frames = (u64)ASND_GetTickCounterVoice(SND_VOICE) * SND_FREQ / ASND_RATE;
    return (int)(frames % SND_SAMPLES) * 2;
}

void SNDDMA_BeginPainting(void)
{
}

/* The DSP reads main memory, not the data cache. */
void SNDDMA_Submit(void)
{
    if (buffer)
        DCFlushRange(buffer, SND_BYTES);
}

void SNDDMA_Shutdown(void)
{
    if (!buffer)
        return;
    ASND_StopVoice(SND_VOICE);
    free(buffer);
    buffer = NULL;
}
