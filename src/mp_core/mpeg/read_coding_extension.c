#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_read_coding_extension */
extern u32 mpeg_read_bits();
typedef struct {
    u8 pad0[0xE8];
    s32 firstStructure;
    u8 padEC[0x174 - 0xEC];
    s32 forwardHorizontal;
    s32 forwardVertical;
    s32 backwardHorizontal;
    s32 backwardVertical;
    s32 pictureStructure;
    s32 topFieldFirst;
    s32 framePredDct;
    s32 concealmentVectors;
    s32 repeatFirstField;
    s32 progressiveFrame;
} MpegCodingExtension;

/* mpeg_read_coding_extension: Read motion ranges and field order for the decoder. Set IPU
 * precision and coding flags and consume any composite display parameters. */
void mpeg_read_coding_extension(MpegCodingExtension *decoder)
{
    s32 bits;
    s32 composite;
    u8 v_axis, field_sequence, sub_carrier, burst_amplitude, sub_carrier_phase;

    decoder->forwardHorizontal = mpeg_read_bits(decoder, 4);
    decoder->forwardVertical = mpeg_read_bits(decoder, 4);
    decoder->backwardHorizontal = mpeg_read_bits(decoder, 4);
    decoder->backwardVertical = mpeg_read_bits(decoder, 4);
    bits = mpeg_read_bits(decoder, 2);
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFFCFFFF) | (bits << 16);
    bits = mpeg_read_bits(decoder, 2);
    decoder->pictureStructure = bits;
    if (decoder->firstStructure == 0) {
        decoder->firstStructure = bits;
    }
    decoder->topFieldFirst = mpeg_read_bits(decoder, 1);
    decoder->framePredDct = mpeg_read_bits(decoder, 1);
    decoder->concealmentVectors = mpeg_read_bits(decoder, 1);
    bits = mpeg_read_bits(decoder, 1);
    /* Set quantizer scale type, intra VLC format and alternate scan. */
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFBFFFFF) | (bits << 22);
    bits = mpeg_read_bits(decoder, 1);
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFDFFFFF) | (bits << 21);
    bits = mpeg_read_bits(decoder, 1);
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFEFFFFF) | (bits << 20);
    decoder->repeatFirstField = mpeg_read_bits(decoder, 1);
    mpeg_read_bits(decoder, 1);
    decoder->progressiveFrame = mpeg_read_bits(decoder, 1);
    composite = mpeg_read_bits(decoder, 1);
    if (composite) {
        v_axis = mpeg_read_bits(decoder, 1);
        field_sequence = mpeg_read_bits(decoder, 3);
        sub_carrier = mpeg_read_bits(decoder, 1);
        burst_amplitude = mpeg_read_bits(decoder, 7);
        sub_carrier_phase = mpeg_read_bits(decoder, 8);
    }
}
/* localdecomp:end mpeg_read_coding_extension */

extern s32 mpeg_report_error();
extern const u8 D_001B6718[];
extern s32 mpeg_report_error();
extern const u8 D_001B6750[];

/* localdecomp:start func_00142058 */
/* mpeg_report_extension_6718: Report the extension error selected by the decoder via the
 * diagnostic at 0x1B6718. */
void func_00142058(void *decoder) {
    mpeg_report_error(decoder, D_001B6718);
}
/* localdecomp:end func_00142058 */

/* localdecomp:start func_00142068 */
/* mpeg_report_extension_6750: Report the extension error selected by the decoder via the
 * diagnostic at 0x1B6750. */
void func_00142068(void *decoder) {
    mpeg_report_error(decoder, D_001B6750);
}
/* localdecomp:end func_00142068 */
