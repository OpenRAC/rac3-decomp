#include "common.h"
#include "structs/mp_core_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 mpeg_read_slice();
extern void mpeg_start_ipu_output();
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_start_ipu_output */
/* libmpeg/libipu: IPU command word from the sync value; 2.9-ee-991111 */
extern s32 func_0012CD60(void);
extern void func_0012CDB0_00141238(void);
/* Start DMA from the IPU to destination for bytes divided by 16 quadwords. */
void mpeg_start_ipu_output(s32 destination, s32 bytes) {
    u32 dmaAddress;
    s32 restoreInterrupts;

    dmaAddress = destination;
    restoreInterrupts = func_0012CD60();
    /* Scratchpad addresses use the DMA address high bit. */
    if ((dmaAddress >> 28) == 7) {
        dmaAddress &= 0xFFFFFFF;
        dmaAddress |= 0x80000000;
    } else {
        dmaAddress &= 0xFFFFFFF;
    }
    *(volatile u32 *)0x1000B010 = dmaAddress;
    *(volatile s32 *)0x1000B020 = bytes >> 4;
    *(volatile u32 *)0x1000B000 = 0x100;
    if (restoreInterrupts) {
        func_0012CDB0_00141238();
    }
}
/* localdecomp:end mpeg_start_ipu_output */

/* localdecomp:start mpeg_read_slice */
typedef struct {
    u8 pad0[0x12C];
    int codeError;
    u8 pad130[0x13C - 0x130];
    int columns;
    u8 pad140[0x1C0 - 0x140];
    int resetPrediction;
    int quantizerScale;
    u8 pad1C8[0x878 - 0x1C8];
    int aborted;
} MpegSlice;
void mpeg_byte_align(void *s);
void mpeg_skip_start_code(void *s);
int mpeg_peek_bits_00141238(void *s, int n);
int mpeg_read_bits_001412D8(void *s, int n);
void mpeg_skip_header_bits_001412D8(void *s, int n);
int mpeg_address_increment(void *s);
void mpeg_format_error(void *s, char *fmt, int x);
extern s32 mpeg_report_error();
extern char mpeg_bad_slice_code_format[];
extern char mpeg_bad_increment_message[];

/*
 * Locate a slice in the decoder, set macroblock and increment and clear motion predictors.
 * unusedCount is ignored. Return 2 for a bad start code, 1 for a bad increment or 0 on success.
 */
int mpeg_read_slice(MpegSlice *decoder, int unusedCount, int *macroblock, int *increment, struct MpegReadSlicePredictors *predictors)
{
    int code;
    int advance;

    decoder->codeError = 0;
    mpeg_byte_align(decoder);
    while (mpeg_peek_bits_00141238(decoder, 0x18) != 1 && decoder->aborted == 0) {
        mpeg_skip_header_bits_001412D8(decoder, 8);
    }
    code = mpeg_peek_bits_00141238(decoder, 0x20);
    /* Slice start codes run from 0x101 through 0x1AF. */
    if ((u32)(code - 0x101) >= 0xAF) {
        mpeg_format_error(decoder, mpeg_bad_slice_code_format, code);
        return 2;
    }
    mpeg_skip_start_code(decoder);
    decoder->quantizerScale = mpeg_read_bits_001412D8(decoder, 5);
    if (mpeg_read_bits_001412D8(decoder, 1)) {
        mpeg_read_bits_001412D8(decoder, 1);
        mpeg_skip_header_bits_001412D8(decoder, 7);
        while (mpeg_read_bits_001412D8(decoder, 1)) {
            mpeg_skip_header_bits_001412D8(decoder, 8);
        }
    }
    advance = mpeg_address_increment(decoder);
    *increment = advance;
    if (decoder->codeError) {
        mpeg_report_error(decoder, mpeg_bad_increment_message);
        return 1;
    }
    *macroblock = ((code & 0xFF) - 1) * decoder->columns + advance - 1;
    *increment = 1;
    decoder->resetPrediction = 1;
    predictors->unk_14 = 0;
    predictors->unk_10 = 0;
    predictors->unk_04 = 0;
    predictors->unk_00 = 0;
    predictors->unk_1C = 0;
    predictors->unk_18 = 0;
    predictors->unk_0C = 0;
    predictors->unk_08 = 0;
    return 0;
}
/* localdecomp:end mpeg_read_slice */

/* localdecomp:start mpeg_resize_frames */
typedef struct {
    s32 base;
    s32 width;
    s32 height;
    s32 columns;
    s32 rows;
    u8 pad14[0x68 - 0x14];
} MpegFrameView;

typedef struct {
    u8 pad0[0x10C];
    u32 firstBuffer;
    u32 secondBuffer;
    u32 thirdBuffer;
    s32 arena[3];
    s32 arenaTail;
    u8 pad128[0x134 - 0x128];
    s32 codedWidth;
    s32 codedHeight;
    s32 macroblockColumns;
    s32 macroblockRows;
    u8 pad144[0x14C - 0x144];
    s32 progressiveSequence;
    s32 chromaFormat;
    s32 matrixCoefficients;
    u8 pad158[0x184 - 0x158];
    s32 pictureStructure;
    s32 topFieldFirst;
    s32 framePredDct;
    u8 pad190[0x198 - 0x190];
    s32 progressiveFrame;
    u8 pad19C[0x1F8 - 0x19C];
    MpegFrameView views[9];
    u8 pad5A0[0x858 - 0x5A0];
    s32 mpeg2;
    u8 pad85C[0x87C - 0x85C];
    s32 bufferMode;
} MpegSequence;

