#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_alloc_mem.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 hud_heap_cursor;
extern s32 hud_heap_end;
/* --- end of declarations from other files --- */

/* localdecomp:start func_003936A0 */
__asm__(".extern D_001D9E98, 16");
__asm__(".extern D_001D9E9C, 16");
/* Takes size bytes, rounded up to 16, from the HUD memory pool, setting the pool up first if
   needed. Returns the block, or 0 if it does not fit. */
s32 hud_heap_alloc(s32 size) {
    register s32 bytes __asm__("$16") = size;
    register s32 cursor __asm__("$4");
    register s32 result __asm__("$2");
    if (hud_heap_cursor == 0) {
        hud_heap_init();
    }
    result = hud_heap_end;
    cursor = hud_heap_cursor;
    if (bytes > result - cursor) {
        goto failure;
    }
    {
        register u32 mask __asm__("$3") = 0xfffffff0U;
        register s32 rounded __asm__("$5") = bytes + 0xF;
        result = cursor;
        bytes = rounded & mask;
        cursor += bytes;
        hud_heap_cursor = cursor;
        __asm__ volatile("" : : : "memory");
    }
    goto done;
failure:
    result = 0;
    __asm__ volatile("");
done:
    return result;
}
/* localdecomp:end func_003936A0 */
TEXT_PADDING(2);
