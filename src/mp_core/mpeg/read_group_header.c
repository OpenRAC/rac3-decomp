#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_read_group_header */
/* mpeg_read_group_header: Advance the decoder's picture number base for a new group. Skip the
 * time code and read the closed group and broken link bits before extensions. */
void mpeg_read_group_header(u8 *decoder) {
    *(s32 *)(decoder + 0xFC) = 0;
    *(s32 *)(decoder + 0x864) = 1;
    *(s32 *)(decoder + 0x85C) = *(s32 *)(decoder + 0x860) + 1;
    mpeg_read_bits(decoder, 1);
    mpeg_read_bits(decoder, 5);
    mpeg_read_bits(decoder, 6);
    mpeg_read_bits(decoder, 1);
    mpeg_read_bits(decoder, 6);
    mpeg_read_bits(decoder, 6);
    *(s32 *)(decoder + 0x1B4) = mpeg_read_bits(decoder, 1);
    *(s32 *)(decoder + 0x1B8) = mpeg_read_bits(decoder, 1);
    mpeg_read_extensions(decoder);
}
/* localdecomp:end mpeg_read_group_header */

/* localdecomp:start mpeg_read_picture_header */
typedef struct {
    u8 pad0[0x160];
    s32 pictureType;
    s32 fullPelForward;
    s32 forwardCode;
    s32 fullPelBackward;
    s32 backwardCode;
    u8 pad174[0x1BC - 0x174];
    s32 pictureNumber;
    u8 pad1C0[0x85C - 0x1C0];
    s32 groupBase;
    s32 lastPicture;
    s32 newGroup;
} MpegPictureHeader;

extern u32 mpeg_read_bits();
extern void mpeg_skip_header_bits();
extern void mpeg_read_extensions();

/* mpeg_read_picture_header: Read the decoder's picture type and motion codes. Combine the
 * 10-bit temporal reference with the group base for display order. */
void mpeg_read_picture_header(MpegPictureHeader *decoder)
{
    s32 temporalReference;
    s32 wrapped;
    s32 previousReference;

    temporalReference = mpeg_read_bits(decoder, 10);
    decoder->pictureType = mpeg_read_bits(decoder, 3);
    mpeg_read_bits(decoder, 16);
    if (decoder->pictureType == 2 || decoder->pictureType == 3) {
        decoder->fullPelForward = mpeg_read_bits(decoder, 1);
        decoder->forwardCode = mpeg_read_bits(decoder, 3);
    }
    if (decoder->pictureType == 3) {
        decoder->fullPelBackward = mpeg_read_bits(decoder, 1);
        decoder->backwardCode = mpeg_read_bits(decoder, 3);
    }
    while (mpeg_read_bits(decoder, 1) != 0) {
        mpeg_skip_header_bits(decoder, 8);
    }
    mpeg_read_extensions(decoder);
    wrapped = 0;
    previousReference = 0;
    if (decoder->pictureType != 3 && temporalReference != 0) {
        if (temporalReference < 0) {
            wrapped = decoder->newGroup == 0;
        }
        decoder->newGroup = 0;
        previousReference = temporalReference;
    }
    decoder->pictureNumber = decoder->groupBase + temporalReference;
    if (wrapped && previousReference >= temporalReference) {
        decoder->pictureNumber += 0x400;
    }
    decoder->lastPicture = (decoder->lastPicture < decoder->pictureNumber) ? decoder->pictureNumber : decoder->lastPicture;
}
/* localdecomp:end mpeg_read_picture_header */

/* localdecomp:start mpeg_read_sequence_extension */
typedef struct {
    u8 pad0[0x134];
    u32 codedWidth;
    u32 codedHeight;
    u8 pad13C[0x144 - 0x13C];
    int bitRate;
    int vbvSize;
    int progressiveSequence;
    int chromaFormat;
    u8 pad154[0x858 - 0x154];
    int mpeg2;
} MpegSequenceExtension;
extern char mpeg_chroma_format_error[];
extern char mpeg_profile_level_error[];
int mpeg_read_bits_00141C28(void *s, int n);
extern s32 mpeg_report_error();

/* mpeg_read_sequence_extension: Switch the decoder to MPEG-2, check chroma format and profile,
 * then extend the dimensions, bit rate and VBV size. */
