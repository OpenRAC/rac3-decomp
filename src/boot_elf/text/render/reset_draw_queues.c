#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/reset_draw_queues.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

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

/* localdecomp:start func_003882D0 */
extern s32 moby_draw_callback_count[], draw_callback_early_count[], draw_callback_middle_count[], moby_effect_callback_count[], draw_callbacks_late_count[], flat_decal_count[], letterbox_active[], letterbox_height[];
extern s32 visibility_fallback_mode[], D_001D99D4[], D_001D99D8[], surface_height_hook_active[];
extern u8 banded_overlay_enabled, D_001D58C0, queued_screen_fill;
extern s32 flat_surface_enabled;
/* Zeroes the draw callback counts, the flags of the optional screen overlays and a few related
   frame globals. */
void reset_draw_queues(void) {
    moby_draw_callback_count[0] = 0;
    draw_callback_early_count[0] = 0;
    draw_callback_middle_count[0] = 0;
    moby_effect_callback_count[0] = 0;
    draw_callbacks_late_count[0] = 0;
    flat_decal_count[0] = 0;
    letterbox_active[0] = 0;
    letterbox_height[0] = 0;
    banded_overlay_enabled = 0;
    D_001D58C0 = 0;
    queued_screen_fill = 0;
    visibility_fallback_mode[0] = 0;
    D_001D99D4[0] = 0;
    D_001D99D8[0] = 0;
    surface_height_hook_active[0] = 0;
    flat_surface_enabled = 0;
}
/* localdecomp:end func_003882D0 */
