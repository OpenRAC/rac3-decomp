#include "common.h"
#include "structs/mp_mpeg_output.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_copy_macroblocks */
typedef struct {
    u8 pad0[0xEC];
    u32 output;
    u8 padF0[4];
    int outputHeight;
    int capacity;
    u8 padFC[0x184 - 0xFC];
    int pictureStructure;
} MpegDestination;
typedef struct {
    u32 base;
    u8 pad4[0xC - 4];
    int columns;
    int rows;
} MpegSource;
int func_0012CD60(void);
int func_0012CDB0(void);

/* mpeg_copy_macroblocks: Copy picture columns through scratchpad to the decoder output. Split
 * field data into two passes when an output height is supplied. */
void mpeg_copy_macroblocks(MpegDestination *decoder, MpegSource *picture)
{
    u32 src;
    u32 dst;
    int columnBytes;
    int quadwords;
    int stride;
    int passes;
    u32 base;
    int i;
    int j;
    int restoreInterrupts;
    u32 nextSource;
    u32 nextDestination;

    src = picture->base & 0x0FFFFFFF;
    base = decoder->output & 0x0FFFFFFF;
    if (decoder->pictureStructure == 3 || decoder->outputHeight == 0) {
        columnBytes = picture->rows * 0x180;
        quadwords = columnBytes >> 4;
        if (decoder->outputHeight) {
            stride = (decoder->outputHeight >> 4) * 0x180;
        } else {
            stride = columnBytes;
        }
        passes = 1;
    } else {
        stride = (decoder->outputHeight >> 4) * 0xC0;
        columnBytes = (picture->rows >> 1) * 0x180;
        quadwords = columnBytes >> 4;
        passes = 2;
    }
    for (i = 0; i < passes; i++) {
        dst = base;
        for (j = 0; j < picture->columns; j++) {
            restoreInterrupts = func_0012CD60();
            *(volatile u32 *)0x1000D480 = 0;
            *(volatile u32 *)0x1000D410 = src;
            *(volatile u32 *)0x1000D420 = quadwords;
            *(volatile u32 *)0x1000D400 = 0x101;
            if (restoreInterrupts) {
                func_0012CDB0();
            }
            nextSource = src + columnBytes;
            nextDestination = dst + stride;
            while (*(volatile u32 *)0x1000D400 & 0x100) {
            }
            restoreInterrupts = func_0012CD60();
            *(volatile u32 *)0x1000D080 = 0;
            *(volatile u32 *)0x1000D010 = dst;
            *(volatile u32 *)0x1000D020 = quadwords;
            *(volatile u32 *)0x1000D000 = 0x100;
            if (restoreInterrupts) {
                func_0012CDB0();
            }
            while (*(volatile u32 *)0x1000D000 & 0x100) {
            }
            while (*(volatile u32 *)0x1000D020) {
            }
            dst = nextDestination;
            src = nextSource;
        }
        base += decoder->capacity * 0xC0;
    }
}
/* localdecomp:end mpeg_copy_macroblocks */

extern s32 mpeg_report_error();
/* libmpeg: frame picture done (time stamps, flags, buffer size check, output); 2.9-ee-991111 */
typedef struct {
    u8 pad0[4];
    int width;
    int height;
    int columns;
    int rows;
    u8 pad14[4];
    long pts;
    long dts;
    int valid;
    int codingType;
    int structure;
    int progressiveSequence;
    int progressiveFrame;
    int topFirst;
    int repeatFirst;
    int displayX0;
    int displayX1;
    int displayX2;
    int displayY0;
    int displayY1;
    int displayY2;
    int widthPixels;
    int heightPixels;
} MpegFrame;
typedef struct {
    long presentationTime;
    long decodeTime;
    long flags;
} MpegFrameTime;
typedef struct {
    u8 pad0[0x10];
    MpegFrameTime ts[2];
} MpegFrameOutput;
typedef struct {
    u8 pad0[8];
    int outputState;
    u8 padC[0x8C - 0xC];
    int inferTime;
    long frameDuration;
    int lastPts;
    int roundingCount;
    long durationFields;
    u8 padA8[0xC0 - 0xA8];
    int firstOutput;
    int convert;
    int offsetX0;
    int offsetX1;
    int offsetX2;
    int offsetY0;
    int offsetY1;
    int offsetY2;
    int displayWidth;
    int displayHeight;
    u8 padE8[0xF0 - 0xE8];
    int outputWidth;
    int outputHeight;
    int capacity;
    u8 padFC[0x100 - 0xFC];
    long pendingPts;
    int timestampState;
    u8 pad10C[0x128 - 0x10C];
    int pictureIndex;
    u8 pad12C[0x834 - 0x12C];
    int outputReady;
    u8 pad838[0x868 - 0x838];
    MpegFrameOutput *handle;
} MpegFrameState;

