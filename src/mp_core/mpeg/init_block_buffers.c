#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_init_block_buffers */
typedef struct {
    u8 pad0[0x5A0];
    u32 firstReference;
    u32 firstResidual;
    u8 pad5A8[0x6E0 - 0x5A8];
    u32 secondReference;
    u32 secondResidual;
    u8 pad6E8[0x820 - 0x6E8];
    u32 active;
    u8 pad824[0x830 - 0x824];
    u32 prediction;
    u8 pad834[0x87C - 0x834];
    s32 bufferMode;
} MpegBlockBuffers;
extern char mpeg_buffer_mode_error[];
extern s32 mpeg_report_error();

/* mpeg_init_block_buffers: Set up alternating decoder blocks and prediction storage in
 * scratchpad or uncached memory according to buffer mode. */
void mpeg_init_block_buffers(MpegBlockBuffers *decoder)
{
    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xFF7FFFFF) | 0x800000;
    if (decoder->bufferMode == 0) {
        u32 referenceBase = 0x70000000;
        u32 predictionBase = 0x70003600;
        decoder->prediction = predictionBase;
        decoder->firstReference = referenceBase;
        decoder->firstResidual = 0x70001800;
        decoder->secondReference = 0x70001B00;
        decoder->secondResidual = 0x70003300;
        decoder->active = 0;
    } else if (decoder->bufferMode == 1) {
        decoder->prediction = (u32)decoder + 0xE80;
        decoder->firstResidual = (((u32)decoder + 0x880) & 0xFFFFFFF) | 0x30000000;
        decoder->secondResidual = (((u32)decoder + 0xB80) & 0xFFFFFFF) | 0x30000000;
        decoder->firstReference = 0;
        decoder->secondReference = 0;
        decoder->active = 0;
    } else {
        mpeg_report_error(decoder, mpeg_buffer_mode_error);
    }
}
/* localdecomp:end mpeg_init_block_buffers */

/* localdecomp:start mpeg_create_decoder */
typedef struct {
    u8 pad0[0x68];
} MpegFrame;

typedef struct {
    MpegFrame *past;
    MpegFrame *future;
    s32 pad;
    MpegFrame *bidirectional;
} MpegFrameSet;

typedef struct {
    u8 pad0[0xC];
    s32 onError;
    u8 pad10[0x18 - 0x10];
    s32 firstDts;
    u8 pad1C[0x24 - 0x1C];
    s32 (*onStopDma)();
    u8 pad28[0x30 - 0x28];
    s32 (*secondDts)();
    u8 pad34[0x3C - 0x34];
    s32 onConvert;
    u8 pad40[0x48 - 0x40];
    s32 onTime;
    u8 pad4C[0x54 - 0x4C];
    s32 onExtra;
    u8 pad58[0x60 - 0x58];
    s32 stagingBuffer;
    s32 stagedBytes;
    u8 pad68[0x8C - 0x68];
    s32 inferTime;
    long frameDuration;
    s32 lastPts;
    s32 roundingCount;
    long durationFields;
    s32 iLimit;
    s32 pLimit;
    s32 bLimit;
    u8 padB4[0xC0 - 0xB4];
    s32 firstOutput;
    s32 convert;
    s32 displayInfo[14];
    long pendingPts;
    s32 timestampState;
    s32 firstBuffer;
    s32 secondBuffer;
    s32 thirdBuffer;
    s32 arena[4];
    u8 pad128[0x1C8 - 0x128];
    MpegFrameSet sets[3];
    MpegFrame frames[9];
    u8 pad5A0[0x85C - 0x5A0];
    s32 groupBase;
    s32 lastPicture;
    s32 newGroup;
    void *handle;
} MpegDecoder;

typedef struct {
    s32 width;
    s32 height;
    s32 frameIndex;
    u8 padC[0x10 - 0xC];
    long firstPts;
    long firstDts;
    long firstFlags;
    long secondPts;
    long secondDts;
    long secondFlags;
    MpegDecoder *decoder;
} MpegHandle;

extern char mpeg_small_workspace_error[];
extern char mpeg_tag_alignment_format[];
extern char mpeg_idct_alignment_format[];
extern s32 func_0011D534(s32, s32, s32);
extern s32 mpeg_report_error();
extern void mpeg_format_error_00142728(void *, char *, ...);
extern void mpeg_init_arena();
extern u32 mpeg_alloc_aligned();
extern void mpeg_init_block_buffers();
extern s32 mpeg_reset_decoder();
extern s32 mpeg_clear_references();
extern void mpeg_mark_arena();
extern s32 mpeg_suspend_callback();
extern s32 mpeg_resume_callback();

