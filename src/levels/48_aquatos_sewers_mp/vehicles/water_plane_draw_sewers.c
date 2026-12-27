#include "common.h"
#include "names/levels/data_48.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_48.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/globals_vehicles.h"

/* localdecomp:start func_L48_003DFAD0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ u8 col0[4];
    /* 0x0C */ u8 col1[4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 layer_count;
    /* 0x18 */ f32 cell_size;
    /* 0x1C */ s32 texture_base;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ f32 scale;
    /* 0x2C */ f32 height;
    /* 0x30 */ u8 unk_30[0x20];
    /* 0x50 */ s32 unk_50;
} SewerWaterVars;
typedef struct {
    /* 0x000 */ u8 unk_00[0x238];
    /* 0x238 */ f32 saved_fog_near;
    /* 0x23C */ f32 saved_fog_far;
} G_3DFAD0;
__asm__(".extern D_L48_002412DC, 16");
extern s32 mp_map_id;
__asm__(".extern D_L48_002424A8, 16");
extern u8 D_L48_002424A8;
extern G_3DFAD0 D_L48_00259500;
extern struct CameraView camera_view;
extern vu0_v4 camera_position;
extern struct WaterPlaneScrollOffsets water_plane_strip_offsets_sewers[1];
__asm__(".extern D_L48_00246A40, 8");
extern struct WaterPlaneScrollOffsets water_plane_strip_offsets_high_sewers[1];
__asm__(".extern D_L48_00246A60, 8");
extern f32 water_plane_uv_scales_sewers[2];
__asm__(".extern D_L48_002469B0, 8");
extern f32 water_plane_uv_scales_paired_sewers[2];
__asm__(".extern D_L48_002469C0, 8");
extern f32 water_plane_layer_fade_heights_sewers[2];
__asm__(".extern D_L48_00246A10, 8");
extern f32 water_plane_layer_alphas_sewers[2];
__asm__(".extern D_L48_00246A20, 8");
extern f32 water_plane_layer_grid_scales_sewers[2];
__asm__(".extern D_L48_00246A30, 8");
extern Vec3f water_plane_strip_positions_sewers[];
extern s32 water_plane_strip_colors_sewers[] __attribute__((section(".sdata")));
extern struct WaterPlaneScrollOffsets water_plane_scroll_offsets[1];
extern struct WaterPlaneScrollOffsets water_plane_strip_uvs_sewers[];
extern f32 water_plane_grid_points_sewers[][2];
extern f32 water_plane_grid_weights_sewers[];
extern Vec3f water_plane_vertex_positions_sewers[];
extern s32 water_plane_vertex_colors_sewers[];
extern struct WaterPlaneScrollOffsets water_plane_vertex_uvs_sewers[];
extern void packet_set_gs_register(s32, unsigned long);
extern long texture_tex0_get(s32);
extern void fx_strip_vu1_setup(void);
extern void camera_heading_axes(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void copy_memory_aligned(void *, void *, s32);
extern void fx_strip(s32, void *, void *, void *, s32);
extern s32 colour_lerp(u32, u32, f32);

/* from `layered_water_draw` (src/levels/shared/gameplay/layered_water.c), the same routine in 18 single-player levels */
/*
 * Draw callback of the sewers' water plane (from `layered_water_draw`, shared by 18 single-player
 * levels): a strip of 6 quads in front of the camera, then up to pVar +0x14 layers of a 60-vertex
 * disc around the camera, textured by layer (+0x1C + 100 + j) and scrolled by
 * `water_plane_scroll_offsets`, fading with the camera's height above the plane. Does nothing in
 * level 5.
 * @param moby the plane.
 */
void water_plane_draw_sewers(struct Moby *moby) {
    SewerWaterVars *pvars;
    vu0_v4 t;
    vu0_v4 forward;
    vu0_v4 side;
    vu0_v4 corners[4];
    vu0_v4 near_edge;
    vu0_v4 far_edge;
    vu0_v4 skew;
    u32 color0;
    u32 color1;
    f32 *layer_scales;
    struct WaterPlaneScrollOffsets *corner_offsets;
    struct WaterPlaneScrollOffsets *scroll;
    f32 (*grid)[2];
    f32 saved_fog_far;
    f32 saved_fog_near;
    f32 height_dist;
    f32 size;
    f32 cell_size;
    f32 lift;
    f32 layer_alpha;
    f32 f;
    f32 uv_scale;
    f32 xy_scale;
    s32 i;
    s32 layer;
    s32 vertex;

    if (mp_map_id == 5) return;
    saved_fog_near = D_L48_00259500.saved_fog_near;
    saved_fog_far = D_L48_00259500.saved_fog_far;
    pvars = moby->pvar;
    if (D_L48_002424A8 == 0) {
        D_L48_00259500.saved_fog_near = 255.0f;
        D_L48_00259500.saved_fog_far = 249.9f;
    }
    packet_set_gs_register(0x42, 0x3200000044UL);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    if (pvars->unk_03 & 0x80) {
        packet_set_gs_register(0x47, 0x5310B);
    } else {
        packet_set_gs_register(0x47, 0x513F1);
    }
    packet_set_gs_register(6, texture_tex0_get(0x16));
    fx_strip_vu1_setup();
    camera_heading_axes(&forward, &side);
    corner_offsets = water_plane_strip_offsets_sewers;
    if (camera_view.z - pvars->unk_20 > 200.0f) {
        corner_offsets = water_plane_strip_offsets_high_sewers;
    }
    for (i = 0; i < 4; i++) {
        vec_scale(&corners[i], &forward, corner_offsets[i].x);
        vec_scale(&t, &side, corner_offsets[i].y);
        if (i & 1) {
            vec_scale(&skew, &forward, pvars->scale);
            vec_add_ab(&t, &skew, &t);
        }
        vec_add_ab(&corners[i], &corners[i], &t);
    }
    for (i = 0; i < 4; i++) {
        vec_add_ab(&corners[i], &corners[i], &camera_position);
        corners[i].z = pvars->height;
    }
    vec_sub_ba(&near_edge, &corners[1], &corners[0]);
    vec_sub_ab(&far_edge, &corners[3], &corners[2]);
    for (i = 0; i < 12; i += 2) {
        f = i;
        f /= 10.0f;
        vec_scale(&t, &near_edge, f);
        vec_add_ab(&t, &t, &corners[0]);
        copy_memory_aligned(&water_plane_strip_positions_sewers[i], &t, 12);
        vec_scale(&t, &far_edge, f);
        vec_add_ab(&t, &t, &corners[2]);
        copy_memory_aligned(&water_plane_strip_positions_sewers[i + 1], &t, 12);
    }
    fx_strip(12, water_plane_strip_positions_sewers, water_plane_strip_colors_sewers, water_plane_strip_uvs_sewers, 1);
    color0 = (pvars->col0[3] << 24) | (pvars->col0[2] << 16) | (pvars->col0[1] << 8) | pvars->col0[0];
    color1 = (pvars->col1[3] << 24) | (pvars->col1[2] << 16) | (pvars->col1[1] << 8) | pvars->col1[0];
    if (pvars->unk_10 != 0 && pvars->layer_count >= 3) {
        layer_scales = water_plane_uv_scales_paired_sewers;
    } else {
        layer_scales = water_plane_uv_scales_sewers;
    }
    if (pvars->unk_10 != 0) {
        packet_set_gs_register(6, texture_tex0_get(pvars->texture_base + 100));
    } else {
        packet_set_gs_register(0x42, 0x8000000048UL);
    }
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(0x47, 0x513F1);
    height_dist = fabs_asm(camera_view.z - pvars->height);
    cell_size = pvars->cell_size;
    size = cell_size * 2.5f;
    if (height_dist < 10.0f) {
        height_dist = 10.0f;
    }
    if (pvars->unk_03 & 0x80) {
        lift = height_dist * cell_size * 2e-5f * 1.05f;
        if (lift < 0.15f) lift = 0.15f;
    } else {
        lift = height_dist * cell_size * 2e-5f;
        if (lift < 0.125f) lift = 0.125f;
    }
    if (camera_view.z < pvars->height) {
        lift = -lift;
    }
    for (layer = 0; layer < pvars->layer_count; layer++) {
        if (water_plane_layer_fade_heights_sewers[layer] < height_dist) continue;
        layer_alpha = (1.0f - height_dist / water_plane_layer_fade_heights_sewers[layer]) * water_plane_layer_alphas_sewers[layer];
        if (1.0f < layer_alpha) {
            layer_alpha = 1.0f;
        } else if (layer_alpha < 0.0f) {
            layer_alpha = 0.0f;
        }
        color1 = (color1 & 0xFFFFFF) | ((s32)(pvars->col1[3] * layer_alpha) << 24);
        if (pvars->unk_10 != 0 && (layer & 1)) {
            ((u8 *)&color0)[3] = 0;
            ((u8 *)&color1)[3] = 0;
        } else {
            ((u8 *)&color0)[3] = pvars->col0[3];
            ((u8 *)&color1)[3] = pvars->col1[3];
        }
        if (pvars->unk_10 != 0) {
            /* With layer textures on, the unpaired last layer of an odd count is not drawn. */
            if ((pvars->layer_count & 1) && layer == pvars->layer_count - 1) continue;
            if (layer & 1) {
                if (pvars->unk_50 != 0) {
                    packet_set_gs_register(0x42, 0x8000000051UL);
                } else {
                    packet_set_gs_register(0x42, 0x8000000058UL);
                }
            } else {
                packet_set_gs_register(0x42, 0x800000006AUL);
            }
        } else {
            packet_set_gs_register(6, texture_tex0_get(pvars->texture_base + 100 + layer));
        }
        uv_scale = layer_scales[layer] / size;
        xy_scale = water_plane_layer_grid_scales_sewers[layer];
        scroll = &water_plane_scroll_offsets[layer];
        grid = water_plane_grid_points_sewers;
        for (vertex = 0; vertex < 60; vertex++) {
            s32 vertex_color = colour_lerp(color1, color0, water_plane_grid_weights_sewers[vertex] * layer_alpha);
            f32 x = grid[vertex][0];
            f32 y = grid[vertex][1];
            water_plane_vertex_colors_sewers[vertex] = vertex_color;
            water_plane_vertex_uvs_sewers[vertex].x = x * uv_scale + scroll->x;
            water_plane_vertex_uvs_sewers[vertex].y = y * uv_scale + scroll->y;
            water_plane_vertex_positions_sewers[vertex].x = x * xy_scale + camera_view.x;
            water_plane_vertex_positions_sewers[vertex].y = y * xy_scale + camera_view.y;
            water_plane_vertex_positions_sewers[vertex].z = pvars->height + lift;
        }
        fx_strip(60, water_plane_vertex_positions_sewers, water_plane_vertex_colors_sewers, water_plane_vertex_uvs_sewers, 1);
    }
    D_L48_00259500.saved_fog_near = saved_fog_near;
    D_L48_00259500.saved_fog_far = saved_fog_far;
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L48_003DFAD0 */
