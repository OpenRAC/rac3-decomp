#include "common.h"

/* declared by functions of L30_0034E420.c, which this file was cut from */
typedef struct { s16 a, b; f32 c; s32 d, e, f; void *g; } S_0034E710;
extern S_0034E710 D_L30_001E1260 __attribute__((section(".sdata")));
extern void func_L30_0034E8A8(void *, void *);

/* localdecomp:start func_L30_0034E8A8 */
#include "vu0.h"
typedef struct {
    u8 pad0[3];
    u8 alpha;
    s32 col0;
    u8 pad8[2];
    s16 hA;
    s32 col1;
    f32 p0[4];
    f32 p1[4];
} S_0034E8A8_A;
typedef struct {
    u8 *moby;
    void *p4;
    u8 b8;
    u8 b9;
    u8 bA;
    u8 padB;
    f32 angle;
} S_0034E8A8_B;
extern f32 D_L30_001DD558; __asm__(".extern D_L30_001DD558, 4");
extern u8 D_L30_001DD55C; __asm__(".extern D_L30_001DD55C, 1");
extern f32 D_L30_001DD560; __asm__(".extern D_L30_001DD560, 4");
extern f32 D_L30_001DD564; __asm__(".extern D_L30_001DD564, 4");
extern f32 D_L30_001DD570; __asm__(".extern D_L30_001DD570, 4");
extern f32 D_L30_001DD57C; __asm__(".extern D_L30_001DD57C, 4");
extern f32 D_L30_001DD580; __asm__(".extern D_L30_001DD580, 4");
extern void func_L30_0034E420(void *, void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CF00(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
/* Update for a pickup's streak particles: a line segment pointing out from the glow point at a
   random angle, whose ends move outward with age and are colored by their distance from the
   center. */
void func_L30_0034E8A8(void *particle_arg, void *params_arg) {
    S_0034E8A8_A *particle = particle_arg;
    S_0034E8A8_B *params = params_arg;
    u8 *moby;
    S_0034E710 *system;
    void *pvars;
    f32 center[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 age_fraction, phase, radius, f, dist0, dist1;
    s32 color;
    f32 y;
    if (params == 0) {
        return;
    }
    moby = params->moby;
    system = &D_L30_001E1260;
    pvars = *(void **)(moby + 0x68);
    if (moby == 0 || pvars == 0 || system == 0) {
        return;
    }
    func_L30_0034E420(moby, center);
    if (params->b9 & 1) {
        if (moby[0x20] >= 0xFD) {
            particle->hA = 0;
            return;
        }
        params->angle = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        particle->alpha = D_L30_001DD55C;
    }
    age_fraction = func_L03_0034B440(0, 0, 0, (f32)particle->hA, (f32)(params->b8 * 4), 1.0f);
    phase = func_003C4088(D_L30_001DD564, D_L30_001DD560, (f32)params->bA * 0.00390625f);
    f = (D_L30_001DD570 + phase) * age_fraction;
    radius = (D_L30_001DD570 < f) ? D_L30_001DD570 : f;
    offset[0] = func_0038D098(params->angle) * radius;
    offset[2] = func_0038D0B0(params->angle) * radius;
    offset[1] = 0.0f;
    vec_add_ab(particle->p0, center, offset);
    f = D_L30_001DD570 * age_fraction - (1.0f - age_fraction) * phase;
    y = offset[1];
    radius = (f < y) ? y : f;
    offset[0] = func_0038D098(params->angle) * radius;
    offset[2] = func_0038D0B0(params->angle) * radius;
    offset[1] = y;
    vec_add_ab(particle->p1, center, offset);
    dist0 = func_0038CF00(center, ((S_0034E8A8_A *)particle_arg)->p0) / D_L30_001DD570;
    dist1 = func_0038CF00(center, particle->p1) / D_L30_001DD570;
    particle->col0 = func_0038DBD8(func_L30_0034E4D0(moby, 1), func_L30_0034E4D0(moby, 0), dist0);
    color = func_0038DBD8(func_L30_0034E4D0(moby, 1), func_L30_0034E4D0(moby, 0), dist1);
    particle->col0 = (particle->col0 & 0xFFFFFF) | 0x80000000;
    particle->col1 = (color & 0xFFFFFF) | 0x80000000;
    particle->p0[3] = func_003C4088(D_L30_001DD57C, D_L30_001DD580, age_fraction);
    particle->p1[3] = D_L30_001DD558;
}
/* localdecomp:end func_L30_0034E8A8 */
