#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_screen_position.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void hud_widget_set_anim();
typedef struct { s32 pad0; s32 f4; s32 pad8[7]; s32 f24; s32 pad28[15]; s32 id; s32 f68; s32 pad6C[9]; } HudWidgetSlot;
extern HudWidgetSlot front_hud_widget_slots[];
extern s32 hud_anim_find(s32 key);

/* localdecomp:start func_00393620 */
typedef struct { u8 pad[0x58]; s32 w; s32 h; union { s32 flags; u8 c; } u; } S_38EDE8;
/* Turns a widget's anchor point into its drawing position from its size and alignment flags. y
   moves up by half the height unless bit 0 or 1 is set. x is left alone with bit 2, moves left
   by the whole width with bit 3, and by half otherwise. Returns 0. */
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
/* localdecomp:end func_00393620 */
