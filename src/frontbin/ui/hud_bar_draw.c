#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_bar_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct { u8 pad[0x58]; s32 w; s32 h; union { s32 flags; u8 c; } u; } S_38EDE8;
extern s32 hud_apply_anchor(S_38EDE8 *p, s32 *x, s32 *y);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00396278 */
/* the copy of func_00396658 */
typedef struct { u8 p0[8]; s32 w8; u8 pC[0x44]; s32 w50; s32 w54; s32 w58; s32 w5C; u8 p60[0xC]; s32 w6C; u8 p70[4]; s32 w74; } O_91A18_00396278;
extern s32 hud_get_texture();
extern void hud_draw_sprite();
extern void hud_draw_sprite_region();
extern void hud_apply_slide();
extern s16 D_001A666A[];
/* Draws a counter as a bar: a background, a fill proportional to the shown number over the
   maximum, and a small icon that is invisible when D_001A666A is 0. Returns the widget's width. */
s32 hud_bar_draw(O_91A18_00396278 *widget) {
    s32 x, y, fill_width;
    x = widget->w50;
    y = widget->w54;
    widget->w58 = 0x100;
    widget->w5C = 0x40;
    hud_apply_anchor(widget, &x, &y);
    hud_apply_slide(widget, &x, &y, widget->w6C, 0);
    fill_width = widget->w74 * 0xDD / widget->w8 + 0x1B;
    hud_draw_sprite_region(hud_get_texture(0x7558, 1), x, y, fill_width, 0x40, 0x80);
    hud_draw_sprite(hud_get_texture(0x7558, 0), x, y, 0x100, 0x40, 0x80);
    hud_draw_sprite(hud_get_texture(0x7558, 2), x, y, 0x20, 0x20, D_001A666A[0] == 0 ? 0 : 0x80);
    return widget->w58;
}
/* localdecomp:end func_00396278 */

typedef struct { u8 p0[8]; s32 w8; u8 pC[0x44]; s32 w50; s32 w54; s32 w58; s32 w5C; u8 p60[0xC]; s32 w6C; u8 p70[4]; s32 w74; } HudBarWidget;
extern void hud_draw_sprite();
extern void hud_draw_sprite_region();
extern void hud_apply_slide();
extern s16 D_001A666A[];

/* PAL candidate for `hud_counter_init_small` (frontbin).
   Same shape as the US draft; the constant stored at offset 0x7C is 0x82 in PAL
   retail (0x96 in the US build). */

/* localdecomp:start func_00396390 */
extern void hud_counter_init(void *);
 
/* Initializes a 32 by 32 counter widget that stays up for 130 frames. */
void hud_counter_init_small(void *widget) {
    *(s32 *)((u8 *)widget + 0x7C) = 0x82;
    *(s32 *)((u8 *)widget + 0x58) = 0x20;
    *(s32 *)((u8 *)widget + 0x5C) = 0x20;
    hud_counter_init(widget);
}
/* localdecomp:end func_00396390 */

/* localdecomp:start func_003963C0 */
/* Draw callback that draws nothing and returns 0. */
s32 hud_widget_draw_nothing_front(void) {
    return 0;
}
/* localdecomp:end func_003963C0 */

LINKER_REMNANT("asm/remnants", func_003963C8);
