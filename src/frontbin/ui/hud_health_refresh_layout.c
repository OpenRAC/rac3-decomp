#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_health_refresh_layout.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u8 hud_health_layout_current;
extern u8 hud_health_layout_changed;
extern s32 hud_gui_movie_block_get(void);
extern s32 gui_model_set_model(s32, s32, s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
/* localdecomp:start func_003E4D70 */
__asm__(".extern D_001D955D, 1");
__asm__(".extern D_001D955C, 1");
extern struct ItemOwned item_owned;
/* When ownership of item 0x20 has changed since the last call, swaps the models of the health
   HUD's two model elements and moves elements 0x9000C and 0x90007 to match. */
void hud_health_refresh_layout(s32 arg0) {
    struct ItemOwned *owned = &item_owned;
    s32 a, b;
    hud_health_layout_changed = (owned->unk_20 != hud_health_layout_current);
    if (hud_health_layout_changed) {
        a = owned->unk_20 ? 0x8E : 0x8C;
        b = owned->unk_20 ? 0x8F : 0x8D;
        hud_health_layout_current = owned->unk_20 != 0;
        gui_model_set_model(0x90002, hud_gui_movie_block_get(), a);
        gui_model_set_model(0x90001, hud_gui_movie_block_get(), b);
        gui_element_set_position_by_id(0x9000C, owned->unk_20 ? 0.4025f : 0.4285f, 0.1315f);
        gui_element_set_size_by_id(0x9000C, 0.6f, 0.6f);
        gui_element_set_position_by_id(0x90007, owned->unk_20 ? 0.4394f : 0.464136f, 0.13f);
    }
}
/* localdecomp:end func_003E4D70 */
