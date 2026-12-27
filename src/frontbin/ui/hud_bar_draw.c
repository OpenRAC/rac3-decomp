#include "common.h"
#include "names/frontbin.h"
#include "structs/frontbin_records.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 hud_apply_anchor(QuickSelectRingDrawView *p, s32 *x, s32 *y);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00396278 */
/* the copy of `hud_bar_draw` */
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x44];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 unk_60[0xC];
    /* 0x6C */ s32 frame;
    /* 0x70 */ u8 unk_70[4];
    /* 0x74 */ s32 unk_74;
} HudBarDrawHudBarWidget;
extern s32 hud_get_texture();
extern void hud_draw_sprite();
extern void hud_draw_sprite_region();
extern void hud_apply_slide();
extern s16 D_001A666A[];
/* Draws a counter as a bar: a background, a fill proportional to the shown number over the
   maximum, and a small icon that is invisible when D_001A666A is 0. Returns the widget's width. */
s32 hud_bar_draw(HudBarDrawHudBarWidget *widget) {
    s32 x, y, fill_width;
    x = widget->unk_50;
    y = widget->unk_54;
    widget->unk_58 = 0x100;
    widget->unk_5C = 0x40;
    hud_apply_anchor(widget, &x, &y);
    hud_apply_slide(widget, &x, &y, widget->frame, 0);
    fill_width = widget->unk_74 * 0xDD / widget->unk_08 + 0x1B;
    hud_draw_sprite_region(hud_get_texture(0x7558, 1), x, y, fill_width, 0x40, 0x80);
    hud_draw_sprite(hud_get_texture(0x7558, 0), x, y, 0x100, 0x40, 0x80);
    hud_draw_sprite(hud_get_texture(0x7558, 2), x, y, 0x20, 0x20, D_001A666A[0] == 0 ? 0 : 0x80);
    return widget->unk_58;
}
/* localdecomp:end func_00396278 */


/* localdecomp:start func_00396390 */
extern void hud_counter_init(void *);
 
/* Initializes a 32 by 32 counter widget that stays up for 130 frames. */
void hud_counter_init_small(struct HudCounterWidget2 *widget) {
    widget->unk_7C = 0x82;
    widget->unk_58 = 0x20;
    widget->unk_5C = 0x20;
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
