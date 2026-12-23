#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003E25B8 (src/levels/shared/L01_003E25B8.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_003E0870 */
typedef struct { f32 x, y, z, radius; f32 x2, y2, z2, kind; } MaterializeShapeBound;
extern vu0_v4 camera_transform_us;
extern u8 particle_type_textures_us[];
extern f32 materialize_fx_color1_camera_pull_us, materialize_fx_color2_camera_pull_us;
__asm__(".extern D_L01_001DF610, 4");
__asm__(".extern D_L01_001DF614, 4");
s32 materialize_fx_sparkle_moby(u8 *self, u8 *vars, vu0_q *velocity, s32 color1, s32 color2)
{
    extern s32 func_003BD668(u8 *, s32);
    extern u8 func_0013D3E0(void);
    extern void func_0037E2F0(void *, f32, f32);
    extern void func_00388830(vu0_q *, vu0_q *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern f32 dist2_xy(void *, void *);
    extern void func_003886C0(void *, void *, void *, f32);
    vu0_v4 first, second, position, offset, delta, center;
    MaterializeShapeBound *bound;
    u8 *pg;
    f32 max_radius, max_height, radius, pull, size, d, r;
    s32 count, left, special, spin, life;
    u8 *particle;
    count = func_003BD668(self, 0);
    if (count) {
    /* The collision query writes its bound records into the EE scratchpad. */
    bound = (MaterializeShapeBound *)0x70000000;
    center = *(vu0_v4 *)(self + 0x10);
    max_radius = 0.010000000707805f;
    max_height = 0.1f;
    if (count > 0) {
    pg = particle_type_textures_us;
    left = count;
    do {
        if (color1 && (!color2 || (func_0013D3E0() & 1))) {
            special = 1;
            radius = bound->radius * 1.25f;
            pull = materialize_fx_color1_camera_pull_us;
        } else {
            special = 0;
            radius = bound->radius;
            pull = materialize_fx_color2_camera_pull_us;
        }
        if (bound->kind == 0.0f) {
            position = *(vu0_v4 *)bound;
            position.w = 1.0f;
            func_0037E2F0(&offset, 0.0f, radius);
            vec_add_ab(&position, &position, &offset);
            vec_sub_ab(&delta, &camera_transform_us, &position);
            func_00388830((vu0_q *)&delta, (vu0_q *)&delta, pull);
            vec_add_ab(&position, &position, &delta);
            spin = (s32)rand_range_signed(2.0f, 5.0f);
            size = func_0037E250(0.7f, 1.0f) * bound->radius;
            if (special) {
                particle = particle_spawn_sprite(&position, velocity, (func_0037E208(10, 15)), color1, spin, 0x30, 0x30, size * 6.0f * 210000.0f,
                    2100.0f, -0.000833333354f, 0);
                if (particle) {
                    particle[3] = 0x41;
                    particle[2] = **(u8 **)(pg + 0xD4);
                }
            } else {
                spin *= -2;
                particle = particle_spawn_sprite(&position, velocity, (func_0037E208(10, 15)), color2, spin, 0x30, 0x30, size * 5.0f * 210000.0f,
                    4200.0f, 0.000833333354f, 0);
                if (particle) particle[2] = **(u8 **)(pg + 0xD4);
            }
            d = dist2_xy(bound, &center);
            r = bound->radius;
            d += r * r;
            if (max_radius < d) max_radius = d;
            d = fabs_asm(bound->z - center.z) + r;
            if (max_height < d) max_height = d;
        } else {
            first = *(vu0_v4 *)bound;
            second = *(vu0_v4 *)((u8 *)bound + 0x10);
            first.w = 1.0f;
            second.w = 1.0f;
            func_003886C0(&position, &first, &second, func_0037E250(0.0f, 1.0f));
            func_0037E2F0(&delta, 0.0f, radius);
            vec_add_ab(&position, &position, &delta);
            vec_sub_ab(&delta, &camera_transform_us, &position);
            func_00388830((vu0_q *)&delta, (vu0_q *)&delta, pull);
            vec_add_ab(&position, &position, &delta);
            spin = (s32)rand_range_signed(2.0f, 5.0f);
            size = func_0037E250(0.7f, 1.0f) * bound->radius;
            if (special) {
                particle = particle_spawn_sprite(&position, velocity, (func_0037E208(10, 15)), color1, spin, 0x30, 0x30, size * 6.0f * 210000.0f,
                    2100.0f, -0.000833333354f, 0);
                if (particle) {
                    particle[3] = 0x41;
                    particle[2] = **(u8 **)(pg + 0xD4);
                }
            } else {
                spin *= -2;
                particle = particle_spawn_sprite(&position, velocity, (func_0037E208(10, 15)), color2, spin, 0x30, 0x30, size * 5.0f * 210000.0f,
                    4200.0f, 0.000833333354f, 0);
                if (particle) particle[2] = **(u8 **)(pg + 0xD4);
            }
            d = dist2_xy(bound, &center);
            r = bound->radius;
            d += r * r;
            if (max_radius < d) max_radius = d;
            d = fabs_asm(bound->z - center.z) + r;
            if (max_height < d) max_height = d;
            d = dist2_xy((u8 *)bound + 0x10, &center);
            r = bound->radius;
            d += r * r;
            if (max_radius < d) max_radius = d;
            d = fabs_asm(bound->z2 - center.z) + r;
            if (max_height < d) max_height = d;
        }
        ++bound;
    } while (--left);
    }
    *(f32 *)(vars + 0x10) = max_height;
    *(f32 *)(vars + 0x14) = sqrt_asm(max_radius);
    return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003E0870 */
