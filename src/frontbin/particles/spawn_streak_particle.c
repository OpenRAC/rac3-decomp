#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/particles/spawn_streak_particle.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/particles_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void update_streak_particle();


/* localdecomp:start func_003BF148 */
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
extern f32 streak_tail_scale_min;
extern f32 streak_tail_scale_max;
extern s32 streak_color_rgb;
extern s32 streak_alpha_min;
extern s32 streak_alpha_max;
extern s32 streak_color2_rgb;
extern s32 streak_alpha2_min;
extern s32 streak_alpha2_max;
extern f32 streak_width;
extern u8 D_001D8E24_003BF148;
extern u8 D_001D8E28_003BF148;
extern StreakTexture *D_002FD004_003BF148[];
extern void *part_alloc(s32);
extern f32 rand_range_003BF148(f32, f32);
extern s32 rand_int(s32, s32);
extern void vec_set_length(s32, s32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 width;
    /* 0x20 */ u8 pad_20[0x1C];
    /* 0x3C */ f32 ceiling_height;
} SpawnStreakParticleParticleView;

/* Spawns a streak particle at a position, moving with the given velocity; its second end is
   offset along the velocity by a random factor, and it is removed once it climbs 5 units above
   where it started. Returns the particle, or 0 if none is free. */
SpawnStreakParticleStreakParticle *spawn_streak_particle(vu0_v4 *position, vu0_v4 *velocity) {
    SpawnStreakParticleStreakParticle *particle = part_alloc(0);
    vu0_v4 tail_offset, w, t;
    f32 tail_scale, width, ceiling_height;
    s32 alpha, alpha2;
    vu0_q x, y;
    if (particle == 0) return 0;
    width = streak_width;
    tail_scale = rand_range_003BF148(streak_tail_scale_min, streak_tail_scale_max);
    alpha = rand_int(streak_alpha_min, streak_alpha_max);
    alpha2 = rand_int(streak_alpha2_min, streak_alpha2_max);
    tail_offset = *velocity;
    vec_set_length((s32)&tail_offset, (s32)&tail_offset, tail_scale);
    particle->color = streak_color_rgb | (alpha << 24);
    particle->color2 = streak_color2_rgb | (alpha2 << 24);
    particle->unk_09 = 0x64;
    particle->unk_03 = D_001D8E28_003BF148;
    particle->unk_01 = D_001D8E24_003BF148;
    particle->unk_02 = D_002FD004_003BF148[0]->texture;
    particle->unk_10 = *(vu0_q *)position;
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(tail_offset));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*position));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(t) : "j"(x));
    w = t;
    particle->unk_20 = w;
    ((SpawnStreakParticleParticleView *)particle)->width = width;
    particle->unk_20.w = 1.0f;
    ceiling_height = position->z + 5.0f;
    particle->unk_30 = *(vu0_q *)velocity;
    ((SpawnStreakParticleParticleView *)particle)->ceiling_height = ceiling_height;
    return particle;
}
/* localdecomp:end func_003BF148 */

typedef struct {
    u8 pad0[0x10];
    vu0_v4 unk_10;
    vu0_v4 unk_20;
    vu0_v4 velocity;
} S_3B9DA8;
extern void particle_free(s32);
/* localdecomp:start func_003BF2A0 */
/* Updates a streak particle: moves both ends by its velocity and applies gravity to the
   velocity. Frees it when it rises above its ceiling height or leaves the 0 to 1024 range in x
   or y. */
