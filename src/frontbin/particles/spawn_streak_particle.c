#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003BF2A0();


typedef int Q_3B9C50 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9C50;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 color;
    u8 b8, b9;
    u8 padA[2];
    s32 color2;
    Q_3B9C50 q10;
    V4_3B9C50 v20;
    Q_3B9C50 q30;
} S_3B9C50;
typedef struct { u8 pad[4]; u8 b4; } T_3B9C50;
extern f32 D_001D8E00;
extern f32 D_001D8E04;
extern s32 D_001D8E08;
extern s32 D_001D8E0C;
extern s32 D_001D8E10;
extern s32 D_001D8E14;
extern s32 D_001D8E18;
extern s32 D_001D8E1C;
extern f32 D_001D8E20;
extern u8 D_001D8E24;
extern u8 D_001D8E28;
extern T_3B9C50 *D_002FD004[];
extern void *func_003CD108(s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CF68(s32, s32, f32);
/* localdecomp:start func_003BF148 */
typedef struct { u8 pad[4]; u8 b4; } T_3B9C50_003BF148;
__asm__(".extern D_001D8E00_003BF148, 4");
__asm__(".extern D_001D8E04_003BF148, 4");
__asm__(".extern D_001D8E08_003BF148, 4");
__asm__(".extern D_001D8E0C_003BF148, 4");
__asm__(".extern D_001D8E10_003BF148, 4");
__asm__(".extern D_001D8E14_003BF148, 4");
__asm__(".extern D_001D8E18_003BF148, 4");
__asm__(".extern D_001D8E1C_003BF148, 4");
__asm__(".extern D_001D8E20_003BF148, 4");
__asm__(".extern D_001D8E24_003BF148, 1");
__asm__(".extern D_001D8E28_003BF148, 1");
extern f32 D_001D8E00_003BF148;
extern f32 D_001D8E04_003BF148;
extern s32 D_001D8E08_003BF148;
extern s32 D_001D8E0C_003BF148;
extern s32 D_001D8E10_003BF148;
extern s32 D_001D8E14_003BF148;
extern s32 D_001D8E18_003BF148;
extern s32 D_001D8E1C_003BF148;
extern f32 D_001D8E20_003BF148;
extern u8 D_001D8E24_003BF148;
extern u8 D_001D8E28_003BF148;
extern T_3B9C50_003BF148 *D_002FD004_003BF148[];
extern void *func_003CD108_003BF148(s32);
extern f32 func_003824E0_003BF148(f32, f32);
extern s32 func_00382498_003BF148(s32, s32);
extern void func_0038CF68_003BF148(s32, s32, f32);
/* Spawns a streak particle at a position, moving with the given velocity; its second end is
   offset along the velocity by a random factor, and it is removed once it climbs 5 units above
   where it started. Returns the particle, or 0 if none is free. */
S_3B9C50 *func_003BF148(V4_3B9C50 *position, V4_3B9C50 *velocity) {
    S_3B9C50 *particle = func_003CD108_003BF148(0);
    V4_3B9C50 tail_offset, w, t;
    f32 tail_scale, width, ceiling_height;
    s32 alpha, alpha2;
    Q_3B9C50 x, y;
    if (particle == 0) return 0;
    width = D_001D8E20_003BF148;
    tail_scale = func_003824E0_003BF148(D_001D8E00_003BF148, D_001D8E04_003BF148);
    alpha = func_00382498_003BF148(D_001D8E0C_003BF148, D_001D8E10_003BF148);
    alpha2 = func_00382498_003BF148(D_001D8E18_003BF148, D_001D8E1C_003BF148);
    *(Q_3B9C50 *)&tail_offset = *(Q_3B9C50 *)velocity;
    func_0038CF68_003BF148((s32)&tail_offset, (s32)&tail_offset, tail_scale);
    particle->color = D_001D8E08_003BF148 | (alpha << 24);
    particle->color2 = D_001D8E14_003BF148 | (alpha2 << 24);
    particle->b9 = 0x64;
    particle->b3 = D_001D8E28_003BF148;
    particle->b1 = D_001D8E24_003BF148;
    particle->b2 = D_002FD004_003BF148[0]->b4;
    particle->q10 = *(Q_3B9C50 *)position;
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(tail_offset));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*position));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(t) : "j"(x));
    w = t;
    particle->v20 = w;
    *(f32 *)((u8 *)particle + 0x1C) = width;
    particle->v20.w = 1.0f;
    ceiling_height = position->z + 5.0f;
    particle->q30 = *(Q_3B9C50 *)velocity;
    *(f32 *)((u8 *)particle + 0x3C) = ceiling_height;
    return particle;
}
/* localdecomp:end func_003BF148 */

typedef int Q_3B9DA8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9DA8;
typedef struct {
    u8 pad0[0x10];
    V4_3B9DA8 v10;
    V4_3B9DA8 v20;
    V4_3B9DA8 v30;
} S_3B9DA8;
extern void func_003CD250(s32);
/* localdecomp:start func_003BF2A0 */
typedef int Q_003BF2A0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BF2A0;
typedef struct {
    u8 pad0[0x10];
    V4_003BF2A0 v10;
    V4_003BF2A0 v20;
    V4_003BF2A0 v30;
} S_003BF2A0;
extern void func_003CD250(s32);
/* Updates a streak particle: moves both ends by its velocity and applies gravity to the
   velocity. Frees it when it rises above its ceiling height or leaves the 0 to 1024 range in x
   or y. */
