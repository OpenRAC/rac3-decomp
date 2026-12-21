#ifndef STRUCTS_MP_MPEG_MACROBLOCK_H
#define STRUCTS_MP_MPEG_MACROBLOCK_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/mpeg/macroblock.c. */

typedef struct {
    u8 pad0[0x12C];
    s32 decodeError;           /* 0x12C */
    u8 pad130[0x828 - 0x130];
    s32 lookaheadStale;           /* 0x828 */
    s32 commandClass;           /* 0x82C */
    u8 pad830[0x848 - 0x830];
    s32 lookahead;           /* 0x848 */
    s32 validBits;           /* 0x84C */
    u8 pad850[0x858 - 0x850];
    s32 mpeg2;           /* 0x858 */
} MpegDecoder_132428;

#endif
