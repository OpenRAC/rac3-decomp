#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "vu0.h"

/* localdecomp:start func_L33_00350188 */
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length(void *);
extern void vidcomic_glob_spawn(void *, void *, void *, s32, s32, f32, f32, f32, f32, f32);
extern u8 vidcomic_glob_split_cross_axis[];
extern f32 vidcomic_glob_split_spawn_lead;
__asm__(".extern D_L33_001DD7E4, 4");

/* Breaks a glob into a random number of smaller ones, thrown back against its velocity and out
   to either side, using the splitting settings in its pvars. Does nothing when it has no split
   class. */
void vidcomic_glob_split(u8 *moby, void *hit_point) {
    vu0_v4 to_hit;
    vu0_v4 side;
    vu0_v4 back;
    vu0_v4 sideways;
    vu0_v4 velocity;
    vu0_v4 position;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 count;
    s32 i;
    f32 speed;
    f32 opacity;

    if (*(s32 *)(pvars + 0x3C) < 0) {
        return;
    }
    count = rand_int(*(s32 *)(pvars + 0x38), *(s32 *)(pvars + 0x34));
    vec_sub_ab(&to_hit, hit_point, moby + 0x10);
    vec3_cross(&side, pvars, vidcomic_glob_split_cross_axis);
    vec_set_length(&side, &side, 1.0f);
    for (i = 0; i < count; i++) {
        vec_scale(&back, pvars, -rand_range(0.6f, 1.0f) * *(f32 *)(pvars + 0x2C));
        vec_scale(&sideways, &side, rand_int(0, 1) ? 1.0f : -1.0f);
        speed = vec_length(pvars);
        vec_scale(&sideways, &sideways, speed * rand_range(0.0f, *(f32 *)(pvars + 0x48)));
        vec_add_ab(&velocity, &back, &sideways);
        vec_scale(&position, &velocity, vidcomic_glob_split_spawn_lead);
        vec_add_ab(&position, &position, moby + 0x10);
        opacity = moby[0x23];
        opacity *= 0.0078125f;
        vidcomic_glob_spawn(&position, &velocity, moby, 0, 0, opacity, *(f32 *)(pvars + 0x30), *(f32 *)(pvars + 0x40),
                          *(f32 *)(pvars + 0x44), rand_range(-*(f32 *)(pvars + 0x28), *(f32 *)(pvars + 0x28)));
    }
}
/* localdecomp:end func_L33_00350188 */
