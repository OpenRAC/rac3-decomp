#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_bar_draw.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */
extern u8 gfx_clear_packet_ref[], gfx_clear_packet_copy_ref[];
s32 hud_anim_find(s32);
extern void hud_counter_init(void *);

/* localdecomp:start func_00396658 */
extern s32 hud_get_texture();
extern void hud_draw_sprite();
extern void hud_draw_sprite_region();
extern void hud_apply_slide();
extern s16 D_001A666A[];
/* Draws a counter as a bar: a background, a fill proportional to the shown number over the
   maximum, and a small icon hidden when D_001A666A is 0. Returns the widget's width. */
s32 hud_bar_draw(HudBarWidget *widget) {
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
/* localdecomp:end func_00396658 */


/* localdecomp:start func_00396770 */
 
/* Initializes a 32 by 32 counter widget with a 130-frame display time. */
void hud_counter_init_small(struct HudCounterWidget *widget) {
    widget->unk_7C = 0x82;
    widget->unk_58 = 0x20;
    widget->unk_5C = 0x20;
    hud_counter_init(widget);
}
/* localdecomp:end func_00396770 */

/* localdecomp:start func_003967A0 */
/* Does nothing and returns 0. */
s32 hud_widget_draw_nothing_front(void) {
    return 0;
}
/* localdecomp:end func_003967A0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003967A8);