/* ts_1439E0: Set pts, dts and flags for picture. The decoder can interpolate missing
 * presentation times and carry half ticks forward. */
static __inline__ void ts_1439E0(MpegFrameState *decoder, long *pts, long *dts, long *flags, MpegFrame *picture)
{
    int fields;
    int carry;
    int halfField;

    if (decoder->inferTime && picture->pts < 0 && decoder->lastPts >= 0) {
            fields = decoder->durationFields;
            halfField = fields & 1;
            { long oddDuration = decoder->frameDuration & 1; long oddCount = decoder->roundingCount & 1; carry = halfField & oddCount & oddDuration; }
            *pts = decoder->lastPts + ((int)((decoder->frameDuration * fields) >> 1) + carry);
            if (halfField & decoder->frameDuration) {
                decoder->roundingCount++;
            }
    } else {
        *pts = picture->pts;
    }
    if (decoder->timestampState == 2 && decoder->pendingPts >= 0) {
        *pts = decoder->pendingPts;
        decoder->timestampState = 0;
        decoder->pendingPts = -1;
    }
    *dts = picture->dts;
    *flags = (long)picture->progressiveSequence << 8 | (long)picture->progressiveFrame << 7 | (long)picture->topFirst << 6 | (long)picture->repeatFirst << 5 | (long)picture->structure << 3 | picture->codingType;
}

/* chk_1439E0: Return whether the decoder output fits picture by dimensions or total macroblock
 * count. Report a mismatch. */
static __inline__ int chk_1439E0(MpegFrameState *decoder, MpegFrame *picture)
{
    extern int debug_snprintf(char *, int, const char *, ...);
    extern char mpeg_output_size_format[];
    char message[0x100];
    int ok;

    if (decoder->outputHeight) {
        ok = decoder->outputWidth >= picture->width && decoder->outputHeight >= picture->height;
    } else {
        ok = decoder->capacity >= picture->columns * picture->rows;
    }
    if (!ok) {
        debug_snprintf(message, 0x100, mpeg_output_size_format, picture->width, picture->height);
        mpeg_report_error(decoder, message);
    }
    return ok;
}

/* localdecomp:start mpeg_present_frame */
/* mpeg_present_frame: Set decoder timestamps and display offsets from frame. Copy or convert a
 * valid frame that fits and signal output ready. */
void mpeg_present_frame(MpegFrameState *decoder, MpegFrame *frame, int unusedIndex)
{
    extern void mpeg_convert_picture();
    extern void mpeg_copy_macroblocks();
    extern u32 mpeg_frame_field_counts[];

    ts_1439E0(decoder, &decoder->handle->ts[0].presentationTime, &decoder->handle->ts[0].decodeTime, &decoder->handle->ts[0].flags, frame);
    decoder->lastPts = decoder->handle->ts[0].presentationTime;
    decoder->durationFields = mpeg_frame_field_counts[(int)(decoder->handle->ts[0].flags >> 5) & 0xF];
    decoder->displayWidth = frame->widthPixels;
    decoder->displayHeight = frame->heightPixels;
    decoder->offsetX0 = frame->displayX0;
    decoder->offsetX1 = frame->displayX1;
    decoder->offsetX2 = frame->displayX2;
    decoder->offsetY0 = frame->displayY0;
    decoder->offsetY1 = frame->displayY1;
    decoder->offsetY2 = frame->displayY2;
    if (chk_1439E0(decoder, frame) && frame->valid == 1) {
        if (decoder->convert) {
            mpeg_convert_picture(decoder, frame);
        } else {
            mpeg_copy_macroblocks(decoder, frame);
        }
        if (decoder->outputState != 2) {
            decoder->outputState = 2;
            decoder->firstOutput = decoder->pictureIndex;
        }
        decoder->outputReady = 1;
    }
}
/* localdecomp:end mpeg_present_frame */
typedef struct {
    u8 pad0[4];
    int width;
    int height;
    int columns;
    int rows;
    u8 pad14[4];
    long pts;
    long dts;
    int valid;
    int codingType;
    int structure;
    int progressiveSequence;
    int progressiveFrame;
    int topFirst;
    int repeatFirst;
    int displayX0;
    int displayX1;
    int displayX2;
    int displayY0;
    int displayY1;
    int displayY2;
    int widthPixels;
    int heightPixels;
} MpegField;
typedef struct {
    long presentationTime;
    long decodeTime;
    long flags;
} MpegFieldTime;
typedef struct {
    u8 pad0[0x10];
    MpegFieldTime ts[2];
} MpegFieldOutput;
typedef struct {
    u8 pad0[8];
    int outputState;
    u8 padC[0x8C - 0xC];
    int inferTime;
    long frameDuration;
    int lastPts;
    int roundingCount;
    long durationFields;
    u8 padA8[0xC0 - 0xA8];
    int firstOutput;
    int convert;
    int offsetX0;
    int offsetX1;
    int offsetX2;
    int offsetY0;
    int offsetY1;
    u8 padDC[0xE0 - 0xDC];
    int displayWidth;
    int displayHeight;
    u8 padE8[0xF0 - 0xE8];
    int outputWidth;
    int outputHeight;
    int capacity;
    u8 padFC[0x100 - 0xFC];
    long pendingPts;
    int timestampState;
    u8 pad10C[0x128 - 0x10C];
    int pictureIndex;
    u8 pad12C[0x184 - 0x12C];
    int pictureStructure;
    u8 pad188[0x834 - 0x188];
    int outputReady;
    u8 pad838[0x868 - 0x838];
    MpegFieldOutput *handle;
} MpegFieldState;
extern char mpeg_output_size_format[];
extern int debug_snprintf(char *, int, const char *, ...);
void mpeg_convert_picture();
void mpeg_copy_macroblocks();