/* mpeg_create_decoder: Initialize handle in the supplied work area of size bytes. Reserve
 * decoder storage, set DMA callbacks and link frame and field buffers. Return zero on size or
 * alignment failure, one on success. */
s32 mpeg_create_decoder(MpegHandle *handle, u8 *work, s32 size)
{
    MpegDecoder *decoder;
    s32 offset;
    s32 remaining;
    u32 misalignment;

    func_0011D534((s32)work, 0, size);
    decoder = (MpegDecoder *)((((u32)work + 3) >> 2) << 2);
    offset = (u8 *)decoder - work;
    remaining = size - offset;
    /* The remaining bytes after the decoder form the frame arena. */
    if (remaining < 0x19A0) {
        mpeg_report_error(decoder, mpeg_small_workspace_error);
        return 0;
    }
    handle->decoder = decoder;
    mpeg_init_arena(decoder->arena, (u8 *)decoder + 0x19A0, remaining - 0x19A0);
    handle->width = 0;
    handle->height = 0;
    handle->frameIndex = 0;
    handle->firstPts = -1;
    handle->firstDts = -1;
    handle->firstFlags = 0;
    handle->secondPts = -1;
    handle->secondDts = -1;
    handle->secondFlags = 0;
    decoder->displayInfo[0] = 0;
    decoder->displayInfo[1] = 0;
    decoder->displayInfo[2] = 0;
    decoder->displayInfo[3] = 0;
    decoder->displayInfo[4] = 0;
    decoder->displayInfo[5] = 0;
    decoder->displayInfo[6] = 0;
    decoder->displayInfo[7] = 0;
    decoder->displayInfo[8] = 0;
    decoder->displayInfo[9] = 0;
    decoder->displayInfo[10] = 0;
    decoder->displayInfo[11] = 0;
    decoder->displayInfo[12] = 0;
    decoder->displayInfo[13] = 0;
    decoder->timestampState = 0;
    decoder->onError = 0;
    decoder->firstDts = 0;
    decoder->onConvert = 0;
    decoder->onTime = 0;
    decoder->onExtra = 0;
    decoder->pendingPts = -1;
    decoder->onStopDma = mpeg_suspend_callback;
    decoder->secondDts = mpeg_resume_callback;
    decoder->stagingBuffer = mpeg_alloc_aligned(decoder, decoder->arena, 0x800, 8);
    decoder->stagedBytes = 0;
    decoder->firstBuffer = 0;
    decoder->secondBuffer = 0;
    decoder->thirdBuffer = 0;
    decoder->inferTime = 0;
    decoder->frameDuration = 0;
    decoder->lastPts = -1;
    decoder->durationFields = 0;
    decoder->roundingCount = 0;
    decoder->firstOutput = 0;
    decoder->iLimit = -1;
    decoder->pLimit = -1;
    decoder->bLimit = -1;
    decoder->handle = handle;
    decoder->convert = 1;
    mpeg_init_block_buffers(decoder);
    mpeg_reset_decoder(handle);
    mpeg_clear_references(handle);
    decoder->sets[0].past = &decoder->frames[0];
    decoder->sets[0].future = &decoder->frames[1];
    decoder->sets[0].bidirectional = &decoder->frames[2];
    decoder->sets[1].past = &decoder->frames[3];
    decoder->sets[1].future = &decoder->frames[4];
    decoder->sets[1].bidirectional = &decoder->frames[5];
    decoder->sets[2].past = &decoder->frames[6];
    decoder->sets[2].future = &decoder->frames[7];
    decoder->sets[2].bidirectional = &decoder->frames[8];
    mpeg_mark_arena(decoder->arena);
    decoder->lastPicture = -1;
    decoder->groupBase = 0;
    decoder->newGroup = 0;
    /* Both _bstag and _idct must start on 64-byte boundaries within decoder. */
    misalignment = ((u32)decoder + 0x40) & 0x3F;
    if (misalignment) {
        mpeg_format_error_00142728(decoder, mpeg_tag_alignment_format, misalignment);
        return 0;
    }
    misalignment = ((u32)decoder + 0x80) & 0x3F;
    if (misalignment) {
        mpeg_format_error_00142728(decoder, mpeg_idct_alignment_format, misalignment);
        return 0;
    }
    return 1;
}
/* localdecomp:end mpeg_create_decoder */
