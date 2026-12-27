#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 mpeg_clear_references();
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_process_picture */
typedef struct {
    /* 0x000 */ u8 pad[0x184];
    /* 0x184 */ s32 pictureStructure;
} MpegPictureMode;
typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ MpegPictureMode *decoder;
} MpegHandle;
extern s32 mpeg_decode_frame(MpegHandle *, s32, s32);
extern s32 mpeg_decode_fields(MpegHandle *, s32, s32);
/*
 * Select frame or paired field decoding on handle. Pass the picture index and skip limit through.
 */
void mpeg_process_picture(MpegHandle *handle, s32 index, s32 limit) {
    if (handle->decoder->pictureStructure != 3) {
        mpeg_decode_fields(handle, index, limit);
    } else {
        mpeg_decode_frame(handle, index, limit);
    }
}
/* localdecomp:end mpeg_process_picture */

/* localdecomp:start mpeg_clear_references */
typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ s32 valid;
} MpegReference;
typedef struct {
    /* 0x000 */ u8 pad[0x1C8];
    /* 0x1C8 */ MpegReference *pastFrame;
    /* 0x1CC */ MpegReference *futureFrame;
    /* 0x1D0 */ u8 p1[8];
    /* 0x1D8 */ MpegReference *pastTop;
    /* 0x1DC */ MpegReference *futureTop;
    /* 0x1E0 */ u8 p2[8];
    /* 0x1E8 */ MpegReference *pastBottom;
    /* 0x1EC */ MpegReference *futureBottom;
} MpegReferences;
typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ MpegReferences *decoder;
} MpegReferenceHandle;
/* Invalidate the frame and field references present on handle. Return 1. */
s32 mpeg_clear_references(MpegReferenceHandle *handle) {
    MpegReferences *decoder = handle->decoder;
    if (decoder->pastFrame != 0) decoder->pastFrame->valid = 0;
    if (decoder->pastTop != 0) decoder->pastTop->valid = 0;
    if (decoder->pastBottom != 0) decoder->pastBottom->valid = 0;
    if (decoder->futureFrame != 0) decoder->futureFrame->valid = 0;
    if (decoder->futureTop != 0) decoder->futureTop->valid = 0;
    if (decoder->futureBottom != 0) decoder->futureBottom->valid = 0;
    return 1;
}
/* localdecomp:end mpeg_clear_references */

LINKER_REMNANT("asm/mp_core/remnants", func_00143560);
