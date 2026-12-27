#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_decode_or_skip.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 sce_mpeg_clear_ref_buff();
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
int mpeg_get_bits_001345A8(void *s, int n);

/* localdecomp:start func_00135E40 */
extern s32 mpeg_decode_frame_picture(MpegProcessHandle *, s32, s32);
extern s32 mpeg_decode_field_pictures(MpegProcessHandle *, s32, s32);
/* Decodes the next picture, or passes over it, using the frame-picture path when the picture
   structure is 3 and the field-picture path otherwise. `index` counts pictures of this kind so
   far and `limit` is how many to decode (-1 for all). */
void mpeg_decode_or_skip(MpegProcessHandle *mpeg, s32 index, s32 limit) {
    if (mpeg->unk_40->unk_184 != 3) {
        mpeg_decode_field_pictures(mpeg, index, limit);
    } else {
        mpeg_decode_frame_picture(mpeg, index, limit);
    }
}
/* localdecomp:end func_00135E40 */

/* localdecomp:start func_00135E88 */
/* Clears the decoded flag of the six reference and output pictures that exist. Returns 1. */
s32 sce_mpeg_clear_ref_buff(MpegReferenceHandle *mpeg) {
    MpegReferences *work = mpeg->unk_40;
    if (work->a0 != 0) work->a0->unk_28 = 0;
    if (work->a1 != 0) work->a1->unk_28 = 0;
    if (work->a2 != 0) work->a2->unk_28 = 0;
    if (work->b0 != 0) work->b0->unk_28 = 0;
    if (work->b1 != 0) work->b1->unk_28 = 0;
    if (work->b2 != 0) work->b2->unk_28 = 0;
    return 1;
}
/* localdecomp:end func_00135E88 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00135EE0);

LINKER_REMNANT("asm/boot_elf/remnants", func_00135F00);
