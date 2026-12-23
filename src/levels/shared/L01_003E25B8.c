#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_003E25B8 */
typedef struct { f32 x, y, z, radius; f32 x2, y2, z2, kind; } Bound_003E2418;
extern vu0_v4 D_L01_001E2A40;
extern u8 D_L01_00221098[];
extern f32 D_L01_001DF5D0, D_L01_001DF5D4;
__asm__(".extern D_L01_001DF5D0, 4");
__asm__(".extern D_L01_001DF5D4, 4");
/* Spawns one sparkle particle on each of a moby's collision spheres or capsules, pushed toward
   the camera, and updates the measured height and radius in vars (+0x10, +0x14). color1 sparkles
   are used at random when both colors are set. Returns 1, or 0 if the moby has no shapes. */
s32 func_L01_003E25B8(u8 *moby, u8 *vars, vu0_q *velocity, s32 color1, s32 color2)
{
    extern s32 func_003C2B88(u8 *, s32);
    extern u8 func_0013D3E0(void);
    extern void func_00382580(void *, f32, f32);
    extern void func_0038CF68(vu0_q *, vu0_q *, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern f32 func_L01_0040E570(void *, void *);
    extern void func_0038CDF8(void *, void *, void *, f32);
    vu0_v4 first, second, position, offset, delta, center;
    Bound_003E2418 *shape;
    u8 *particle_textures;
    f32 max_radius_sq, max_height, radius, camera_pull, particle_size, extent, shape_radius;
    s32 count, left, use_color1, spin, unused_life;
    u8 *particle;
    count = func_003C2B88(moby, 0);
    if (count) {
    /* The collision query writes its bound records into the EE scratchpad. */
    shape = (Bound_003E2418 *)0x70000000;
    center = *(vu0_v4 *)(moby + 0x10);
    max_radius_sq = 0.010000000707805f;
    max_height = 0.1f;
    if (count > 0) {
    particle_textures = D_L01_00221098;
    left = count;
    do {
        if (color1 && (!color2 || (func_0013D3E0() & 1))) {
            use_color1 = 1;
            radius = shape->radius * 1.25f;
            camera_pull = D_L01_001DF5D0;
        } else {
            use_color1 = 0;
            radius = shape->radius;
            camera_pull = D_L01_001DF5D4;
        }
        if (shape->kind == 0.0f) {
            position = *(vu0_v4 *)shape;
            position.w = 1.0f;
            func_00382580(&offset, 0.0f, radius);
            vec_add_ab(&position, &position, &offset);
            vec_sub_ab(&delta, &D_L01_001E2A40, &position);
            func_0038CF68((vu0_q *)&delta, (vu0_q *)&delta, camera_pull);
            vec_add_ab(&position, &position, &delta);
            spin = (s32)func_L01_00443A18(2.0f, 5.0f);
            particle_size = func_003824E0(0.7f, 1.0f) * shape->radius;
            if (use_color1) {
                particle = func_L01_004713C8(&position, velocity, (func_00382498(10, 15) * 5 + 2) / 6, color1, spin, 0x30, 0x30, particle_size * 6.0f * 210000.0f,
                    2100.0f, -0.0012000000569969416f, 0);
                if (particle) {
                    particle[3] = 0x41;
                    particle[2] = **(u8 **)(particle_textures + 0xD4);
                }
            } else {
                spin *= -2;
                particle = func_L01_004713C8(&position, velocity, (func_00382498(10, 15) * 5 + 2) / 6, color2, spin, 0x30, 0x30, particle_size * 5.0f * 210000.0f,
                    4200.0f, 0.0012000000569969416f, 0);
                if (particle) particle[2] = **(u8 **)(particle_textures + 0xD4);
            }
            extent = func_L01_0040E570(shape, &center);
            shape_radius = shape->radius;
            extent += shape_radius * shape_radius;
            if (max_radius_sq < extent) max_radius_sq = extent;
            extent = fabs_asm(shape->z - center.z) + shape_radius;
            if (max_height < extent) max_height = extent;
        } else {
            first = *(vu0_v4 *)shape;
            second = *(vu0_v4 *)((u8 *)shape + 0x10);
            first.w = 1.0f;
            second.w = 1.0f;
            func_0038CDF8(&position, &first, &second, func_003824E0(0.0f, 1.0f));
            func_00382580(&delta, 0.0f, radius);
            vec_add_ab(&position, &position, &delta);
            vec_sub_ab(&delta, &D_L01_001E2A40, &position);
            func_0038CF68((vu0_q *)&delta, (vu0_q *)&delta, camera_pull);
            vec_add_ab(&position, &position, &delta);
            spin = (s32)func_L01_00443A18(2.0f, 5.0f);
            particle_size = func_003824E0(0.7f, 1.0f) * shape->radius;
            if (use_color1) {
                particle = func_L01_004713C8(&position, velocity, (func_00382498(10, 15) * 5 + 2) / 6, color1, spin, 0x30, 0x30, particle_size * 6.0f * 210000.0f,
                    2100.0f, -0.0012000000569969416f, 0);
                if (particle) {
                    particle[3] = 0x41;
                    particle[2] = **(u8 **)(particle_textures + 0xD4);
                }
            } else {
                spin *= -2;
                particle = func_L01_004713C8(&position, velocity, (func_00382498(10, 15) * 5 + 2) / 6, color2, spin, 0x30, 0x30, particle_size * 5.0f * 210000.0f,
                    4200.0f, 0.0012000000569969416f, 0);
                if (particle) particle[2] = **(u8 **)(particle_textures + 0xD4);
            }
            extent = func_L01_0040E570(shape, &center);
            shape_radius = shape->radius;
            extent += shape_radius * shape_radius;
            if (max_radius_sq < extent) max_radius_sq = extent;
            extent = fabs_asm(shape->z - center.z) + shape_radius;
            if (max_height < extent) max_height = extent;
            extent = func_L01_0040E570((u8 *)shape + 0x10, &center);
            shape_radius = shape->radius;
            extent += shape_radius * shape_radius;
            if (max_radius_sq < extent) max_radius_sq = extent;
            extent = fabs_asm(shape->z2 - center.z) + shape_radius;
            if (max_height < extent) max_height = extent;
        }
        ++shape;
    } while (--left);
    }
    *(f32 *)(vars + 0x10) = max_height;
    *(f32 *)(vars + 0x14) = sqrt_asm(max_radius_sq);
    return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003E25B8 */
