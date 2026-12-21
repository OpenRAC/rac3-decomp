#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void mpeg_byte_align(void *s);
void mpeg_skip_start_code(void *s);
extern void mpeg_skip_header_bits();
extern void mpeg_read_extensions();
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_read_extensions */
/* libmpeg: walk the extension and user data start codes (0x1B5 / 0x1B2); 2.9-ee-991111 */
typedef struct { u8 pad[0x878]; s32 aborted; } MpegExtensionState;
typedef struct { void (*handlers[11])(MpegExtensionState *); } MpegExtensionTable;

extern void mpeg_byte_align_00142078(MpegExtensionState *);
extern void mpeg_skip_start_code_00142078(MpegExtensionState *);
extern void mpeg_skip_header_bits_00142078(MpegExtensionState *, s32);
extern s32 mpeg_peek_bits_00142078(MpegExtensionState *, s32);
extern u32 mpeg_read_bits_00142078(MpegExtensionState *, s32);
extern u8 mpeg_extension_handlers[];

/* next_1349F8: Byte-align the decoder, then search for the 24-bit start code prefix or an
 * abort. */
static __inline__ void next_1349F8(MpegExtensionState *decoder) {
    mpeg_byte_align_00142078(decoder);
    while (mpeg_peek_bits_00142078(decoder, 0x18) != 1) {
        if (decoder->aborted != 0) {
            break;
        }
        mpeg_skip_header_bits_00142078(decoder, 8);
    }
}

/* mpeg_read_extensions: Walk the decoder's extension and user data sections. Dispatch
 * extensions by ID and leave the next header in lookahead. */
void mpeg_read_extensions(MpegExtensionState *decoder) {
    MpegExtensionTable table = *(MpegExtensionTable *)mpeg_extension_handlers;
    s32 startCode;

    next_1349F8(decoder);
    while ((startCode = mpeg_peek_bits_00142078(decoder, 0x20)) == 0x1B5 || startCode == 0x1B2) {
        if (startCode == 0x1B5) {
            u32 extensionId;
            mpeg_skip_start_code_00142078(decoder);
            extensionId = mpeg_read_bits_00142078(decoder, 4);
            /* Unknown IDs use the reserved slot at index zero. */
            extensionId = extensionId > 10 ? 0 : extensionId;
            table.handlers[extensionId](decoder);
            next_1349F8(decoder);
        } else {
            mpeg_skip_start_code_00142078(decoder);
            next_1349F8(decoder);
        }
    }
}
/* localdecomp:end mpeg_read_extensions */

/* localdecomp:start mpeg_sync_header */
typedef struct {
    u8 pad0[0x82C];
    int commandClass;
    u8 pad830[0x868 - 0x830];
    int handle;
    u8 pad86C[0x878 - 0x86C];
    int aborted;
} MpegWait;
/* mpeg_sync_header: Service the decoder while the IPU is busy and its error bit is clear so the
 * header parser can issue another command. */
void mpeg_sync_header(MpegWait *decoder) {
    if ((*(volatile u32 *)0x10002010 & 0x80004000) == 0x80000000) {
        ipu_wait_idle(decoder);
    }
}
/* localdecomp:end mpeg_sync_header */

/* localdecomp:start mpeg_skip_header_bits */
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
/* mpeg_skip_header_bits: Skip bits in the decoder's header stream and refill lookahead with
 * FDEC. */
void mpeg_skip_header_bits(MpegBitReader *decoder, s32 bits) {
    mpeg_skip_bits((u8 *)decoder, bits);
}
/* localdecomp:end mpeg_skip_header_bits */

/* localdecomp:start mpeg_next_picture_header */
typedef struct {
    u8 pad0[0x160];
    s32 pictureType;
    u8 pad164[0x838 - 0x164];
    long pts;
    long dts;
    u8 pad848[0x868 - 0x848];
    s32 handle;
    u8 pad86C[0x878 - 0x86C];
    s32 aborted;
} MpegHeaderState;

typedef struct {
    s32 type;
    s32 pad4;
    long presentationTime;
    long decodeTime;
} MpegTimestampEvent;

extern void mpeg_byte_align_00142288();
extern void mpeg_skip_header_bits();
extern s32 mpeg_peek_bits_00142288();
extern u32 mpeg_read_bits();
extern void mpeg_read_sequence_header();
extern void mpeg_read_group_header();
extern void mpeg_read_picture_header();
extern s32 mpeg_dispatch_callback(s32, s32 *);

/* mpeg_next_picture_header: Parse sequence and group headers until a picture starts. Fetch its
 * timestamps from decoder callback 5. Return the picture type, zero at sequence end or -1 on
 * abort. */
s32 mpeg_next_picture_header(MpegHeaderState *decoder)
{
    MpegTimestampEvent event;

    for (;;) {
        if (decoder->aborted != 0) {
            return -1;
        }
        mpeg_byte_align_00142288(decoder);
        while (mpeg_peek_bits_00142288(decoder, 0x18) != 1 && decoder->aborted == 0) {
            mpeg_skip_header_bits(decoder, 8);
        }
        switch (mpeg_read_bits(decoder, 0x20)) {
        case 0x1B3:
            mpeg_read_sequence_header(decoder);
            break;
        case 0x1B7:
            return 0;
        case 0x1B8:
            mpeg_read_group_header(decoder);
            break;
        case 0x100:
            mpeg_read_picture_header(decoder);
            event.type = 5;
            event.presentationTime = -1;
            event.decodeTime = -1;
            mpeg_dispatch_callback(decoder->handle, (s32 *)&event);
            decoder->pts = event.presentationTime;
            decoder->dts = event.decodeTime;
            return decoder->pictureType;
        }
    }
}
/* localdecomp:end mpeg_next_picture_header */

