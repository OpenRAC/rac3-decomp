#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/occlusion_mask_update.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/globals_render.h"
#include "structs/globals_system.h"
#include "structs/collision_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 382780.c's earlier functions (tools/port_from_us.py) */
void copy_qwords(void *, void *, s32);
s32 func_00381C88(void *, s32, s32, s32);
extern f32 camera_track_damping, camera_track_stiffness, camera_track_state32_stiffness;
extern vu0_q camera_eye_position[];
extern void copy_qwords();
extern s32 screen_center_x_00385400, screen_center_y_00385400, screen_offset_x_00385400, screen_offset_y_00385400;
extern f32 reticle_size_scale, reticle_size_max, reticle_size_min, reticle_fade_speed, reticle_outer_ring_angle, reticle_spin_speed, reticle_gauge_ref_health, reticle_gauge_arc_scale;
extern s32 reticle_ring_colours, reticle_ring_faded_colours;
extern s32 reticle_gauge_texture, reticle_gauge_outer_colour_0, reticle_gauge_outer_colour_1, reticle_gauge_outer_colour_2, reticle_gauge_outer_colour_3, reticle_gauge_inner_scale, reticle_gauge_outer_scale, reticle_gauge_back_colour, reticle_gauge_fill_colour;
extern s32 screen_offset_x_00385A98, screen_offset_y_00385A98;
extern f32 fast_atan2(f32, f32);
extern s32 screen_width_00386108, screen_height_00386108, screen_offset_x_00386108, screen_offset_y_00386108;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern u8 underwater_fog_red, underwater_fog_green, underwater_fog_blue, fog_color_r, fog_color_g, fog_color_b;
extern f32 underwater_fog_near_distance, underwater_fog_far_distance, underwater_fog_near_intensity, underwater_fog_far_intensity, fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 D_001DA5D0, D_001D9C58;
extern s32 occlusion_cell_lookup();

typedef struct {
    /* 0x00 */ f32 x, y, z, w;
    /* 0x10 */ u8 d[1][0x80];
} OcclusionDirectionTable;
extern OcclusionDirectionTable *occlusion_octant_table, *occlusion_direction_table, *occlusion_direction_table_alt;
extern u8 *occlusion_last_masks[2];
extern s32 occlusion_cell_missing;
extern s32 current_view_index;
extern u8 occlusion_mask_merged[];
extern s32 occlusion_mask[];
extern void occlusion_cell_lookup_pair(s32, s32, s32, s32, s32, s32, f32);
extern void fill_words();
extern void zero_qwords();
extern void or_qwords();
extern f32 vec_distance_xy();
/* localdecomp:start func_00386B10 */
/* The merged mask: one for each view in the Asian versions. */
#ifdef VERSION_ASIA
extern u8 occlusion_masks_merged[][0x80];
#define MERGED_MASK occlusion_masks_merged[current_view_index]
#else
#define MERGED_MASK occlusion_mask_merged
#endif
void occlusion_cell_lookup_pair(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 fparg0);
extern struct ViewMatrices view_matrices;
extern OcclusionDirectionTable *occlusion_octant_table_xr00386B10, *occlusion_direction_table_xr00386B10, *occlusion_direction_table_alt_xr00386B10;
extern s32 visibility_fallback_mode;
extern s32 occlusion_mask_update();
extern void fill_words(void *, s32, s32);
extern s32 occlusion_mask_update(void);
void func_00389D60(void (*callback)(s32), s32 argument);
void func_00389F18(void (*callback)(s32), s32 argument);

/* Fills the visibility mask at `occlusion_mask` for the camera position, using the grid cell (4 units
   per side) that holds it. Without one, it ORs together the neighboring cells, or falls back as
   `visibility_fallback_mode` says: last cell found, everything visible, or a table picked by the camera's
   direction from a center point. The last bit is always set. */
