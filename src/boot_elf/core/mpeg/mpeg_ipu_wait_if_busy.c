#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_ipu_wait_if_busy.h"
#include "structs/boot_elf_records.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot_00133C58(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
extern void mpeg_skip_header_bits_boot();
int mpeg_get_bits_001345A8(void *s, int n);
extern void mpeg_ipu_wait_if_busy(MpegQuantizers *);

/* localdecomp:start func_00134BC8 */
/* Waits for the IPU only if it is busy and has not flagged an error code. */
void mpeg_ipu_wait_if_busy(MpegQuantizers *dec) {
    if ((*(volatile u32 *)0x10002010 & 0x80004000) == 0x80000000) {
        mpeg_ipu_wait_idle(dec);
    }
}
/* localdecomp:end func_00134BC8 */

/* localdecomp:start func_00134C00 */
extern void mpeg_skip_bits_boot();
/* Skips n bits of the video stream. */
void mpeg_skip_header_bits_boot(struct MpegSkipRecord *dec, s32 bit_count) {
    mpeg_skip_bits_boot(dec, bit_count);
}
/* localdecomp:end func_00134C00 */
