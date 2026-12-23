#include "common.h"
#include "cpu.h"
#include "structs/mp_mpeg_macroblock.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_dual_prime_vectors */
typedef struct {
    u8 pad0[0x184];
    int pictureStructure;
    int topFieldFirst;
} MpegDualPrimeDecoder;

/* mpeg_dual_prime_vectors: Combine the motion vector and coded delta to produce
 * opposite-field predictions. Write two XY pairs for a frame or one for a field, using the
 * decoder field order. */
void mpeg_dual_prime_vectors(MpegDualPrimeDecoder *decoder, int *derived, int *delta, int motionX, int motionY)
{
    if (decoder->pictureStructure == 3) {
        /* Field order selects which vector uses the longer three-half interval. */
        if (decoder->topFieldFirst) {
            derived[0] = ((motionX + (motionX > 0)) >> 1) + delta[0];
            derived[1] = ((motionY + (motionY > 0)) >> 1) + delta[1] - 1;
            derived[2] = ((3 * motionX + (motionX > 0)) >> 1) + delta[0];
            derived[3] = ((3 * motionY + (motionY > 0)) >> 1) + delta[1] + 1;
        } else {
            derived[0] = ((3 * motionX + (motionX > 0)) >> 1) + delta[0];
            derived[1] = ((3 * motionY + (motionY > 0)) >> 1) + delta[1] - 1;
            derived[2] = ((motionX + (motionX > 0)) >> 1) + delta[0];
            derived[3] = ((motionY + (motionY > 0)) >> 1) + delta[1] + 1;
        }
    } else {
        derived[0] = ((motionX + (motionX > 0)) >> 1) + delta[0];
        derived[1] = ((motionY + (motionY > 0)) >> 1) + delta[1];
        if (decoder->pictureStructure == 1) {
            derived[1]--;
        } else {
            derived[1]++;
        }
    }
}
/* localdecomp:end mpeg_dual_prime_vectors */

/* localdecomp:start mpeg_form_predictions */
typedef struct {
    u8 pad0[0x12C];
    s32 predictionCount;              /* 0x12C: motion requests queued */
    u8 pad130[0x140 - 0x130];
} MpegBlock_130398;

typedef struct {
    u8 pad0[0x130];
    s32 secondField;
    u8 pad134[0x160 - 0x134];
    s32 pictureType;
    u8 pad164[0x184 - 0x164];
    s32 pictureStructure;
    u8 pad188[0x1C8 - 0x188];
    s32 forwardFrame;
    s32 backwardFrame;
    u8 pad1D0[0x1D8 - 0x1D0];
    s32 forwardTop;
    s32 backwardTop;
    u8 pad1E0[0x1E8 - 0x1E0];
    s32 forwardBottom;
    s32 backwardBottom;
    u8 pad1F0[0x5A0 - 0x1F0];
    MpegBlock_130398 blocks[2];  /* 0x5A0, 0x140 each */
    s32 activeBlock;
} MpegPredictionDecoder;

/* libmpeg form_predictions (MSSG recon.c shape); 2.9-ee-991111 */
/* mpeg_form_predictions: Queue motion predictions for the block at the given pixel
 * coordinates. Use the flags, motion type, vectors, field selections and dual-prime delta to
 * choose reference pictures. */
void mpeg_form_predictions(MpegPredictionDecoder *decoder, s32 blockX, s32 blockY, s32 flags, s32 motionType, s32 *vectors, s32 *fieldSelect, s32 *delta) {
    extern void mpeg_queue_prediction();
    extern void mpeg_dual_prime_vectors();
    extern void mpeg_format_error(void *s, char *fmt, int x);
    extern char mp_mpeg_frame_motion_message[];
    extern char mp_mpeg_field_motion_message[];
    extern char mp_mpeg_backward_motion_message[];
    s32 haveForward;
    s32 derived[4];
    s32 references[2][2];
    s32 currentField;
    s32 fieldMode;     /* 1: field flag of the frame-picture field calls; field pictures: which reference frame */

    haveForward = 0;
    fieldMode = 1;
    decoder->blocks[decoder->activeBlock].predictionCount = 0;
    /* A P picture still needs forward prediction when there is no explicit motion vector. */
    if ((flags & 8) || decoder->pictureType == 2) {
        if (decoder->pictureStructure == 3) {
            if (motionType == 2 || !(flags & 8)) {
                mpeg_queue_prediction(decoder, decoder->forwardFrame, 0, 0, 0, 0x10, blockX, blockY, vectors[0], vectors[1], 0, 0);
            } else if (motionType == 1) {
                mpeg_queue_prediction(decoder, decoder->forwardFrame, fieldSelect[0], 0, 0, 8, blockX, blockY, vectors[0], vectors[1] >> 1, 1, 0);
                mpeg_queue_prediction(decoder, decoder->forwardFrame, fieldSelect[2], 1, 0, 8, blockX, blockY, vectors[4], vectors[5] >> 1, 1, 0);
            } else if (motionType == 3) {
                mpeg_dual_prime_vectors(decoder, derived, delta, vectors[0], vectors[1] >> 1);
                mpeg_queue_prediction(decoder, decoder->forwardFrame, 0, 0, 0, 8, blockX, blockY, vectors[0], vectors[1] >> 1, fieldMode, 0);
                mpeg_queue_prediction(decoder, decoder->forwardFrame, 1, 0, 0, 8, blockX, blockY, derived[0], derived[1], fieldMode, fieldMode);
                mpeg_queue_prediction(decoder, decoder->forwardFrame, 1, 1, 0, 8, blockX, blockY, vectors[0], vectors[1] >> 1, fieldMode, 0);
                mpeg_queue_prediction(decoder, decoder->forwardFrame, 0, 1, 0, 8, blockX, blockY, derived[2], derived[3], fieldMode, fieldMode);
            } else {
                mpeg_format_error(decoder, mp_mpeg_frame_motion_message, motionType);
            }
        } else {
            /* Index first by reference picture, then by top or bottom field. */
            references[0][0] = decoder->forwardTop;
            references[0][1] = decoder->forwardBottom;
            references[1][0] = decoder->backwardTop;
            references[1][1] = decoder->backwardBottom;
            currentField = decoder->pictureStructure == 2;
            if (decoder->pictureType == 2 && decoder->secondField != 0 && currentField != fieldSelect[0]) {
                fieldMode = 1;
            } else {
                fieldMode = 0;
            }
            if (motionType == 1 || !(flags & 8)) {
                mpeg_queue_prediction(decoder, references[fieldMode][fieldSelect[0]], 0, 0, 0, 0x10, blockX, blockY, vectors[0], vectors[1], 0, 0);
            } else if (motionType == 2) {
                mpeg_queue_prediction(decoder, references[fieldMode][fieldSelect[0]], 0, 0, 0, 8, blockX, blockY, vectors[0], vectors[1], 0, 0);
                fieldMode = 0;
                if (decoder->pictureType == motionType && decoder->secondField != 0 && currentField != fieldSelect[2]) {
                    fieldMode = 1;
                }
                mpeg_queue_prediction(decoder, references[fieldMode][fieldSelect[2]], 0, 0, 8, 8, blockX, blockY, vectors[4], vectors[5], 0, 0);
            } else if (motionType == 3) {
                fieldMode = 0;
                if (decoder->secondField != 0) {
                    fieldMode = 1;
                }
                mpeg_dual_prime_vectors(decoder, derived, delta, vectors[0], vectors[1]);
                mpeg_queue_prediction(decoder, references[0][currentField], 0, 0, 0, 0x10, blockX, blockY, vectors[0], vectors[1], 0, 0);
                mpeg_queue_prediction(decoder, references[fieldMode][currentField ? 0 : 1], 0, 0, 0, 0x10, blockX, blockY, derived[0], derived[1], 0, 1);
            } else {
                mpeg_format_error(decoder, mp_mpeg_field_motion_message, motionType);
            }
        }
        haveForward = 1;
    }
    /* Average backward prediction into the result only if a forward prediction exists. */
    if (flags & 4) {
        if (decoder->pictureStructure == 3) {
            fieldMode = 1;
            if (motionType == 2) {
                mpeg_queue_prediction(decoder, decoder->backwardFrame, 0, 0, 0, 0x10, blockX, blockY, vectors[2], vectors[3], 0, haveForward);
            } else {
                mpeg_queue_prediction(decoder, decoder->backwardFrame, fieldSelect[1], 0, 0, 8, blockX, blockY, vectors[2], vectors[3] >> 1, fieldMode, haveForward);
                mpeg_queue_prediction(decoder, decoder->backwardFrame, fieldSelect[3], 1, 0, 8, blockX, blockY, vectors[6], vectors[7] >> 1, fieldMode, haveForward);
            }
        } else if (motionType == 1) {
            mpeg_queue_prediction(decoder, fieldSelect[1] ? decoder->backwardBottom : decoder->backwardTop, 0, 0, 0, 0x10, blockX, blockY, vectors[2], vectors[3], 0, haveForward);
        } else if (motionType == 2) {
            mpeg_queue_prediction(decoder, fieldSelect[1] ? decoder->backwardBottom : decoder->backwardTop, 0, 0, 0, 8, blockX, blockY, vectors[2], vectors[3], 0, haveForward);
            mpeg_queue_prediction(decoder, fieldSelect[3] ? decoder->backwardBottom : decoder->backwardTop, 0, 0, 8, 8, blockX, blockY, vectors[6], vectors[7], 0, haveForward);
        } else {
            mpeg_format_error(decoder, mp_mpeg_backward_motion_message, motionType);
        }
    }
}
/* localdecomp:end mpeg_form_predictions */