/* ts_143CA0: Set pts, dts and flags for picture. The decoder can interpolate missing
 * presentation times and carry half ticks forward. */
static inline void ts_143CA0(MpegFieldState *decoder, long *pts, long *dts, long *flags, MpegField *picture)
{
    long t;
    int fields;
    int carry;
    int halfField;

    if (decoder->inferTime && picture->pts < 0 && decoder->lastPts >= 0) {
            fields = decoder->durationFields;
            halfField = fields & 1;
            { long oddDuration = decoder->frameDuration & 1; long oddCount = decoder->roundingCount & 1; carry = halfField & oddCount & oddDuration; }
            *pts = decoder->lastPts + ((int)((decoder->frameDuration * fields) >> 1) + carry);
            if (halfField & decoder->frameDuration) {
                decoder->roundingCount++;
            }
    } else {
        *pts = picture->pts;
    }
    if (decoder->timestampState == 2 && decoder->pendingPts >= 0) {
        *pts = decoder->pendingPts;
        decoder->timestampState = 0;
        decoder->pendingPts = -1;
    }
    *dts = picture->dts;
    *flags = (long)picture->progressiveSequence << 8 | (long)picture->progressiveFrame << 7 | (long)picture->topFirst << 6 | (long)picture->repeatFirst << 5 | (long)picture->structure << 3 | picture->codingType;
}

/* chk_143CA0: Return whether the decoder output fits picture by dimensions or total macroblock
 * count. Report a mismatch. */
static inline int chk_143CA0(MpegFieldState *decoder, MpegField *picture)
{
    char message[0x100];
    int ok;

    if (decoder->outputHeight) {
        ok = decoder->outputWidth >= picture->width && decoder->outputHeight >= picture->height;
    } else {
        ok = decoder->capacity >= picture->columns * picture->rows;
    }
    if (!ok) {
        debug_snprintf(message, 0x100, mpeg_output_size_format, picture->width, picture->height);
        mpeg_report_error(decoder, message);
    }
    return ok;
}

/* localdecomp:start mpeg_output_fields */
/* mpeg_output_fields: Order first and second fields for display and stamp both. Output them
 * together through the decoder using twice the field height. unusedIndex is ignored. */
void mpeg_output_fields(MpegFieldState *decoder, MpegField *first, MpegField *second, int unusedIndex)
{
    int orderFlag;
    MpegField *top;
    MpegField *bottom;

    orderFlag = 0;
    if (decoder->pictureStructure == 2) {
        top = first;
        bottom = second;
        orderFlag = 0x40;
    } else {
        top = second;
        bottom = first;
    }
    ts_143CA0(decoder, &decoder->handle->ts[0].presentationTime, &decoder->handle->ts[0].decodeTime, &decoder->handle->ts[0].flags, top);
    decoder->lastPts = decoder->handle->ts[0].presentationTime;
    decoder->durationFields = 1;
    ts_143CA0(decoder, &decoder->handle->ts[1].presentationTime, &decoder->handle->ts[1].decodeTime, &decoder->handle->ts[1].flags, bottom);
    decoder->lastPts = decoder->handle->ts[1].presentationTime;
    decoder->durationFields = 1;
    decoder->handle->ts[0].flags |= orderFlag;
    decoder->handle->ts[1].flags |= orderFlag;
    decoder->displayWidth = top->widthPixels;
    decoder->displayHeight = top->heightPixels;
    decoder->offsetX0 = top->displayX0;
    decoder->offsetX1 = bottom->displayX1;
    decoder->offsetY0 = top->displayY0;
    decoder->offsetY1 = bottom->displayY1;
    if (chk_143CA0(decoder, first) && first->valid == 1 && second->valid == 1) {
        first->rows <<= 1;
        if (decoder->convert) {
            mpeg_convert_picture(decoder, first);
        } else {
            mpeg_copy_macroblocks(decoder, first);
        }
        first->rows >>= 1;
        if (decoder->outputState != 2) {
            decoder->outputState = 2;
            decoder->firstOutput = decoder->pictureIndex;
        }
        decoder->outputReady = 1;
    }
}
/* localdecomp:end mpeg_output_fields */

