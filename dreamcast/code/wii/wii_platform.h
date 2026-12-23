// The Makefile includes this header before each source file.
#ifndef WII_PLATFORM_H
#define WII_PLATFORM_H

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>

// libogc and q_shared.h use the same names; after this include, only q_shared.h defines them.
#include <ogc/color.h>
#undef COLOR_BLACK
#undef COLOR_RED
#undef COLOR_GREEN
#undef COLOR_YELLOW
#undef COLOR_BLUE
#undef COLOR_WHITE

#define IOAPI_NO_64BIT

#ifdef WII_INCLUDE_NET
#include "wii_net.h"
#endif

// Sizes for the 88 MB of the Wii. PACKET_BACKUP must be a power of 2.
#define PACKET_BACKUP               16
#define PACKET_MASK                 (PACKET_BACKUP - 1)
#define MIN_DEDICATED_COMHUNKMEGS   8
#define MIN_COMHUNKMEGS             8
#define DEF_COMHUNKMEGS             32
#define DEF_COMZONEMEGS             4
// the stock 129 streams take 16 MB; without voice chat only the music uses one
#define MAX_RAW_STREAMS             1

#ifdef WII_DEBUG
#include <unistd.h>

extern char wii_dev_root[];
extern FILE *wii_diag_fp;

// Adds a line to diag.txt and syncs it, so it survives a crash. Slow: do not call it in a frame.
static inline __attribute__((format(printf, 1, 2))) void wii_diag_sync(const char *fmt, ...)
{
    char path[64];
    va_list ap;

    if (!wii_diag_fp) {
        snprintf(path, sizeof(path), "%s/diag.txt", wii_dev_root);
        wii_diag_fp = fopen(path, "a");
        if (!wii_diag_fp)
            return;
    }
    va_start(ap, fmt);
    vfprintf(wii_diag_fp, fmt, ap);
    va_end(ap);
    fflush(wii_diag_fp);
    fsync(fileno(wii_diag_fp));
}
#else
static inline __attribute__((format(printf, 1, 2))) void wii_diag_sync(const char *fmt, ...) { (void)fmt; }
#endif

#endif
