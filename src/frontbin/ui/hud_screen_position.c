#include "common.h"
#include "names/frontbin.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */

/* localdecomp:start func_00393620 */
/* Turns a widget's anchor point into its drawing position from its size and alignment flags. y
   moves up by half the height unless bit 0 or 1 is set. x is left alone with bit 2, moves left
   by the whole width with bit 3, and by half otherwise. Returns 0. */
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
/* localdecomp:end func_00393620 */
