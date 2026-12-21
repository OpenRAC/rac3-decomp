#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void mpeg_format_error(void *s, char *fmt, int x);
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_reset_ipu */
#include "cpu.h"
extern s32 func_0012CD60(void);
extern void func_0012CDB0_00142960(void);
typedef struct {
    u8 pad0[0x1C0];
    s32 resetPrediction;
    u8 pad1C4[0x828 - 0x1C4];
    s32 needBits;
} MpegResetState;

/* mpeg_reset_ipu: Discard decoder lookahead, stop both IPU channels and the scratchpad input
 * channel, and reset the IPU. */
void mpeg_reset_ipu(MpegResetState *decoder)
{
    extern void ipu_sync();
    s32 restoreInterrupts;

    decoder->needBits = 1;
    decoder->resetPrediction = 0;
    restoreInterrupts = func_0012CD60();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 = 0;
    *(volatile u32 *)0x1000B400 = 0;
    *(volatile u32 *)0x1000D400 = 0;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (restoreInterrupts) {
        func_0012CDB0_00142960();
    }
    *(volatile u32 *)0x1000B020 = 0;
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000D420 = 0;
    *(volatile u32 *)0x10002010 = 0x40000000;
    ipu_sync(0, 0);
}
/* localdecomp:end mpeg_reset_ipu */

/* localdecomp:start mpeg_decode_next */
typedef struct {
    s32 ended;
    u8 pad4[0xA8 - 4];
    s32 iLimit;
    s32 pLimit;
    s32 bLimit;
    s32 iCount;
    s32 pCount;
    s32 bCount;
    u8 padC0[0xE8 - 0xC0];
    s32 firstStructure;
    u32 output;
    u8 padF0[0x184 - 0xF0];
    s32 pictureStructure;
    u8 pad188[0x834 - 0x188];
    s32 outputReady;
    u8 pad838[0x858 - 0x838];
    s32 mpeg2;
    u8 pad85C[0x878 - 0x85C];
    s32 aborted;
} MpegDecodeState;
typedef struct {
    u8 pad0[0x40];
    MpegDecodeState *decoder;
} MpegHandle;
extern char mpeg_output_alignment_format[];
extern char mpeg_abort_before_decode_message[];
extern char mpeg_abort_after_decode_message[];

/* mpeg_decode_next: Decode from handle until output is ready or the sequence ends. Return 1 in
 * either case or -1 on input or alignment error. */
s32 mpeg_decode_next(MpegHandle *handle)
{
    extern s32 mpeg_next_picture_header();
    extern s32 mpeg_process_picture();
    extern s32 mpeg_flush_picture();
    MpegDecodeState *decoder;
    s32 decodeResult;
    s32 pictureType;

    decodeResult = 0;
    pictureType = 1;
    decoder = handle->decoder;
    decoder->ended = 0;
    if (decoder->output & 0x3F) {
        mpeg_format_error(decoder, mpeg_output_alignment_format, decoder->output);
        return -1;
    }
    if (decoder->aborted) {
        func_00128BF0_00142A28(mpeg_abort_before_decode_message);
        return -1;
    }
    decoder->outputReady = 0;
    do {
        if (decodeResult != -1) {
            do {
                pictureType = mpeg_next_picture_header(decoder);
                if (pictureType < 0) {
                    return -1;
                }
                if (pictureType == 0) {
                    break;
                }
                if (decoder->pictureStructure == decoder->firstStructure) {
                    break;
                }
            } while (decoder->mpeg2 != 0);
        }
        switch (pictureType) {
        case 0:
            mpeg_flush_picture(handle);
            decoder->ended = 1;
            break;
        /* An I picture starts a new run of picture counts for the skip limits. */
        case 1:
            decoder->bCount = 0;
            decoder->pCount = 0;
            decoder->iCount = 0;
            decodeResult = mpeg_process_picture(handle, 0, decoder->iLimit);
            decoder->iCount++;
            break;
        case 2:
            decodeResult = mpeg_process_picture(handle, decoder->pCount, decoder->pLimit);
            decoder->pCount++;
            break;
        case 3:
        case 4:
            decodeResult = mpeg_process_picture(handle, decoder->bCount, decoder->bLimit);
            decoder->bCount++;
            break;
        }
        if (decoder->aborted) {
            func_00128BF0_00142A28(mpeg_abort_after_decode_message);
            return -1;
        }
        if (decoder->outputReady) {
            return 1;
        }
    } while (decoder->ended == 0);
    return 1;
}
/* localdecomp:end mpeg_decode_next */