/* localdecomp:start mpeg_flush_picture */
extern s32 mpeg_report_error();
typedef struct {
    u8 pad0[8];
    int outputState;
    u8 padC[0x40 - 0xC];
    MpegDecoder *decoder;
} MpegHandle;
extern char mpeg_unpaired_field_message[];
extern void mpeg_present_frame(MpegFrameState *, MpegFrame *, int);
extern void mpeg_output_fields(MpegFieldState *, MpegField *, MpegField *, int);

/* mpeg_flush_picture: Drain the last reference picture from handle at sequence end. Return 1 if
 * pending output was handled or 0 if idle. */
int mpeg_flush_picture(MpegHandle *handle)
{
    MpegDecoder *decoder;
    int hadPicture;
    int pictureIndex;

    decoder = handle->decoder;
    hadPicture = 0;
    if (decoder->pendingCount != 0 && decoder->outputState != 0) {
        pictureIndex = decoder->pictureIndex;
        if (decoder->secondField) {
            mpeg_report_error(decoder, mpeg_unpaired_field_message, pictureIndex);
        } else if (decoder->pictureStructure == 3) {
            mpeg_present_frame(decoder, decoder->futureFrame, pictureIndex - 1);
        } else {
            mpeg_output_fields((MpegOutputState *)decoder, decoder->futureTop, decoder->futureBottom, pictureIndex - 1);
        }
        hadPicture = 1;
        decoder->secondField = 0;
        handle->outputState = decoder->pictureIndex - decoder->firstOutput;
        decoder->pendingCount = 0;
    }
    return hadPicture;
}
/* localdecomp:end mpeg_flush_picture */

/* localdecomp:start mpeg_output_in_display_order */
extern void mpeg_present_frame(MpegFrameState *, MpegFrame *, int);
extern void mpeg_output_fields(MpegFieldState *, MpegField *, MpegField *, int);
typedef struct {
    u8 pad0[0x108];
    s32 timestampState;
    u8 pad10C[0x160 - 0x10C];
    s32 pictureType;
    u8 pad164[0x184 - 0x164];
    s32 pictureStructure;
    u8 pad188[0x1C8 - 0x188];
    s32 pastFrame;
    u8 pad1CC[0x1D4 - 0x1CC];
    s32 bFrame;
    u8 pad1D8[0x1D8 - 0x1D8];
    s32 pastTop;
    u8 pad1DC[0x1E4 - 0x1DC];
    s32 bTop;
    u8 pad1E8[0x1E8 - 0x1E8];
    s32 pastBottom;
    u8 pad1EC[0x1F4 - 0x1EC];
    s32 bBottom;
} MpegDisplayOrder;

/* mpeg_output_in_display_order: When pendingCount is nonzero, output the B picture or the older
 * reference at pictureIndex minus one. Advance the decoder's pending timestamp state. */
void mpeg_output_in_display_order(MpegDisplayOrder *decoder, s32 pictureIndex, s32 pendingCount) {
    s32 first;
    s32 second;

    if (pendingCount != 0) {
        if (decoder->pictureStructure == 3) {
            if (decoder->pictureType == 3) {
                first = decoder->bFrame;
            } else {
                first = decoder->pastFrame;
            }
            mpeg_present_frame((MpegDecoder *)decoder, first, pictureIndex - 1);
        } else {
            if (decoder->pictureType == 3) {
                first = decoder->bTop;
                second = decoder->bBottom;
            } else {
                first = decoder->pastTop;
                second = decoder->pastBottom;
            }
            mpeg_output_fields((MpegOutputState *)decoder, (MpegPicture *)first, (MpegPicture *)second, pictureIndex - 1);
        }
    }
    if (decoder->timestampState == 1) {
        decoder->timestampState = 2;
    }
}
/* localdecomp:end mpeg_output_in_display_order */
