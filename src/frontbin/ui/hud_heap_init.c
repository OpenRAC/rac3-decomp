#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_heap_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);

extern s32 hud_mem_pool_base[];
extern s32 hud_heap_cursor;
extern s32 hud_heap_end;
/* localdecomp:start func_00393290 */
extern s32 hud_heap_cursor_00393290[2];
__asm__(".extern D_001D9E98_00393290, 16");
/* Initializes the HUD heap: a 0x64000-byte arena starting at the address in `hud_mem_pool_base`. */
void hud_heap_init(void) {
    s32 start = hud_mem_pool_base[0];
    hud_heap_cursor_00393290[0] = start;
    hud_heap_cursor_00393290[1] = start + 0x64000;
}
/* localdecomp:end func_00393290 */
