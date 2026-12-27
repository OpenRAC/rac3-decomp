#ifndef STRUCTS_MP_MPEG_TYPES_H
#define STRUCTS_MP_MPEG_TYPES_H

/* Types that several mp mpeg files use. */

#include "common.h"

typedef struct {
    /* 0x000 */ u8 pad0[0x12C];
    /* 0x12C */ s32 codeError;
    /* 0x130 */ u8 pad130[0x828 - 0x130];
    /* 0x828 */ s32 needBits;
    /* 0x82C */ s32 pendingCommand;
    /* 0x830 */ u8 pad830[0x848 - 0x830];
    /* 0x848 */ s32 lookahead;
    /* 0x84C */ s32 validBits;
    /* 0x850 */ u8 pad850[0x858 - 0x850];
    /* 0x858 */ s32 mpeg2;
} MpegBitReader;

typedef struct {
    /* 0x000 */ u8 pad0[0x82C];
    /* 0x82C */ int commandClass;
    /* 0x830 */ u8 pad830[0x868 - 0x830];
    /* 0x868 */ int handle;
    /* 0x86C */ u8 pad86C[0x878 - 0x86C];
    /* 0x878 */ int aborted;
} MpegWait;

typedef struct {
    /* 0x000 */ u8 pad0[0x828];
    /* 0x828 */ s32 needBits;
    /* 0x82C */ u32 commandClass;
    /* 0x830 */ u8 pad830[0x850 - 0x830];
    /* 0x850 */ u32 loadIntra;
    /* 0x854 */ u32 loadNonIntra;
} ReadGroupHeaderMpegQuantizers;

#endif
