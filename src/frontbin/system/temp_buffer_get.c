#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/temp_buffer_get.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void temp_buffer_flag_clear(void);
/* --- end of declarations from other files --- */

/* declarations of 392A18.c's earlier functions */

LINKER_REMNANT("asm/remnants", func_00392EC0);

/* localdecomp:start func_00392EF0 */
extern u8 D_001D551C;
/* Clears D_001D551C. */
void temp_buffer_flag_clear(void) {
    D_001D551C = 0;
}
/* localdecomp:end func_00392EF0 */

LINKER_REMNANT("asm/remnants", func_00392EF8);

extern u8 front_end_active;
extern s32 temp_buffer_override;
extern s32 packet_buffer_size;
/* localdecomp:start func_00392F08 */
__asm__(".extern D_001DA058, 16");
extern s32 temp_buffer_base __attribute__((section(".data")));
/* Gives the address of a temporary buffer of size bytes: the override set by `temp_buffer_set_override` if
   any, else the end of a fixed region minus size. Returns -1 with a null result for sizes over
   0x40000, else 0. */
s32 temp_buffer_get(u32 size, s32 *out_addr) {
    if (size > 0x40000) {
        *out_addr = 0;
        return -1;
    }
    if (front_end_active != 0 || temp_buffer_override == 0) {
        *out_addr = temp_buffer_base + packet_buffer_size - size;
    } else {
        *out_addr = temp_buffer_override;
    }
    return 0;
}
/* localdecomp:end func_00392F08 */

/* localdecomp:start func_00392F60 */
/* Sets the address that `temp_buffer_get` hands out instead of its default; 0 restores the default. */
void temp_buffer_set_override(s32 address) {
    temp_buffer_override = address;
}
/* localdecomp:end func_00392F60 */
