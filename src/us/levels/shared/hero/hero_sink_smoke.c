#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
/* localdecomp:start func_L01_004F1738 */
#include "vu0.h"
extern vu0_q hero_position_us[];
extern s32 level_current_us;
/* Spawns 10 orange smoke puffs rising at random spots round the hero, at the liquid surface
   height except on level 6. Probably the smoke from sinking into lava. */
void hero_sink_smoke_us(void) {
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
    struct { vu0_q position, velocity; } v;
    s32 i, size, life;
    f32 speed, angle, elevation, radius;
    vu0_q *base = hero_position_us;
    struct HeroSinkSmokeRatchet *hero = (u8 *)base - 0x80;
    for (i = 0; i < 10; i++) {
        size = (s32)(rand_range_us(4200.0f, 7350.0f) / 1000.0f);
        life = (s32)(rand_range_us(21000.0f, 31500.001953125f) / 1000.0f);
        speed = rand_range_us(0.00250000018f, 0.0116666667f);
        v.position = *base;
        if (level_current_us != 6) {
            ((vu0_v4 *) &v.position)->z = hero->unk_354;
        }
        do {
            angle = rand_angle_us();
            elevation = rand_range_us(DEG_TO_RAD(20.0f), DEG_TO_RAD(80.0f));
            radius = rand_range_us(0.05f, hero->unk_284 + 0.2f);
        } while (0);
        dir_from_angles_us(&v.velocity, speed, angle, elevation);
        ((vu0_v4 *) &v.position)->x += fast_cos_us(angle) * radius;
        ((vu0_v4 *) &v.position)->y += fast_sin_us(angle) * radius;
        particle_spawn_smoke_puff(&v.position, &v.velocity, 0x7000C0F0, 0x70F0, 0x28, size, life, 1);
    }
}
/* localdecomp:end func_L01_004F1738 */
