#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "structs/pad.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void weapon_panel_set_highlight(u8 *, s32, f32);
extern void widget_set_visible(void *, s32);
/* --- end of declarations from other files --- */

extern void weapon_panel_reset_wheel_front(struct WeaponPanelResetWheelFrontPanel *, s32);
extern void tween_play(struct WeaponPanelResetTween *p, s32 a);
extern void tween_play(struct WeaponPanelResetTween *, s32);

/* localdecomp:start func_003AEF00 */

/*
 * Stores `value` in the panel; if its flag was set, clears it, hides the wheel highlight and snaps
 * the six wheel tweens to their end in the forward direction.
 */
void weapon_panel_reset_wheel_front(struct WeaponPanelResetWheelFrontPanel *panel, s32 value) {
    struct WeaponPanelResetTween *tween5;
    struct WeaponPanelResetTween *tween4;
    struct WeaponPanelResetTween *tween3;
    struct WeaponPanelResetTween *tween2;
    struct WeaponPanelResetTween *tween0;
    struct WeaponPanelResetTween *tween1;

    (panel->unk_B38) = value;
    if ((panel->unk_B3C) != 0) {
        (panel->unk_B3C) = 0;
        tween0 = panel->unk_7E8;
        widget_set_visible(panel->unk_628, 0);
        tween1 = panel->unk_870;
        tween_play(tween0, 1);
        tween2 = panel->unk_8F8;
        tween_play(tween1, 1);
        tween3 = panel->unk_980;
        tween_play(tween2, 1);
        tween4 = panel->unk_A08;
        tween_play(tween3, 1);
        tween5 = panel->unk_A90;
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
/* localdecomp:end func_003AEF00 */

/* Draft of `weapon_panel_set_highlight` (from the US rac3-uya-decomp func_003AEE58), names moved to PAL
   addresses: the US symbol func_003829F8 is the PAL `color_pulse_blend`. */


/* localdecomp:start func_003AEFF8 */
extern struct Pad *hero_pad[];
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
    if ((hero_pad[0]->menu_pressed & 0xF000) != 0) {
        color_pulse_blend(0, 0, 1, 0, 1, 0);
    }
    highlight = panel + 0x628;
    color = widget_get_color(highlight);
    *color = color_pulse_blend(0x331465B7, 0x706EC8FF, 0x14, 0, 0, 0);
    anim_time = widget3d_get_anim_time(highlight);
    *anim_time = time;
    widget_set_visible(highlight, visible);
}
/* localdecomp:end func_003AEFF8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AF0B8);