/* localdecomp:start mpeg_prepare_picture */
#include "cpu.h"
typedef struct MpegPicture {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ long pts;
    /* 0x20 */ long dts;
    /* 0x28 */ s32 state;
    /* 0x2C */ s32 codingType;
    /* 0x30 */ s32 structure;
    /* 0x34 */ s32 progressive;
    /* 0x38 */ s32 progressiveFrame;
    /* 0x3C */ s32 topFirst;
    /* 0x40 */ s32 repeatFirst;
    /* 0x44 */ s32 displayX0;
    /* 0x48 */ s32 displayX1;
    /* 0x4C */ s32 displayX2;
    /* 0x50 */ s32 displayY0;
    /* 0x54 */ s32 displayY1;
    /* 0x58 */ s32 displayY2;
    /* 0x5C */ s32 width;
    /* 0x60 */ s32 height;
} MpegPicture;

typedef struct MpegReferences {
    /* 0x000 */ u8 pad0[0xB4];
    /* 0x0B4 */ s32 iCount;
    /* 0x0B8 */ s32 pCount;
    /* 0x0BC */ u8 pad1[0xFC - 0xBC];
    /* 0x0FC */ s32 resetReferences;
    /* 0x100 */ u8 pad2[0x14C - 0x100];
    /* 0x14C */ s32 progressiveSequence;
    /* 0x150 */ u8 pad3[0x158 - 0x150];
    /* 0x158 */ s32 displayWidth;
    /* 0x15C */ s32 displayHeight;
    /* 0x160 */ s32 pictureType;
    /* 0x164 */ u8 pad4[0x184 - 0x164];
    /* 0x184 */ s32 pictureStructure;
    /* 0x188 */ s32 topFieldFirst;
    /* 0x18C */ u8 pad5[0x194 - 0x18C];
    /* 0x194 */ s32 repeatFirstField;
    /* 0x198 */ s32 frameProgressive;
    /* 0x19C */ s32 offsetX0;
    /* 0x1A0 */ s32 offsetX1;
    /* 0x1A4 */ s32 offsetX2;
    /* 0x1A8 */ s32 offsetY0;
    /* 0x1AC */ s32 offsetY1;
    /* 0x1B0 */ s32 offsetY2;
    /* 0x1B4 */ s32 closedGroup;
    /* 0x1B8 */ s32 brokenLink;
    /* 0x1BC */ u8 pad6[0x1C8 - 0x1BC];
    /* 0x1C8 */ MpegPicture *pastFrame;
    /* 0x1CC */ MpegPicture *futureFrame;
    /* 0x1D0 */ MpegPicture *currentFrame;
    /* 0x1D4 */ MpegPicture *bFrame;
    /* 0x1D8 */ MpegPicture *pastTop;
    /* 0x1DC */ MpegPicture *futureTop;
    /* 0x1E0 */ MpegPicture *currentTop;
    /* 0x1E4 */ MpegPicture *bTop;
    /* 0x1E8 */ MpegPicture *pastBottom;
    /* 0x1EC */ MpegPicture *futureBottom;
    /* 0x1F0 */ MpegPicture *currentBottom;
    /* 0x1F4 */ MpegPicture *bBottom;
    /* 0x1F8 */ u8 pad7[0x838 - 0x1F8];
    /* 0x838 */ long inputPts;
    /* 0x840 */ long inputDts;
} MpegReferences;

/* mpeg_prepare_picture: Choose the decoder's destination picture and copy timestamps and
 * display information. Return whether the required references are ready. Only rotate buffers
 * before the first field. */