void mpeg_read_sequence_extension(MpegSequenceExtension *decoder)
{
    u32 bits;
    u32 profileLevel;
    u32 widthHigh;
    u32 heightHigh;
    u32 rateHigh;
    u32 bufferHigh;

    decoder->mpeg2 = 1;
    *(u32 *)0x10002010 &= ~0x800000;
    bits = (u32)mpeg_read_bits_00141C28(decoder, 0x1C);
    rateHigh = (bits >> 1) & 0xFFF;
    decoder->chromaFormat = (bits >> 17) & 3;
    heightHigh = (bits >> 13) & 3;
    widthHigh = (bits >> 15) & 3;
    if (decoder->chromaFormat != 1) {
        mpeg_report_error(decoder, mpeg_chroma_format_error);
    }
    decoder->progressiveSequence = (bits >> 19) & 1;
    profileLevel = bits >> 20;
    bufferHigh = (u32)mpeg_read_bits_00141C28(decoder, 0x10) >> 8;
    if (profileLevel != 0x48 && profileLevel != 0x58 && profileLevel != 0x44) {
        mpeg_report_error(decoder, mpeg_profile_level_error);
    }
    decoder->codedWidth = (widthHigh << 12) | (decoder->codedWidth & 0xFFF);
    decoder->codedHeight = (heightHigh << 12) | (decoder->codedHeight & 0xFFF);
    decoder->bitRate += rateHigh << 18;
    decoder->vbvSize += bufferHigh << 10;
}
/* localdecomp:end mpeg_read_sequence_extension */

/* localdecomp:start mpeg_read_matrix_extension */
/* libmpeg: sequence extension flags (two IPU setup commands, two checks); 2.9-ee-991111 */
typedef struct {
    u8 pad0[0x828];
    s32 needBits;           /* 0x828 */
    u32 commandClass;           /* 0x82C */
    u8 pad830[0x850 - 0x830];
    u32 loadIntra;           /* 0x850 */
    u32 loadNonIntra;           /* 0x854 */
} MpegQuantizers;

extern u32 mpeg_read_bits();
extern void mpeg_sync_header_00141AE0(MpegQuantizers *);
extern s32 mpeg_report_error();
extern char mpeg_chroma_intra_error[];
extern char mpeg_chroma_non_intra_error[];

/* cmd_1346E8: Write command and record its class for the decoder's next bit read. */
static __inline__ void cmd_1346E8(MpegQuantizers *decoder, u32 command) {
    *(volatile u32 *)0x10002000 = command;
    decoder->commandClass = command & 0xF0000000;
    if (decoder->commandClass == 0x20000000 || decoder->commandClass == 0x30000000 || decoder->commandClass == 0x40000000) {
        decoder->needBits = 0;
    } else {
        decoder->needBits = 1;
    }
}

/* mpeg_read_matrix_extension: Load replacement intra and non-intra quantizers into the
 * decoder's IPU. Report unsupported chroma matrices. */
void mpeg_read_matrix_extension(MpegQuantizers *decoder) {
    if ((decoder->loadIntra = mpeg_read_bits(decoder, 1)) != 0) {
        mpeg_sync_header_00141AE0(decoder);
        cmd_1346E8(decoder, 0x50000000);
        mpeg_sync_header_00141AE0(decoder);
    }
    if ((decoder->loadNonIntra = mpeg_read_bits(decoder, 1)) != 0) {
        mpeg_sync_header_00141AE0(decoder);
        cmd_1346E8(decoder, 0x58000000);
        mpeg_sync_header_00141AE0(decoder);
    }
    if (mpeg_read_bits(decoder, 1) != 0) {
        mpeg_report_error(decoder, mpeg_chroma_intra_error);
    }
    if (mpeg_read_bits(decoder, 1) != 0) {
        mpeg_report_error(decoder, mpeg_chroma_non_intra_error);
    }
}
/* localdecomp:end mpeg_read_matrix_extension */

extern s32 mpeg_report_error();
extern const u8 D_001B66D0[];
extern s32 mpeg_report_error();
extern const u8 D_001B6700[];

/* localdecomp:start func_00141E50 */
/* mpeg_report_extension_66d0: Send the first of two adjacent extension diagnostics to the
 * decoder's error callback. */
void func_00141E50(void *decoder) {
    mpeg_report_error(decoder, D_001B66D0);
}
/* localdecomp:end func_00141E50 */

/* localdecomp:start func_00141E60 */
/* mpeg_report_extension_6700: Send the second diagnostic preceding the picture coding handler
 * to the decoder's error callback. */
void func_00141E60(void *decoder) {
    mpeg_report_error(decoder, D_001B6700);
}
/* localdecomp:end func_00141E60 */
