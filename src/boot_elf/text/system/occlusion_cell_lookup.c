#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/occlusion_cell_lookup.h"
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

/* localdecomp:start func_00386980 */
extern u8 *occlusion_grid[];
/* Looks up cell (x, y, z) in the sparse three-level grid at `occlusion_grid` (z first, then y, then
   x). Returns the address of the cell's 0x80-byte record, or 0 when the cell is outside the grid
   or empty. */
s32 occlusion_cell_lookup(s32 cell_x, s32 cell_y, s32 cell_z) {
    u8 *grid = occlusion_grid[0];
    u8 *cells = grid + *(s32 *)grid;
    u16 *node = (u16 *)(grid + 4);
    s32 y = cell_z - node[0];
    s32 x, z;
    if (y < 0 || y >= node[1]) return 0;
    if ((*(volatile u16 *)&node[2 + y]) == 0) return 0;
    node = (u16 *)(grid + node[2 + y] * 4);
    x = cell_y - node[0];
    if (x < 0 || x >= node[1]) return 0;
    if ((*(volatile u16 *)&node[2 + x]) == 0) return 0;
    node = (u16 *)(grid + node[2 + x] * 4);
    z = cell_x - node[0];
    if (z < 0 || z >= node[1]) return 0;
    if (node[2 + z] == 0xFFFF) return 0;
    return (s32)(cells + (node[2 + z] << 7));
}
/* localdecomp:end func_00386980 */