/* localdecomp:start mpeg_prepare_macroblock */
typedef struct {
    int pixels;
    u8 pad4[0x10 - 4];
    int rows;
} MpegDestinationImage;
typedef struct {
    int destination;
    int pad4;
    int intra;
    int hasPattern;
    int needsPrediction;
    u8 pad14[0x140 - 0x14];
} MpegSlotOutput;
typedef struct {
    u8 pad0[0x12C];
    int decodeError;
    u8 pad130[0x13C - 0x130];
    int columns;
    u8 pad140[0x184 - 0x140];
    int pictureStructure;
    u8 pad188[0x1D0 - 0x188];
    MpegDestinationImage *currentFrame;
    u8 pad1D4[0x1E0 - 0x1D4];
    MpegDestinationImage *currentTop;
    u8 pad1E4[0x1F0 - 0x1E4];
    MpegDestinationImage *currentBottom;
    u8 pad1F4[0x6C8 - 0x1F4];
    MpegSlotOutput blocks[1];
    u8 pad808[0x820 - 0x808];
    int activeBlock;
} MpegPrepareDecoder;
extern char mp_mpeg_motion_type_message[];
void mpeg_format_error(void *s, char *fmt, int x);
extern void mpeg_form_predictions(MpegPredictionDecoder *, s32, s32, s32, s32, s32 *, s32 *, s32 *);
void mpeg_fetch_reference_blocks();

/* mpeg_prepare_macroblock: Map the raster address to a frame or field destination. Use the
 * address increment and flags to identify coded blocks. Queue prediction from the motion
 * type, vectors, field selections and delta. Return zero on invalid motion or one on success. */
int mpeg_prepare_macroblock(MpegPrepareDecoder *decoder, int address, int increment, int flags, int motionType, int *vectors, int *fieldSelect, int *delta)
{
    int intra;
    int column;
    int row;
    MpegDestinationImage *field;
    int pixelX;
    int pixelY;

    intra = flags & 1;
    row = address / decoder->columns;
    column = address % decoder->columns;
    pixelX = column << 4;
    pixelY = row << 4;
    /* Wait for scratchpad DMA before reusing the previous reference data. */
    if (intra) {
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        decoder->blocks[decoder->activeBlock].needsPrediction = 0;
    } else {
        if ((u32)(motionType - 1) >= 3) {
            mpeg_format_error(decoder, mp_mpeg_motion_type_message, motionType);
            decoder->decodeError = 1;
            return 0;
        }
        mpeg_form_predictions(decoder, pixelX, pixelY, flags, motionType, vectors, fieldSelect, delta);
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        mpeg_fetch_reference_blocks(decoder);
        decoder->blocks[decoder->activeBlock].needsPrediction = 1;
    }
    if (increment == 1 && (flags & 2)) {
        decoder->blocks[decoder->activeBlock].hasPattern = increment;
    } else {
        decoder->blocks[decoder->activeBlock].hasPattern = 0;
    }
    decoder->blocks[decoder->activeBlock].intra = intra;
    /* Macroblocks occupy 384 bytes each and run down columns in picture memory. */
    if (decoder->pictureStructure == 3) {
        decoder->blocks[decoder->activeBlock].destination = decoder->currentFrame->pixels + (column * decoder->currentFrame->rows + row) * 0x180;
    } else {
        if (decoder->pictureStructure == 2) {
            field = decoder->currentBottom;
        } else {
            field = decoder->currentTop;
        }
        decoder->blocks[decoder->activeBlock].destination = field->pixels + (column * field->rows + row) * 0x180;
    }
    return 1;
}
/* localdecomp:end mpeg_prepare_macroblock */

/* localdecomp:start mpeg_queue_prediction */
typedef struct {
    u8 *destination;
    s32 columnOffset;
    s32 firstRows;
    s32 remainingRows;
    s32 stride;
    u8 *leftSource;
    u8 *rightSource;
} MpegInterpolationJob;
typedef struct {
    u8 *referenceBuffer;
    s32 decodedSamples;
    void *leftBlocks[4];
    void *rightBlocks[4];
    void (*lumaFilters[4])(void *);
    void (*chromaFilters[4])(void *);
    MpegInterpolationJob luma[4];
    MpegInterpolationJob chroma[4];
    s32 destination;
    s32 predictionCount;
    u8 pad130[0x10];
} MpegPredictionSlot;
typedef struct {
    u8 pad0[0x5A0];
    MpegPredictionSlot blocks[2];
    s32 activeBlock;
    u8 pad824[0xC];
    u8 *prediction;
    u8 pad834[0x48];
    s32 directAccess;
} MpegQueueDecoder;
typedef struct { void *pixels; u8 pad4[0xC]; s32 rows; } MpegReferenceImage;
extern void (*mp_mpeg_luma_filters[])(void *);
extern void (*mp_mpeg_chroma_filters[])(void *);

/* mpeg_queue_prediction: Append luma and chroma interpolation work for a reference region.
 * Block coordinates and motion locate it. Field selectors, row offset, height and field step
 * select lines. Average requests blending with the prior prediction. */
