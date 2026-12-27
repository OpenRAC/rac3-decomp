#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/florana.h"
#include "structs/weapons_types.h"


/* localdecomp:start func_L12_003D50C8 */
extern s32 hero_ridden_vehicle[];
extern struct Moby *moby_spawn(s32, s32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_set_state(HomingRocketSpawnView *, int, int);
extern void moby_update_bounds(void *);

/* Spawns a homing rocket (class 0x1C17) owned by owner, aimed at target from pos with the given
   velocity and damage, and returns it, or 0 if no moby could be spawned. Its lifetime is 350
   frames when `hero_ridden_vehicle` is set, else 133. */
struct Moby *homing_rocket_spawn(u8 *owner, u8 *target, u8 *pos, struct FloranaEnemyProjectileVars *velocity, f32 damage) {
    struct Moby *moby;
    struct HomingRocketVars *pvars;

    moby = moby_spawn(0x1C17, 0x80);
    if (moby != 0) {
        pvars = moby->pvar;
        moby->parent = owner;
        *(u8 * *)&pvars->target = target;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x40;
        moby->in_view = 1;
        moby->scale = moby->pclass->scale * 0.75f;
        *(vu0_q *)&moby->position = *(vu0_q *)pos;
        moby->rotation.y = -fast_atan2(vec_length_xy(velocity), velocity->from.z);
        moby->rotation.z = fast_atan2(*(f32 *)velocity, velocity->from.y);
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        *(vu0_q *)&pvars->unk_00 = *(vu0_q *)velocity;
        pvars->unk_38 = vec_length(velocity);
        pvars->damage = damage;
        if (hero_ridden_vehicle[0] != 0) {
            pvars->timer_24 = 350;
        } else {
            pvars->timer_24 = 133;
        }
        pvars->unk_2C = 0;
        pvars->sound = -1;
        moby_set_state(moby, 1, -1);
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L12_003D50C8 */