/* localdecomp:start mpeg_skip_start_code */
extern void mpeg_skip_header_bits();
/* mpeg_skip_start_code: Consume all 32 bits of the start code already identified in decoder
 * lookahead. */
void mpeg_skip_start_code(void *decoder) {
    mpeg_skip_header_bits(decoder, 0x20);
}
/* localdecomp:end mpeg_skip_start_code */

/* localdecomp:start mpeg_byte_align */
extern void mpeg_skip_header_bits();
typedef struct {
    u8 pad0[0x828];
    s32 needBits;
    u32 commandClass;
    u8 pad830[0x850 - 0x830];
    u32 loadIntra;
    u32 loadNonIntra;
} MpegQuantizers;
extern void mpeg_sync_header_001423E8(MpegQuantizers *);
/* mpeg_byte_align: Skip the remaining bits of the current decoder byte using the low three bits
 * of IPU_BP. */
void mpeg_byte_align(void *decoder) {
    s32 paddingBits;
    mpeg_sync_header_001423E8(decoder);
    paddingBits = (-(*(volatile s32 *)0x10002020 & 7)) & 7;
    if (paddingBits != 0) {
        mpeg_skip_header_bits(decoder, paddingBits);
        return;
    }
}
/* localdecomp:end mpeg_byte_align */

/* localdecomp:start mpeg_read_display_extension */
extern u32 mpeg_read_bits();

typedef struct {
    u8 pad[0x154];
    s32 matrixCoefficients;
    s32 displayWidth;
    s32 displayHeight;
} MpegDisplayExtension;

/* mpeg_read_display_extension: Record optional color matrix coefficients and the two 14-bit
 * display dimensions in the decoder. */
void mpeg_read_display_extension(MpegDisplayExtension *decoder) {
    mpeg_read_bits(decoder, 3);
    if (mpeg_read_bits(decoder, 1)) {
        mpeg_read_bits(decoder, 8);
        mpeg_read_bits(decoder, 8);
        decoder->matrixCoefficients = mpeg_read_bits(decoder, 8);
    }
    decoder->displayWidth = mpeg_read_bits(decoder, 14);
    mpeg_read_bits(decoder, 1);
    decoder->displayHeight = mpeg_read_bits(decoder, 14);
}
/* localdecomp:end mpeg_read_display_extension */

/* localdecomp:start mpeg_read_copyright_extension */
extern u32 mpeg_read_bits();
/* mpeg_read_copyright_extension: Consume the decoder's copyright fields and marker bits. Return
 * the final 22 bits of the copyright number. */
u32 mpeg_read_copyright_extension(void *decoder) {
    mpeg_read_bits(decoder, 1);
    mpeg_read_bits(decoder, 8);
    mpeg_read_bits(decoder, 1);
    mpeg_read_bits(decoder, 7);
    mpeg_read_bits(decoder, 1);
    mpeg_read_bits(decoder, 0x14);
    mpeg_read_bits(decoder, 1);
    mpeg_read_bits(decoder, 0x16);
    mpeg_read_bits(decoder, 1);
    return mpeg_read_bits(decoder, 0x16);
}
/* localdecomp:end mpeg_read_copyright_extension */

/* localdecomp:start mpeg_read_picture_offsets */
typedef struct {
    u8 pad0[0x14C];
    s32 progressiveSequence;
    u8 pad150[0x184 - 0x150];
    s32 pictureStructure;
    s32 topFieldFirst;
    u8 pad18C[0x194 - 0x18C];
    s32 repeatFirstField;
    u8 pad198[0x19C - 0x198];
    s32 horizontal[3];
    s32 vertical[3];
} MpegDisplayOffsets;

extern u32 mpeg_read_bits();

/* mpeg_read_picture_offsets: Read one display offset pair per displayed field or frame. Decoder
 * repeat and field order flags select one to three pairs. */
void mpeg_read_picture_offsets(MpegDisplayOffsets *decoder)
{
    s32 count;
    s32 i;

    if (decoder->progressiveSequence != 0) {
        if (decoder->repeatFirstField != 0) {
            count = decoder->topFieldFirst ? 3 : 2;
        } else {
            count = 1;
        }
    } else {
        if (decoder->pictureStructure != 3) {
            count = 1;
        } else {
            count = decoder->repeatFirstField ? 3 : 2;
        }
    }
    for (i = 0; i < count; i++) {
        decoder->horizontal[i] = mpeg_read_bits(decoder, 16);
        mpeg_read_bits(decoder, 1);
        decoder->vertical[i] = mpeg_read_bits(decoder, 16);
        mpeg_read_bits(decoder, 1);
    }
}
/* localdecomp:end mpeg_read_picture_offsets */
TEXT_FILL(1);
