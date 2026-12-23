#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/particles/spawn_streak_particle.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void update_streak_particle();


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
} StreakParticle;
typedef struct { u8 pad[4]; u8 b4; } T_3B9C50;
extern f32 streak_tail_scale_min;
extern f32 streak_tail_scale_max;
extern s32 streak_color_rgb;
extern s32 streak_alpha_min;
extern s32 streak_alpha_max;
extern s32 streak_color2_rgb;
extern s32 streak_alpha2_min;
extern s32 streak_alpha2_max;
extern f32 streak_width;
extern u8 D_001D8E24;
extern u8 D_001D8E28;
extern T_3B9C50 *D_002FD004[];
extern void *part_alloc(s32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void vec_set_length(s32, s32, f32);
/* localdecomp:start func_003BF148 */
typedef struct { u8 pad[4]; u8 b4; } StreakTextureEntry;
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
extern f32 streak_tail_scale_min_003BF148;
extern f32 streak_tail_scale_max_003BF148;
extern s32 streak_color_rgb_003BF148;
extern s32 streak_alpha_min_003BF148;
extern s32 streak_alpha_max_003BF148;
extern s32 streak_color2_rgb_003BF148;
extern s32 streak_alpha2_min_003BF148;
extern s32 streak_alpha2_max_003BF148;
extern f32 streak_width_003BF148;
extern u8 D_001D8E24_003BF148;
extern u8 D_001D8E28_003BF148;
extern StreakTextureEntry *D_002FD004_003BF148[];
extern void *part_alloc_003BF148(s32);
extern f32 rand_range_003BF148(f32, f32);
extern s32 rand_int_003BF148(s32, s32);
extern void vec_set_length_003BF148(s32, s32, f32);
/* Spawns a streak particle at a position, moving with the given velocity; its second end is
   offset along the velocity by a random factor, and it is removed once it climbs 5 units above
   where it started. Returns the particle, or 0 if none is free. */
StreakParticle *spawn_streak_particle(V4_3B9C50 *position, V4_3B9C50 *velocity) {
    StreakParticle *particle = part_alloc_003BF148(0);
    V4_3B9C50 tail_offset, w, t;
    f32 tail_scale, width, ceiling_height;
    s32 alpha, alpha2;
    Q_3B9C50 x, y;
    if (particle == 0) return 0;
    width = streak_width_003BF148;
    tail_scale = rand_range_003BF148(streak_tail_scale_min_003BF148, streak_tail_scale_max_003BF148);
    alpha = rand_int_003BF148(streak_alpha_min_003BF148, streak_alpha_max_003BF148);
    alpha2 = rand_int_003BF148(streak_alpha2_min_003BF148, streak_alpha2_max_003BF148);
    *(Q_3B9C50 *)&tail_offset = *(Q_3B9C50 *)velocity;
    vec_set_length_003BF148((s32)&tail_offset, (s32)&tail_offset, tail_scale);
    particle->color = streak_color_rgb_003BF148 | (alpha << 24);
    particle->color2 = streak_color2_rgb_003BF148 | (alpha2 << 24);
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
extern void particle_free(s32);
/* localdecomp:start func_003BF2A0 */
typedef int Q_003BF2A0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BF2A0;
typedef struct {
    u8 pad0[0x10];
    V4_003BF2A0 v10;
    V4_003BF2A0 v20;
    V4_003BF2A0 v30;
} S_003BF2A0;
extern void particle_free(s32);
/* Updates a streak particle: moves both ends by its velocity and applies gravity to the
   velocity. Frees it when it rises above its ceiling height or leaves the 0 to 1024 range in x
   or y. */
void update_streak_particle(S_003BF2A0 *particle) {
    V4_003BF2A0 *velocity = &particle->v30;
    f32 ceiling_height = velocity->w;
    V4_003BF2A0 step;
    Q_003BF2A0 a20, a10, b1, b2, r1, r2;
    if (ceiling_height < particle->v10.z || particle->v10.x < 0.0f || particle->v10.y < 0.0f || 1024.0f < particle->v10.x || 1024.0f < particle->v10.y) {
        particle_free((s32)particle);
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
typedef struct { V4_3B9C50 a; V4_3B9C50 b; } StreakEmitShape;
extern s32 func_003C2B88_003BF390(void *, s32);
extern StreakParticle *spawn_streak_particle(V4_3B9C50 *, V4_3B9C50 *);
extern void rand_direction(V4_3B9C50 *, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec3_lerp(void *, void *, void *, f32);
/* localdecomp:start func_003BF390 */
/* US draft of `emit_streaks_over_moby` (rac3-uya-decomp func_003B9E98, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: flags: the US matched it with `@ps2as` (a single-function override). */


extern s32 func_003C2B88_003BF390_003BF390(void *, s32);
extern StreakParticle *spawn_streak_particle_003BF390(V4_3B9C50 *, V4_3B9C50 *);
extern void rand_direction_003BF390(V4_3B9C50 *, f32, f32);
extern f32 rand_range_003BF390(f32, f32);
extern void vec3_lerp_003BF390(void *, void *, void *, f32);
/* Emits rising streak particles over a moby: four at points of particular collision shapes that
   it first nudges in place, then one at a random point inside each sphere or capsule of the
   moby. */
void emit_streaks_over_moby(void *moby) {
    V4_3B9C50 velocity;
    V4_3B9C50 point;
    V4_3B9C50 jitter;
    Q_3B9E98 x, y;
    StreakEmitShape *shape;
    s32 shape_count;
    s32 i;
    shape = (StreakEmitShape *)0x70000000;
    shape_count = func_003C2B88_003BF390_003BF390(moby, 0);
    *(Q_3B9E98 *)&velocity = 0;
    velocity.z = 0.2f;
    *(f32 *)((u8 *)shape + 0x1D4) += 1.32f;
    *(f32 *)((u8 *)shape + 0x204) += -1.32f;
    spawn_streak_particle_003BF390((V4_3B9C50 *)0x700001D0, &velocity);
    spawn_streak_particle_003BF390((V4_3B9C50 *)0x70000200, &velocity);
    *(f32 *)((u8 *)shape + 0x180) += -0.2f;
    *(f32 *)((u8 *)shape + 0x188) += -0.15f;
    *(f32 *)((u8 *)shape + 0x120) += -0.2f;
    *(f32 *)((u8 *)shape + 0x128) += -0.15f;
    spawn_streak_particle_003BF390((V4_3B9C50 *)0x70000180, &velocity);
    spawn_streak_particle_003BF390((V4_3B9C50 *)0x70000120, &velocity);
    for (i = 0; i < shape_count; i++, shape++) {
        /* A zero here marks a sphere (center and radius); otherwise the entry is a capsule from
           a to b. */
        if (shape->b.w == 0.0f) {
            *(Q_3B9E98 *)&point = *(Q_3B9E98 *)&shape->a;
            point.w = 1.0f;
            rand_direction_003BF390(&jitter, 0.0f, shape->a.w);
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(point));
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(jitter));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(point) : "j"(x));
        } else {
            vec3_lerp_003BF390(&point, &shape->a, &shape->b, rand_range_003BF390(0.0f, 0.9f));
            point.x += rand_range_003BF390(-shape->a.w * 0.4f, shape->a.w * 0.4f);
            point.y += rand_range_003BF390(-shape->a.w * 0.4f, shape->a.w * 0.4f);
            point.w = 1.0f;
        }
        spawn_streak_particle_003BF390(&point, &velocity);
    }
}
/* localdecomp:end func_003BF390 */