void mpeg_queue_prediction(MpegQueueDecoder *decoder, MpegReferenceImage *reference, s32 sourceField, s32 destField, s32 rowOffset, s32 height,
                   s32 blockX, s32 blockY, s32 motionX, s32 motionY, s32 fieldStep, s32 average) {
    s32 index;
    MpegInterpolationJob *luma;
    MpegInterpolationJob *chroma;
    u8 *prediction;
    void *leftBlock;
    void *rightBlock;
    u8 *lumaBase;
    u8 *chromaBase;
    s32 x, y, column, row, chromaColumn, chromaRow, blockIndex, blockOffset;
    s32 halfX, halfY, lumaMode, chromaMode;
    s32 chromaMotionY, chromaMotionX, chromaHeight, chromaOffset, byteOffset;

    prediction = decoder->prediction;
    index = decoder->blocks[decoder->activeBlock].predictionCount;
    luma = &decoder->blocks[decoder->activeBlock].luma[index];
    chroma = &decoder->blocks[decoder->activeBlock].chroma[index];

    x = (motionX >> 1) + blockX;
    if (fieldStep) {
        y = ((motionY >> 1) << 1) + rowOffset + (blockY + sourceField);
    } else {
        y = (motionY >> 1) + rowOffset + (blockY + sourceField);
    }
    column = x >> 4;
    row = y >> 4;
    blockIndex = column * reference->rows + row;
    leftBlock = reference->pixels + blockIndex * 0x180;
    rightBlock = reference->pixels + (blockIndex + reference->rows) * 0x180;
    y = y - (row << 4);
    decoder->blocks[decoder->activeBlock].leftBlocks[index] = leftBlock;
    decoder->blocks[decoder->activeBlock].rightBlocks[index] = rightBlock;
    luma->destination = prediction + ((destField + rowOffset) << 5);
    luma->columnOffset = x - (column << 4);
    halfX = motionX & 1;
    halfY = motionY & 1;
    if (halfY) {
        /* Vertical half-pixel interpolation needs a second source row at the block edge. */
        if (y + (height << fieldStep) < 16) {
            luma->firstRows = height;
            luma->remainingRows = 0;
        } else {
            luma->firstRows = (16 >> fieldStep) - (y >> fieldStep) - 1;
            luma->remainingRows = height - luma->firstRows;
        }
    } else {
        if (y + (height << fieldStep) > 16) {
            luma->firstRows = (16 >> fieldStep) - (y >> fieldStep);
            luma->remainingRows = height - luma->firstRows;
        } else {
            luma->firstRows = height;
            luma->remainingRows = 0;
        }
    }
    if (decoder->directAccess == 0) {
        /* DMA packs two adjacent columns of two macroblocks each into 0x600 bytes. */
        lumaBase = decoder->blocks[decoder->activeBlock].referenceBuffer + index * 0x600;
        luma->leftSource = lumaBase + y * 16;
        luma->rightSource = lumaBase + (y * 16 + 0x300);
    } else {
        lumaBase = leftBlock;
        luma->leftSource = lumaBase + y * 16;
        luma->rightSource = rightBlock + y * 16;
    }
    luma->stride = 16 << fieldStep;
    /* Select the filter by averaging, horizontal half-pixel and vertical half-pixel bits. */
    lumaMode = (average << 2) | (halfX << 1) | halfY;

    /* Chroma has half the luma resolution in both directions. */
    chromaMotionX = motionX / 2;
    chromaMotionY = motionY / 2;
    chromaHeight = height >> 1;
    chromaOffset = rowOffset >> 1;
    x = (chromaMotionX >> 1) + (blockX >> 1);
    if (fieldStep) {
        y = ((chromaMotionY >> 1) << 1) + chromaOffset + ((blockY >> 1) + sourceField);
    } else {
        y = (chromaMotionY >> 1) + chromaOffset + ((blockY >> 1) + sourceField);
    }
    chromaColumn = x >> 3;
    chromaRow = y >> 3;
    y = y - (chromaRow << 3);
    halfX = chromaMotionX & 1;
    halfY = chromaMotionY & 1;
    chroma->columnOffset = x - (chromaColumn << 3);
    chroma->destination = prediction + (((destField + chromaOffset) << 4) + 0x200);
    if (halfY) {
        if (y + (chromaHeight << fieldStep) < 8) {
            chroma->firstRows = chromaHeight;
            chroma->remainingRows = 0;
        } else {
            chroma->firstRows = (8 >> fieldStep) - (y >> fieldStep) - 1;
            chroma->remainingRows = chromaHeight - chroma->firstRows;
        }
    } else {
        if (y + (chromaHeight << fieldStep) > 8) {
            chroma->firstRows = (8 >> fieldStep) - (y >> fieldStep);
            chroma->remainingRows = chromaHeight - chroma->firstRows;
        } else {
            chroma->firstRows = chromaHeight;
            chroma->remainingRows = 0;
        }
    }
    blockOffset = ((chromaColumn - column) * 2 + (chromaRow - row)) * 0x180;
    chromaBase = lumaBase + blockOffset;
    if (decoder->directAccess == 0) {
        chroma->leftSource = chromaBase + ((y << 3) + 0x100);
        chroma->rightSource = chromaBase + ((y << 3) + 0x400);
    } else {
        byteOffset = (y << 3) + 0x100;
        if ((u32)(blockOffset + byteOffset) <= 0x300) {
            chroma->leftSource = leftBlock + blockOffset + byteOffset;
        } else {
            chroma->leftSource = rightBlock + blockOffset + byteOffset - 0x300;
        }
        chroma->rightSource = rightBlock + blockOffset + ((y << 3) + 0x100);
    }
    chroma->stride = 8 << fieldStep;
    chromaMode = (average << 2) | (halfX << 1) | halfY;
    decoder->blocks[decoder->activeBlock].lumaFilters[index] = mp_mpeg_luma_filters[lumaMode];
    decoder->blocks[decoder->activeBlock].chromaFilters[index] = mp_mpeg_chroma_filters[chromaMode];
    decoder->blocks[decoder->activeBlock].predictionCount++;
}
/* localdecomp:end mpeg_queue_prediction */

/* localdecomp:start mpeg_finish_macroblock */
typedef struct {
    s32 referenceBuffer;
    s32 decodedSamples;
    u8 pad08[0x28 - 0x08];
    void (*lumaFilters[4])(void *);
    void (*chromaFilters[4])(void *);
    u8 luma[4][0x1C];
    u8 chroma[4][0x1C];
    s32 destination;
    s32 predictionCount;
    s32 intra;
    s32 hasPattern;
    s32 needsPrediction;
    s32 predictionOnly;
} MpegFinishSlot;
typedef struct {
    u8 pad0[0x5A0];
    MpegFinishSlot blocks[2];
    u8 pad820[0x830 - 0x820];
    s32 prediction;
} MpegFinishDecoder;
/* func_0013E7F8: run the two callbacks of each entry of the selected buffer, then hand it on. */

extern void func_00140308();
extern s32 mpeg_report_error();
extern char mp_mpeg_intra_prediction_message[];
extern void func_00140218();

/* mpeg_finish_macroblock: Run the queued luma and chroma filters for block in the decoder.
 * Write decoded samples for intra blocks, prediction alone for skipped blocks or the sum for
 * coded inter blocks. */
void mpeg_finish_macroblock(MpegFinishDecoder *decoder, s32 block) {
    s32 index;

    if (decoder->blocks[block].needsPrediction != 0) {
        for (index = 0; index < decoder->blocks[block].predictionCount; index++) {
            decoder->blocks[block].lumaFilters[index](decoder->blocks[block].luma[index]);
            decoder->blocks[block].chromaFilters[index](decoder->blocks[block].chroma[index]);
        }
    }
    if (decoder->blocks[block].intra != 0 && decoder->blocks[block].predictionOnly != 0) {
        mpeg_report_error(decoder, mp_mpeg_intra_prediction_message);
    }
    if (decoder->blocks[block].intra != 0) {
        func_00140308(decoder->blocks[block].destination, decoder->blocks[block].decodedSamples);
    } else if (decoder->blocks[block].predictionOnly != 0) {
        func_00140308(decoder->blocks[block].destination, decoder->prediction);
    } else {
        func_00140218(decoder->blocks[block].destination, decoder->prediction, decoder->blocks[block].decodedSamples);
    }
}
/* localdecomp:end mpeg_finish_macroblock */

/* localdecomp:start mpeg_decode_picture */
typedef struct {
    u8 pad0[0x13C];
    int columns;
    int rows;
    u8 pad144[0x184 - 0x144];
    int pictureStructure;
    u8 pad188[0x820 - 0x188];
    int activeBlock;
    int resetState;
    u8 pad828[0x848 - 0x828];
    int lookahead;
    int validBits;
    u8 pad850[0x868 - 0x850];
    int callbackContext;
    u8 pad86C[0x878 - 0x86C];
    int abortRequested;
} MpegPictureLoopDecoder;
extern char mp_mpeg_picture_failure_message[];
int mpeg_decode_slice_0013EA18(void *s, int n);
void mpeg_sync_decode_0013EA18(void *s);
int mpeg_request_input(int x);
void ipu_abort_dma(void);
void mpeg_reset_after_error(void *s);
void mpeg_finish_macroblock_0013EA18(void *s, int first);
extern s32 mpeg_report_error();

