#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_reset.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 mpeg_reset();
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

/* localdecomp:start func_00135C60 */


extern void mpeg_clear_each(MpegPlayback *);

/* Resets the MPEG decoder: clears the end, picture and frame counters in the handle and its work
   area, clears the decoder hardware state and sets bit 23 (MPEG-1 mode) of IPU_CTRL. Returns 1. */
s32 mpeg_reset(MpegPlaybackHandle *mpeg) {
    MpegPlayback *work = mpeg->unk_40;
    u32 ipu_ctrl;

    work->unk_878 = 0;
    work->unk_00 = 0;
    work->unk_04 = 0;
    work->unk_08 = 0;
    mpeg->unk_08 = 0;
    work->unk_C0 = 0;
    work->unk_98 = -1;
    mpeg_clear_each(work);
    work->unk_128 = 0;
    work->unk_858 = 0;
    ipu_ctrl = *(u32 *)0x10002010;
    *(u32 *)0x10002010 = (ipu_ctrl & 0xFF7FFFFF) | 0x800000;
    return 1;
}
/* localdecomp:end func_00135C60 */