void func_003BF2A0(S_003BF2A0 *particle) {
    V4_003BF2A0 *velocity = &particle->v30;
    f32 ceiling_height = velocity->w;
    V4_003BF2A0 step;
    Q_003BF2A0 a20, a10, b1, b2, r1, r2;
    if (ceiling_height < particle->v10.z || particle->v10.x < 0.0f || particle->v10.y < 0.0f || 1024.0f < particle->v10.x || 1024.0f < particle->v10.y) {
        func_003CD250((s32)particle);
        return;
    }
    /* Both ends of the streak move by the velocity (its w, the ceiling height, is cleared for
       the add); gravity then lowers the velocity. */
    step = *velocity;
    step.w = 0.0f;
    __asm__("lqc2 %0, %1" : "=j"(a20) : "m"(particle->v20));
    __asm__("lqc2 %0, %1" : "=j"(b1) : "m"(step));
    __asm__("lqc2 %0, %1" : "=j"(b2) : "m"(step));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r1) : "j"(a20), "j"(b2));
    __asm__("sqc2 %1, %0" : "=m"(particle->v20) : "j"(r1));
    __asm__("lqc2 %0, %1" : "=j"(a10) : "m"(particle->v10));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r2) : "j"(a10), "j"(b1));
    __asm__("sqc2 %1, %0" : "=m"(particle->v10) : "j"(r2));
    velocity->z -= 0.00392f;
    velocity->w = ceiling_height;
}
/* localdecomp:end func_003BF2A0 */

typedef int Q_3B9E98 __attribute__((mode(TI)));
typedef struct { V4_3B9C50 a; V4_3B9C50 b; } E_3B9E98;
extern s32 func_003C2B88_003BF390(void *, s32);
extern S_3B9C50 *func_003BF148(V4_3B9C50 *, V4_3B9C50 *);
extern void func_00382580(V4_3B9C50 *, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CDF8(void *, void *, void *, f32);
/* localdecomp:start func_003BF390 */
/* US draft of func_003BF390 (rac3-uya-decomp func_003B9E98, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: flags: the US matched it with `@ps2as` (a single-function override). */


extern s32 func_003C2B88_003BF390_003BF390(void *, s32);
extern S_3B9C50 *func_003BF148_003BF390(V4_3B9C50 *, V4_3B9C50 *);
extern void func_00382580_003BF390(V4_3B9C50 *, f32, f32);
extern f32 func_003824E0_003BF390(f32, f32);
extern void func_0038CDF8_003BF390(void *, void *, void *, f32);
/* Emits rising streak particles over a moby: four at points of particular collision shapes that
   it first nudges in place, then one at a random point inside each sphere or capsule of the
   moby. */
void func_003BF390(void *moby) {
    V4_3B9C50 velocity;
    V4_3B9C50 point;
    V4_3B9C50 jitter;
    Q_3B9E98 x, y;
    E_3B9E98 *shape;
    s32 shape_count;
    s32 i;
    shape = (E_3B9E98 *)0x70000000;
    shape_count = func_003C2B88_003BF390_003BF390(moby, 0);
    *(Q_3B9E98 *)&velocity = 0;
    velocity.z = 0.2f;
    *(f32 *)((u8 *)shape + 0x1D4) += 1.32f;
    *(f32 *)((u8 *)shape + 0x204) += -1.32f;
    func_003BF148_003BF390((V4_3B9C50 *)0x700001D0, &velocity);
    func_003BF148_003BF390((V4_3B9C50 *)0x70000200, &velocity);
    *(f32 *)((u8 *)shape + 0x180) += -0.2f;
    *(f32 *)((u8 *)shape + 0x188) += -0.15f;
    *(f32 *)((u8 *)shape + 0x120) += -0.2f;
    *(f32 *)((u8 *)shape + 0x128) += -0.15f;
    func_003BF148_003BF390((V4_3B9C50 *)0x70000180, &velocity);
    func_003BF148_003BF390((V4_3B9C50 *)0x70000120, &velocity);
    for (i = 0; i < shape_count; i++, shape++) {
        /* A zero here marks a sphere (center and radius); otherwise the entry is a capsule from
           a to b. */
        if (shape->b.w == 0.0f) {
            *(Q_3B9E98 *)&point = *(Q_3B9E98 *)&shape->a;
            point.w = 1.0f;
            func_00382580_003BF390(&jitter, 0.0f, shape->a.w);
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(point));
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(jitter));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(point) : "j"(x));
        } else {
            func_0038CDF8_003BF390(&point, &shape->a, &shape->b, func_003824E0_003BF390(0.0f, 0.9f));
            point.x += func_003824E0_003BF390(-shape->a.w * 0.4f, shape->a.w * 0.4f);
            point.y += func_003824E0_003BF390(-shape->a.w * 0.4f, shape->a.w * 0.4f);
            point.w = 1.0f;
        }
        func_003BF148_003BF390(&point, &velocity);
    }
}
/* localdecomp:end func_003BF390 */