s32 occlusion_mask_update(void) {
    f32 center[4];
    f32 rel[4];
    s32 x = view_matrices.x * 0.25f;
    s32 y = view_matrices.y * 0.25f;
    s32 z = view_matrices.z * 0.25f;
    u8 *mask = (u8 *)occlusion_cell_lookup(x, y, z);
    if (mask != 0) {
        occlusion_cell_missing = 0;
        copy_qwords(occlusion_mask, mask, 0x80);
        occlusion_last_masks[current_view_index] = mask;
    } else {
        occlusion_cell_missing = 1;
        if (visibility_fallback_mode == 0) {
            s32 a = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))occlusion_cell_lookup_pair)(x - 1, y, z, x + 1, y, z, view_matrices.x * 0.25f - x);
            s32 b = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))occlusion_cell_lookup_pair)(x, y - 1, z, x, y + 1, z, view_matrices.y * 0.25f - y);
            s32 c = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))occlusion_cell_lookup_pair)(x, y, z - 1, x, y, z + 1, view_matrices.z * 0.25f - z);
            if (a != 0 || b != 0 || c != 0) {
                zero_qwords(MERGED_MASK, 0x80);
                if (a != 0) or_qwords(MERGED_MASK, MERGED_MASK, a, 0x80);
                if (b != 0) or_qwords(MERGED_MASK, MERGED_MASK, b, 0x80);
                if (c != 0) or_qwords(MERGED_MASK, MERGED_MASK, c, 0x80);
                mask = MERGED_MASK;
                occlusion_last_masks[current_view_index] = mask;
                copy_qwords(occlusion_mask, mask, 0x80);
            }
        }
        if (mask == 0) {
            switch (visibility_fallback_mode) {
            /* One mask per octant around the table's center. */
            case 2:
                if (occlusion_octant_table_xr00386B10 != 0) {
                    OcclusionDirectionTable *table = occlusion_octant_table_xr00386B10;
                    s32 a = view_matrices.x - table->x > 0.0f;
                    s32 b = view_matrices.y - table->y > 0.0f;
                    s32 c = view_matrices.z - table->z > 0.0f;
                    copy_qwords(occlusion_mask, table->d[c + b * 2 + a * 4], 0x80);
                    break;
                }
                goto case0;
            /* One mask per direction from the center: 64 azimuth steps of 64 elevation steps. */
            case 3:
                if (occlusion_direction_table_xr00386B10 != 0) {
                    s32 idx = 0;
                    center[0] = occlusion_direction_table_xr00386B10->x;
                    center[1] = occlusion_direction_table_xr00386B10->y;
                    center[2] = occlusion_direction_table_xr00386B10->z;
                    center[3] = 0.0f;
                    rel[0] = view_matrices.x - center[0];
                    rel[1] = view_matrices.y - center[1];
                    rel[2] = view_matrices.z - center[2];
                    rel[3] = 0.0f;
                    if (rel[0] > 0.0f && rel[1] > 0.0f) {
                        idx = (s32)(fast_atan2(rel[0], rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = vec_distance_xy(&view_matrices.x, center);
                    } else if (rel[0] <= 0.0f && rel[1] > 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(fast_atan2(rel[1], 0.0f - rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = vec_distance_xy(camera_eye_position, center);
                        }
                    } else if (rel[0] < 0.0f && rel[1] < 0.0f) {
                        idx = (s32)(fast_atan2(0.0f - rel[0], 0.0f - rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = 0.0f - vec_distance_xy(camera_eye_position, center);
                    } else if (rel[0] >= 0.0f && rel[1] < 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(fast_atan2(0.0f - rel[1], rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = 0.0f - vec_distance_xy(camera_eye_position, center);
                        }
                    }
                    if (rel[2] > 0.0f && rel[0] > 0.0f) {
                        idx += (s32)(fast_atan2(rel[2], rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] <= 0.0f && rel[0] > 0.0f) {
                        idx += 0x10;
                        if (rel[2] != 0.0f) idx += (s32)(fast_atan2(rel[0], 0.0f - rel[2]) * 32.0f / 3.1415927f);
                    } else if (rel[2] < 0.0f && rel[0] <= 0.0f) {
                        idx += 0x20;
                        if (rel[0] != 0.0f) idx += (s32)(fast_atan2(0.0f - rel[2], 0.0f - rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] >= 0.0f && rel[0] < 0.0f) {
                        idx += 0x30;
                        if (rel[2] != 0.0f) idx += (s32)(fast_atan2(0.0f - rel[0], rel[2]) * 32.0f / 3.1415927f);
                    }
                    copy_qwords(occlusion_mask, occlusion_direction_table_xr00386B10->d[idx], 0x80);
                    break;
                }
            case0:
            case 0:
                if (occlusion_last_masks[current_view_index] != 0) {
                    copy_qwords(occlusion_mask, occlusion_last_masks[current_view_index], 0x80);
                    break;
                }
            case 1:
                fill_words(occlusion_mask, -1, 0x80);
                break;
            case 4:
                if (occlusion_direction_table_alt_xr00386B10 != 0) {
                    s32 idx = 0;
                    center[0] = occlusion_direction_table_alt_xr00386B10->x;
                    center[1] = occlusion_direction_table_alt_xr00386B10->y;
                    center[2] = occlusion_direction_table_alt_xr00386B10->z;
                    center[3] = 0.0f;
                    rel[0] = view_matrices.x - center[0];
                    rel[1] = view_matrices.y - center[1];
                    rel[2] = view_matrices.z - center[2];
                    rel[3] = 0.0f;
                    if (rel[0] > 0.0f && rel[1] > 0.0f) {
                        idx = (s32)(fast_atan2(rel[0], rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = vec_distance_xy(&view_matrices.x, center);
                    } else if (rel[0] <= 0.0f && rel[1] > 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(fast_atan2(rel[1], 0.0f - rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = vec_distance_xy(camera_eye_position, center);
                        }
                    } else if (rel[0] < 0.0f && rel[1] < 0.0f) {
                        idx = (s32)(fast_atan2(0.0f - rel[0], 0.0f - rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = 0.0f - vec_distance_xy(camera_eye_position, center);
                    } else if (rel[0] >= 0.0f && rel[1] < 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(fast_atan2(0.0f - rel[1], rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = 0.0f - vec_distance_xy(camera_eye_position, center);
                        }
                    }
                    if (rel[2] > 0.0f && rel[0] > 0.0f) {
                        idx += (s32)(fast_atan2(rel[2], rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] <= 0.0f && rel[0] > 0.0f) {
                        idx += 0x10;
                        if (rel[2] != 0.0f) idx += (s32)(fast_atan2(rel[0], 0.0f - rel[2]) * 32.0f / 3.1415927f);
                    } else if (rel[2] < 0.0f && rel[0] <= 0.0f) {
                        idx += 0x20;
                        if (rel[0] != 0.0f) idx += (s32)(fast_atan2(0.0f - rel[2], 0.0f - rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] >= 0.0f && rel[0] < 0.0f) {
                        idx += 0x30;
                        if (rel[2] != 0.0f) idx += (s32)(fast_atan2(0.0f - rel[0], rel[2]) * 32.0f / 3.1415927f);
                    }
                    copy_qwords(occlusion_mask, occlusion_direction_table_alt_xr00386B10->d[idx], 0x80);
                } else if (occlusion_last_masks[current_view_index] != 0) {
                    copy_qwords(occlusion_mask, occlusion_last_masks[current_view_index], 0x80);
                } else {
                    fill_words(occlusion_mask, -1, 0x80);
                }
                break;
            }
        }
    }
    {
        u8 *mask_bytes = (u8 *)occlusion_mask;
        mask_bytes[0x7F] |= 0x80;
    }
}
/* localdecomp:end func_00386B10 */

/* localdecomp:start func_003875F8 */
extern s32 occlusion_update_mode;

/* Updates the visibility mask according to `occlusion_update_mode`: 0 marks everything visible, 2 computes it
   from the camera position, and any other value leaves it alone. */
void occlusion_update(void) {
    if (occlusion_update_mode == 0) {
        fill_words(occlusion_mask, -1, 0x80);
    } else if (occlusion_update_mode == 2) {
        occlusion_mask_update();
    }
}
/* localdecomp:end func_003875F8 */

/* localdecomp:start func_00387648 */
extern struct ScreenState screen_state;
extern ViewConstantsBlock render_view_state;
extern s32 screen_width_00387648, screen_height_00387648, screen_center_x_00387648, screen_center_y_00387648;
extern s32 screen_offset_x_00387648, screen_offset_y_00387648, gs_window_right, gs_window_bottom;
/* Derives the screen center and GS offsets from the display width and height, and resets the
   renderer's projection, clip and fog constants to their defaults. */
void screen_params_init(void) {
    screen_width_00387648 = (s16)screen_state.width;
    screen_height_00387648 = (s16)screen_state.height;
    screen_center_x_00387648 = screen_width_00387648 >> 1;
    screen_center_y_00387648 = screen_height_00387648 >> 1;
    screen_offset_x_00387648 = (0x800 - screen_center_x_00387648) << 4;
    screen_offset_y_00387648 = (0x800 - screen_center_y_00387648) << 4;
    gs_window_right = (screen_center_x_00387648 + 0x800) << 4;
    gs_window_bottom = (screen_center_y_00387648 + 0x800) << 4;
    render_view_state.unk_A0 = 32.0f;
    render_view_state.unk_A4 = 1048576.0f;
    render_view_state.unk_B0 = 0.62f;
    render_view_state.unk_210 = (f32)screen_width_00387648 * 0.5f;
    render_view_state.unk_214 = (f32)screen_height_00387648 * 0.5f;
    render_view_state.unk_1A0 = 2048.0f;
    render_view_state.unk_1A4 = 2048.0f;
    render_view_state.unk_218 = render_view_state.unk_210 * 4.0f;
    render_view_state.unk_21C = render_view_state.unk_214 * 4.0f;
    render_view_state.unk_22C = 524288.0f;
    render_view_state.unk_238 = 255.0f;
    render_view_state.unk_244 = screen_width_00387648 - 1;
    render_view_state.unk_24C = screen_height_00387648 - 1;
    render_view_state.unk_228 = 0.0f;
    render_view_state.unk_23C = 0.0f;
    render_view_state.unk_240 = 0;
    render_view_state.unk_248 = 0;
    render_view_state.unk_268 = 0;
}
/* localdecomp:end func_00387648 */