/* sync_131398: Drain IPU output, asking the decoder for more input as needed. Refresh bit
 * lookahead and return zero on abort or IPU error, one otherwise. */
static inline int sync_131398(MpegPictureLoopDecoder *decoder)
{
    int success;
    u32 bitPointer;
    long lookahead;
    u32 bitOffset;
    int validBits;

    success = 1;
    mpeg_sync_decode_0013EA18(decoder);
    mpeg_sync_decode_0013EA18(decoder);
    while (*(volatile u32 *)0x1000B020 != 0 && !(*(volatile u32 *)0x10002010 & 0x4000)) {
        if (*(volatile u32 *)0x1000B420 == 0 && !(*(volatile u32 *)0x1000B400 & 0x100)) {
            mpeg_request_input(decoder->callbackContext);
        }
        if (decoder->abortRequested) {
            ipu_abort_dma();
            return 0;
        }
    }
    bitPointer = *(volatile u32 *)0x10002020;
    lookahead = *(volatile long *)0x10002030;
    decoder->lookahead = lookahead;
    if (lookahead < 0) {
        bitOffset = bitPointer & 0x1F;
        if (bitOffset) {
            validBits = 0x20 - bitOffset;
        } else {
            validBits = 0;
        }
    } else {
        validBits = 0x20;
    }
    decoder->validBits = validBits;
    if (*(volatile u32 *)0x10002010 & 0x4000) {
        mpeg_reset_after_error(decoder);
        success = 0;
    }
    return success;
}

/* mpeg_decode_picture: Decode slices up to the frame or field limit in decoder and finish the
 * last buffered block. Return one for success, zero for failure or four for an abort during
 * the final wait. */
int mpeg_decode_picture(MpegPictureLoopDecoder *decoder)
{
    int blockCount;
    int status;

    decoder->activeBlock = 0;
    decoder->resetState = 0;
    blockCount = decoder->columns * decoder->rows;
    if (decoder->pictureStructure != 3) {
        /* A field picture contains half the macroblocks of a full frame. */
        blockCount >>= 1;
    }
    do {
        status = mpeg_decode_slice_0013EA18(decoder, blockCount);
    } while (status == 1 || status == 3);
    if (!sync_131398(decoder)) {
        if (decoder->abortRequested) {
            return 4;
        }
        status = 2;
    }
    while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
    }
    if (status == 0) {
        mpeg_finish_macroblock_0013EA18(decoder, decoder->activeBlock == 0);
    }
    if ((u32)(status - 1) < 2) {
        mpeg_report_error(decoder, mp_mpeg_picture_failure_message);
    }
    return status == 0;
}
/* localdecomp:end mpeg_decode_picture */

/* localdecomp:start mpeg_decode_slice */
/* libmpeg: decode loop over the macroblocks of a slice (IPU/DMA polling); 2.9-ee-991111 */
typedef struct {
    u8 pad0[0x12C];
    s32 decodeError;           /* 0x12C */
    u8 pad130[0x6DC - 0x130];
    s32 firstPredictionOnly;           /* 0x6DC: prediction-only flag in the first 0x140-byte entry */
    u8 pad6E0[0x820 - 0x6E0];
    s32 activeBlock;           /* 0x820 */
    u8 pad824[0x848 - 0x824];
    s32 lookahead;           /* 0x848 */
    s32 validBits;           /* 0x84C */
    u8 pad850[0x868 - 0x850];
    s32 callbackContext;           /* 0x868 */
    u8 pad86C[0x878 - 0x86C];
    s32 abortRequested;           /* 0x878 */
} MpegSliceDecoder;

extern s32 mpeg_read_slice();
extern void mpeg_sync_decode();
extern void mpeg_request_input_0013EC58();
extern void ipu_abort_dma();
extern void mpeg_reset_after_error();
extern s32 mpeg_peek_bits_0013E7F8();
extern s32 mpeg_address_increment();
extern s32 mpeg_decode_macroblock();
extern s32 mpeg_skip_macroblock();
extern s32 mpeg_prepare_macroblock();
extern void mpeg_finish_macroblock_0013EC58();
extern s32 mpeg_report_error();
extern char mp_mpeg_block_limit_message[];

/* mpeg_decode_slice: Decode macroblocks into alternating buffers up to blockCount. Return
 * zero at picture end, one for a recoverable parse error, two on failure, three at a slice
 * boundary or four on abort. */
s32 mpeg_decode_slice(MpegSliceDecoder *decoder, s32 blockCount) {
    s32 vectors[8];
    s32 fieldSelect[4];
    s32 delta[4];
    s32 address, increment;
    s32 flags, motionType, dctType;
    s32 status;

    address = 0;
    increment = 0;
    status = mpeg_read_slice(decoder, blockCount, &address, &increment, vectors);
    if (status != 0) {
        return status;
    }
    decoder->decodeError = 0;
    for (;;) {
        s32 success;
        if (!(address < blockCount)) {
            return 0;
        }
        /* Clear the prediction-only flag in this slot before decoding a new block. */
        *(s32 *)((u8 *)decoder + decoder->activeBlock * 0x140 + 0x6DC) = 0;
        success = 1;
        mpeg_sync_decode(decoder);
        while (*(volatile s32 *)0x1000B020 != 0 && !(*(volatile s32 *)0x10002010 & 0x4000)) {
            if (*(volatile s32 *)0x1000B420 == 0 && !(*(volatile s32 *)0x1000B400 & 0x100)) {
                mpeg_request_input_0013EC58(decoder->callbackContext);
            }
            if (decoder->abortRequested != 0) {
                ipu_abort_dma();
                status = 0;
                goto done;
            }
        }
        {
            s32 bitPointer = *(volatile s32 *)0x10002020;
            long lookahead = *(volatile long *)0x10002030;
            s32 validBits;
            decoder->lookahead = lookahead;
            if (lookahead < 0) {
                s32 bitOffset = bitPointer & 0x1F;
                if (bitOffset != 0) {
                    validBits = 0x20 - bitOffset;
                } else {
                    validBits = 0;
                }
            } else {
                validBits = 0x20;
            }
            decoder->validBits = validBits;
        }
        if (*(volatile s32 *)0x10002010 & 0x4000) {
            mpeg_reset_after_error(decoder);
            success = 0;
        }
        status = success;
    done:
        if (status == 0) {
            return decoder->abortRequested == 0 ? 2 : 4;
        }
        if (increment == 0) {
            /* A prefix of 23 zero bits marks the next start code. */
            if (mpeg_peek_bits_0013E7F8(decoder, 0x17) == 0 || decoder->decodeError != 0) {
                decoder->decodeError = 0;
                return 3;
            }
            increment = mpeg_address_increment(decoder);
            if (decoder->decodeError != 0) {
                decoder->decodeError = 0;
                return 1;
            }
        }
        if (!(address < blockCount)) {
            mpeg_report_error(decoder, mp_mpeg_block_limit_message);
            return 2;
        }
        /* An increment above one leaves skipped blocks before the next coded block. */
        if (increment == 1) {
            if (mpeg_decode_macroblock(decoder, &flags, &motionType, &dctType, vectors, fieldSelect, delta) == 0) {
                decoder->decodeError = 0;
                return 1;
            }
        } else {
            if (mpeg_skip_macroblock(decoder, vectors, &motionType, fieldSelect, &flags) == 0) {
                decoder->decodeError = 0;
                return 2;
            }
        }
        if (mpeg_prepare_macroblock(decoder, address, increment, flags, motionType, vectors, fieldSelect, delta) == 0) {
            decoder->decodeError = 0;
            return 2;
        }
        /* Finish the other buffer while the IPU processes this block. */
        if (address != 0) {
            mpeg_finish_macroblock_0013EC58(decoder, decoder->activeBlock ^ 1);
        }
        address++;
        decoder->activeBlock ^= 1;
        increment--;
    }
}
/* localdecomp:end mpeg_decode_slice */

