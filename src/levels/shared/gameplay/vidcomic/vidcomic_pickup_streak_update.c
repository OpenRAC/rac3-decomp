#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* declared by functions of L30_0034E420.c, which this file was cut from */
typedef struct { s16 a, b; f32 c; s32 d, e, f; void *g; } ParticleEmitter;
extern ParticleEmitter vidcomic_pickup_streak_emitter __attribute__((section(".sdata")));
extern void vidcomic_pickup_streak_update(void *, void *);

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
extern u8 vidcomic_pickup_streak_blend; __asm__(".extern D_L30_001DD55C, 1");
extern f32 vidcomic_pickup_streak_lead_max; __asm__(".extern D_L30_001DD560, 4");
extern f32 vidcomic_pickup_streak_lead_min; __asm__(".extern D_L30_001DD564, 4");
extern f32 vidcomic_pickup_streak_radius; __asm__(".extern D_L30_001DD570, 4");
extern f32 D_L30_001DD57C; __asm__(".extern D_L30_001DD57C, 4");
extern f32 D_L30_001DD580; __asm__(".extern D_L30_001DD580, 4");
extern void vidcomic_pickup_glow_point(void *, void *);
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 lerp(f32, f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_distance(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
/* Update for a pickup's streak particles: a line segment pointing out from the glow point at a
   random angle, whose ends move outward with age and are colored by their distance from the
   center. */
void vidcomic_pickup_streak_update(void *particle_arg, void *params_arg) {
    S_0034E8A8_A *particle = particle_arg;
    S_0034E8A8_B *params = params_arg;
    u8 *moby;
    ParticleEmitter *system;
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
    system = &vidcomic_pickup_streak_emitter;
    pvars = *(void **)(moby + 0x68);
    if (moby == 0 || pvars == 0 || system == 0) {
        return;
    }
    vidcomic_pickup_glow_point(moby, center);
    if (params->b9 & 1) {
        if (moby[0x20] >= 0xFD) {
            particle->hA = 0;
            return;
        }
        params->angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        particle->alpha = vidcomic_pickup_streak_blend;
    }
    age_fraction = cycle_phase_curve(0, 0, 0, (f32)particle->hA, (f32)(params->b8 * 4), 1.0f);
    phase = lerp(vidcomic_pickup_streak_lead_min, vidcomic_pickup_streak_lead_max, (f32)params->bA * 0.00390625f);
    f = (vidcomic_pickup_streak_radius + phase) * age_fraction;
    radius = (vidcomic_pickup_streak_radius < f) ? vidcomic_pickup_streak_radius : f;
    offset[0] = fast_cos(params->angle) * radius;
    offset[2] = fast_sin(params->angle) * radius;
    offset[1] = 0.0f;
    vec_add_ab(particle->p0, center, offset);
    f = vidcomic_pickup_streak_radius * age_fraction - (1.0f - age_fraction) * phase;
    y = offset[1];
    radius = (f < y) ? y : f;
    offset[0] = fast_cos(params->angle) * radius;
    offset[2] = fast_sin(params->angle) * radius;
    offset[1] = y;
    vec_add_ab(particle->p1, center, offset);
    dist0 = vec_distance(center, ((S_0034E8A8_A *)particle_arg)->p0) / vidcomic_pickup_streak_radius;
    dist1 = vec_distance(center, particle->p1) / vidcomic_pickup_streak_radius;
    particle->col0 = colour_lerp(vidcomic_pickup_color(moby, 1), vidcomic_pickup_color(moby, 0), dist0);
    color = colour_lerp(vidcomic_pickup_color(moby, 1), vidcomic_pickup_color(moby, 0), dist1);
    particle->col0 = (particle->col0 & 0xFFFFFF) | 0x80000000;
    particle->col1 = (color & 0xFFFFFF) | 0x80000000;
    particle->p0[3] = lerp(D_L30_001DD57C, D_L30_001DD580, age_fraction);
    particle->p1[3] = D_L30_001DD558;
}
/* localdecomp:end func_L30_0034E8A8 */