s32 mpeg_prepare_picture(MpegReferences *decoder, s32 secondField) {
    MpegPicture *picture;
    s32 canDecode;
    s32 requiredReferences;
    MpegPicture *swap;
    MpegPicture *otherField;
    s32 structure;
    s32 codingType;

    picture = 0;
    canDecode = 0;
    structure = decoder->pictureStructure;
    codingType = decoder->pictureType;
    requiredReferences = (structure == 3) ? 2 : 4;
    /* B pictures have their own destination and leave both references in place. */
    if (codingType == 3) {
        decoder->currentFrame = decoder->bFrame;
        decoder->currentTop = decoder->bTop;
        decoder->currentBottom = decoder->bBottom;
        if (decoder->iCount + decoder->pCount >= requiredReferences) {
            decoder->resetReferences = 0;
            decoder->brokenLink = 0;
            decoder->closedGroup = 0;
        }
        if ((decoder->resetReferences != 0 || decoder->brokenLink != 0) && decoder->closedGroup == 0) {
            MpegPicture *frame = decoder->pastFrame;
            MpegPicture *top = decoder->pastTop;
            MpegPicture *bottom;
            frame->state = 0;
            bottom = decoder->pastBottom;
            top->state = 0;
            bottom->state = 0;
            structure = decoder->pictureStructure;
        }
        decoder->resetReferences = 0;
        decoder->brokenLink = 0;
        if (structure == 3) {
            if (decoder->pastFrame->state == 1 || decoder->closedGroup != 0) {
                if (decoder->futureFrame->state == 1) {
                    canDecode = 1;
                }
            }
        } else {
            if ((decoder->pastTop->state == 1 && decoder->pastBottom->state == 1) || decoder->closedGroup != 0) {
                if (decoder->futureTop->state == 1) {
                    if (decoder->futureBottom->state == 1) {
                        canDecode = 1;
                    }
                }
            }
        }
    } else {
        if (secondField == 0) {
            swap = decoder->pastFrame;
            decoder->pastFrame = decoder->futureFrame;
            decoder->futureFrame = swap;
            swap = decoder->pastTop;
            decoder->pastTop = decoder->futureTop;
            decoder->futureTop = swap;
            swap = decoder->pastBottom;
            decoder->pastBottom = decoder->futureBottom;
            decoder->futureBottom = swap;
        }
        decoder->currentFrame = decoder->futureFrame;
        decoder->currentTop = decoder->futureTop;
        decoder->currentBottom = decoder->futureBottom;
        if (structure == 3) {
            if (codingType != 2 || decoder->pastFrame->state == 1) {
                canDecode = 1;
            }
        } else {
            otherField = (structure == 1) ? decoder->currentBottom : decoder->currentTop;
            if (codingType != 2 || (secondField != 0 && otherField->state == 1) ||
                (decoder->pastTop->state == 1 && decoder->pastBottom->state == 1)) {
                canDecode = 1;
            }
        }
    }
    switch (structure) {
    case 3:
        picture = decoder->currentFrame;
        break;
    case 1:
        picture = decoder->currentTop;
        break;
    case 2:
        picture = decoder->currentBottom;
        break;
    }
    picture->state = 0;
    {
        long pts = decoder->inputPts;
        s32 pictureType = decoder->pictureType;
        picture->pts = pts;
        picture->codingType = pictureType;
    }
    {
        long dts = decoder->inputDts;
        s32 pictureStructure = decoder->pictureStructure;
        picture->dts = dts;
        picture->structure = pictureStructure;
    }
    picture->progressive = decoder->progressiveSequence;
    picture->progressiveFrame = decoder->frameProgressive;
    picture->topFirst = decoder->topFieldFirst;
    picture->repeatFirst = decoder->repeatFirstField;
    picture->displayX0 = decoder->offsetX0;
    picture->displayX1 = decoder->offsetX1;
    picture->displayX2 = decoder->offsetX2;
    picture->displayY0 = decoder->offsetY0;
    picture->displayY1 = decoder->offsetY1;
    picture->displayY2 = decoder->offsetY2;
    picture->width = decoder->displayWidth;
    picture->height = decoder->displayHeight;
    return canDecode;
}
/* localdecomp:end mpeg_prepare_picture */

