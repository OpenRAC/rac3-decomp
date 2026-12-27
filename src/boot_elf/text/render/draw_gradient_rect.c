#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/draw_gradient_rect.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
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
extern s32 moby_draw_callback_count[], draw_callback_early_count[], draw_callback_middle_count[], moby_effect_callback_count[], draw_callbacks_late_count[], flat_decal_count[], letterbox_active[], letterbox_height[];
extern s32 visibility_fallback_mode[], D_001D99D4[], D_001D99D8[], surface_height_hook_active[];
extern u8 banded_overlay_enabled, D_001D58C0, queued_screen_fill;
extern unsigned long screen_copy_tex0_256, screen_copy_tex0_64;
extern s32 screen_offset_x_0038B500, screen_offset_y_0038B500;
extern s32 screen_offset_x_0038BA50, screen_offset_y_0038BA50;
extern s32 screen_offset_x_0038BC30, screen_offset_y_0038BC30;

/* localdecomp:start func_0038C6F0 */
extern s32 screen_offset_x[];
extern s32 screen_offset_y[];
extern void draw_gradient_quad(unsigned long *, s32);
/* Draws a blended rectangle from (left, top) to (right, bottom) in screen pixels at the given
   depth, shading from colors[0] on the left to colors[1] on the right. */
void draw_gradient_rect(s32 left, s32 top, s32 right, s32 bottom, unsigned long depth, s32 colors) {
    unsigned long positions[4];
    s32 origin_y = screen_offset_y[0];
    s32 origin_x = screen_offset_x[0];
    s32 bottom_fixed = (bottom << 4) + origin_y - 8;
    s32 right_fixed = (right << 4) + origin_x - 8;
    s32 top_fixed = (top << 4) + origin_y - 8;
    s32 left_fixed = (left << 4) + origin_x - 8;
    positions[0] = (unsigned long)left_fixed | ((unsigned long)top_fixed << 16) | (depth << 32);
    positions[1] = (unsigned long)right_fixed | ((unsigned long)top_fixed << 16) | (depth << 32);
    positions[2] = (unsigned long)left_fixed | ((unsigned long)bottom_fixed << 16) | (depth << 32);
    positions[3] = (unsigned long)right_fixed | ((unsigned long)bottom_fixed << 16) | (depth << 32);
    draw_gradient_quad(positions, colors);
}
/* localdecomp:end func_0038C6F0 */
