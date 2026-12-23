#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x60 - 0x1C];
    f32 f60;
    f32 f64;
    f32 f68;
} State_416A50;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class_416A50;
typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x20 - 0x1C];
    u8 b20;
    u8 pad2[0x24 - 0x21];
    Class_416A50 *cls;
    u8 pad3[0x2C - 0x28];
    f32 f2C;
    u8 pad4[0x68 - 0x30];
    State_416A50 *st;
    u8 pad5[0xF0 - 0x6C];
    f32 fF0;
    f32 fF4;
    f32 fF8;
    f32 fFC;
} Obj_416A50;

typedef struct { f32 x, y; } LayeredWaterVec2;
typedef struct {
    u8 p0[0x10]; s32 w10; s32 layer_count; f32 cell_size; u8 p1C[4]; f32 base_height; f32 f24; u8 p28[4]; f32 height;
    f32 bob_amplitude; s32 w34; s32 w38; s32 w3C; f32 scroll_speed; f32 swirl_radius; f32 swirl_rate; f32 swirl_angle; u8 p50[8]; s32 w58; u8 p5C[4]; vu0_v4 last_camera_pos;
} LayeredWaterVars;
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x47]; LayeredWaterVars *p68; } LayeredWaterMoby;

/* localdecomp:start func_L02_00326C90 */
#include "vu0.h"

