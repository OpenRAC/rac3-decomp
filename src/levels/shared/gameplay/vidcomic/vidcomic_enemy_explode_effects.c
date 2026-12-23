#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union { u128_t q; f32 f[4]; } Vec4;

/* localdecomp:start func_L30_003A14F8 */
#include "vu0.h"
typedef struct { Vec4 a; Vec4 b; } E_003A14F8;
typedef struct { u8 pad0[0xD4]; u8 *xD4; u8 pad1[0x16C - 0xD8]; u8 *x16C; } G_003A14F8;
typedef struct { u8 b0, b1, b2, b3; } P_003A14F8;
extern G_003A14F8 D_L30_0021F098;
extern u8 D_L30_001D66B0;
extern f32 D_L30_001DE9F0;
__asm__(".extern D_L30_001DE9F0, 4");
extern f32 D_L30_001DE9D0;
__asm__(".extern D_L30_001DE9D0, 4");
extern f32 D_L30_001DE9CC;
__asm__(".extern D_L30_001DE9CC, 4");
extern f32 D_L30_001DE9C4;
__asm__(".extern D_L30_001DE9C4, 4");
extern f32 D_L30_001DE9C8;
__asm__(".extern D_L30_001DE9C8, 4");
extern s32 D_L30_001DE924;
__asm__(".extern D_L30_001DE924, 4");
extern f32 D_L30_001DE9BC;
__asm__(".extern D_L30_001DE9BC, 4");
extern s32 D_L30_001DE9B8;
__asm__(".extern D_L30_001DE9B8, 4");
extern s32 D_L30_001DE9DC;
__asm__(".extern D_L30_001DE9DC, 4");
extern f32 D_L30_001DE9E4;
__asm__(".extern D_L30_001DE9E4, 4");
extern f32 D_L30_001DE9E8;
__asm__(".extern D_L30_001DE9E8, 4");
extern f32 D_L30_001DE9EC;
__asm__(".extern D_L30_001DE9EC, 4");
extern s32 D_L30_001DE9E0;
__asm__(".extern D_L30_001DE9E0, 4");
extern u8 D_L30_001DE9D8;
__asm__(".extern D_L30_001DE9D8, 4");
extern f32 D_L30_001DE9D4;
__asm__(".extern D_L30_001DE9D4, 4");
extern f32 D_L30_001DE9A8;
__asm__(".extern D_L30_001DE9A8, 4");
extern f32 D_L30_001DE9AC;
__asm__(".extern D_L30_001DE9AC, 4");
extern s32 D_L30_001DE9A0;
__asm__(".extern D_L30_001DE9A0, 4");
extern s32 D_L30_001DE9A4;
__asm__(".extern D_L30_001DE9A4, 4");
extern s32 func_003C2B88(void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_0038D328(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern P_003A14F8 *func_L30_004437E8(void *, s32, s32, s32, f32, f32);
extern void func_00382580(void *, f32, f32);
extern P_003A14F8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_00382468(s32);
extern f32 func_L01_00443A18(f32, f32);
extern void func_0038CDF8(void *, void *, void *, f32);

/* Spawns one large additive-style sprite particle of the explosion at a point and gives it the
   texture at D_L30_0021F098+0xD4. */
static __inline__ void spawn_003A14F8(Vec4 *position, s32 life, f32 size) {
    P_003A14F8 *particle;

    particle = func_L01_004713C8(position, &D_L30_001D66B0, life, D_L30_001DE9A4, 0, 0x30, 0x30, size * 210000.0f, 4200.0f, -0.0012f, 0);
    if (particle != 0) {
        particle->b2 = *D_L30_0021F098.xD4;
    }
}

/* Spawns the explosion of a vid-comic enemy: a light flash of debris, a glow, D_L30_001DE9DC
   random sprites, and a burst on each of the moby's collision shapes (spheres when the second
   vector's w is 0, otherwise a random point between the two ends). */
void func_L30_003A14F8(u8 *moby) {
    Vec4 debris_velocity;
    Vec4 glow_position;
    Vec4 glow_offset;
    u8 rotation[0x40] __attribute__((aligned(16)));
    Vec4 point;
    Vec4 point_b;
    Vec4 mid_point;
    s32 shape_count;
    s32 i;
    s32 j;
    s32 life;
    s32 spin;
    f32 glow_size;
    f32 size;
    P_003A14F8 *particle;
    P_003A14F8 *glow;
    E_003A14F8 *shape;

    shape_count = func_003C2B88(moby, 0);
    if (shape_count <= 0) {
        return;
    }
    func_0038CF68(&debris_velocity, *(void **)(moby + 0x68), D_L30_001DE9F0 * 0.020000001f);
    func_L01_00451FE0(moby, 7, (u8 *)&debris_velocity, 0xFF, 0xB4, 0, 0, 0x23,
                      D_L30_001DE9C4, D_L30_001DE9C8, D_L30_001DE9CC, D_L30_001DE9D0,
                      -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
    glow_position.q = 0;
    glow_position.f[2] = 0.7f;
    glow_position.f[0] = -0.3f;
    func_0038D328(rotation, moby + 0xF0);
    func_0038D028(&glow_offset, &glow_position, rotation);
    vec_add_ab(&glow_position, &glow_offset, moby + 0x10);
    life = (func_00382498(D_L30_001DE924 + 10, D_L30_001DE924 + 20) * 5 + 2) / 6;
    glow_size = func_003824E0(D_L30_001DE9BC * 0.7f, D_L30_001DE9BC);
    glow = func_L30_004437E8(&glow_position, D_L30_001DE9B8, D_L30_001DE9B8 & 0xFFFFFF, life, glow_size, glow_size * 0.7f);
    if (glow != 0) {
        glow->b2 = *D_L30_0021F098.xD4;
    }
    for (i = 0; i < D_L30_001DE9DC; i++) {
        func_00382580(&point, 0.3f, D_L30_001DE9E4);
        vec_add_ba(&point, moby + 0x10, &point);
        spin = func_00382498(-2, 2);
        particle = func_L01_004713C8(&point, &D_L30_001D66B0, D_L30_001DE9E0, 0x7F808080, spin, D_L30_001DE9D8, 0, D_L30_001DE9E8 * 210000.0f, D_L30_001DE9EC * 210000.0f, -0.0012f, 1);
        if (particle != 0) {
            if (func_00382468(4) != 0) {
                particle->b2 = D_L30_0021F098.x16C[4];
                particle->b3 = func_00382468(2) != 0 ? 0x44 : 0x48;
            } else {
                particle->b2 = D_L30_0021F098.x16C[0];
                particle->b3 = 0x48;
            }
        }
    }
    shape = (E_003A14F8 *)0x70000000; /* scratchpad */
    for (j = 0; j < shape_count; j++, shape++) {
        life = (func_00382498(D_L30_001DE924 - 5, D_L30_001DE924 + 10) * 5 + 2) / 6;
        if (shape->b.f[3] == 0.0f) {
            point.q = shape->a.q;
            point.f[3] = 1.0f;
            func_00382580(&point_b, 0.0f, shape->a.f[3]);
            vec_add_ab(&point, &point, &point_b);
            spin = func_L01_00443A18(2.0f, 5.0f);
            size = func_003824E0(D_L30_001DE9A8, D_L30_001DE9AC) * shape->a.f[3];
            func_L01_004713C8(&point, &D_L30_001D66B0, life, D_L30_001DE9A0, spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f, -0.0012f, 1);
            size *= D_L30_001DE9D4;
            spawn_003A14F8(&point, life, size);
        } else {
            point.q = shape->a.q;
            point_b.q = shape->b.q;
            point.f[3] = 1.0f;
            point_b.f[3] = 1.0f;
            func_0038CDF8(&mid_point, &point, &point_b, func_003824E0(0.0f, 1.0f));
            mid_point.f[0] += func_003824E0(-shape->a.f[3] * 0.4f, shape->a.f[3] * 0.4f);
            mid_point.f[1] += func_003824E0(-shape->a.f[3] * 0.4f, shape->a.f[3] * 0.4f);
            mid_point.f[2] += func_003824E0(-shape->a.f[3] * 0.4f, shape->a.f[3] * 0.4f);
            spin = func_L01_00443A18(2.0f, 5.0f);
            size = func_003824E0(D_L30_001DE9A8, D_L30_001DE9AC) * shape->a.f[3];
            func_L01_004713C8(&mid_point, &D_L30_001D66B0, life, D_L30_001DE9A0, spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f, -0.0012f, 1);
            size *= 6.0f;
            spawn_003A14F8(&mid_point, life, size);
        }
    }
}
/* localdecomp:end func_L30_003A14F8 */
