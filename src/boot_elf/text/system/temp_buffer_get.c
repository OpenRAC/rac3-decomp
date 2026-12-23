#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/temp_buffer_get.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void func_003932D0(void);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/boot_elf/remnants", func_003932A0);

/* localdecomp:start func_003932D0 */
extern u8 D_001D551C;
/* Clears the byte at D_001D551C. */
void func_003932D0(void) {
    D_001D551C = 0;
}
/* localdecomp:end func_003932D0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003932D8);

extern u8 front_end_active;
extern s32 temp_buffer_override;
extern s32 temp_buffer_base;
extern s32 packet_buffer_size;
/* localdecomp:start func_003932E8 */
/* the copy of func_00392F08 */
__asm__(".extern D_001DA058, 16");
extern s32 temp_buffer_base_003932E8 __asm__("D_0022758C") __attribute__((section(".data")));
/* Gives the address of a temporary buffer for size bytes through result: the override set by
   `temp_buffer_set_override` if there is one and `front_end_active` is 0, else size bytes below the end of the area
   starting at `temp_buffer_base`. Returns -1 and a null address if size exceeds 0x40000. */
s32 temp_buffer_get(u32 size, s32 *address_out) {
    if (size > 0x40000) {
        *address_out = 0;
        return -1;
    }
    if (front_end_active != 0 || temp_buffer_override == 0) {
        *address_out = temp_buffer_base_003932E8 + packet_buffer_size - size;
    } else {
        *address_out = temp_buffer_override;
    }
    return 0;
}
/* localdecomp:end func_003932E8 */

/* localdecomp:start func_00393340 */
extern s32 temp_buffer_override;
/* Sets the fixed temporary buffer address (0 removes it). */
void temp_buffer_set_override(s32 address) {
    temp_buffer_override = address;
}
/* localdecomp:end func_00393340 */
