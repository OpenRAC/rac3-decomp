#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00409070 (src/levels/shared/L01_00409070.c). */
#include "common.h"

/* localdecomp:start func_L01_00406CA0 */
#include "vu0.h"
typedef int Quad_00409070 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_00409070;
typedef struct { Vec_00409070 a, b; } MobyShapePoint;
extern u8 zero_vector_us_l01[8];
typedef struct { u8 pad[0xD4]; u8 *texture; } ParticleTextureRecord;
extern ParticleTextureRecord particle_type_textures_us[];
extern s32 func_003BD668(void *, void *);
extern void func_0037E2F0(void *, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_003886C0(void *, void *, void *, f32);
s32 moby_shape_sparks_spawn_us(void *arg0, s32 arg1, s32 arg2) {
    Vec_00409070 a, b, c;
    s32 count = func_003BD668(arg0, 0);
    MobyShapePoint *p;
    s32 i;
    s32 t;
    s32 n;
    u8 *out;
    if (count == 0) return 0;
    p = (MobyShapePoint *)0x70000000;
    for (i = 0; i < count; i++, p++) {
        if (p->b.w == 0.0f) {
            f32 f, g;
            *(Quad_00409070 *)&a = *(Quad_00409070 *)&p->a;
            a.w = 1.0f;
            func_0037E2F0(&b, 0.0f, p->a.w);
            vec_add_ab(&a, &a, &b);
            t = rand_range_signed(2.0f, 5.0f);
            f = func_0037E250(0.7f, 1.0f) * p->a.w;
            particle_spawn_sprite(&a, zero_vector_us_l01, (func_0037E208(10, 15)), arg1, t, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.000833333354f, 1);
            t = -(t * 2);
            n = func_0037E208(10, 15);
            g = f * 6.0f;
            out = particle_spawn_sprite(&a, zero_vector_us_l01, (n), arg2, t, 0x30, 0x30, g * 210000.0f, 4200.0f, -0.000833333354f, 0);
            if (out) out[2] = *particle_type_textures_us[0].texture;
        } else {
            f32 f, g;
            *(Quad_00409070 *)&a = *(Quad_00409070 *)&p->a;
            *(Quad_00409070 *)&b = *(Quad_00409070 *)&p->b;
            a.w = 1.0f;
            b.w = 1.0f;
            func_003886C0(&c, &a, &b, func_0037E250(0.0f, 1.0f));
            c.x += func_0037E250(-p->a.w * 0.4f, p->a.w * 0.4f);
            c.y += func_0037E250(-p->a.w * 0.4f, p->a.w * 0.4f);
            c.z += func_0037E250(-p->a.w * 0.4f, p->a.w * 0.4f);
            t = rand_range_signed(2.0f, 5.0f);
            f = func_0037E250(0.7f, 1.0f) * p->a.w;
            particle_spawn_sprite(&c, zero_vector_us_l01, (func_0037E208(10, 15)), arg1, t, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.000833333354f, 1);
            t = -(t * 2);
            n = func_0037E208(10, 15);
            g = f * 6.0f;
            out = particle_spawn_sprite(&c, zero_vector_us_l01, (n), arg2, t, 0x30, 0x30, g * 210000.0f, 4200.0f, -0.000833333354f, 0);
            if (out) out[2] = *particle_type_textures_us[0].texture;
        }
    }
    return 1;
}
/* localdecomp:end func_L01_00406CA0 */
