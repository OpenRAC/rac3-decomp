#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"


/* declared by functions of L39_00632888.c, which this file was cut from */

/* declared by functions of L39_00632C48.c, which this file was cut from */
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 fast_atan2(f32 x, f32 y);

/* localdecomp:start func_L39_00633748 */
#include "vu0.h"

extern void func_0013D528(void *, void *);
extern void vec_scale(void *, void *, f32);

/* For an airborne hero near the ground and against a surface steeper than 50 degrees, removes
   the velocity heading into it and adds a little downward speed. */
void hero_slide_off_steep_mp(struct MpHero *hero) {
    vu0_v4 normal;
    f32 amount;

    if (hero->air_frames == 0) {
        return;
    }
    if (!(hero->ground_distance < 0.15f)) {
        return;
    }
    if (!(0.0f < hero->outside_push.z)) {
        return;
    }
    if (hero->wall_hit == 0) {
        return;
    }
    if (!(0.0f < hero->wall_contact_normal.z)) {
        return;
    }
    amount = fast_atan2(hero->wall_contact_normal.z, vec_length_xy(&hero->wall_contact_normal));
    if (0.87266463f <= amount) {
        normal = hero->wall_contact_normal;
        normal.z = 0.0f;
        func_0013D528(&normal, &normal);
        amount = -hero->velocity.x * normal.x - hero->velocity.y * normal.y;
        if (0.0f < amount) {
            vec_scale(&normal, &normal, amount);
            vec_add_ab(&hero->velocity, &hero->velocity, &normal);
            hero->velocity.z = hero->velocity.z - 0.0432f;
        }
    }
}
/* localdecomp:end func_L39_00633748 */
