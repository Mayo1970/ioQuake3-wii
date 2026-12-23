// Quake III Arena (Dreamcast) .adp sounds: "ADP1" 11025 Hz or "ADP2" 22050 Hz, then 4-bit Yamaha ADPCM.
#include "client.h"
#include "snd_codec.h"

static const int adpDiff[8] = { 1, 3, 5, 7, 9, 11, 13, 15 };
static const int adpScale[8] = { 230, 230, 230, 230, 307, 409, 512, 614 };

static void *S_ADP_CodecLoad(const char *filename, snd_info_t *info)
{
	byte *in;
	short *out;
	int i, len, sample = 0, step = 127;
	fileHandle_t file;

	len = FS_FOpenFileRead(filename, &file, qtrue);
	if(!file)
		return NULL;

	// The caller frees the result last, so the input must not come from the same temp stack.
	in = Z_Malloc(len + 1);
	FS_Read(in, len, file);
	FS_FCloseFile(file);

	if(len <= 4 || (memcmp(in, "ADP1", 4) && memcmp(in, "ADP2", 4)))
	{
		Com_Printf(S_COLOR_RED "ERROR: %s is not an ADP sound\n", filename);
		Z_Free(in);
		return NULL;
	}

	info->rate = in[3] == '1' ? 11025 : 22050;
	info->width = 2;
	info->channels = 1;
	info->samples = (len - 4) * 2;
	info->size = info->samples * info->width;
	info->dataofs = 0;

	out = Hunk_AllocateTempMemory(info->size);
	for(i = 0; i < info->samples; i++)
	{
		int n = (in[4 + i / 2] >> ((i & 1) * 4)) & 15;
		int diff = step * adpDiff[n & 7] / 8;

		sample += (n & 8) ? -diff : diff;
		sample = Com_Clamp(-32768, 32767, sample);
		step = (step * adpScale[n & 7]) >> 8;
		step = Com_Clamp(127, 24576, step);
		out[i] = sample;
	}

	Z_Free(in);
	return out;
}

// ADP is only used for effects; music comes from the disc audio tracks.
static snd_stream_t *S_ADP_CodecOpenStream(const char *filename)
{
	return NULL;
}

static void S_ADP_CodecCloseStream(snd_stream_t *stream)
{
}

static int S_ADP_CodecReadStream(snd_stream_t *stream, int bytes, void *buffer)
{
	return 0;
}

snd_codec_t adp_codec =
{
	"adp",
	S_ADP_CodecLoad,
	S_ADP_CodecOpenStream,
	S_ADP_CodecReadStream,
	S_ADP_CodecCloseStream,
	NULL
};
