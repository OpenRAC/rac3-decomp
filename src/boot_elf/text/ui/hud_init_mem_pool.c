#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_init_mem_pool.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393670 */
/* the copy of func_00393290 */
extern s32 hud_mem_pool_base_00393670[] __asm__("D_00227600");
extern s32 hud_heap_cursor_00393670[2] __asm__("D_001D9E98");
__asm__(".extern D_001D9E98, 16");
/* Sets up the HUD memory pool: the start pointer and an end 0x64000 bytes above it. */
void hud_heap_init(void) {
    s32 pool_start = hud_mem_pool_base_00393670[0];
    hud_heap_cursor_00393670[0] = pool_start;
    hud_heap_cursor_00393670[1] = pool_start + 0x64000;
}
/* localdecomp:end func_00393670 */

extern s32 hud_mem_pool_base[];
extern s32 hud_heap_cursor;
extern s32 hud_heap_end;