/* localdecomp:start mpeg_decode_motion_vector */
typedef struct {
    u8 pad0[0x12C];
    s32 decodeError;
    u8 pad1[0x828 - 0x130];
    s32 lookaheadStale;
    u32 commandClass;
    u8 pad2[0x848 - 0x830];
    s32 lookahead;
    s32 validBits;
} MpegVectorDecoder;

extern void mpeg_sync_decode_0013EF88(MpegVectorDecoder *);
extern u64 ipu_wait_result_0013EF88(MpegVectorDecoder *);
extern s32 mpeg_read_bits_0013EF88(MpegVectorDecoder *, s32);

#define IPU_CMD_13EF88 ((volatile u32 *)0x10002000)
#define IPU_BP_13EF88  ((volatile u32 *)0x10002020)
#define IPU_TOP_13EF88 ((volatile s64 *)0x10002030)

/* cmd_13EF88: Issue command and record whether the decoder must refill its lookahead. */
static __inline__ void cmd_13EF88(MpegVectorDecoder *decoder, u32 command) {
    *IPU_CMD_13EF88 = command;
    decoder->commandClass = command & 0xF0000000;
    if (decoder->commandClass == 0x20000000 || decoder->commandClass == 0x30000000 || decoder->commandClass == 0x40000000) {
        decoder->lookaheadStale = 0;
    } else {
        decoder->lookaheadStale = 1;
    }
}

/* vdec_13EF88: Run the variable-length decode command. Update decoder lookahead and return
 * the signed code, flagging a zero result as an error. */
static __inline__ s16 vdec_13EF88(MpegVectorDecoder *decoder, u32 command) {
    u64 result;
    u32 bitPointer;
    s64 lookahead;
    cmd_13EF88(decoder, command);
    result = ipu_wait_result_0013EF88(decoder);
    bitPointer = *IPU_BP_13EF88;
    lookahead = *IPU_TOP_13EF88;
    decoder->lookahead = lookahead;
    if (lookahead < 0) {
        decoder->validBits = -(bitPointer & 0x1F) & 0x1F;
    } else {
        decoder->validBits = 32;
    }
    decoder->decodeError = (s32)result == 0;
    return result;
}

/* vdecw_13EF88: Return the signed value decoded with the selected IPU table. Table two reads
 * motion codes and three reads dual-prime deltas. */
static __inline__ s16 vdecw_13EF88(MpegVectorDecoder *decoder, s32 table) {
    return vdec_13EF88(decoder, 0x30000000 | (table << 26));
}

/* dmv_13EF88: Apply the signed motion code and residual to one predictor. Wrap to the range
 * set by residualBits and restore full-pixel scaling if requested. */
static __inline__ void dmv_13EF88(s32 *predictor, s32 residualBits, s32 motionCode, s32 residual, s32 fullPel) {
    s32 limit, component;
    limit = 16 << residualBits;
    component = fullPel ? (*predictor >> 1) : (*predictor);
    if (motionCode > 0) {
        component += ((motionCode - 1) << residualBits) + residual + 1;
        if (component >= limit) component -= limit + limit;
    } else if (motionCode < 0) {
        component -= ((-motionCode - 1) << residualBits) + residual + 1;
        if (component < -limit) component += limit + limit;
    }
    *predictor = fullPel ? (component << 1) : component;
}

/* mpeg_decode_motion_vector: Update the XY predictor from motion codes and the specified
 * residual bit counts. Read delta for dual-prime motion. Scale Y for field prediction and
 * honor full-pixel vectors. */
void mpeg_decode_motion_vector(MpegVectorDecoder *decoder, s32 *predictor, s32 *delta, s32 horizontalBits, s32 verticalBits, s32 dualPrime, s32 scaleY, s32 fullPel) {
    s32 motionCode, residual;

    mpeg_sync_decode_0013EF88(decoder);
    motionCode = vdecw_13EF88(decoder, 2);
    residual = (horizontalBits != 0 && motionCode != 0) ? mpeg_read_bits_0013EF88(decoder, horizontalBits) : 0;
    dmv_13EF88(&predictor[0], horizontalBits, motionCode, residual, fullPel);
    if (dualPrime) {
        mpeg_sync_decode_0013EF88(decoder);
        delta[0] = vdecw_13EF88(decoder, 3);
    }
    mpeg_sync_decode_0013EF88(decoder);
    motionCode = vdecw_13EF88(decoder, 2);
    residual = (verticalBits != 0 && motionCode != 0) ? mpeg_read_bits_0013EF88(decoder, verticalBits) : 0;
    if (scaleY) predictor[1] >>= 1;
    dmv_13EF88(&predictor[1], verticalBits, motionCode, residual, fullPel);
    if (scaleY) predictor[1] <<= 1;
    if (dualPrime) {
        mpeg_sync_decode_0013EF88(decoder);
        delta[1] = vdecw_13EF88(decoder, 3);
    }
}
/* localdecomp:end mpeg_decode_motion_vector */

/* localdecomp:start mpeg_decode_motion_vectors */
typedef struct {
    s32 x;
    s32 y;
} MpegVectorPair;

extern s32 mpeg_read_bits_0013F3B0();
extern void mpeg_decode_motion_vector();

/* mpeg_decode_motion_vectors: Read one or two vectors and field selectors for the prediction
 * direction. Use the supplied residual widths, frame format and vertical scaling. Store
 * dual-prime differences at delta when requested. */
void mpeg_decode_motion_vectors(void *decoder, MpegVectorPair *vectors, s32 delta, s32 *fieldSelect, s32 direction, s32 vectorCount, s32 frameFormat, s32 horizontalBits, s32 verticalBits, s32 dualPrime, s32 scaleY)
{
    if (vectorCount == 1) {
        if (frameFormat == 0 && dualPrime == 0) {
            s32 field = mpeg_read_bits_0013F3B0(decoder, 1);
            fieldSelect[direction] = field;
            fieldSelect[direction + 2] = field;
        }
        mpeg_decode_motion_vector(decoder, &vectors[direction], delta, horizontalBits, verticalBits, dualPrime, scaleY, 0);
        /* One vector updates both predictors for this direction. */
        vectors[direction + 2].x = vectors[direction].x;
        vectors[direction + 2].y = vectors[direction].y;
    } else {
        fieldSelect[direction] = mpeg_read_bits_0013F3B0(decoder, 1);
        mpeg_decode_motion_vector(decoder, &vectors[direction], delta, horizontalBits, verticalBits, dualPrime, scaleY, 0);
        fieldSelect[direction + 2] = mpeg_read_bits_0013F3B0(decoder, 1);
        mpeg_decode_motion_vector(decoder, &vectors[direction + 2], delta, horizontalBits, verticalBits, dualPrime, scaleY, 0);
    }
}
/* localdecomp:end mpeg_decode_motion_vectors */

/* localdecomp:start mpeg_decode_macroblock */
typedef struct {
    s32 decodedSamples;
    u8 pad4[0x138 - 4];
    s32 predictionOnly;
    u8 pad13C[0x140 - 0x13C];
} MpegSampleSlot;

typedef struct {
    u8 pad0[0x12C];
    s32 decodeError;
    u8 pad130[0x160 - 0x130];
    s32 pictureType;
    s32 fullPelForward;
    s32 forwardCode;
    s32 fullPelBackward;
    s32 backwardCode;
    s32 forwardHorizontalCode;
    s32 forwardVerticalCode;
    s32 backwardHorizontalCode;
    s32 backwardVerticalCode;
    s32 pictureStructure;
    s32 topFieldFirst;
    s32 framePredFrameDct;
    s32 concealmentVectors;
    u8 pad194[0x1C0 - 0x194];
    s32 resetDcPredictors;
    s32 quantizerScale;
    u8 pad1C8[0x5A4 - 0x1C8];
    MpegSampleSlot blocks[1];
    u8 pad6E4[0x820 - 0x6E4];
    s32 activeBlock;
    s32 resetState;
    s32 lookaheadStale;
    s32 commandClass;
    u8 pad830[0x848 - 0x830];
    s32 lookahead;
    s32 validBits;
    u8 pad850[0x858 - 0x850];
    s32 mpeg2;
} MpegMacroblockDecoder;

