#include "common.h"
#include "names/boot_elf.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393A00 */
/* Turns a widget's anchor point into its top left corner according to its alignment flags:
   centered by default, with bit 0 or 1 keeping the top edge, bit 2 the left edge and bit 3
   aligning the right edge. Returns 0. */
s32 hud_apply_anchor(QuickSelectRingDrawView *widget, s32 *x, s32 *y) {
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
