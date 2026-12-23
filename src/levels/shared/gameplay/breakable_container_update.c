#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L19_0030D130 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0030D130;

extern s32 moby_array_end[] __attribute__((section(".sdata")));
extern s32 frame_counter[] __attribute__((section(".sdata")));
extern s32 breakable_container_glow_colour_high[] __attribute__((section(".sdata")));
__asm__(".extern D_L19_001DC5C8, 4");
extern s32 breakable_container_glow_colour_low;
__asm__(".extern D_L19_001DC5D0, 2");
extern u16 breakable_container_bangle_mask;
__asm__(".extern D_L19_001DC5D4, 2");
extern u16 breakable_container_broken_bangle_mask;
__asm__(".extern D_L19_001DC5D8, 4");
extern s32 D_L19_001DC5D8;
__asm__(".extern D_L19_001DC5DC, 4");
extern f32 D_L19_001DC5DC;
__asm__(".extern D_L19_001DC5E0, 4");
extern f32 D_L19_001DC5E0;
__asm__(".extern D_L19_001DC5E4, 4");
extern f32 D_L19_001DC5E4;
__asm__(".extern D_L19_001DC5E8, 4");
extern f32 D_L19_001DC5E8;
extern u8 zero_vector[] __attribute__((section(".sdata")));

