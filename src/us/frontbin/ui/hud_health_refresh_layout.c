#include "common.h"
#include "names/us/frontbin.h"
#include "structs/ui_types.h"

/* NTSC-U version of `hud_health_refresh_layout`: (frontbin): 0.13 -> 0.1335. */
#include "common.h"
#include "structs/hero.h"





extern u8 hud_health_layout_current_us;
extern u8 hud_health_layout_changed_us;
extern s32 hud_gui_movie_block_get(void);
extern s32 gui_model_set_model(s32, s32, s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
/* localdecomp:start func_U_003DF820 */
__asm__(".extern D_U_001D959D, 1");
__asm__(".extern D_U_001D959C, 1");
extern HudHealthItemFlags D_00142CA0_003E4D70;
/* When ownership of item 0x20 has changed since the last call, swaps the two health HUD models to
   the matching pair (0x8E/0x8F when owned, 0x8C/0x8D otherwise) and moves elements 0x9000C and
   0x90007 to suit. The argument is not read. */
void hud_health_refresh_layout(s32 arg0) {
    HudHealthItemFlags *g = &D_00142CA0_003E4D70;
    s32 a, b;
    hud_health_layout_changed_us = (g->unk_20 != hud_health_layout_current_us);
    if (hud_health_layout_changed_us) {
        a = g->unk_20 ? 0x8E : 0x8C;
        b = g->unk_20 ? 0x8F : 0x8D;
        hud_health_layout_current_us = g->unk_20 != 0;
        gui_model_set_model(0x90002, hud_gui_movie_block_get(), a);
        gui_model_set_model(0x90001, hud_gui_movie_block_get(), b);
        gui_element_set_position_by_id(0x9000C, g->unk_20 ? 0.4025f : 0.4285f, 0.1315f);
        gui_element_set_size_by_id(0x9000C, 0.6f, 0.6f);
        gui_element_set_position_by_id(0x90007, g->unk_20 ? 0.4394f : 0.464136f, 0.133499995f);
    }
}
/* localdecomp:end func_U_003DF820 */
