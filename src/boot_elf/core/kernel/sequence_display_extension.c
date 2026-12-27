#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sequence_display_extension.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void mpeg_byte_align_boot(void *s);
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot_00133C58(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
extern u32 mpeg_get_bits();
extern void mpeg_skip_header_bits_boot();
int mpeg_get_bits_001345A8(void *s, int n);
extern void mpeg_ipu_wait_if_busy(MpegQuantizers *);

/* localdecomp:start func_00134D68 */
/* Advances the video stream to the next byte boundary. */
void mpeg_byte_align_boot(void *dec) {
    s32 pad_bits;
    mpeg_ipu_wait_if_busy(dec);
    pad_bits = (-(*(volatile s32 *)0x10002020 & 7)) & 7;
    if (pad_bits != 0) {
        mpeg_skip_header_bits_boot(dec, pad_bits);
        return;
    }
}
/* localdecomp:end func_00134D68 */

/* localdecomp:start func_00134DB8 */

typedef struct {
    u8 pad[0x154];
    s32 matrix_coefficients;
    s32 display_width;
    s32 display_height;
} S_134DB8;

/* Parses the sequence display extension, keeping the matrix coefficients and the display width
   and height. */
void _sequenceDisplayExtension(S_134DB8 *dec) {
    mpeg_get_bits(dec, 3);
    if (mpeg_get_bits(dec, 1)) {
        mpeg_get_bits(dec, 8);
        mpeg_get_bits(dec, 8);
        dec->matrix_coefficients = mpeg_get_bits(dec, 8);
    }
    dec->display_width = mpeg_get_bits(dec, 14);
    mpeg_get_bits(dec, 1);
    dec->display_height = mpeg_get_bits(dec, 14);
}
/* localdecomp:end func_00134DB8 */

/* localdecomp:start func_00134E48 */
/* Parses the copyright extension and discards it; returns the last field read. */
u32 copyright_extension(void *dec) {
    mpeg_get_bits(dec, 1);
    mpeg_get_bits(dec, 8);
    mpeg_get_bits(dec, 1);
    mpeg_get_bits(dec, 7);
    mpeg_get_bits(dec, 1);
    mpeg_get_bits(dec, 0x14);
    mpeg_get_bits(dec, 1);
    mpeg_get_bits(dec, 0x16);
    mpeg_get_bits(dec, 1);
    return mpeg_get_bits(dec, 0x16);
}
/* localdecomp:end func_00134E48 */

/* localdecomp:start func_00134EE0 */
typedef struct {
    u8 pad0[0x14C];
    s32 progressive_sequence;
    u8 pad150[0x184 - 0x150];
    s32 picture_structure;
    s32 top_field_first;
    u8 pad18C[0x194 - 0x18C];
    s32 repeat_first_field;
    u8 pad198[0x19C - 0x198];
    s32 horizontal_offset[3];
    s32 vertical_offset[3];
} S_134EE0;


/* Parses the picture display extension: one to three frame center offsets, the count depending
   on the sequence and picture flags. */
void picture_display_extension(S_134EE0 *dec)
{
    s32 offset_count;
    s32 i;

    if (dec->progressive_sequence != 0) {
        if (dec->repeat_first_field != 0) {
            offset_count = dec->top_field_first ? 3 : 2;
        } else {
            offset_count = 1;
        }
    } else {
        if (dec->picture_structure != 3) {
            offset_count = 1;
        } else {
            offset_count = dec->repeat_first_field ? 3 : 2;
        }
    }
    for (i = 0; i < offset_count; i++) {
        dec->horizontal_offset[i] = mpeg_get_bits(dec, 16);
        mpeg_get_bits(dec, 1);
        dec->vertical_offset[i] = mpeg_get_bits(dec, 16);
        mpeg_get_bits(dec, 1);
    }
}
/* localdecomp:end func_00134EE0 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_00134FD4);
