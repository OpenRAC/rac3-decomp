#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_dec_picture.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
extern s32 _Error();
int mpeg_get_bits_001345A8(void *s, int n);

/* localdecomp:start func_00135F08 */


extern char mpeg_odd_field_pictures_message[];
extern char mpeg_unknown_picture_structure_message[];
extern s32 mpeg_decode_picture_slices(MpegPictureDecoder *);

/* Decodes one picture and, on success, marks the picture buffer for the current picture
   structure as decoded. Reports an error if a frame picture arrives while a second field is
   still expected, or if the structure is unknown. Returns the decode result. */
s32 mpeg_dec_picture(MpegPictureDecoder *work) {
    MpegReference *picture;
    s32 result;

    if (work->state == 3 && work->unk_130 != 0) {
        _Error(work, mpeg_odd_field_pictures_message);
        work->unk_130 = 0;
    }
    switch (work->state) {
    case 3:
        picture = work->picture;
        break;
    case 1:
        picture = work->picture2;
        break;
    case 2:
        picture = work->picture3;
        break;
    default:
        picture = work->picture;
        _Error(work, mpeg_unknown_picture_structure_message);
        break;
    }
    result = mpeg_decode_picture_slices(work);
    if (result != 0) {
        picture->unk_28 = 1;
    }
    return result;
}
/* localdecomp:end func_00135F08 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_00135FD4);
