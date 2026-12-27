#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_sequence_scalable_extension.h"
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
extern u32 mpeg_get_bits();
int mpeg_get_bits_001345A8(void *s, int n);

/* localdecomp:start func_001347D0 */
extern u8 mpeg_sequence_scalable_message[];
/* Reports that the sequence scalable extension is not implemented. */
void mpeg_sequence_scalable_extension(s32 dec) {
    _Error(dec, mpeg_sequence_scalable_message);
}
/* localdecomp:end func_001347D0 */

/* localdecomp:start func_001347E0 */
extern u8 mpeg_unknown_extension_message[];
/* Reports an unknown extension. */
void mpeg_unknown_extension(s32 dec) {
    _Error(dec, mpeg_unknown_extension_message);
}
/* localdecomp:end func_001347E0 */

/* localdecomp:start func_001347F0 */
typedef struct {
    u8 pad0[0xE8];
    s32 first_structure;
    u8 padEC[0x174 - 0xEC];
    s32 unk_174;
    s32 unk_178;
    s32 unk_17C;
    s32 unk_180;
    s32 picture_structure;
    s32 top_field_first;
    s32 frame_pred_frame_dct;
    s32 concealment_vectors;
    s32 repeat_first_field;
    s32 progressive_frame;
} MpegPictureCodingFields;

/* Parses the MPEG-2 picture coding extension: the four f_codes, picture structure and frame
   flags, passing DC precision and the quantizer scale, VLC format and scan choices to the IPU
   control register. */
void picture_coding_extension(MpegPictureCodingFields *dec)
{
    s32 bits;
    s32 composite;
    u8 v_axis, field_sequence, sub_carrier, burst_amplitude, sub_carrier_phase;

    dec->unk_174 = mpeg_get_bits(dec, 4);
    dec->unk_178 = mpeg_get_bits(dec, 4);
    dec->unk_17C = mpeg_get_bits(dec, 4);
    dec->unk_180 = mpeg_get_bits(dec, 4);
    bits = mpeg_get_bits(dec, 2);
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFFCFFFF) | (bits << 16);
    bits = mpeg_get_bits(dec, 2);
    dec->picture_structure = bits;
    if (dec->first_structure == 0) {
        dec->first_structure = bits;
    }
    dec->top_field_first = mpeg_get_bits(dec, 1);
    dec->frame_pred_frame_dct = mpeg_get_bits(dec, 1);
    dec->concealment_vectors = mpeg_get_bits(dec, 1);
    bits = mpeg_get_bits(dec, 1);
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFBFFFFF) | (bits << 22);
    bits = mpeg_get_bits(dec, 1);
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFDFFFFF) | (bits << 21);
    bits = mpeg_get_bits(dec, 1);
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFEFFFFF) | (bits << 20);
    dec->repeat_first_field = mpeg_get_bits(dec, 1);
    mpeg_get_bits(dec, 1);
    dec->progressive_frame = mpeg_get_bits(dec, 1);
    composite = mpeg_get_bits(dec, 1);
    if (composite) {
        v_axis = mpeg_get_bits(dec, 1);
        field_sequence = mpeg_get_bits(dec, 3);
        sub_carrier = mpeg_get_bits(dec, 1);
        burst_amplitude = mpeg_get_bits(dec, 7);
        sub_carrier_phase = mpeg_get_bits(dec, 8);
    }
}
/* localdecomp:end func_001347F0 */

/* localdecomp:start func_001349D8 */
extern u8 mpeg_spatial_scalable_message[];
/* Reports that the picture spatial scalable extension is not supported. */
void mpeg_picture_spatial_scalable_extension(s32 dec) {
    _Error(dec, mpeg_spatial_scalable_message);
}
/* localdecomp:end func_001349D8 */

/* localdecomp:start func_001349E8 */
extern u8 mpeg_temporal_scalable_message[];
/* Reports that the picture temporal scalable extension is not supported. */
void mpeg_picture_temporal_scalable_extension(s32 dec) {
    _Error(dec, mpeg_temporal_scalable_message);
}
/* localdecomp:end func_001349E8 */
