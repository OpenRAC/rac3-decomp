#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/occlusion_cell_lookup_pair.h"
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
extern s32 screen_center_x, screen_center_y, screen_offset_x_00385400, screen_offset_y_00385400;
extern f32 reticle_size_scale, reticle_size_max, reticle_size_min, reticle_fade_speed, reticle_outer_ring_angle, reticle_spin_speed, reticle_gauge_ref_health, reticle_gauge_arc_scale;
extern s32 reticle_ring_colours, reticle_ring_faded_colours;
extern s32 reticle_gauge_texture, reticle_gauge_outer_colour_0, reticle_gauge_outer_colour_1, reticle_gauge_outer_colour_2, reticle_gauge_outer_colour_3, reticle_gauge_inner_scale, reticle_gauge_outer_scale, reticle_gauge_back_colour, reticle_gauge_fill_colour;
extern s32 screen_offset_x_00385A98, screen_offset_y_00385A98;
extern s32 screen_width, screen_height, screen_offset_x_00386108, screen_offset_y_00386108;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern u8 underwater_fog_red, underwater_fog_green, underwater_fog_blue, fog_color_r, fog_color_g, fog_color_b;
extern f32 underwater_fog_near_distance, underwater_fog_far_distance, underwater_fog_near_intensity, underwater_fog_far_intensity, fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 D_001DA5D0, D_001D9C58;

/* localdecomp:start func_00386A58 */
extern s32 occlusion_cell_lookup();
/* Looks up two grid cells, trying first (x0, y0, z0) if frac is below 0.5 and (x1, y1, z1)
   otherwise, and the other one if that is empty. The result of the last lookup is left as the
   return value. */
void occlusion_cell_lookup_pair(s32 x0, s32 y0, s32 z0, s32 x1, s32 y1, s32 z1, f32 frac) {
    s32 other_x;
    s32 other_y;
    s32 other_z;

    if (frac < 0.5f) {
        /* The empty argument list passes x0, y0 and z0 straight through in their registers. */
        if (((s32 (*)())occlusion_cell_lookup)() == 0) {
            other_x = x1;
            other_y = y1;
            other_z = z1;
            goto block_5;
        }
    } else if (((s32 (*)())occlusion_cell_lookup)(x1, y1, z1) == 0) {
        other_x = x0;
        other_y = y0;
        other_z = z0;
block_5:
        ((s32 (*)())occlusion_cell_lookup)(other_x, other_y, other_z);
    }
}
/* localdecomp:end func_00386A58 */
