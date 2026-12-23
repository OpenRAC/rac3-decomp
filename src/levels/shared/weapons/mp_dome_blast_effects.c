#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t v0, v1, v2;
    u128_t matrix[3];
} Local_51FC18;

typedef struct __attribute__((packed)) { s32 values[2]; } Pair;

/* declared by functions of L39_0051F740.c, which this file was cut from */
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L39_0051FD90 */
#include "vu0.h"

typedef struct { u8 b[0x460]; } S_0051FD90_E;
typedef struct { s32 v[6]; } S_0051FD90_C;

extern S_0051FD90_E mp_game_cameras[];
extern S_0051FD90_C mp_dome_blast_fireball_start_colors;
extern S_0051FD90_C mp_dome_blast_fireball_end_colors;
typedef struct { u8 pad[0x20]; f32 x, y, z; } S_0051FD90_P;
extern S_0051FD90_P mp_dome_blast_light;
extern f32 mp_dome_blast_near_distance __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024A938, 4");
extern f32 mp_dome_blast_mid_distance __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024A93C, 4");
extern f32 mp_dome_blast_far_distance __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024A940, 4");
extern f32 mp_dome_blast_view_range __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024A944, 4");

extern f32 vec_length(void *);
extern s32 sphere_in_view_mp(void *, void *, f32);
extern f32 rand_range_mp(f32, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 rand_int_mp(s32, s32);
extern void debris_piece_spawn(void *, void *, s32, s32, s32, s32);
extern f32 rand_angle_mp(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 rand_below_mp(s32);
extern void func_L39_005C6E90(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32);
extern void light_moby_spawn(u8 *, u8 *, s32, s32);
extern u32 colour_swap_channels(u32, s32);
extern void particle_spawn_with_velocity_mp(void *, void *, u32, u32, s32, s32, s32, s32, s32, f32);

/* Spawns the visuals of the dome explosion at pos: debris, fireballs, a flash of light and
   sparks, in amounts that depend on how close the camera is and whether the blast is in view. */
void mp_dome_blast_effects(u8 *moby, u8 *pos)
{
    vu0_v4 to_camera;
    vu0_v4 bounds;
    vu0_v4 sum;
    vu0_v4 v;
    s32 c1[6];
    s32 c2[6];
    f32 view_distance;
    s32 spark_count;
    s32 visible;
    u8 *owner;
    f32 camera_distance;
    s32 debris_count;
    s32 fireball_count;
    s32 i;
    f32 a, b, s;
    s32 *x, *y;
    s32 k;
    u32 u, w;
    S_0051FD90_P *light;

    owner = *(u8 **)(*(u8 **)(moby + 0x68) + 0x30);
    if (owner != 0)
        vec_sub_ba(&to_camera, &mp_game_cameras[owner[0x24C9]], pos);
    else
        vec_sub_ba(&to_camera, &mp_game_cameras[0], pos);
    camera_distance = vec_length(&to_camera);
    debris_count = 5;
    fireball_count = 10;
    bounds = *(vu0_v4 *)(moby + 0x10);
    spark_count = 50;
    visible = 1;
    bounds.w = 0.5f;
    if (sphere_in_view_mp(&bounds, &view_distance, mp_dome_blast_view_range) > 0) {
        if (view_distance < mp_dome_blast_near_distance * mp_dome_blast_near_distance) {
        } else if (view_distance < mp_dome_blast_mid_distance * mp_dome_blast_mid_distance) {
            debris_count = 2;
            fireball_count = 5;
            spark_count = 25;
        } else if (view_distance < mp_dome_blast_far_distance * mp_dome_blast_far_distance) {
            debris_count = 0;
            fireball_count = 5;
            spark_count = 10;
        } else {
            debris_count = 0;
            fireball_count = 3;
            spark_count = 0;
        }
    } else {
        spark_count = 0;
        debris_count = 0;
        visible = 0;
        fireball_count = 0;
    }

    if (debris_count != 0) {
        *(u128_t *)&v = 0;
        v.x = rand_range_mp(-1.0f, 1.0f);
        v.y = rand_range_mp(-1.0f, 1.0f);
        v.z = rand_range_mp(-1.0f, 1.0f);
        sum = v;
        to_camera.z += camera_distance * 0.5f;
        vec_set_length(&sum, &sum, camera_distance / 5.0f * 0.0200000014f);
        vec_set_length(&to_camera, &to_camera, (camera_distance + camera_distance) * 0.0200000014f);
        vec_add_ab(&sum, &sum, &to_camera);
        clamp_vector_length(&sum, &sum, 0.2000000179f);
        vec_rotate_by_matrix(&sum, &sum, moby + 0xC0);
        debris_piece_spawn(pos, &sum, rand_int_mp(50, 75), 0, 0, 0);
        debris_count--;
        for (i = 0; i < debris_count; i++) {
            a = rand_range_mp(0.43633232f, 0.7853982f);
            b = rand_angle_mp();
            s = rand_range_mp(13.0f, 20.0f);
            dir_from_angles(&v, s * 0.0200000014f, b, a);
            vec_rotate_by_matrix(&v, &v, moby + 0xC0);
            debris_piece_spawn(pos, &v, rand_int_mp(50, 75), 1, 0, 0);
        }
    }

    qzero(&sum);
    while (fireball_count != 0) {
        fireball_count--;
        s = rand_range_mp(8.0f, 10.0f) * 0.0200000014f;
        *(S_0051FD90_C *)c1 = mp_dome_blast_fireball_start_colors;
        *(S_0051FD90_C *)c2 = mp_dome_blast_fireball_end_colors;
        x = &c1[rand_below_mp(6)];
        y = &c2[rand_below_mp(6)];
        k = rand_int_mp(17, 33);
        func_L39_005C6E90(pos, &sum, *x, *y, k, rand_int_mp(42, 58), 0, 0, 600000.0f, s * 1.5f);
    }

    light = &mp_dome_blast_light;
    light->y = 40.0f;
    light->z = 40.0f;
    light->x = 40.0f;
    if (visible != 0)
        light_moby_spawn((u8 *)light, pos, 0, 0);

    for (fireball_count = 0; fireball_count < spark_count; fireball_count++) {
        a = rand_range_mp(0.13962634f, 0.61086523f);
        b = rand_angle_mp();
        s = rand_range_mp(16.0f, 30.0f);
        dir_from_angles(&v, s * 0.0200000014f, b, a);
        u = colour_swap_channels(0x4F007FFF, 0);
        w = colour_swap_channels(0x1F00007F, 0);
        vec_rotate_by_matrix(&v, &v, moby + 0xC0);
        particle_spawn_with_velocity_mp(pos, &v, u, w, rand_int_mp(50, 100) - 10, 1, -1, -1, 0, 40000.0f);
    }
}
/* localdecomp:end func_L39_0051FD90 */