extern void mpeg_sync_decode();
extern long ipu_wait_result();
extern s32 mpeg_report_error();
extern s32 mpeg_read_bits_0013F550();
extern void mpeg_decode_motion_vectors();
extern void mpeg_decode_motion_vector();
extern void mpeg_skip_decode_bits_0013F550();
extern void mpeg_start_ipu_output();
extern char mp_mpeg_block_type_message[];

/* ipucmd_131ED0: Issue the IPU command and record its class and lookahead state in the
 * decoder. */
static __inline__ void ipucmd_131ED0(MpegMacroblockDecoder *decoder, u32 command)
{
    u32 commandClass;

    *(volatile u32 *)0x10002000 = command;
    commandClass = command & 0xF0000000;
    decoder->commandClass = commandClass;
    if (commandClass == 0x20000000 || commandClass == 0x30000000 || commandClass == 0x40000000) {
        decoder->lookaheadStale = 0;
    } else {
        decoder->lookaheadStale = 1;
    }
}

/* mpeg_decode_macroblock: Read the macroblock flags, motion and DCT types, field selectors,
 * vectors and dual-prime delta. Start IPU block decoding when samples are present. Return one
 * on success or zero for a bitstream error. */
s32 mpeg_decode_macroblock(MpegMacroblockDecoder *decoder, s32 *flags, s32 *motionType, s32 *dctType, s32 *vectors, s32 *fieldSelect, s32 delta)
{
    long result;
    u32 bitPointer;
    long lookahead;
    s32 blockType;
    s32 vectorCount;
    s32 frameFormat;
    s32 dualPrime;
    s32 scaleY;
    s32 unused;

    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xF8FFFFFF) | (decoder->pictureType << 24);
    mpeg_sync_decode(decoder);
    /* VDEC table one decodes the macroblock type for the current picture type. */
    ipucmd_131ED0(decoder, 0x34000000);
    result = ipu_wait_result(decoder);
    bitPointer = *(volatile u32 *)0x10002020;
    lookahead = *(volatile long *)0x10002030;
    decoder->lookahead = lookahead;
    if (lookahead < 0) {
        decoder->validBits = -(bitPointer & 0x1F) & 0x1F;
    } else {
        decoder->validBits = 0x20;
    }
    decoder->decodeError = (s32)result == 0;
    blockType = (s16)result;
    *flags = blockType;
    if (blockType == 0) {
        mpeg_report_error(decoder, mp_mpeg_block_type_message);
        decoder->decodeError = 1;
        return 0;
    }
    /* Bits three and two request forward and backward motion respectively. */
    if (blockType & 0xC) {
        if (decoder->pictureStructure == 3 && decoder->framePredFrameDct != 0) {
            *motionType = 2;
        } else {
            *motionType = mpeg_read_bits_0013F550(decoder, 2);
        }
    } else if (blockType & 1) {
        if (decoder->concealmentVectors != 0) {
            *motionType = (decoder->pictureStructure == 3) ? 2 : 1;
        }
    }
    if (decoder->pictureStructure == 3) {
        vectorCount = (*motionType == 1) ? 2 : 1;
        frameFormat = (*motionType == 2);
    } else {
        vectorCount = (*motionType == 2) ? 2 : 1;
        frameFormat = 0;
    }
    dualPrime = (*motionType == 3);
    scaleY = 0;
    if (!frameFormat) {
        scaleY = (decoder->pictureStructure == 3);
    }
    *dctType = (decoder->pictureStructure == 3 && decoder->framePredFrameDct == 0 && (*flags & 3)) ? mpeg_read_bits_0013F550(decoder, 1) : 0;
    /* A new quantizer scale occupies five bits. */
    if (*flags & 0x10) {
        decoder->quantizerScale = mpeg_read_bits_0013F550(decoder, 5);
    }
    if ((*flags & 8) || ((*flags & 1) && decoder->concealmentVectors != 0)) {
        if (decoder->mpeg2 != 0) {
            mpeg_decode_motion_vectors(decoder, vectors, delta, fieldSelect, 0, vectorCount, frameFormat, decoder->forwardHorizontalCode - 1, decoder->forwardVerticalCode - 1, dualPrime, scaleY);
        } else {
            mpeg_decode_motion_vector(decoder, vectors, delta, decoder->forwardCode - 1, decoder->forwardCode - 1, 0, 0, decoder->fullPelForward);
        }
    }
    if (decoder->decodeError != 0) {
        return 0;
    }
    if (*flags & 4) {
        if (decoder->mpeg2 != 0) {
            mpeg_decode_motion_vectors(decoder, vectors, delta, fieldSelect, 1, vectorCount, frameFormat, decoder->backwardHorizontalCode - 1, decoder->backwardVerticalCode - 1, 0, scaleY);
        } else {
            mpeg_decode_motion_vector(decoder, vectors + 2, delta, decoder->backwardCode - 1, decoder->backwardCode - 1, 0, 0, decoder->fullPelBackward);
        }
    }
    if (decoder->decodeError != 0) {
        return 0;
    }
    if ((*flags & 1) && decoder->concealmentVectors != 0) {
        mpeg_skip_decode_bits_0013F550(decoder, 1);
    }
    /* Intra or patterned blocks need decoded samples. Other blocks use prediction alone. */
    if (*flags & 3) {
        mpeg_start_ipu_output(decoder->blocks[decoder->activeBlock].decodedSamples, 0x300);
        mpeg_sync_decode(decoder);
        ipucmd_131ED0(decoder, ((*flags & 1) << 27) | (((*dctType << 25) | (decoder->resetDcPredictors << 26)) | ((decoder->quantizerScale << 16) | 0x20000000)));
    } else {
        decoder->blocks[decoder->activeBlock].predictionOnly = 1;
    }
    decoder->resetDcPredictors = 0;
    if (decoder->decodeError != 0) {
        return 0;
    }
    if (!(*flags & 1)) {
        decoder->resetDcPredictors = 1;
    }
    if ((*flags & 1) && decoder->concealmentVectors == 0) {
        vectors[5] = 0;
        vectors[4] = 0;
        vectors[1] = 0;
        vectors[0] = 0;
        vectors[7] = 0;
        vectors[6] = 0;
        vectors[3] = 0;
        vectors[2] = 0;
    }
    /* A P block with no forward vector and no intra data uses zero motion. */
    if (decoder->pictureType == 2 && !(*flags & 9)) {
        vectors[5] = 0;
        vectors[4] = 0;
        vectors[1] = 0;
        vectors[0] = 0;
        if (decoder->pictureStructure == 3) {
            *motionType = 2;
        } else {
            *motionType = 1;
            *fieldSelect = (decoder->pictureStructure == 2);
        }
    }
    return 1;
}
/* localdecomp:end mpeg_decode_macroblock */

/* localdecomp:start mpeg_address_increment */
/* libmpeg: macroblock_address_increment through IPU VDEC; 2.9-ee-991111 */

extern void mpeg_sync_decode_0013FAA8(MpegDecoder_132428 *);
extern long ipu_wait_result_0013FAA8(MpegDecoder_132428 *);
extern s32 mpeg_peek_bits_0013FAA8(MpegDecoder_132428 *, s32);
extern void mpeg_skip_decode_bits_0013FAA8(MpegDecoder_132428 *, s32);
extern void mpeg_format_error_0013FAA8(MpegDecoder_132428 *, char *, s32);
extern char mp_mpeg_increment_message[];

/* mpeg_address_increment: Return the macroblock address increment from the decoder,
 * accumulating escapes and skipping stuffing. Set the decoder error and return one on an
 * invalid code. */