/* localdecomp:start mpeg_decode_frame */

typedef struct MpegFrameState {
    u8 pad0[4];
    s32 pendingCount;
    s32 outputState;
    u8 padC[0x18 - 0xC];
    s32 (*onInput)(void *, s32 *, s32);
    s32 pad1C;
    s32 gp;
    u8 pad24[0xC0 - 0x24];
    s32 firstOutput;
    u8 padC4[0x128 - 0xC4];
    s32 pictureIndex;
    s32 pad12C;
    s32 secondField;
    u8 pad134[0x184 - 0x134];
    s32 fieldStructure;
    u8 pad188[0x878 - 0x188];
    s32 aborted;
} MpegFrameState;
typedef struct MpegFrameHandle {
    u8 pad0[8];
    s32 frameIndex;
    u8 padC[0x40 - 0xC];
    MpegFrameState *ctx;
} MpegFrameHandle;

/* mpeg_decode_frame: Decode a frame on handle below limit or for unlimited mode (-1). At the
 * limit, request input instead. Return the preparation or decode result, zero on abort. */
s32 mpeg_decode_frame(MpegFrameHandle *handle, s32 index, s32 limit) {
    extern s32 mpeg_decode_picture_data(void *);
    extern void mpeg_output_in_display_order(void *, s32, s32);
    MpegFrameState *ctx = handle->ctx;
    s32 skipped = 0;
    s32 result;
    s32 event[8];

    if (limit == -1 || index < limit) {
        if (ctx->outputState == 0) {
            handle->frameIndex = 0;
            ctx->outputState = 1;
        }
        {
            s32 decoded;
            s32 selection = mpeg_prepare_picture((MpegReferences *)ctx, 0);
            decoded = 0;
            if (selection != 0) {
                decoded = mpeg_decode_picture_data(ctx) != 0;
            }
            result = decoded;
        }
    } else {
        result = mpeg_prepare_picture((MpegReferences *)ctx, 0);
        event[0] = 1;
        if (handle != 0) {
            MpegFrameState *selection = handle->ctx;
            if (selection != 0) {
                s32 (*fn)(void *, s32 *, s32) = selection->onInput;
                if (fn != 0) {
                    s32 savedGp;
                    s32 callbackGp;
                    s32 callbackResult;
                    savedGp = (s32)CpuSwapGp((void *)selection->gp);
                    callbackResult = fn(handle, event, *(s32 *)((u8 *)selection + event[0] * 12 + 0x10));
                    callbackGp = (s32)CpuSwapGp((void *)savedGp);
                }
            }
        }
        skipped = 1;
    }
    if (ctx->aborted != 0) {
        return 0;
    }
    mpeg_output_in_display_order(ctx, ctx->pictureIndex, ctx->pendingCount);
    if (ctx->fieldStructure != 3 && skipped == 0) {
        ctx->secondField = ctx->secondField == 0;
    }
    handle->frameIndex = ctx->pictureIndex - ctx->firstOutput;
    if (ctx->secondField == 0) {
        ctx->pictureIndex += 1;
        ctx->pendingCount += 1;
    }
    return result;
}
/* localdecomp:end mpeg_decode_frame */

/* localdecomp:start mpeg_decode_fields */
typedef struct MpegFieldState {
    s32 ended;
    s32 pendingCount;
    s32 outputState;
    u8 padC[0x18 - 0xC];
    s32 (*onInput)(void *, s32 *, s32);
    s32 pad1C;
    s32 gp;
    u8 pad24[0xC0 - 0x24];
    s32 firstOutput;
    u8 padC4[0xE8 - 0xC4];
    s32 firstStructure;
    u8 padEC[0x128 - 0xEC];
    s32 pictureIndex;
    s32 pad12C;
    s32 secondField;
    u8 pad134[0x184 - 0x134];
    s32 fieldStructure;
    u8 pad188[0x878 - 0x188];
    s32 aborted;
} MpegFieldState;
typedef struct MpegFieldHandle {
    u8 pad0[8];
    s32 frameIndex;
    u8 padC[0x40 - 0xC];
    MpegFieldState *ctx;
} MpegFieldHandle;

