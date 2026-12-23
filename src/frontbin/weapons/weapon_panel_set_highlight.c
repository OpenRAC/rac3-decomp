#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/weapons/weapon_panel_set_highlight.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void weapon_panel_reset_wheel_front(void *, s32);
extern void weapon_panel_set_highlight(u8 *, s32, f32);
extern void widget_set_visible(void *, s32);
/* --- end of declarations from other files --- */

/* declarations of 3AD328.c's earlier functions */
typedef struct {
    char pad_0[0x18];   
    f32 float_field;    
    char pad_1C[0xC];   
    char byte_flag;     
} InitContext;
extern void tween_jump_to_end(InitContext* ctx);
extern void tween_play(u8 *p, s32 a);
extern u8 *weapon_panel_construct(u8 *p);

/* localdecomp:start func_003AEB48 */

/* Stores `value` in the panel; if its flag at +0xB3C was set, clears it, hides the wheel
   highlight and snaps the six wheel tweens to their end in the forward direction. */
void weapon_panel_reset_wheel_front(void *panel, s32 value) {
    void *tween5;
    void *tween4;
    void *tween3;
    void *tween2;
    void *tween0;
    void *tween1;

    (*(s32 *)((u8 *)(panel) + 0xB38)) = value;
    if ((*(s32 *)((u8 *)(panel) + 0xB3C)) != 0) {
        (*(s32 *)((u8 *)(panel) + 0xB3C)) = 0;
        tween0 = panel + 0x7E8;
        widget_set_visible(panel + 0x628, 0);
        tween1 = panel + 0x870;
        tween_play(tween0, 1);
        tween2 = panel + 0x8F8;
        tween_play(tween1, 1);
        tween3 = panel + 0x980;
        tween_play(tween2, 1);
        tween4 = panel + 0xA08;
        tween_play(tween3, 1);
        tween5 = panel + 0xA90;
        tween_play(tween4, 1);
        tween_play(tween5, 1);
        tween_jump_to_end(tween0);
        tween_jump_to_end(tween1);
        tween_jump_to_end(tween2);
        tween_jump_to_end(tween3);
        tween_jump_to_end(tween4);
        tween_jump_to_end(tween5);
    }
}
/* localdecomp:end func_003AEB48 */

/* PAL candidate for `weapon_panel_set_highlight` (US draft func_003A9698). The US decompilation
   called the PAL function `color_pulse_blend` as "func_0037E368"; PAL retail calls
   `color_pulse_blend` at 0x3825F8. */


/* localdecomp:start func_003AEC40 */
typedef struct { u8 p0[0x1C4]; u32 f1C4; } PadButtons;
extern PadButtons *pad_player[];
extern s32 color_pulse_blend(s32, s32, s32, s32, s32, s32);
extern s32 widget_get_color();
extern s32 widget3d_get_anim_time();
extern void widget_set_visible();
/* Updates the quick-select highlight: gives it the pulsing color from `color_pulse_blend` and
   animation time `time`, and shows it when `visible` is set. The pulse is restarted while a
   direction button (mask 0xF000) is set. */
void weapon_panel_set_highlight(u8 *panel, s32 visible, f32 time) {
    s32 *color;
    f32 *anim_time;
    u8 *highlight;
    if ((pad_player[0]->f1C4 & 0xF000) != 0) {
        color_pulse_blend(0, 0, 1, 0, 1, 0);
    }
    highlight = panel + 0x628;
    color = widget_get_color(highlight);
    *color = color_pulse_blend(0x331465B7, 0x706EC8FF, 0x14, 0, 0, 0);
    anim_time = widget3d_get_anim_time(highlight);
    *anim_time = time;
    widget_set_visible(highlight, visible);
}
/* localdecomp:end func_003AEC40 */

LINKER_REMNANT("asm/remnants", func_003AED00);

/* localdecomp:start func_003AED10 */
/* Constructor of the whole in-game GUI: four sets of 26 bar widgets, one more bar, four weapon
   panels, a sprite and five message boxes. */
u8 *hud_gui_construct(u8 *hud) {
    u8 *item; u8 *bar_set; s32 i, j, k;
    bar_set = hud;
    for (j = 3; j != -1; j--) {
        item = bar_set;
        for (k = 25; k != -1; k--) { bar_widget_construct(item); item += 0x3C; }
        bar_set += 0x618;
    }
    bar_widget_construct(hud + 0x1860);
    item = hud + 0x18A0;
    for (i = 3; i != -1; i--) { weapon_panel_construct(item); item += 0xB50; }
    sprite_widget_construct(hud + 0x45E0);
    item = hud + 0x4610;
    for (i = 3; i != -1; i--) { message_box_construct(item); item += 0x230; }
    message_box_construct(hud + 0x4ED0);
    return hud;
}
/* localdecomp:end func_003AED10 */