extern u8 hero_position[];
extern s32 current_chunk[];
extern vu0_v4 camera_position;
extern LayeredWaterVec2 layered_water_scroll_offsets_florana[1];
extern LayeredWaterVec2 layered_water_scroll_speeds_paired_florana[1];
__asm__(".extern D_L02_001DC988, 8");
extern LayeredWaterVec2 layered_water_scroll_speeds_florana[1];
__asm__(".extern D_L02_001DC968, 8");
extern f32 layered_water_uv_scales_paired_florana[2];
__asm__(".extern D_L02_001DC958, 8");
extern f32 D_L02_001DC948_00326C90[2];
__asm__(".extern D_L02_001DC948_00326C90, 8");
extern s32 level_frame_count;
extern s32 point_in_cuboid(void *, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void layered_water_init(void *, void *);
extern void uv_offset_scroll(f32 *, f32, f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern s32 layered_water_uses_list3(void *);
extern void draw_callback3_add(void *, void *);
extern void draw_callback2_add(void *, void *);
extern void layered_water_draw();
extern f32 frame_time_step;
__asm__(".extern D_001D5324, 16");
/* Update function of what is probably a water surface. While its level chunk is current and the
   hero is not in one of its excluded cuboids, it bobs the surface height, scrolls the texture
   layers (compensating for camera movement, with an optional swirl) and queues the draw
   callback. */
void layered_water_update(LayeredWaterMoby *moby) {
    LayeredWaterVars *pvars = moby->p68;
    vu0_v4 camera_delta;
    vu0_v4 shift;
    LayeredWaterVec2 *scroll_speeds;
    f32 *layer_scales;
    s32 layer;
    f32 cell_size;
    if (pvars->w58 != -1 && point_in_cuboid(hero_position, pvars->w58, 0) == 0) return;
    if (moby->b20 == 0) layered_water_init(moby, pvars);
    if (current_chunk[0] != pvars->w34) return;
    if (point_in_cuboid(hero_position, pvars->w38, 0) != 0) {
        *(s16 *)(hero_position + 0x17E) = 0;
        return;
    }
    if (point_in_cuboid(hero_position, pvars->w3C, 0) != 0) {
        *(s16 *)(hero_position + 0x17E) = 0;
        return;
    }
    cell_size = pvars->cell_size;
    *(s16 *)(hero_position + 0x17E) = 2;
    vec_sub_ba(&camera_delta, &camera_position, &pvars->last_camera_pos);
    pvars->last_camera_pos = camera_position;
    if (!(pvars->f24 < camera_position.z)) return;
    if (pvars->w10 != 0 && pvars->layer_count >= 3) {
        scroll_speeds = layered_water_scroll_speeds_paired_florana;
        layer_scales = layered_water_uv_scales_paired_florana;
    } else {
        scroll_speeds = layered_water_scroll_speeds_florana;
        layer_scales = D_L02_001DC948_00326C90;
    }
    for (layer = 0; layer < pvars->layer_count; layer++) {
        vec_scale(&shift, &camera_delta, (layer_scales[layer] * 1.5f) / (cell_size * 5.0f));
        uv_offset_scroll(&layered_water_scroll_offsets_florana[layer].x, shift.x, shift.y);
    }
    pvars->height = pvars->base_height + fast_sin((f32)(level_frame_count % 360) * 0.017444445f - 3.14f) * pvars->bob_amplitude;
    for (layer = 0; layer < pvars->layer_count; layer++, scroll_speeds++) {
        f32 t = frame_time_step * pvars->scroll_speed;
        uv_offset_scroll(&layered_water_scroll_offsets_florana[layer].x, scroll_speeds->x * t, scroll_speeds->y * t);
        if (pvars->swirl_radius != 0.0f) {
            f32 x;
            pvars->swirl_angle = angle_add(pvars->swirl_angle, pvars->swirl_rate);
            t = pvars->swirl_angle;
            if (layer & 1) t = -t;
            x = scroll_speeds->x * pvars->swirl_radius * fast_cos(t);
            uv_offset_scroll(&layered_water_scroll_offsets_florana[layer].x, x, scroll_speeds->y * pvars->swirl_radius * fast_sin(t));
        }
    }
    if (layered_water_uses_list3(pvars)) draw_callback3_add(layered_water_draw, moby);
    else draw_callback2_add(layered_water_draw, moby);
}
/* localdecomp:end func_L02_00326C90 */

/* localdecomp:start func_L02_00326FC0 */
typedef int u128_00326730 __attribute__((mode(TI)));
typedef union { u128_00326730 q; f32 f[4]; s32 w[4]; } V_00326730;

extern u128_00326730 camera_forward[];
extern void vec_set_length(V_00326730 *, V_00326730 *, f32);
extern void vec3_cross(void *, V_00326730 *, V_00326730 *);

/* Writes the camera's horizontal direction, at length 1, to the first argument, and its cross
   product with the up axis (probably the sideways axis) to the second. */
void camera_heading_axes(V_00326730 *forward, void *side) {
    V_00326730 up;
    forward->q = camera_forward[0];
    up.q = 0;
    forward->w[2] = 0;
    up.f[2] = 1.0f;
    up.f[3] = 1.0f;
    forward->f[3] = 1.0f;
    vec_set_length(forward, forward, 1.0f);
    vec3_cross(side, forward, &up);
}
/* localdecomp:end func_L02_00326FC0 */

/* localdecomp:start func_L02_00327038 */
#include "vu0.h"

typedef struct {
    u8 p0[3];
    u8 b3;
    u8 p4[4];
    u8 col0[4];
    u8 col1[4];
    s32 w10;
    s32 layer_count;
    f32 cell_size;
    s32 tex1C;
    f32 f20;
    u8 p24[4];
    f32 f28;
    f32 height;
    u8 p30[0x50 - 0x30];
    s32 w50;
} S_00327038;
typedef struct { u8 p0[0x68]; S_00327038 *s; } M_00327038;
typedef struct { u8 pad[0x238]; f32 f238; f32 f23C; } R_00327038;
typedef struct { u8 pad[0x140]; vu0_v4 pos; } LayeredWaterCamera;
typedef struct { f32 x, y, z; } LayeredWaterVec3;
typedef struct { f32 u, v; } LayeredWaterUv;

extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern s32 hero_state[];
extern u8 D_L02_001D60F8[] __attribute__((section(".sdata")));
extern R_00327038 D_L02_001E5E40;
extern LayeredWaterCamera camera_view;
extern LayeredWaterVec2 layered_water_strip_offsets_florana[] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC9D8, 8");
extern LayeredWaterVec2 layered_water_strip_offsets_high_florana[] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC9F8, 8");
extern f32 layered_water_layer_fade_heights_florana[] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC9A8, 8");
extern f32 layered_water_layer_alphas_florana[] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC9B8, 8");
extern f32 layered_water_layer_grid_scales_florana[] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC9C8, 8");
__asm__(".extern D_L02_001DC948_00326C90, 8");
__asm__(".extern D_L02_001DC958, 8");
extern LayeredWaterVec3 layered_water_strip_positions_florana[];
extern s32 layered_water_strip_colors_florana[] __attribute__((section(".sdata")));
extern s32 layered_water_strip_uvs_florana[];
extern f32 layered_water_grid_points_florana[][2];
extern f32 layered_water_grid_weights_florana[];
extern LayeredWaterVec3 layered_water_vertex_positions_florana[];
extern s32 layered_water_vertex_colors_florana[];
extern LayeredWaterUv layered_water_vertex_uvs_florana[];
extern void packet_set_gs_register(s32, unsigned long);
extern long fx_tex0(s32);
extern void fx_strip_vu1_setup(void);
extern void copy_memory_aligned(void *, void *, s32);
extern void fx_strip(s32, void *, void *, void *, s32);
extern s32 colour_lerp(u32, u32, f32);
extern void camera_heading_axes(V_00326730 *, void *);

/* Draw callback of the water surface. It draws a 12-vertex strip aligned with the camera, then
   for each texture layer a 60-vertex grid centered under the camera, fading layers out with
   height above the water. */
void layered_water_draw(M_00327038 *moby) {
    S_00327038 *pvars;
    vu0_v4 t;
    V_00326730 forward;
    vu0_v4 side;
    vu0_v4 corners[4];
    vu0_v4 near_edge;
    vu0_v4 far_edge;
    vu0_v4 skew;
    u32 color0;
    u32 color1;
    f32 *layer_scales;
    LayeredWaterVec2 *corner_offsets;
    LayeredWaterVec2 *scroll;
    f32 (*grid)[2];
    f32 saved_fog_near;
    f32 saved_fog_far;
    f32 height_dist;
    f32 size;
    f32 r;
    f32 lift;
    f32 layer_alpha;
    f32 f;
    f32 uv_scale;
    f32 xy_scale;
    s32 i;
    s32 layer;
    s32 vertex;

    if (level_current == 5) return;
    saved_fog_near = D_L02_001E5E40.f238;
    saved_fog_far = D_L02_001E5E40.f23C;
    pvars = moby->s;
    if (hero_state[0] != 0x1C && D_L02_001D60F8[0] == 0) {
        D_L02_001E5E40.f238 = 255.0f;
        D_L02_001E5E40.f23C = 249.9f;
    }
    packet_set_gs_register(0x42, 0x3200000044UL);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    if (pvars->b3 & 0x80) {
        packet_set_gs_register(0x47, 0x5310B);
    } else {
        packet_set_gs_register(0x47, 0x513F1);
    }
    packet_set_gs_register(6, fx_tex0(0x16));
    fx_strip_vu1_setup();
    camera_heading_axes(&forward, &side);
    corner_offsets = layered_water_strip_offsets_florana;
    if (camera_view.pos.z - pvars->f20 > 200.0f) {
        corner_offsets = layered_water_strip_offsets_high_florana;
    }
    for (i = 0; i < 4; i++) {
        vec_scale(&corners[i], &forward, corner_offsets[i].x);
        vec_scale(&t, &side, corner_offsets[i].y);
        if (i & 1) {
            vec_scale(&skew, &forward, pvars->f28);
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
        copy_memory_aligned(&layered_water_strip_positions_florana[i], &t, 12);
        vec_scale(&t, &far_edge, f);
        vec_add_ab(&t, &t, &corners[2]);
        copy_memory_aligned(&layered_water_strip_positions_florana[i + 1], &t, 12);
    }
    fx_strip(12, layered_water_strip_positions_florana, layered_water_strip_colors_florana, layered_water_strip_uvs_florana, 1);
    color0 = (pvars->col0[3] << 24) | (pvars->col0[2] << 16) | (pvars->col0[1] << 8) | pvars->col0[0];
    color1 = (pvars->col1[3] << 24) | (pvars->col1[2] << 16) | (pvars->col1[1] << 8) | pvars->col1[0];
    if (pvars->w10 != 0 && pvars->layer_count >= 3) {
        layer_scales = layered_water_uv_scales_paired_florana;
    } else {
        layer_scales = D_L02_001DC948_00326C90;
    }
    if (pvars->w10 != 0) {
        packet_set_gs_register(6, fx_tex0(pvars->tex1C + 100));
    } else {
        packet_set_gs_register(0x42, 0x8000000048UL);
    }
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(0x47, 0x513F1);
    height_dist = fabs_asm(camera_view.pos.z - pvars->height);
    r = pvars->cell_size;
    size = r * 2.5f;
    if (height_dist < 10.0f) {
        height_dist = 10.0f;
    }
    if (pvars->b3 & 0x80) {
        lift = height_dist * r * 2e-5f * 1.05f;
        if (lift < 0.15f) lift = 0.15f;
    } else {
        lift = height_dist * r * 2e-5f;
        if (lift < 0.125f) lift = 0.125f;
    }
    if (camera_view.pos.z < pvars->height) {
        lift = -lift;
    }
    for (layer = 0; layer < pvars->layer_count; layer++) {
        if (layered_water_layer_fade_heights_florana[layer] < height_dist) continue;
        layer_alpha = (1.0f - height_dist / layered_water_layer_fade_heights_florana[layer]) * layered_water_layer_alphas_florana[layer];
        if (1.0f < layer_alpha) {
            layer_alpha = 1.0f;
        } else if (layer_alpha < 0.0f) {
            layer_alpha = 0.0f;
        }
        color1 = (color1 & 0xFFFFFF) | ((s32)(pvars->col1[3] * layer_alpha) << 24);
        if (pvars->w10 != 0 && (layer & 1)) {
            ((u8 *)&color0)[3] = 0;
            ((u8 *)&color1)[3] = 0;
        } else {
            ((u8 *)&color0)[3] = pvars->col0[3];
            ((u8 *)&color1)[3] = pvars->col1[3];
        }
        if (pvars->w10 != 0) {
            if ((pvars->layer_count & 1) && layer == pvars->layer_count - 1) continue;
            if (layer & 1) {
                if (pvars->w50 != 0) {
                    packet_set_gs_register(0x42, 0x8000000051UL);
                } else {
                    packet_set_gs_register(0x42, 0x8000000058UL);
                }
            } else {
                packet_set_gs_register(0x42, 0x800000006AUL);
            }
        } else {
            packet_set_gs_register(6, fx_tex0(pvars->tex1C + 100 + layer));
        }
        uv_scale = layer_scales[layer] / size;
        xy_scale = layered_water_layer_grid_scales_florana[layer];
        scroll = &layered_water_scroll_offsets_florana[layer];
        grid = layered_water_grid_points_florana;
        for (vertex = 0; vertex < 60; vertex++) {
            s32 c = colour_lerp(color1, color0, layered_water_grid_weights_florana[vertex] * layer_alpha);
            f32 x = grid[vertex][0];
            f32 y = grid[vertex][1];
            layered_water_vertex_colors_florana[vertex] = c;
            layered_water_vertex_uvs_florana[vertex].u = x * uv_scale + scroll->x;
            layered_water_vertex_uvs_florana[vertex].v = y * uv_scale + scroll->y;
            layered_water_vertex_positions_florana[vertex].x = x * xy_scale + camera_view.pos.x;
            layered_water_vertex_positions_florana[vertex].y = y * xy_scale + camera_view.pos.y;
            layered_water_vertex_positions_florana[vertex].z = pvars->height + lift;
        }
        fx_strip(60, layered_water_vertex_positions_florana, layered_water_vertex_colors_florana, layered_water_vertex_uvs_florana, 1);
    }
    D_L02_001E5E40.f238 = saved_fog_near;
    D_L02_001E5E40.f23C = saved_fog_far;
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L02_00327038 */

/* localdecomp:start func_L02_003278C0 */
#include "vu0.h"
extern f32 layered_water_grid_points_florana[][2];
extern f32 layered_water_grid_weights_florana[];

/* Appends one vertex (x, y) to the water grid and stores its blend weight, which eases from 1 at
   the center to 0 at distance d, then advances the vertex count. */
void layered_water_add_vertex(f32 max_dist, void *count, f32 x, f32 y) {
    s32 *vertex_count = (s32 *)count;
    f32 weight = sqrt_asm(x * x + y * y);

    layered_water_grid_points_florana[*vertex_count][0] = x;
    weight = weight / max_dist;
    layered_water_grid_points_florana[*vertex_count][1] = y;
    if (1.0f < weight) {
        weight = 1.0f;
    }
    weight = 1.0f - weight;
    layered_water_grid_weights_florana[*vertex_count] = weight + weight - weight * weight;
    (*vertex_count)++;
}
/* localdecomp:end func_L02_003278C0 */

/* localdecomp:start func_L02_00327960 */
extern s32 layered_water_strip_uvs_florana[];
extern s32 layered_water_strip_colors_florana[] __attribute__((section(".sdata")));
extern s32 colour_lerp(u32, u32, f32);
extern void layered_water_add_vertex(f32, void *, f32, f32);

/* Builds the fixed geometry of the water surface: the edge strip's colors, blending the two
   surface colors, and a 5 by 5 cell grid of zigzag rows. */
void layered_water_build_mesh(s32 unused, u8 *pvars) {
    s32 i;
    s32 *colors;
    s32 *uvs;
    u32 color0;
    u32 color1;
    s32 vertex_count;
    f32 cell_size;
    f32 half_width;
    f32 row_y;
    f32 next_y;
    f32 x;
    s32 j;
    s32 k;
    s32 r;

    uvs = layered_water_strip_uvs_florana;
    i = 0;
    color0 = (pvars[3] << 24) | (pvars[2] << 16) | (pvars[1] << 8) | pvars[0];
    color1 = (pvars[7] << 24) | (pvars[6] << 16) | (pvars[5] << 8) | pvars[4];
    colors = layered_water_strip_colors_florana;
    for (; i < 12; i += 2) {
        uvs[0] = 0;
        uvs[1] = 0;
        r = colour_lerp(color0, color1, i / 10.0f);
        colors[0] = r;
        colors[1] = r;
        colors += 2;
        uvs += 4;
    }
    cell_size = *(f32 *)(pvars + 0x18);
    vertex_count = 0;
    half_width = cell_size * 2.5f;
    row_y = -half_width;
    for (k = 0; k < 5; k++) {
        if (k & 1) {
            next_y = row_y + cell_size;
            x = half_width;
            for (j = 5; j >= 0; j--) {
                layered_water_add_vertex(half_width, &vertex_count, x, row_y);
                layered_water_add_vertex(half_width, &vertex_count, x, next_y);
                x -= cell_size;
            }
        } else {
            x = -half_width;
            next_y = row_y + cell_size;
            for (j = 5; j >= 0; j--) {
                layered_water_add_vertex(half_width, &vertex_count, x, row_y);
                layered_water_add_vertex(half_width, &vertex_count, x, next_y);
                x += cell_size;
            }
        }
        row_y = next_y;
    }
}
/* localdecomp:end func_L02_00327960 */

/* localdecomp:start func_L02_00327B50 */
/* log:
 * v1: first draft
 */
#include "vu0.h"

extern vu0_v4 camera_position;
extern LayeredWaterVec2 layered_water_scroll_offsets_florana[1];
extern void moby_set_state(void *, int, int);
extern float rand_range(float, float);
extern void layered_water_build_mesh(s32 unused, u8 *p);

/* Initializes the water surface: makes it opaque, doubles the layer count (at most 4), caps the
   cell size at 32, gives each layer a random scroll offset and builds the grid. */
void layered_water_init(void *moby_ptr, void *pvars_ptr) {
    u8 *moby = moby_ptr;
    LayeredWaterVars *pvars = pvars_ptr;
    s32 i;

    moby_set_state(moby, 1, -1);
    moby[0x30] = 0xFF;
    pvars->layer_count = pvars->layer_count * 2;
    if (pvars->layer_count > 4) pvars->layer_count = 4;
    else if (pvars->layer_count < 0) pvars->layer_count = 0;
    if (pvars->cell_size > 32.0f) pvars->cell_size = 32.0f;
    for (i = 0; i < pvars->layer_count; i++) {
        layered_water_scroll_offsets_florana[i].x = rand_range(0.0f, 1.0f);
        layered_water_scroll_offsets_florana[i].y = rand_range(0.0f, 1.0f);
    }
    pvars->swirl_angle = 0.0f;
    layered_water_build_mesh((s32)moby, (u8 *)pvars);
    pvars->last_camera_pos = camera_position;
}
/* localdecomp:end func_L02_00327B50 */

/* localdecomp:start func_L02_00327C70 */
/* Adds (x, y) to a pair of texture offsets and keeps only the fractional part of each. */
void uv_offset_scroll(f32 *offset, f32 x, f32 y) {
    f32 new_u = offset[0] + x;
    f32 new_v = offset[1] + y;

    offset[0] = new_u - (f32)(s32)new_u;
    offset[1] = new_v - (f32)(s32)new_v;
}
/* localdecomp:end func_L02_00327C70 */

/* localdecomp:start func_L02_00327CC0 */
/* Returns bit 7 of byte 3 of the pvars (the alpha of the first color). The water update uses it
   to choose which draw callback list to use. */
s32 layered_water_uses_list3(void *pvars) {
    return (*(u8 *)((u8 *)pvars + 3)) & 0x80;
}
/* localdecomp:end func_L02_00327CC0 */
