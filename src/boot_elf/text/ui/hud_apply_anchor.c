#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_apply_anchor.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393A00 */
typedef struct { u8 pad[0x58]; s32 w; s32 h; union { s32 flags; u8 c; } u; } S_38EDE8;
/* Turns a widget's anchor point into its top left corner according to its alignment flags:
   centered by default, with bit 0 or 1 keeping the top edge, bit 2 the left edge and bit 3
   aligning the right edge. Returns 0. */
s32 hud_apply_anchor(S_38EDE8 *widget, s32 *x, s32 *y) {
    s32 w = widget->w;
    s32 h = widget->h;
    if ((widget->u.c ^ 1) & 1) {
        if (!(widget->u.flags & 2)) *y -= h >> 1;
    }
    if (!(widget->u.flags & 4)) {
        if (widget->u.flags & 8) *x -= w;
        else *x -= w >> 1;
    }
    return 0;
}
/* localdecomp:end func_00393A00 */
