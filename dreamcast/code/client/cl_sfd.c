// Sofdec (.sfd) movies of the Dreamcast disc: an MPEG-1 program stream with MPEG-1 video and ADX audio.
#include "client.h"
#include "cl_sfd.h"
#define PLM_NO_STDIO
#include "../thirdparty/pl_mpeg/pl_mpeg.h"

// pl_mpeg has these, but its header does not declare them
int plm_buffer_read( plm_buffer_t *self, int count );
void plm_buffer_skip( plm_buffer_t *self, size_t count );

#define SFD_SECTOR		2048
#define SFD_MAX_WIDTH	1024
#define SFD_MAX_HEIGHT	512
#define SFD_AUDIO_LEAD	200		// msec of sound to queue ahead of the picture
#define ADX_BLOCK		18
#define ADX_SAMPLES		32
#define ADX_CUTOFF		500

struct sfd_s {
	fileHandle_t	file;
	qboolean		eof, videoEnd;
	plm_buffer_t	*videoBuffer, *audioBuffer;
	plm_video_t		*video;
	int				frames;
	int				width, height, texWidth, texHeight;
	byte			*rgba;

	int				channels, rate, totalSamples, samples;
	int				coef[2], history[2][2];
};

static void SFD_ReadSector( sfd_t *sfd ) {
	byte	sector[SFD_SECTOR];
	int		pos = 0, end, type;

	if ( FS_Read( sector, sizeof( sector ), sfd->file ) != sizeof( sector ) ) {
		sfd->eof = qtrue;
		return;
	}

	while ( pos + 12 <= SFD_SECTOR && !sector[pos] && !sector[pos + 1] && sector[pos + 2] == 1 ) {
		type = sector[pos + 3];
		if ( type == 0xb9 ) {
			sfd->eof = qtrue;
			return;
		}
		if ( type == 0xba ) {
			pos += 12;
			continue;
		}
		end = pos + 6 + ( sector[pos + 4] << 8 | sector[pos + 5] );
		if ( end > SFD_SECTOR ) {
			return;
		}
		pos += 6;
		if ( type == 0xc0 || type == 0xe0 ) {
			// stuffing, buffer size and time stamps come before the data
			while ( pos < end && sector[pos] == 0xff ) {
				pos++;
			}
			if ( pos < end && ( sector[pos] & 0xc0 ) == 0x40 ) {
				pos += 2;
			}
			if ( pos < end ) {
				pos += ( sector[pos] & 0xf0 ) == 0x20 ? 5 : ( sector[pos] & 0xf0 ) == 0x30 ? 10 : 1;
			}
			if ( pos < end ) {
				plm_buffer_write( type == 0xe0 ? sfd->videoBuffer : sfd->audioBuffer, sector + pos, end - pos );
			}
		}
		pos = end;
	}
}

static qboolean SFD_ReadAudioHeader( sfd_t *sfd ) {
	byte	header[20];
	int		i, skip;
	double	a, b, c;

	if ( plm_buffer_get_remaining( sfd->audioBuffer ) < SFD_SECTOR / 2 ) {
		return qfalse;
	}
	for ( i = 0 ; i < sizeof( header ) ; i++ ) {
		header[i] = plm_buffer_read( sfd->audioBuffer, 8 );
	}
	skip = ( header[2] << 8 | header[3] ) + 4 - (int)sizeof( header );
	sfd->channels = header[7];
	sfd->rate = header[8] << 24 | header[9] << 16 | header[10] << 8 | header[11];
	sfd->totalSamples = header[12] << 24 | header[13] << 16 | header[14] << 8 | header[15];
	if ( header[0] != 0x80 || header[1] || header[4] != 3 || header[5] != ADX_BLOCK || header[6] != 4
		|| sfd->channels < 1 || sfd->channels > 2 || sfd->rate < 8000 || sfd->rate > 48000
		|| skip < 0 || skip > plm_buffer_get_remaining( sfd->audioBuffer ) ) {
		Com_Printf( S_COLOR_YELLOW "WARNING: SFD movie has unknown audio\n" );
		sfd->channels = -1;
		return qfalse;
	}
	plm_buffer_skip( sfd->audioBuffer, skip * 8 );

	a = sqrt( 2.0 ) - cos( 2.0 * M_PI * ADX_CUTOFF / sfd->rate );
	b = sqrt( 2.0 ) - 1.0;
	c = ( a - sqrt( ( a + b ) * ( a - b ) ) ) / b;
	sfd->coef[0] = (int)floor( c * 8192.0 );
	sfd->coef[1] = (int)floor( c * c * -4096.0 );
	return qtrue;
}

// Returns qfalse if the block is not complete yet.
static qboolean SFD_PlayAudioBlock( sfd_t *sfd, qboolean silent ) {
	short	pcm[ADX_SAMPLES * 2];
	int		ch, i, scale, nibble, sample, count;

	if ( !sfd->channels && !SFD_ReadAudioHeader( sfd ) ) {
		return qfalse;
	}
	if ( plm_buffer_get_remaining( sfd->audioBuffer ) < ADX_BLOCK * sfd->channels ) {
		return qfalse;
	}
	for ( ch = 0 ; ch < sfd->channels ; ch++ ) {
		int		*history = sfd->history[ch];

		scale = plm_buffer_read( sfd->audioBuffer, 16 ) + 1;
		for ( i = 0 ; i < ADX_SAMPLES ; i++ ) {
			nibble = plm_buffer_read( sfd->audioBuffer, 4 );
			if ( nibble & 8 ) {
				nibble -= 16;
			}
			sample = nibble * scale + ( ( sfd->coef[0] * history[0] + sfd->coef[1] * history[1] ) >> 12 );
			sample = Com_Clamp( -32768, 32767, sample );
			history[1] = history[0];
			history[0] = sample;
			pcm[i * sfd->channels + ch] = sample;
		}
	}
	count = MIN( ADX_SAMPLES, sfd->totalSamples - sfd->samples );
	sfd->samples += count;
	if ( !silent && count > 0 ) {
		S_RawSamples( 0, count, sfd->rate, 2, sfd->channels, (byte *)pcm, 1.0f, -1 );
	}
	return qtrue;
}

