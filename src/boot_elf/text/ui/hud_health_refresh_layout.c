#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_health_refresh_layout.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3E50C8.c's earlier functions */
typedef struct { u8 pad[0x20]; u8 x20; } HudHealthItemFlags;
extern HudHealthItemFlags item_owned[];
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern u8 hud_health_layout_current;
extern u8 hud_health_layout_changed;
extern s32 func_00392DF8(void);
extern s32 gui_model_set_model(s32, s32, s32);

extern u8 hud_health_layout_current;
extern u8 hud_health_layout_changed;
extern s32 func_00392DF8(void);
extern s32 gui_model_set_model(s32, s32, s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
/* localdecomp:start func_003E5128 */
__asm__(".extern D_001D955D, 1");
__asm__(".extern D_001D955C, 1");
/* When ownership of item 0x20 has changed since the last call, swaps the two health HUD models
   to the matching pair (0x8E/0x8F when owned, 0x8C/0x8D otherwise) and moves elements 0x9000C
   and 0x90007 to suit. The argument is not read. */
void hud_health_refresh_layout(s32 arg0) {
    HudHealthItemFlags *items = item_owned;
    s32 first_model, second_model;
    hud_health_layout_changed = (items->x20 != hud_health_layout_current);
    if (hud_health_layout_changed) {
        first_model = items->x20 ? 0x8E : 0x8C;
        second_model = items->x20 ? 0x8F : 0x8D;
        hud_health_layout_current = items->x20 != 0;
        gui_model_set_model(0x90002, func_00392DF8(), first_model);
        gui_model_set_model(0x90001, func_00392DF8(), second_model);
        gui_element_set_position_by_id(0x9000C, items->x20 ? 0.4025f : 0.4285f, 0.1315f);
        gui_element_set_size_by_id(0x9000C, 0.6f, 0.6f);
        gui_element_set_position_by_id(0x90007, items->x20 ? 0.4394f : 0.464136f, 0.13f);
    }
}
/* localdecomp:end func_003E5128 */
