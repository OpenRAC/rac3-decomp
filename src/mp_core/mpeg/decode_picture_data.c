#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_decode_picture_data */
typedef struct {
    u8 pad[0x28];
    s32 valid;
} MpegPicture;

typedef struct {
    u8 pad[0x130];
    s32 secondField;
    u8 pad134[0x50];
    s32 pictureStructure;
    u8 pad188[0x48];
    MpegPicture *frame;
    u8 pad1D4[0xC];
    MpegPicture *top;
    u8 pad1E4[0xC];
    MpegPicture *bottom;
} MpegDecoder;

extern char mpeg_frame_parity_error[];
extern char mpeg_picture_structure_error[];
extern s32 mpeg_report_error();
extern s32 mpeg_decode_picture(MpegDecoder *);

/* mpeg_decode_picture_data: Decode the selected frame or field on decoder. Mark it valid on
 * success and return the decode result. */
s32 mpeg_decode_picture_data(MpegDecoder *decoder) {
    MpegPicture *picture;
    s32 result;

    if (decoder->pictureStructure == 3 && decoder->secondField != 0) {
        mpeg_report_error(decoder, mpeg_frame_parity_error);
        decoder->secondField = 0;
    }
    switch (decoder->pictureStructure) {
    case 3:
        picture = decoder->frame;
        break;
    case 1:
        picture = decoder->top;
        break;
    case 2:
        picture = decoder->bottom;
        break;
    default:
        picture = decoder->frame;
        mpeg_report_error(decoder, mpeg_picture_structure_error);
        break;
    }
    result = mpeg_decode_picture(decoder);
    if (result != 0) {
        picture->valid = 1;
    }
    return result;
}
/* localdecomp:end mpeg_decode_picture_data */
TEXT_FILL(1);
