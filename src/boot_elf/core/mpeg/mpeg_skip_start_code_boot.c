#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_skip_start_code_boot.h"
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

/* localdecomp:start func_00134D60 */
/* Skips the 32 bits of a start code. */
void mpeg_skip_start_code_boot(void *dec) {
    mpeg_skip_header_bits_boot(dec, 0x20);
}
/* localdecomp:end func_00134D60 */
