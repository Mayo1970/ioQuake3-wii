// Sofdec movies of the Dreamcast disc.
typedef struct sfd_s sfd_t;

sfd_t *SFD_Open( fileHandle_t file, int *texWidth, int *texHeight );
void SFD_Close( sfd_t *sfd );
qboolean SFD_Run( sfd_t *sfd, int msec, qboolean silent, byte *out, qboolean *dirty );

#ifdef WII_NATIVE_GX
// The GPU of the Wii takes the planes of the decoder and converts them, so there is no RGBA picture.
void GXBE_UploadMovie( const byte *y, const byte *cb, const byte *cr, int width, int height );
void GXBE_DrawMovie( int x, int y, int w, int h );
void GXBE_FreeMovie( void );
#endif