typedef struct {
    s32 frameWidth;
    s32 frameHeight;
    u8 pad8[0x40 - 8];
    MpegSequence *sequence;
} MpegHandle;

extern void mpeg_rewind_arena();
extern u32 mpeg_alloc_aligned();

/* Store the view dimensions in pixels and in 16 by 16 macroblocks. */
static __inline__ void setfb_133DF8(MpegFrameView *view, s32 width, s32 height)
{
    view->width = width;
    view->height = height;
    view->columns = width >> 4;
    view->rows = height >> 4;
}

/*
 * Round the coded dimensions to whole macroblocks. When the size changes, rebuild the handle's
 * three frame buffers and both field views of each.
 */
void mpeg_resize_frames(MpegHandle *handle)
{
    MpegSequence *sequence;
    s32 mpeg2;
    s32 width;
    s32 height;
    u32 frameBytes;
    u32 firstBase;
    u32 secondBase;
    u32 thirdBase;
    s32 macroblockBytes;
    s32 rows;

    sequence = handle->sequence;
    mpeg2 = sequence->mpeg2;
    if (mpeg2 == 0) {
        sequence->pictureStructure = 3;
        sequence->progressiveSequence = 1;
        sequence->chromaFormat = 1;
        sequence->progressiveFrame = 1;
        sequence->framePredDct = 1;
        sequence->matrixCoefficients = 5;
    }
    sequence->macroblockColumns = (sequence->codedWidth + 15) >> 4;
    if (mpeg2 != 0 && sequence->progressiveSequence == 0) {
        rows = ((sequence->codedHeight + 31) >> 5) << 1;
    } else {
        rows = (sequence->codedHeight + 15) >> 4;
    }
    sequence->macroblockRows = rows;
    height = rows << 4;
    width = sequence->macroblockColumns << 4;
    if (width == handle->frameWidth && height == handle->frameHeight) {
        return;
    }
    /* Each 4:2:0 macroblock has 256 luma and 128 chroma bytes. */
    macroblockBytes = 0x180;
    handle->frameWidth = width;
    handle->frameHeight = height;
    frameBytes = (u32)(width * (height * macroblockBytes)) >> 8;
    mpeg_rewind_arena(sequence->arena);
    sequence->firstBuffer = mpeg_alloc_aligned(sequence, sequence->arena, frameBytes, 0x40);
    sequence->secondBuffer = mpeg_alloc_aligned(sequence, sequence->arena, frameBytes, 0x40);
    sequence->thirdBuffer = mpeg_alloc_aligned(sequence, sequence->arena, frameBytes, 0x40);
    if (sequence->bufferMode == 0) {
        s32 fieldBytes;
        firstBase = (sequence->firstBuffer & 0x0FFFFFFF) | 0x20000000;
        secondBase = (sequence->secondBuffer & 0x0FFFFFFF) | 0x20000000;
        thirdBase = (sequence->thirdBuffer & 0x0FFFFFFF) | 0x20000000;
        fieldBytes = handle->frameWidth * handle->frameHeight / 512 * macroblockBytes;
        sequence->views[0].base = firstBase;
        sequence->views[1].base = secondBase;
        sequence->views[2].base = thirdBase;
        sequence->views[3].base = firstBase;
        sequence->views[4].base = secondBase;
        sequence->views[5].base = thirdBase;
        sequence->views[6].base = firstBase + fieldBytes;
        sequence->views[7].base = secondBase + fieldBytes;
        sequence->views[8].base = thirdBase + fieldBytes;
    } else if (sequence->bufferMode == 1) {
        s32 fieldBytes;
        fieldBytes = handle->frameWidth * handle->frameHeight / 512 * macroblockBytes;
        sequence->views[0].base = sequence->firstBuffer;
        sequence->views[1].base = sequence->secondBuffer;
        sequence->views[2].base = sequence->thirdBuffer;
        sequence->views[3].base = sequence->firstBuffer;
        sequence->views[4].base = sequence->secondBuffer;
        sequence->views[5].base = sequence->thirdBuffer;
        sequence->views[6].base = sequence->firstBuffer + fieldBytes;
        sequence->views[7].base = sequence->secondBuffer + fieldBytes;
        sequence->views[8].base = sequence->thirdBuffer + fieldBytes;
    }
    setfb_133DF8(&sequence->views[0], width, height);
    setfb_133DF8(&sequence->views[1], width, height);
    setfb_133DF8(&sequence->views[2], width, height);
    setfb_133DF8(&sequence->views[3], width, height / 2);
    setfb_133DF8(&sequence->views[4], width, height / 2);
    setfb_133DF8(&sequence->views[5], width, height / 2);
    setfb_133DF8(&sequence->views[6], width, height / 2);
    setfb_133DF8(&sequence->views[7], width, height / 2);
    setfb_133DF8(&sequence->views[8], width, height / 2);
}
/* localdecomp:end mpeg_resize_frames */
