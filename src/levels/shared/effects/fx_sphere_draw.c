#include "common.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L12_0040DEE0 */
typedef struct { f32 x, y, z; } SphereStripPoint;
typedef struct { f32 a, b; } SphereStripUv;
__asm__(".extern D_001D6500, 4");
__asm__(".extern D_001D64D0, 4");
extern f32 sphere_ring_unit_y;
extern f32 sphere_ring_unit_x;
extern s32 D_L12_001DBBA0;
extern vu0_v4 view_camera_position;
extern SphereStripPoint sphere_strip_points_rilgar[];
extern s32 sphere_strip_colours_rilgar[];
extern SphereStripUv sphere_strip_uvs_rilgar[];
extern void matrix_cofactor(void *, void *);
extern void matrix_invert_rotation(void *, void *);
extern void packet_set_gs_register(s32, unsigned long);
extern long fx_tex0(s32);
extern void fx_strip_vu1_setup(void);
extern void vec4_transform(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_strip(s32, void *, void *, void *, s32);
/* Draws a textured sphere, or a cap of one, under matrix m as triangle strips from the pole
   down, up to ten rings. Color depends on how squarely each vertex faces the camera (k1
   threshold, k2 slope) and t scrolls the texture. A negative cnt draws -cnt rings without the
   ring-to-ring fade. */
void fx_sphere_draw(void *matrix, s32 texture, s32 rgba, s32 rings, s32 mode, f32 scroll, f32 facing_threshold, f32 facing_slope) {
    f32 local_pos[4];
    f32 world_pos[4];
    f32 normal[4];
    f32 view_dir[4];
    u8 normal_matrix[0x30];
    s32 i, n, ring_color, pole_color, faded_color, mask;
    f32 ring_angle_step, slot_angle, fade, fade_step, ring_radius, facing;
    s32 segment;
    matrix_cofactor(normal_matrix, matrix);
    matrix_invert_rotation(normal_matrix, normal_matrix);
    packet_set_gs_register(8, 0);
    ring_angle_step = 0.31415927f;
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(6, fx_tex0(texture));
    if (mode != 0) {
        if (mode == 2) {
            packet_set_gs_register(0x47, 0x513F1);
            D_L12_001DBBA0 |= 1;
        } else {
            packet_set_gs_register(0x47, 0x53001);
        }
        packet_set_gs_register(0x42, 0x8000000048UL);
        mask = 0xFF000000;
        faded_color = rgba & mask;
    } else {
        packet_set_gs_register(0x47, 0x513F1);
        packet_set_gs_register(0x42, 0x8000000044UL);
        faded_color = rgba & 0xFFFFFF;
    }
    fx_strip_vu1_setup();
    scroll = scroll - (f32)(s32)scroll + 7.0f;
    local_pos[0] = 0;
    local_pos[1] = 0;
    local_pos[2] = 1.0f;
    local_pos[3] = 1.0f;
    vec4_transform(world_pos, local_pos, matrix);
    vec_rotate_by_matrix(normal, local_pos, normal_matrix);
    vec_set_length(normal, normal, 1.0f);
    vec_sub_ab(view_dir, world_pos, &view_camera_position);
    vec_set_length(view_dir, view_dir, 1.0f);
    facing = (fabs_asm(vec3_dot(normal, view_dir)) - facing_threshold) * facing_slope;
    if (facing > 1.0f) {
        facing = 1.0f;
    } else if (facing < 0.0f) {
        facing = 0.0f;
    }
    pole_color = colour_lerp(faded_color, rgba, facing);
    for (i = 0; i < 22; i++) {
        sphere_strip_uvs_rilgar[i].a = (f32)((i / 2) & 1);
        if ((i ^ 1) & 1) {
            sphere_strip_points_rilgar[i].x = world_pos[0];
            sphere_strip_points_rilgar[i].y = world_pos[1];
            sphere_strip_points_rilgar[i].z = world_pos[2];
            sphere_strip_colours_rilgar[i] = pole_color;
            sphere_strip_uvs_rilgar[i].b = scroll;
        }
    }
    if (rings < 0) {
        fade_step = 0;
        rings = -rings;
    } else {
        fade_step = 1.0f / (f32)rings;
    }
    fade = 0;
    if (rings > 10) rings = 10;
    n = rings;
    slot_angle = fade;
    while (n != 0) {
        slot_angle += ring_angle_step;
        fade += fade_step;
        scroll -= 1.0f;
        ring_radius = fast_sin(slot_angle);
        local_pos[2] = fast_cos(slot_angle);
        ring_color = colour_lerp(rgba, faded_color, fade);
        for (i = 1, segment = 0; i < 22; i += 2, segment++) {
            local_pos[0] = ring_radius * (&sphere_ring_unit_x)[segment];
            local_pos[1] = ring_radius * (&sphere_ring_unit_y)[segment];
            vec4_transform(world_pos, local_pos, matrix);
            sphere_strip_points_rilgar[i].x = world_pos[0];
            sphere_strip_points_rilgar[i].y = world_pos[1];
            sphere_strip_points_rilgar[i].z = world_pos[2];
            vec_rotate_by_matrix(normal, local_pos, normal_matrix);
            vec_set_length(normal, normal, 1.0f);
            vec_sub_ab(view_dir, world_pos, &view_camera_position);
            vec_set_length(view_dir, view_dir, 1.0f);
            facing = (fabs_asm(vec3_dot(normal, view_dir)) - facing_threshold) * facing_slope;
            if (facing > 1.0f) {
                facing = 1.0f;
            } else if (facing < 0.0f) {
                facing = 0.0f;
            }
            sphere_strip_colours_rilgar[i] = colour_lerp(faded_color, ring_color, facing);
            sphere_strip_uvs_rilgar[i].b = scroll;
        }
        fx_strip(0x16, sphere_strip_points_rilgar, sphere_strip_colours_rilgar, sphere_strip_uvs_rilgar, 1);
        n--;
        if (n == 0) break;
        slot_angle += ring_angle_step;
        fade += fade_step;
        scroll -= 1.0f;
        ring_radius = fast_sin(slot_angle);
        local_pos[2] = fast_cos(slot_angle);
        ring_color = colour_lerp(rgba, faded_color, fade);
        for (i = 0, segment = 0; i < 22; i += 2, segment++) {
            local_pos[0] = ring_radius * (&sphere_ring_unit_x)[segment];
            local_pos[1] = ring_radius * (&sphere_ring_unit_y)[segment];
            vec4_transform(world_pos, local_pos, matrix);
            sphere_strip_points_rilgar[i].x = world_pos[0];
            sphere_strip_points_rilgar[i].y = world_pos[1];
            sphere_strip_points_rilgar[i].z = world_pos[2];
            vec_rotate_by_matrix(normal, local_pos, normal_matrix);
            vec_set_length(normal, normal, 1.0f);
            vec_sub_ab(view_dir, world_pos, &view_camera_position);
            vec_set_length(view_dir, view_dir, 1.0f);
            facing = (fabs_asm(vec3_dot(normal, view_dir)) - facing_threshold) * facing_slope;
            if (facing > 1.0f) {
                facing = 1.0f;
            } else if (facing < 0.0f) {
                facing = 0.0f;
            }
            sphere_strip_colours_rilgar[i] = colour_lerp(faded_color, ring_color, facing);
            sphere_strip_uvs_rilgar[i].b = scroll;
        }
        fx_strip(0x16, sphere_strip_points_rilgar, sphere_strip_colours_rilgar, sphere_strip_uvs_rilgar, 1);
        n--;
    }
}
/* localdecomp:end func_L12_0040DEE0 */