void moby_set_state(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
void breakable_container_draw(void *);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void glint_pieces_spawn(void *, void *, s32, s32, void *, f32, f32, f32, f32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_set_triggered(void *, s32);

/* Update of a breakable container (the one Gadgebots appear from, probably). While on screen it
   draws itself as glass and pulses its glow; when damaged it shatters into pieces, plays its
   sound and is marked as triggered and hidden. */
void breakable_container_update(u8 *moby) {
    V4_0030D130 offset, velocity;

    switch (moby[0x20]) {
    case 0:
        if ((s32)moby < moby_array_end[0]) {
            *(s32 *)(moby + 0x9C) = 15;
            moby_set_state(moby, 3, -1);
        } else {
            *(u16 *)(moby + 0x7C) = breakable_container_bangle_mask;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby[0x31]) {
            draw_callback2_add(breakable_container_draw, moby);
            *(s32 *)(moby + 0x78) = colour_lerp(breakable_container_glow_colour_low, breakable_container_glow_colour_high[0],
                (fast_sin((f32)(frame_counter[0] % 150) / 150.0f * 6.28318f - 3.14159f) + 1.0f) * 0.5f);
        }
        if (damage_queue_get(moby, 0x10000, 0)) {
            *(u128_t *)&offset = 0;
            *(u128_t *)&velocity = 0;
            offset.z = 0.5f;
            velocity.z = 0.060000002f;
            vec_add_ba(&offset, &offset, moby + 0x10);
            glint_pieces_spawn(moby, &offset, 5, 1, &velocity, 0.333f, 3.0f, 0.5f, 1.0f, 0x504040C0, 0, 180);
            func_L01_00451FE0(moby, D_L19_001DC5D8, zero_vector, 255, 180, 0, 0, 35, 0, 3,
                D_L19_001DC5DC, D_L19_001DC5E0, D_L19_001DC5E4, D_L19_001DC5E8, -1.0f, -1.0f, 1.0f, 1.0f);
            moby_play_sound(0, 0, moby);
            *(u16 *)(moby + 0x7C) = breakable_container_broken_bangle_mask;
            moby_set_triggered(moby, 1);
            *(s32 *)(moby + 0x9C) = 15;
            *(u16 *)(moby + 0x34) |= 2;
            moby_set_state(moby, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L19_0030D130 */

/* localdecomp:start func_L19_0030D388 */
#include "vu0.h"

typedef struct {
    u128_t vertices[4];
    u32 colors[4];
    f32 uv[4][2];
    unsigned long zero;
    unsigned long texture;
    unsigned long prim;
    unsigned long mode;
} ContainerShellQuad;

extern u8 game_camera[];
extern vu0_v4 camera_position;
extern f32 breakable_container_world_vertices[][4];
extern f32 breakable_container_model_vertices[][4];
extern f32 breakable_container_vertex_normals[][4];
extern f32 breakable_container_face_centres[][4];
extern f32 breakable_container_face_normals[][4];
extern f32 breakable_container_reflect_uvs[][2];
extern f32 breakable_container_fixed_uvs[][2];
extern s16 breakable_container_face_corners[][8];
__asm__(".extern D_L19_001DC608, 4");
extern f32 breakable_container_normal_scale;
__asm__(".extern D_L19_001DC600, 4");
extern s32 breakable_container_texture;
__asm__(".extern D_L19_001DC5EC, 4");
extern s32 breakable_container_blend_a;
__asm__(".extern D_L19_001DC5F0, 4");
extern s32 breakable_container_blend_b;
__asm__(".extern D_L19_001DC5F4, 4");
extern s32 breakable_container_blend_c;
__asm__(".extern D_L19_001DC5F8, 4");
extern s32 breakable_container_blend_d;
__asm__(".extern D_L19_001DC5FC, 4");
extern s32 breakable_container_blend_fix;
__asm__(".extern D_L19_001DC604, 4");
extern u32 breakable_container_shell_colour;

extern void vec_set_length(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern long fx_tex0(s32);
extern void fx_quad_draw(void *, s32, s32);

/* from rac1-decomp's draw_gadgebot_spawn_container: transform src by the matrix into dst */
static __inline__ void TransformPoint_0030D388(f32 *dst, f32 *src, f32 (*m)[4]) {
    vec4_transform(dst, src, m);
}

/* from rac1-decomp's draw_gadgebot_spawn_container */
/* Draws the breakable container as a shiny shell of 42 quads, skipping back faces. Within 16
   units of the camera the texture coordinates are computed per vertex as a reflection; farther
   away fixed ones are used. */
void breakable_container_draw(void *moby_arg) {
    u8 *moby = moby_arg;
    ContainerShellQuad quad;
    f32 matrix[3][4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    f32 view_dir[4] __attribute__((aligned(16)));
    f32 face_center[4] __attribute__((aligned(16)));
    f32 normal[4] __attribute__((aligned(16)));
    f32 projected[4] __attribute__((aligned(16)));
    s32 camera_near;
    s32 i;
    f32 scale;
    f32 reflect_length;
    f32 *camera;

    scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    vec_set_length(matrix[0], moby + 0xC0, scale);
    vec_set_length(matrix[1], moby + 0xD0, scale);
    vec_set_length(matrix[2], moby + 0xE0, scale);
    position[0] = *(f32 *)(moby + 0x10);
    position[1] = *(f32 *)(moby + 0x14);
    position[2] = *(f32 *)(moby + 0x18);
    position[3] = 1.0f;
    camera_near = 0;
    camera = (f32 *)game_camera;
    if (fabs_asm(camera[0x140 / 4] - position[0]) < 16.0f && fabs_asm(camera[0x144 / 4] - *(f32 *)(moby + 0x14)) < 16.0f) {
        camera_near = 1;
    }
    if (camera_near) {
        for (i = 0; i < 57; i++) {
            vec4_transform(breakable_container_world_vertices[i], breakable_container_model_vertices[i], matrix);
            vec_sub_ab(view_dir, breakable_container_world_vertices[i], &camera_position);
            vec_set_length(view_dir, view_dir, 1.0f);
            vec4_transform(normal, breakable_container_vertex_normals[i], matrix);
            vec_set_length(normal, normal, breakable_container_normal_scale);
            scale = vec3_dot(normal, view_dir);
            vec_scale(projected, normal, scale + scale);
            vec_sub_ab(projected, view_dir, projected);
            vec_set_length(projected, projected, 1.0f);
            projected[2] += 1.0f;
            reflect_length = sqrt_asm(projected[2] + projected[2]);
            breakable_container_reflect_uvs[i][0] = projected[0] / (reflect_length + reflect_length) + 0.5f;
            breakable_container_reflect_uvs[i][1] = projected[1] / (reflect_length + reflect_length) + 0.5f;
        }
    } else {
        for (i = 0; i < 57; i++) {
            vec4_transform(breakable_container_world_vertices[i], breakable_container_model_vertices[i], matrix);
        }
    }
    quad.texture = fx_tex0(breakable_container_texture);
    quad.prim = 0xFF9000000260L;
    quad.mode = (long)breakable_container_blend_a | (long)breakable_container_blend_b << 2 | (long)breakable_container_blend_c << 4 |
                (long)breakable_container_blend_d << 6 | (long)breakable_container_blend_fix << 32;
    quad.zero = 0;
    quad.colors[3] = breakable_container_shell_colour;
    quad.colors[2] = breakable_container_shell_colour;
    quad.colors[1] = breakable_container_shell_colour;
    quad.colors[0] = breakable_container_shell_colour;
    i = 0;
    do {
        f32 *center = face_center;
        TransformPoint_0030D388(center, breakable_container_face_centres[i], matrix);
        vec_sub_ab(view_dir, center, &camera_position);
        vec_set_length(view_dir, view_dir, 1.0f);
        vec_rotate_by_matrix(center, breakable_container_face_normals[i], matrix);
        if (!(0.0f < vec3_dot(view_dir, center))) {
            s16 *corners = breakable_container_face_corners[i];
            s32 j;
            for (j = 0; j < 4; j++, corners += 2) {
                s16 vertex = corners[0];
                quad.vertices[j] = *(u128_t *)breakable_container_world_vertices[vertex];
                if (camera_near) {
                    quad.uv[j][0] = breakable_container_reflect_uvs[vertex][0];
                    quad.uv[j][1] = breakable_container_reflect_uvs[vertex][1];
                } else {
                    quad.uv[j][0] = breakable_container_fixed_uvs[corners[1]][0];
                    quad.uv[j][1] = breakable_container_fixed_uvs[corners[1]][1];
                }
            }
            fx_quad_draw(&quad, 0, 0);
        }
        i++;
    } while (i < 42);
}
/* localdecomp:end func_L19_0030D388 */
