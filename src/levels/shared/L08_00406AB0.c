#include "common.h"

/* localdecomp:start func_L08_00406AB0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00406AB0;
typedef struct { V_00406AB0 start, end; } P_00406AB0;
typedef struct { u8 pad[0xD4]; u8 *bytes; } G_00406AB0;
extern G_00406AB0 D_L08_0021EB18;
extern u8 D_L08_001D66B0;
extern s32 func_003C2B88(void *, s32);
extern void func_00382580(void *, f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CDF8(void *, void *, void *, f32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Scatters two sprites of the two colors, count times in each of the moby's shapes (spheres, or
   segments when the second point's w is set; probably its collision volume). low and high bound
   the random size, scale stretches their lifetime. Returns 0 if the moby has no shapes. */
s32 func_L08_00406AB0(void *moby, s32 inner_color, s32 outer_color, s32 count, f32 size_min, f32 size_max, f32 scale) {
    V_00406AB0 a, b, c;
    s32 shape_count = func_003C2B88(moby, 0);
    s32 life_min, life_max, i, j;
    f32 inv_scale;
    u8 *particle;
    P_00406AB0 *shape;

    if (shape_count != 0) {
        life_min = (s32)(scale * 10.0f);
        life_max = (s32)(scale * 15.0f);
        inv_scale = 1.0f / scale;
        shape = (P_00406AB0 *)0x70000000;
        for (i = 0; i < shape_count; i++, shape++) {
            for (j = 0; j < count; j++) {
                if (shape->end.w == 0.0f) {
                    s32 spin, life;
                    f32 size;
                    a = shape->start;
                    a.w = 1.0f;
                    func_00382580(&b, 0.0f, shape->start.w);
                    vec_add_ab(&a, &a, &b);
                    spin = (s32)func_L01_00443A18(2.0f, 5.0f);
                    size = func_003824E0(size_min, size_max) * shape->start.w;
                    life = (func_00382498(life_min, life_max) * 5 + 2) / 6;
                    func_L01_004713C8(&a, &D_L08_001D66B0, life, inner_color, spin, 127, 127, size * 210000.0f, 2100.0f, inv_scale * -3.0f * 0.00040000002f, 1);
                    spin = -(spin * 2);
                    life = (func_00382498(life_min, life_max) * 5 + 2) / 6;
                    particle = func_L01_004713C8(&a, &D_L08_001D66B0, life, outer_color, spin, 48, 48, size * 6.0f * 210000.0f, 4200.0f, inv_scale * -3.0f * 0.00040000002f, 0);
                    if (particle) {
                        particle[2] = D_L08_0021EB18.bytes[0];
                    }
                } else {
                    s32 spin, life;
                    f32 size;
                    a = shape->start;
                    b = shape->end;
                    a.w = 1.0f;
                    b.w = 1.0f;
                    func_0038CDF8(&c, &a, &b, func_003824E0(0.0f, 1.0f));
                    c.x += func_003824E0(-shape->start.w * 0.4f, shape->start.w * 0.4f);
                    c.y += func_003824E0(-shape->start.w * 0.4f, shape->start.w * 0.4f);
                    c.z += func_003824E0(-shape->start.w * 0.4f, shape->start.w * 0.4f);
                    spin = (s32)func_L01_00443A18(2.0f, 5.0f);
                    size = inv_scale * (func_003824E0(size_min, size_max) * shape->start.w);
                    life = (func_00382498(life_min, life_max) * 5 + 2) / 6;
                    func_L01_004713C8(&c, &D_L08_001D66B0, life, inner_color, spin, 127, 127, size * 210000.0f, 2100.0f, inv_scale * -3.0f * 0.00040000002f, 1);
                    spin = -(spin * 2);
                    life = (func_00382498(life_min, life_max) * 5 + 2) / 6;
                    particle = func_L01_004713C8(&c, &D_L08_001D66B0, life, outer_color, spin, 48, 48, size * 6.0f * 210000.0f, 4200.0f, inv_scale * -3.0f * 0.00040000002f, 0);
                    if (particle) {
                        particle[2] = D_L08_0021EB18.bytes[0];
                    }
                }
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L08_00406AB0 */