void update_streak_particle(S_3B9DA8 *particle) {
    vu0_v4 *velocity = &particle->velocity;
    f32 ceiling_height = velocity->w;
    vu0_v4 step;
    vu0_q a20, a10, b1, b2, r1, r2;
    if (ceiling_height < particle->unk_10.z || particle->unk_10.x < 0.0f || particle->unk_10.y < 0.0f || 1024.0f < particle->unk_10.x || 1024.0f < particle->unk_10.y) {
        particle_free((s32)particle);
        return;
    }
    /* Both ends of the streak move by the velocity (its w, the ceiling height, is cleared for
       the add); gravity then lowers the velocity. */
    step = *velocity;
    step.w = 0.0f;
    __asm__("lqc2 %0, %1" : "=j"(a20) : "m"(particle->unk_20));
    __asm__("lqc2 %0, %1" : "=j"(b1) : "m"(step));
    __asm__("lqc2 %0, %1" : "=j"(b2) : "m"(step));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r1) : "j"(a20), "j"(b2));
    __asm__("sqc2 %1, %0" : "=m"(particle->unk_20) : "j"(r1));
    __asm__("lqc2 %0, %1" : "=j"(a10) : "m"(particle->unk_10));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r2) : "j"(a10), "j"(b1));
    __asm__("sqc2 %1, %0" : "=m"(particle->unk_10) : "j"(r2));
    velocity->z -= 0.00392f;
    velocity->w = ceiling_height;
}
/* localdecomp:end func_003BF2A0 */

extern SpawnStreakParticleStreakParticle *spawn_streak_particle(vu0_v4 *, vu0_v4 *);
/* localdecomp:start func_003BF390 */
/* Not carried: flags: the US matched it with `@ps2as` (a single-function override). */


extern s32 moby_shadow_shapes_build_to(void *, s32);
extern SpawnStreakParticleStreakParticle *spawn_streak_particle_003BF390(vu0_v4 *, vu0_v4 *);
extern void rand_direction(vu0_v4 *, f32, f32);
extern f32 rand_range_003BF390(f32, f32);
extern void vec3_lerp(void *, void *, void *, f32);


/* Emits rising streak particles over a moby: four at points of particular collision shapes that
   it first nudges in place, then one at a random point inside each sphere or capsule of the
   moby. */
void emit_streaks_over_moby(void *moby) {
    vu0_v4 velocity;
    vu0_v4 point;
    vu0_v4 jitter;
    vu0_q x, y;
    StreakEmitShape *shape;
    s32 shape_count;
    s32 i;
    shape = (StreakEmitShape *)0x70000000;
    shape_count = moby_shadow_shapes_build_to(moby, 0);
    *(vu0_q *)&velocity = 0;
    velocity.z = 0.2f;
    ((SpawnStreakParticleShape *)shape)->unk_1D4 += 1.32f;
    ((SpawnStreakParticleShape *)shape)->unk_204 += -1.32f;
    spawn_streak_particle_003BF390((vu0_v4 *)0x700001D0, &velocity);
    spawn_streak_particle_003BF390((vu0_v4 *)0x70000200, &velocity);
    ((SpawnStreakParticleShape *)shape)->unk_180 += -0.2f;
    ((SpawnStreakParticleShape *)shape)->unk_188 += -0.15f;
    ((SpawnStreakParticleShape *)shape)->unk_120 += -0.2f;
    ((SpawnStreakParticleShape *)shape)->unk_128 += -0.15f;
    spawn_streak_particle_003BF390((vu0_v4 *)0x70000180, &velocity);
    spawn_streak_particle_003BF390((vu0_v4 *)0x70000120, &velocity);
    for (i = 0; i < shape_count; i++, shape++) {
        /* A zero here marks a sphere (center and radius); otherwise the entry is a capsule from
           a to b. */
        if (shape->b.w == 0.0f) {
            point = shape->a;
            point.w = 1.0f;
            rand_direction(&jitter, 0.0f, shape->a.w);
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(point));
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(jitter));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(point) : "j"(x));
        } else {
            vec3_lerp(&point, &shape->a, &shape->b, rand_range_003BF390(0.0f, 0.9f));
            point.x += rand_range_003BF390(-shape->a.w * 0.4f, shape->a.w * 0.4f);
            point.y += rand_range_003BF390(-shape->a.w * 0.4f, shape->a.w * 0.4f);
            point.w = 1.0f;
        }
        spawn_streak_particle_003BF390(&point, &velocity);
    }
}
/* localdecomp:end func_003BF390 */
