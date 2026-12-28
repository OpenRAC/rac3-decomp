#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

extern struct Hero hero_us;
extern s32 timer_tick_short_us(void *);
extern f32 fast_sin_us(f32);
extern s32 rand_int_us(s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero_types.h"
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);

/* localdecomp:start func_L01_004E2320 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x80];
    /* 0x080 */ vu0_q position;
    /* 0x090 */ f32 rotation[4];
    /* 0x0A0 */ u8 unk_A0[0x1B8-0xA0];
    /* 0x1B8 */ s32 timer;
    /* 0x1BC */ u8 unk_1BC[0x4EC-0x1BC];
    /* 0x4EC */ s16 emit;
    /* 0x4EE */ s16 trail;
} HeroBurn;
extern s16 hero_burn_spark_timer_us[];
/* Effects on two countdown timers: the first throws a falling spark sideways from the hero every
   2 or 3 frames; the second bursts 57 orange smoke puffs from him every 2 to 7 frames, fading
   over the first 40 frames of the state. Probably the burning effect. */
void hero_burn_particles_us(void) {
    extern s32 timer_tick_short_us(void *);
    extern f32 rand_range_signed_us(f32, f32);
    extern void particle_spawn_spark_us(f32 *, f32 *, s32, f32, f32);
    extern void dir_from_angles_us(f32 *, f32, f32, f32);
    extern void particle_spawn_smoke_puff(f32 *, f32 *, s32, s32, s32, s32, s32, s32);
    f32 position[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    s16 *trail = hero_burn_spark_timer_us;
    f32 angle, radius, factor, alpha, r1, r2;
    s32 color, a, b, i;
    s32 intensity;
    if (timer_tick_short_us(trail)) {
        HeroBurn *hero = (HeroBurn *)((u8 *)trail - 0x4EE);
        *(vu0_q *)position = *(vu0_q *)((u8 *)trail - 0x46E);
        angle = angle_add_us(hero->rotation[2], DEG_TO_RAD(90.0f));
        radius = rand_range_signed_us(0.0033333336f, 0.011666667f);
        velocity[0] = fast_cos_us(angle) * radius;
        velocity[1] = fast_sin_us(angle) * radius;
        velocity[2] = 0.0f;
        velocity[3] = -0.0022222223f;
        particle_spawn_spark_us(position, velocity, 0, -1.0f, velocity[2]);
        hero->trail = rand_int_us(2, 3);
    }
    if (timer_tick_short_us(trail - 1)) {
        vu0_q *origin;
        f32 *out;
        factor = (f32)(40 - *(s32 *)((u8 *)trail - 0x336)) / 40.0f;
        if (factor > 1.0f) factor = 1.0f;
        if (factor < 0.0f) factor = 0.0f;
        intensity = (s32)(factor * 240.0f);
        if (intensity > 160) intensity = 160;
        if (intensity < 32) intensity = 32;
        color = (intensity << 24) | 0xC0F0;
        origin = (vu0_q *)((u8 *)trail - 0x46E);
        out = velocity;
        for (i = 56; i >= 0; i--) {
            a = (s32)(rand_range_us(4200.0f, 7350.0f) / 1000.0f);
            b = (s32)(rand_range_us(21000.0f, 31500.001953125f) / 1000.0f);
            alpha = rand_range_us(0.0025000002f, 0.0095000006f);
            *(vu0_q *)position = *origin;
            r1 = rand_angle_us();
            r2 = rand_angle_us();
            dir_from_angles_us(out, alpha, r1, r2);
            particle_spawn_smoke_puff(position, out, color, 0x70F0, 40, a, b, 1);
        }
        ((HeroBurn *)&(*(struct Hero *)&hero_us))->emit = rand_int_us(3, 7);
    }
}
/* localdecomp:end func_L01_004E2320 */
