#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/begin_dma_section.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_render.h"
#include "structs/render_types.h"
#include "structs/collision_types.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void begin_dma_section(s32);
/* --- end of declarations from other files --- */

/* declarations of 382780.c's earlier functions (tools/port_from_us.py) */
void copy_qwords(void *, void *, s32);
s32 func_00381C88(void *, s32, s32, s32);
extern f32 camera_track_damping, camera_track_stiffness, camera_track_state32_stiffness;
extern void copy_qwords();
extern s32 screen_center_x_00385400, screen_center_y_00385400, screen_offset_x_00385400, screen_offset_y_00385400;
extern f32 reticle_size_scale, reticle_size_max, reticle_size_min, reticle_fade_speed, reticle_outer_ring_angle, reticle_spin_speed, reticle_gauge_ref_health, reticle_gauge_arc_scale;
extern s32 reticle_ring_colours, reticle_ring_faded_colours;
extern s32 reticle_gauge_texture, reticle_gauge_outer_colour_0, reticle_gauge_outer_colour_1, reticle_gauge_outer_colour_2, reticle_gauge_outer_colour_3, reticle_gauge_inner_scale, reticle_gauge_outer_scale, reticle_gauge_back_colour, reticle_gauge_fill_colour;
extern s32 screen_offset_x_00385A98, screen_offset_y_00385A98;
extern s32 screen_width_00386108, screen_height_00386108, screen_offset_x_00386108, screen_offset_y_00386108;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern u8 underwater_fog_red, underwater_fog_green, underwater_fog_blue, fog_color_r, fog_color_g, fog_color_b;
extern f32 underwater_fog_near_distance, underwater_fog_far_distance, underwater_fog_near_intensity, underwater_fog_far_intensity, fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 D_001DA5D0, D_001D9C58;
extern struct OcclusionDirectionTableAlt *occlusion_octant_table, *occlusion_direction_table, *occlusion_direction_table_alt;
extern s32 screen_width_00387648, screen_height_00387648, screen_center_x_00387648, screen_center_y_00387648;
extern s32 screen_offset_x_00387648, screen_offset_y_00387648, gs_window_right, gs_window_bottom;
extern s32 moby_draw_callback_count[], draw_callback_early_count[], draw_callback_middle_count[], moby_effect_callback_count[], draw_callbacks_late_count[], flat_decal_count[], letterbox_active[], letterbox_height[];
extern s32 visibility_fallback_mode[], D_001D99D4[], D_001D99D8[], surface_height_hook_active[];
extern u8 banded_overlay_enabled, D_001D58C0, queued_screen_fill;

/* localdecomp:start func_00389620 */
extern s32 D_001D9BF4_00389620;
extern s32 packet_write_ptr;
extern s32 texture_table_count;
extern long texture_cache_entries[];
extern s32 hud_header;
extern s32 hud_image_pages;
extern volatile s32 hud_palette_pages;
extern s32 texture_upload_count;
extern s32 vram_alloc_base;
extern s32 vram_alloc_ptr;
extern unsigned long screen_copy_tex0_256, screen_copy_tex0_64;
extern s32 indexed_frame_clut_block;
extern s32 gs_buffer_addresses[];
__asm__(".extern D_001D9BFC, 4");
__asm__(".extern D_001D58E0, 8");
__asm__(".extern D_001D58E8, 8");
__asm__(".extern D_001D58F0, 4");
extern void font_textures_invalidate(void);


/* Starts a section of the DMA chain: reserves a quadword for the tag that `dma_close_draw_section` fills
   in, and resets the texture upload state. When keep_textures is 0 it also forgets the cached
   video memory addresses, probably of textures that are no longer resident. */
void begin_dma_section(s32 keep_textures) {
    s32 entry_count;
    s32 chain;
    s32 upload_start;
    s32 i;
    s32 remaining;
    s32 j;
    long *entry;
    chain = packet_write_ptr;
    D_001D9BF4_00389620 = chain;
    chain += 0x10;
    packet_write_ptr = chain;
    upload_start = vram_alloc_base;
    entry_count = texture_table_count;
    vram_alloc_ptr = upload_start;
    texture_upload_count = 0;
    if (entry_count > 0) {
        entry = texture_cache_entries;
        for (remaining = entry_count; remaining != 0; remaining--) {
            *entry = 0;
            entry += 2;
        }
    }
    screen_copy_tex0_256 = 0;
    screen_copy_tex0_64 = 0;
    indexed_frame_clut_block = 0;
    if (keep_textures == 0) {
        for (i = 0; i < ((struct HudHeader *)hud_header)->unk_34[4]; i++) {
            u16 *vram_address = (u16 *)((i << 3) + hud_image_pages + 4);
            if (*vram_address >= (gs_buffer_addresses[1] >> 8)) {
                *vram_address = 0;
            }
        }
        for (j = 0; j < ((struct HudHeader *)hud_header)->unk_14[4]; j++) {
            *(u16 *)&((HudPalettePageEntry *)hud_palette_pages)[j].unk_04 = 0;
        }
    }
    font_textures_invalidate();
}
/* localdecomp:end func_00389620 */
