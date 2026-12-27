#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_get_texture.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/globals_ui.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"
#include "structs/text_types.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 hud_get_texture(s32, s32);
extern s32 hud_get_texture();
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */
extern u8 gfx_clear_packet_ref[], gfx_clear_packet_copy_ref[];
extern struct HudAnimDefs *hud_anim_defs[];
s32 hud_anim_find(s32);

/* localdecomp:start func_00396D48 */
extern u8 hud_icon_lookup_failed;
extern struct HudFrameRefs *hud_frame_refs[];
extern struct HudImagePages *hud_image_pages[];
extern struct HudImagePages *hud_palette_pages[];
/* Looks up icon key in the HUD texture directory and returns the texture index of its frame n,
   or 0 if there is no such frame or either of its images has the top bit set in its first word.
   Once a key is not found, `hud_icon_lookup_failed` latches and every later call returns 0. */
s32 hud_get_texture(s32 icon_id, s32 frame) {
    s32 entry_index;
    s32 texture;
    u32 mask;
    struct HudAnimDefs *entry;
    struct HudFrameRefs *pair;
    if (hud_icon_lookup_failed == 0) {
        entry_index = hud_anim_find(icon_id);
        hud_icon_lookup_failed = (u32)entry_index >> 31;
        entry = (struct HudAnimDefs *)((entry_index << 3) + (s32)hud_anim_defs[0]);
        if (entry->key != 0xFFFF && frame < entry->unk_02) {
            texture = entry->unk_04 + frame;
            pair = (struct HudFrameRefs *)((texture << 2) + (s32)hud_frame_refs[0]);
            if (((s32)hud_palette_pages[0][(*(s16 *)&pair->unk_00)].w & 0x80000000) == 0) {
                return ((s32)hud_image_pages[0][pair->hud_image_page_index].w & 0x80000000) ? 0 : texture;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_00396D48 */