/* mpeg_decode_fields: Process a pair of fields on handle if index is below limit or limit is
 * -1. Return -1 for unexpected parity, 1 for a decoded pair or 0 otherwise. */
s32 mpeg_decode_fields(MpegFieldHandle *handle, s32 index, s32 limit) {
    extern s32 mpeg_decode_picture_data(void *);
    extern s32 mpeg_next_picture_header(MpegFieldState *);
    extern s32 mpeg_flush_picture(MpegFieldHandle *);
    extern void mpeg_output_in_display_order(void *, s32, s32);
    MpegFieldState *ctx = handle->ctx;
    s32 decode = 0;
    s32 result;
    s32 expectedField;
    s32 event[8];

    ctx->secondField = 0;
    if (limit == -1 || index < limit) {
        decode = 1;
    }
    if (ctx->outputState == 0) {
        handle->frameIndex = 0;
        ctx->outputState = 1;
    }
    if (mpeg_prepare_picture((MpegReferences *)ctx, 0) != 0 && decode != 0) {
        mpeg_decode_picture_data(ctx);
    }
    if (ctx->aborted != 0) {
        return 0;
    }
    ctx->secondField = 1;
    if (mpeg_next_picture_header(ctx) == 0) {
        mpeg_flush_picture(handle);
        ctx->ended = 1;
        return 0;
    }
    expectedField = (ctx->firstStructure ^ 1) != 0 ? 1 : 2;
    if (ctx->fieldStructure != expectedField) {
        return -1;
    }
    {
        s32 selection = 0;
        if (mpeg_prepare_picture((MpegReferences *)ctx, 1) != 0) {
            selection = 1;
        }
        result = 0;
        if (selection != 0 && decode != 0) {
            if (mpeg_decode_picture_data(ctx) != 0) {
                result = 1;
            }
        }
    }
    if (ctx->aborted != 0) {
        return 0;
    }
    mpeg_output_in_display_order(ctx, ctx->pictureIndex, ctx->pendingCount);
    ctx->secondField = 0;
    handle->frameIndex = ctx->pictureIndex - ctx->firstOutput;
    ctx->pictureIndex += 1;
    ctx->pendingCount += 1;
    if (decode == 0) {
        event[0] = 1;
        if (handle != 0) {
            MpegFieldState *selection = handle->ctx;
            if (selection != 0) {
                s32 (*fn)(void *, s32 *, s32) = selection->onInput;
                if (fn != 0) {
                    s32 savedGp;
                    s32 callbackGp;
                    s32 callbackResult;
                    savedGp = (s32)CpuSwapGp((void *)selection->gp);
                    callbackResult = fn(handle, event, *(s32 *)((u8 *)selection + event[0] * 12 + 0x10));
                    callbackGp = (s32)CpuSwapGp((void *)savedGp);
                }
            }
        }
    }
    return result;
}
/* localdecomp:end mpeg_decode_fields */

/* localdecomp:start mpeg_initialize_ipu */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern void ipu_load_default_tables(void);
/* mpeg_initialize_ipu: Stop both IPU DMA channels and load the default tables before playback.
 * Return 1. */
s32 mpeg_initialize_ipu(void) {
    s32 restoreInterrupts = func_0012CD60();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 &= 0xFFFFFEFF;
    *(volatile u32 *)0x1000B400 &= 0xFFFFFEFF;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (restoreInterrupts) {
        func_0012CDB0();
    }
    *(volatile u32 *)0x1000B020 = 0;
    *(volatile u32 *)0x1000B420 = 0;
    ipu_load_default_tables();
    return 1;
}
/* localdecomp:end mpeg_initialize_ipu */

/* localdecomp:start func_00143280 */
/* mpeg_finish_stub: Acknowledge the movie player's cleanup call. Always return 1. */
s32 func_00143280(void) {
    return 1;
}
/* localdecomp:end func_00143280 */

LINKER_REMNANT("asm/mp_core/remnants", func_00143288);
