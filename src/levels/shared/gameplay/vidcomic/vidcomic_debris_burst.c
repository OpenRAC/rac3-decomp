#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L31_003ABC08.c, which this file was cut from */
extern f32 rand_range(f32 a, f32 b);

/* localdecomp:start func_L31_003AC238 */
#include "vu0.h"

__asm__(".extern D_L31_001DEAEC, 4");
extern f32 vidcomic_debris_fragment_lead;
extern u8 vidcomic_boss_wriggle_axis[];
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32 a, f32 b);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern u8 *vidcomic_debris_spawn(u128_t *, u128_t *, s32, s32, s32, s32, f32, f32, f32, f32);

/* Bursts a landed lump into a random number of smaller ones, thrown back against its velocity
   and spread to either side. Does nothing if no fragment class is set. */
void vidcomic_debris_burst(u8 *moby, u8 *hit_point) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 to_hit;
    vu0_v4 side;
    vu0_v4 rebound;
    vu0_v4 sideways;
    vu0_v4 velocity;
    vu0_v4 spawn_pos;
    s32 count;
    s32 i;
    f32 speed;

    if (*(s32 *)(vars + 0x3C) < 0) {
        return;
    }
    count = rand_int(*(s32 *)(vars + 0x38), *(s32 *)(vars + 0x34));
    vec_sub_ab(&to_hit, hit_point, moby + 0x10);
    vec3_cross(&side, vars, vidcomic_boss_wriggle_axis);
    vec_set_length(&side, &side, 1.0f);
    for (i = 0; i < count; i++) {
        vec_scale(&rebound, vars, -rand_range(0.6f, 1.0f) * *(f32 *)(vars + 0x2C));
        vec_scale(&sideways, &side, rand_int(0, 1) ? 1.0f : -1.0f);
        speed = vec_length(vars);
        vec_scale(&sideways, &sideways, speed * rand_range(0.0f, *(f32 *)(vars + 0x48)));
        vec_add_ab(&velocity, &rebound, &sideways);
        vec_scale(&spawn_pos, &velocity, vidcomic_debris_fragment_lead);
        vec_add_ab(&spawn_pos, &spawn_pos, moby + 0x10);
        /* the call passes its arguments in this order: the same registers as the definition's */
        ((u8 *(*)(u128_t *, u128_t *, s32, f32, s32, f32, s32, s32, f32, f32))vidcomic_debris_spawn)(
            (u128_t *)&spawn_pos, (u128_t *)&velocity, *(s32 *)(vars + 0x3C), *(f32 *)(vars + 0x44), *(s32 *)(vars + 0x30),
            *(f32 *)(vars + 0x18), 0, (s32)moby, *(f32 *)(vars + 0x40),
            rand_range(-*(f32 *)(vars + 0x28), *(f32 *)(vars + 0x28)));
    }
}
/* localdecomp:end func_L31_003AC238 */
