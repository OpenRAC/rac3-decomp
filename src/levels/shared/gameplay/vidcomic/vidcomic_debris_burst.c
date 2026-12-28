#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"


/* declared by functions of L31_003ABC08.c, which this file was cut from */
extern f32 rand_range(f32 a, f32 b);

/* localdecomp:start func_L31_003AC238 */
#include "vu0.h"

__asm__(".extern D_L31_001DEAEC, 4");
extern f32 vidcomic_debris_fragment_lead;
extern u8 vidcomic_boss_wriggle_axis[];
extern s32 rand_int(s32, s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern u8 *vidcomic_debris_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32);

/* Bursts a landed lump into a random number of smaller ones, thrown back against its velocity
   and spread to either side. Does nothing if no fragment class is set. */
void vidcomic_debris_burst(struct Moby *moby, u8 *hit_point) {
    struct VidcomicDebrisVars *vars = moby->pvar;
    vu0_v4 to_hit;
    vu0_v4 side;
    vu0_v4 rebound;
    vu0_v4 sideways;
    vu0_v4 velocity;
    vu0_v4 spawn_pos;
    s32 count;
    s32 i;
    f32 speed;

    if (vars->fragment_class < 0) {
        return;
    }
    count = rand_int(vars->min_count, vars->max_count);
    vec_sub_ab(&to_hit, hit_point, &moby->position);
    vec3_cross(&side, vars, vidcomic_boss_wriggle_axis);
    vec_set_length(&side, &side, 1.0f);
    for (i = 0; i < count; i++) {
#ifdef VERSION_KR
        vec_scale(&rebound, vars, rand_range(0.6f, 1.0f) * -vars->bounce);
#else
        vec_scale(&rebound, vars, -rand_range(0.6f, 1.0f) * vars->bounce);
#endif
        vec_scale(&sideways, &side, rand_int(0, 1) ? 1.0f : -1.0f);
        speed = vec_length(vars);
        vec_scale(&sideways, &sideways, speed * rand_range(0.0f, vars->spread));
        vec_add_ab(&velocity, &rebound, &sideways);
        vec_scale(&spawn_pos, &velocity, vidcomic_debris_fragment_lead);
        vec_add_ab(&spawn_pos, &spawn_pos, &moby->position);
        /* the call passes its arguments in this order: the same registers as the definition's */
        ((u8 *(*)(vu0_q *, vu0_q *, s32, f32, s32, f32, s32, s32, f32, f32))vidcomic_debris_spawn)(
            (vu0_q *)&spawn_pos, (vu0_q *)&velocity, vars->fragment_class, vars->scale, vars->damage_30,
            vars->gravity, 0, (s32)moby, vars->radius_40,
            rand_range(-vars->spin, vars->spin));
    }
}
/* localdecomp:end func_L31_003AC238 */