#ifndef WII_NATIVE_GX
// The renderer draws only textures with power of two sizes, so this enlarges the picture with a filter.
static void SFD_Scale( const sfd_t *sfd, byte *out ) {
	int		x, y, c;
	int		stepX = ( sfd->width << 8 ) / sfd->texWidth, stepY = ( sfd->height << 8 ) / sfd->texHeight;

	for ( y = 0 ; y < sfd->texHeight ; y++ ) {
		int			fy = y * stepY & 255, y0 = y * stepY >> 8, y1 = MIN( y0 + 1, sfd->height - 1 );
		const byte	*row0 = sfd->rgba + y0 * sfd->width * 4;
		const byte	*row1 = sfd->rgba + y1 * sfd->width * 4;

		for ( x = 0 ; x < sfd->texWidth ; x++, out += 4 ) {
			int		fx = x * stepX & 255, x0 = ( x * stepX >> 8 ) * 4, x1 = MIN( x0 + 4, ( sfd->width - 1 ) * 4 );

			for ( c = 0 ; c < 3 ; c++ ) {
				out[c] = ( ( row0[x0 + c] * ( 256 - fx ) + row0[x1 + c] * fx ) * ( 256 - fy )
					+ ( row1[x0 + c] * ( 256 - fx ) + row1[x1 + c] * fx ) * fy ) >> 16;
			}
			out[3] = 255;
		}
	}
}
#endif

sfd_t *SFD_Open( fileHandle_t file, int *texWidth, int *texHeight ) {
	sfd_t	*sfd = Z_Malloc( sizeof( *sfd ) );
	int		i;

	sfd->file = file;
	sfd->videoBuffer = plm_buffer_create_with_capacity( 256 * 1024 );
	sfd->audioBuffer = plm_buffer_create_with_capacity( 64 * 1024 );
	sfd->video = plm_video_create_with_buffer( sfd->videoBuffer, 1 );
	for ( i = 0 ; i < 64 && !sfd->eof && !plm_video_has_header( sfd->video ) ; i++ ) {
		SFD_ReadSector( sfd );
	}
	sfd->width = plm_video_get_width( sfd->video );
	sfd->height = plm_video_get_height( sfd->video );
	if ( sfd->width < 16 || sfd->height < 16 || sfd->width > SFD_MAX_WIDTH || sfd->height > SFD_MAX_HEIGHT
		|| plm_video_get_framerate( sfd->video ) < 1.0 ) {
		SFD_Close( sfd );
		return NULL;
	}
	for ( sfd->texWidth = 1 ; sfd->texWidth < sfd->width ; sfd->texWidth *= 2 ) {
	}
	for ( sfd->texHeight = 1 ; sfd->texHeight < sfd->height ; sfd->texHeight *= 2 ) {
	}
#ifndef WII_NATIVE_GX
	sfd->rgba = Z_Malloc( sfd->width * sfd->height * 4 );
#endif
	*texWidth = sfd->texWidth;
	*texHeight = sfd->texHeight;
	return sfd;
}

void SFD_Close( sfd_t *sfd ) {
#ifdef WII_NATIVE_GX
	GXBE_FreeMovie();
#endif
	plm_video_destroy( sfd->video );
	plm_buffer_destroy( sfd->audioBuffer );
	if ( sfd->rgba ) {
		Z_Free( sfd->rgba );
	}
	Z_Free( sfd );
}

// Decodes up to the given time. Returns qfalse at the end of the movie.
qboolean SFD_Run( sfd_t *sfd, int msec, qboolean silent, byte *out, qboolean *dirty ) {
	double		framerate = plm_video_get_framerate( sfd->video );
	plm_frame_t	*frame, *shown = NULL;

	while ( !sfd->videoEnd && sfd->frames <= msec * framerate / 1000.0 ) {
		// the decoder moves its data at each picture, which loses the end mark
		if ( sfd->eof ) {
			plm_buffer_signal_end( sfd->videoBuffer );
		}
		frame = plm_video_decode( sfd->video );
		if ( frame ) {
			shown = frame;
			sfd->frames++;
		} else if ( sfd->eof ) {
			sfd->videoEnd = qtrue;
		} else {
			SFD_ReadSector( sfd );
		}
	}
	if ( shown ) {
#ifdef WII_NATIVE_GX
		GXBE_UploadMovie( shown->y.data, shown->cb.data, shown->cr.data, shown->y.width, shown->y.height );
#else
		plm_frame_to_rgba( shown, sfd->rgba, sfd->width * 4 );
		SFD_Scale( sfd, out );
#endif
		*dirty = qtrue;
	}

	while ( sfd->channels >= 0
		&& ( !sfd->channels || sfd->samples < (double)( msec + SFD_AUDIO_LEAD ) * sfd->rate / 1000.0 ) ) {
		if ( sfd->channels && sfd->samples >= sfd->totalSamples ) {
			break;
		}
		if ( !SFD_PlayAudioBlock( sfd, silent ) ) {
			if ( sfd->eof ) {
				break;
			}
			SFD_ReadSector( sfd );
		}
	}
	return !sfd->videoEnd;
}