s32 mpeg_address_increment(MpegDecoder_132428 *decoder) {
    s32 increment = 0;
    s32 repeat;

    do {
        long result;
        u32 code;
        s32 nextBits;
        mpeg_sync_decode_0013FAA8(decoder);
        {
            u32 command = 0x30000000;
            *(volatile u32 *)0x10002000 = command;
            decoder->commandClass = command;
            decoder->lookaheadStale = 0;
        }
        result = ipu_wait_result_0013FAA8(decoder);
        {
            s32 bitPointer = *(volatile s32 *)0x10002020;
            long lookahead = *(volatile long *)0x10002030;
            decoder->lookahead = lookahead;
            if (lookahead < 0) {
                decoder->validBits = (0x20 - (bitPointer & 0x1F)) & 0x1F;
            } else {
                decoder->validBits = 0x20;
            }
        }
        decoder->decodeError = (s32)result == 0;
        code = (s16)result;
        switch (code) {
        /* Stuffing adds nothing. An escape extends the increment by 33 macroblocks. */
        case 0x22:
            repeat = 1;
            break;
        case 0x23:
            repeat = 1;
            increment += 0x21;
            break;
        case 0:
            nextBits = mpeg_peek_bits_0013FAA8(decoder, 0xB);
            if (decoder->mpeg2 != 0 && nextBits == 0xF) {
                mpeg_skip_decode_bits_0013FAA8(decoder, 0xB);
                repeat = 1;
                break;
            }
            mpeg_format_error_0013FAA8(decoder, mp_mpeg_increment_message, code);
            decoder->decodeError = 1;
            return 1;
        default:
            increment += code;
            repeat = 0;
            break;
        }
    } while (repeat);
    return increment;
}
/* localdecomp:end mpeg_address_increment */

/* localdecomp:start ipu_wait_idle */
typedef struct {
    u8 pad0[0x82C];
    int commandClass;
    u8 pad830[0x868 - 0x830];
    int callbackContext;
    u8 pad86C[0x878 - 0x86C];
    int abortRequested;
} MpegIdleWaitDecoder;
int mpeg_request_input(int x);
void ipu_abort_dma(void);

/* ipu_wait_idle: Wait for the decoder IPU busy flag to clear or for a hardware error. Request
 * input when short of bits or stalled. Reset the IPU on abort and clear the pending command
 * class. */
void ipu_wait_idle(MpegIdleWaitDecoder *decoder)
{
    int polls;
    u32 bitPointer;
    int commandClass;
    u32 availableBits;

    polls = 0;
    while ((*(volatile u32 *)0x10002010 & 0x80004000) == 0x80000000) {
        bitPointer = *(volatile u32 *)0x10002020;
        /* The bit pointer reports two counts of 128 bit units and an offset into the first
         * unit. */
        commandClass = decoder->commandClass;
        availableBits = ((bitPointer & 0xFF00) >> 1) + ((bitPointer & 0x30000) >> 9) - (bitPointer & 0x7F);
        if ((commandClass == 0x20000000 || commandClass == 0x30000000 || commandClass == 0x40000000) && availableBits < 0x20 &&
            *(volatile u32 *)0x1000B420 == 0) {
            mpeg_request_input(decoder->callbackContext);
            if (decoder->abortRequested) {
                goto err;
            }
            polls = 0;
        }
        if (polls++ > 0x1388) {
            mpeg_request_input(decoder->callbackContext);
            if (decoder->abortRequested) {
            err:
                ipu_abort_dma();
                decoder->commandClass = 0;
                return;
            }
            polls = 0;
        }
    }
    decoder->commandClass = 0;
}
/* localdecomp:end ipu_wait_idle */

/* localdecomp:start ipu_wait_result */
typedef struct {
    u8 pad0[0x82C];
    s32 commandClass;
    u8 pad830[0x868 - 0x830];
    s32 callbackContext;
    u8 pad86C[0x878 - 0x86C];
    s32 abortRequested;
} MpegResultWaitDecoder;

extern s32 mpeg_request_input_0013FD88(s32);
extern void ipu_abort_dma(void);

/* ipu_wait_result: Poll the decoder command register, servicing input until ready, error or
 * abort. Return the last register value and clear the outstanding command class. */
long ipu_wait_result(MpegResultWaitDecoder *decoder)
{
    long result;
    s32 polls;
    u32 bitPointer;
    s32 commandClass;
    u32 availableBits;

    polls = 0;
    while ((result = *(volatile long *)0x10002000) < 0 && !(*(volatile u32 *)0x10002010 & 0x4000)) {
        bitPointer = *(volatile u32 *)0x10002020;
        commandClass = decoder->commandClass;
        availableBits = ((bitPointer & 0xFF00) >> 1) + ((bitPointer & 0x30000) >> 9) - (bitPointer & 0x7F);
        if ((commandClass == 0x20000000 || commandClass == 0x30000000 || commandClass == 0x40000000) && availableBits < 0x20
            && *(volatile u32 *)0x1000B420 == 0) {
            mpeg_request_input_0013FD88(decoder->callbackContext);
            if (decoder->abortRequested != 0) {
                ipu_abort_dma();
                break;
            }
            polls = 0;
        }
        if (polls++ >= 0x1F5) {
            mpeg_request_input_0013FD88(decoder->callbackContext);
            if (decoder->abortRequested != 0) {
                ipu_abort_dma();
                break;
            }
            polls = 0;
        }
    }
    decoder->commandClass = 0;
    return result;
}
/* localdecomp:end ipu_wait_result */

/* localdecomp:start mpeg_read_bits */
extern void mpeg_sync_decode();
extern long ipu_wait_result();
/* libmpeg: get bits through IPU FDEC; 2.9-ee-991111 */
/* cmd_132888: Write the IPU command and update the decoder command class and lookahead state. */
static __inline__ void cmd_132888(MpegDecoder_132428 *decoder, u32 command) {
    *(volatile u32 *)0x10002000 = command;
    decoder->commandClass = command & 0xF0000000;
    if (decoder->commandClass == 0x20000000 || decoder->commandClass == 0x30000000 || decoder->commandClass == 0x40000000) {
        decoder->lookaheadStale = 0;
    } else {
        decoder->lookaheadStale = 1;
    }
}

/* mpeg_read_bits: Return the next count bits from the decoder. Advance the stream by that
 * count and cache the new 32 bit lookahead. */
u32 mpeg_read_bits(MpegDecoder_132428 *decoder, s32 count) {
    u32 bits;

    mpeg_sync_decode(decoder);
    if (decoder->lookaheadStale != 0 || decoder->validBits < count) {
        /* FDEC with a zero skip refreshes the current window without consuming bits. */
        cmd_132888(decoder, 0x40000000);
        decoder->lookahead = ipu_wait_result((MpegResultWaitDecoder *)decoder);
    }
    bits = (u32)decoder->lookahead >> (0x20 - count);
    decoder->validBits = 0x20;
    cmd_132888(decoder, count | 0x40000000);
    decoder->lookahead = ipu_wait_result((MpegResultWaitDecoder *)decoder);
    return bits;
}
/* localdecomp:end mpeg_read_bits */

/* localdecomp:start mpeg_peek_bits */
extern void mpeg_sync_decode();
extern long ipu_wait_result();

/* mpeg_peek_bits: Return the next count bits without advancing the decoder. Refresh the
 * cached word only when it is stale or too short. */
s32 mpeg_peek_bits(MpegDecoder_132428 *decoder, s32 count) {
    u8 *state;
    long lookahead;
    volatile s32 *commandRegister;
    state = (u8 *)decoder;
    if (*(s32 *)(state + 0x828) != 0 || *(s32 *)(state + 0x84C) < count) {
        mpeg_sync_decode(state);
        commandRegister = (volatile s32 *)0x10002000; *commandRegister = 0x40000000;
        *(s32 *)(state + 0x828) = 0;
        *(s32 *)(state + 0x82C) = 0x40000000;
        lookahead = ipu_wait_result((MpegResultWaitDecoder *)state);
        *(s32 *)(state + 0x848) = (s32)lookahead;
        *(s32 *)(state + 0x84C) = 0x20;
    }
    /* The EE variable shift uses the low five bits of the negative count. */
    return (s32)((u32)*(s32 *)(state + 0x848) >> (-count));
}
/* localdecomp:end mpeg_peek_bits */

