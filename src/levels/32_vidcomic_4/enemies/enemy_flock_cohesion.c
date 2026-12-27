#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */
void enemy_flock_cohesion(struct Moby *);

/* localdecomp:start func_L32_003B8230 */
#include "vu0.h"

extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance(void *, void *);

/* Pulls every flock member toward the members' average position, more strongly the further away
   it is, up to the flock's strength. The shift is added to the start of each member's pvars. */
void enemy_flock_cohesion(struct Moby *flock) {
    vu0_v4 center;
    vu0_v4 v10;
    vu0_v4 pull;
    struct EnemyFlockVars *pvars = flock->pvar;
    u8 **slot;
    u8 *member_pvars;
    s32 i;
    f32 strength;

    qzero(&center);
    for (i = 0; i < 32; i++) {
        if (((u8 **)pvars)[i] != 0) {
            vec_add_ba(&center, &center, ((u8 **)pvars)[i] + 0x10);
        }
    }
    vec_scale(&center, &center, 1.0f / (f32)pvars->unk_8C);
    for (i = 0; i < 32; i++) {
        slot = &((u8 **)pvars)[i];
        if (*slot == 0) {
            continue;
        }
        member_pvars = ((struct Moby *)*slot)->pvar;
        if (member_pvars == 0) {
            return;
        }
        strength = vec_distance(*slot + 0x10, &center) / pvars->unk_84;
        if (strength > 1.0f) {
            strength = 1.0f;
        }
        strength *= pvars->unk_80;
        vec_sub_ab(&pull, &center, *slot + 0x10);
        vec_set_length(&pull, &pull, strength);
        vec_add_ab(member_pvars, member_pvars, &pull);
        vec_set_length(&v10, &pull, 2.0f);
        vec_add_ab(&v10, &v10, *slot + 0x10);
    }
}
/* localdecomp:end func_L32_003B8230 */
