#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_heap_alloc.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 hud_heap_cursor;
extern s32 hud_heap_end;

/* localdecomp:start func_003932C0 */
__asm__(".extern D_001D9E98, 16");
__asm__(".extern D_001D9E9C, 16");
/* Allocates size bytes, rounded up to 16, from the HUD heap, setting it up first if needed.
   Returns 0 when it does not fit. */
s32 hud_heap_alloc(s32 size) {
    register s32 amount __asm__("$16") = size;
    register s32 current __asm__("$4");
    register s32 result __asm__("$2");
    if (hud_heap_cursor == 0) {
        hud_heap_init();
    }
    result = hud_heap_end;
    current = hud_heap_cursor;
    if (amount > result - current) {
        goto failure;
    }
    {
        register u32 mask __asm__("$3") = 0xfffffff0U;
        register s32 rounded __asm__("$5") = amount + 0xF;
        result = current;
        amount = rounded & mask;
        current += amount;
        hud_heap_cursor = current;
        __asm__ volatile("" : : : "memory");
    }
    goto done;
failure:
    result = 0;
    __asm__ volatile("");
done:
    return result;
}
/* localdecomp:end func_003932C0 */
TEXT_PADDING(2);