/* localdecomp:start mpeg_skip_bits */
extern void mpeg_sync_decode();
/* mpeg_skip_bits: Advance the decoder by count bits with IPU FDEC and save the next 32 bits
 * for subsequent reads. */
void mpeg_skip_bits(u8 *decoder, s32 count) {
    s32 commandClass;
    mpeg_sync_decode(decoder, count);
    count = count | 0x40000000;
    *(volatile u32 *)0x10002000 = count;
    commandClass = count & 0xF0000000;
    *(s32 *)(decoder + 0x82C) = commandClass;
    if (commandClass == 0x20000000 || commandClass == 0x30000000 || commandClass == 0x40000000) {
        *(s32 *)(decoder + 0x828) = 0;
    } else {
        *(s32 *)(decoder + 0x828) = 1;
    }
    {
        long lookahead = ipu_wait_result((MpegResultWaitDecoder *)decoder);
        *(s32 *)(decoder + 0x848) = (s32)lookahead;
        *(s32 *)(decoder + 0x84C) = 0x20;
    }
}
/* localdecomp:end mpeg_skip_bits */

/* localdecomp:start mpeg_sync_decode */
typedef struct {
    u8 pad0[0x82C];
    int commandClass;
    u8 pad830[0x868 - 0x830];
    int handle;
    u8 pad86C[0x878 - 0x86C];
    int aborted;
} MpegWait;
/* mpeg_sync_decode: Wait for the decoder to finish a busy IPU command unless the error flag is
 * set. The wait loop can request more input. */
void mpeg_sync_decode(MpegWait *decoder) {
    if ((*(volatile u32 *)0x10002010 & 0x80004000) == 0x80000000) {
        ipu_wait_idle(decoder);
    }
}
/* localdecomp:end mpeg_sync_decode */

/* localdecomp:start mpeg_skip_decode_bits */
typedef struct {
    u8 pad0[0x12C];
    s32 codeError;
    u8 pad130[0x828 - 0x130];
    s32 needBits;
    s32 pendingCommand;
    u8 pad830[0x848 - 0x830];
    s32 lookahead;
    s32 validBits;
    u8 pad850[0x858 - 0x850];
    s32 mpeg2;
} MpegBitReader;
/* mpeg_skip_decode_bits: Advance the decoder by bits through FDEC and refresh the 32-bit
 * lookahead. */
void mpeg_skip_decode_bits(MpegBitReader *decoder, s32 bits) {
    mpeg_skip_bits((u8 *)decoder, bits);
}
/* localdecomp:end mpeg_skip_decode_bits */

/* localdecomp:start mpeg_skip_macroblock */
typedef struct {
    u8 pad[0x1C];
    s32 predict;
    u8 pad20[0x120];
} MpegPrediction;

typedef struct {
    u8 pad[0x160];
    s32 pictureType;
    u8 pad164[0x20];
    s32 pictureStructure;
    u8 pad188[0x38];
    s32 resetPrediction;
    u8 pad1C4[0x4FC];
    MpegPrediction pics[1];
} MpegSkipState;

typedef struct {
    s32 firstX;
    s32 firstY;
    u8 pad8[8];
    s32 secondX;
    s32 secondY;
} MpegVectors;

extern char mpeg_intra_skip_error[];
extern s32 mpeg_report_error();

/* mpeg_skip_macroblock: Set motionType and fieldSelect for a skipped macroblock. Clear the low
 * flags bit and zero the P picture vectors. Return zero for an invalid skip in an I picture,
 * one otherwise. */
s32 mpeg_skip_macroblock(MpegSkipState *decoder, MpegVectors *vectors, s32 *motionType, s32 *fieldSelect, s32 *flags) {
    s32 valid;
    s32 bottomField;

    valid = 1;
    decoder->pics[*(s32 *)((u8 *)decoder + 0x820)].predict = 1;
    decoder->resetPrediction = 1;
    if (decoder->pictureType == 2) {
        vectors->secondY = 0;
        vectors->secondX = 0;
        vectors->firstY = 0;
        vectors->firstX = 0;
    }
    /* Frame pictures use frame prediction. Fields select the matching parity. */
    if (decoder->pictureStructure == 3) {
        *motionType = 2;
    } else {
        *motionType = 1;
        bottomField = decoder->pictureStructure == 2;
        fieldSelect[1] = bottomField;
        fieldSelect[0] = bottomField;
    }
    if (decoder->pictureType == 1) {
        mpeg_report_error(decoder, mpeg_intra_skip_error);
        valid = 0;
    }
    *flags &= ~1;
    return valid;
}
/* localdecomp:end mpeg_skip_macroblock */

/* mpeg_combine_block: Combine two sources into the destination macroblock when both prediction
 * and decoded data are present. */
ASM_FUNC("asm/mp_core/handwritten", func_00140218);
/* mpeg_copy_block: Write the destination macroblock from one source when the other is absent.
 * The code embeds its 0x00FF00FF masks and uses the trapping ADDI with MMI byte operations. */
ASM_FUNC("asm/mp_core/handwritten", func_00140308);

/* localdecomp:start mpeg_fetch_reference_blocks */
typedef struct {
    int scratchAddress;
    int pad4;
    int firstRow[4];
    int secondRow[4];
    u8 pad28[0x12C - 0x28];
    int pairCount;
    u8 pad130[0x140 - 0x130];
} MpegReferenceBlock;
typedef struct {
    u8 pad0[0x5A0];
    MpegReferenceBlock blocks[2];
    int active;
    u8 pad824[0x87C - 0x824];
    int bufferMode;
} MpegReferenceDma;
extern u64 mpeg_reference_tags[];
int func_0012CD60(void);
void func_0012CDB0(void);

/* tag_132D48: Pack address, tagId and quadwords into the low half of a DMA chain tag and return
 * it. */
static inline u64 tag_132D48(u32 address, int tagId, int quadwords)
{
    return ((u64)address << 32) | ((u64)tagId << 28) | (u64)quadwords;
}

/* mpeg_fetch_reference_blocks: Build a DMA chain for the active decoder block and start the
 * transfer to scratchpad in buffer mode zero. */
void mpeg_fetch_reference_blocks(MpegReferenceDma *decoder)
{
    u64 *tag;
    int i;
    int pairCount;
    int active;
    int restoreInterrupts;
    int unusedId;

    if (decoder->bufferMode == 0) {
        active = decoder->active;
        pairCount = decoder->blocks[active].pairCount;
        tag = (u64 *)(((u32)mpeg_reference_tags & 0x0FFFFFFF) | 0x20000000);
        for (i = 0; i < pairCount; i++) {
            /* Each reference spans 48 quadwords. Tag 0 ends the chain after the last pair. */
            tag[0] = tag_132D48(decoder->blocks[active].firstRow[i] & 0x0FFFFFFF, 3, 0x30);
            tag[2] = tag_132D48(decoder->blocks[active].secondRow[i] & 0x0FFFFFFF, i == pairCount - 1 ? 0 : 3, 0x30);
            tag += 4;
        }
        restoreInterrupts = func_0012CD60();
        CpuSync();
        *(volatile u32 *)0x1000D480 = decoder->blocks[decoder->active].scratchAddress;
        *(volatile u32 *)0x1000D430 = (u32)mpeg_reference_tags;
        *(volatile u32 *)0x1000D420 = 0;
        *(volatile u32 *)0x1000D400 = 0x105;
        if (restoreInterrupts) {
            func_0012CDB0();
        }
    }
}
/* localdecomp:end mpeg_fetch_reference_blocks */
