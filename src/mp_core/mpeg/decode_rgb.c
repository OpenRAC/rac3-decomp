#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_decode_rgb */
typedef struct {
    /* 0x00 */ u8 pad[0xC4];
    /* 0xC4 */ s32 convert;
    /* 0xC8 */ u8 pad2[0x24];
    /* 0xEC */ s32 destination;
    /* 0xF0 */ s32 width;
    /* 0xF4 */ s32 height;
    /* 0xF8 */ s32 capacity;
} MpegOutput;
typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ MpegOutput *decoder;
} MpegHandle;
extern s32 mpeg_decode_next(MpegHandle *);
/*
 * Select the uncached destination and capacity in macroblocks, enable color conversion and decode
 * the next picture on handle.
 */
void mpeg_decode_rgb(MpegHandle *handle, u32 destination, s32 macroblocks) {
    MpegOutput *decoder = handle->decoder;
    decoder->convert = 1;
    decoder->destination = (destination & 0x0FFFFFFF) | 0x20000000;
    decoder->capacity = macroblocks;
    decoder->height = 0;
    decoder->width = 0;
    mpeg_decode_next(handle);
}
/* localdecomp:end mpeg_decode_rgb */

LINKER_REMNANT("asm/mp_core/remnants", func_001432D8);
