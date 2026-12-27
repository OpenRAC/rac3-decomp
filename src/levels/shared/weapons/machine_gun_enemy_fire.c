#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L05_00323AC0 */
extern struct Moby *moby_spawn(s32, s32);

/* Fires one projectile (class 0xD1B) for an enemy, copying the owner's lighting and storing the
   two vectors and two parameters in its pvars. Returns it, or 0 if none could be spawned. */
struct Moby *machine_gun_enemy_fire(struct Moby *owner, vu0_q *start, vu0_q *velocity_vec, float param_a, float param_b) {
    vu0_q vectors[2];
    struct Moby *shot;
    struct MachineGunEnemyFireVars *pvars;

    vectors[0] = *start;
    vectors[1] = *velocity_vec;
    shot = moby_spawn(0xD1B, 0x80);

    if (shot != 0) {
        shot->update_dist = 0xFF;
        shot->draw_dist = 0xFF;
        shot->in_view = 1;
        shot->state = 0;
        shot->parent = owner;
        pvars = shot->pvar;
        shot->light = owner->light;
        shot->position = pvars->position;
        *(vu0_q *)&pvars->position = vectors[0];
        *(vu0_q *)&pvars->unk_20 = vectors[1];
        pvars->param_a = param_a;
        pvars->unk_34 = 0;
        pvars->unk_38 = 0;
        pvars->unk_44 = param_b * 0.020000001f;
    }
    return shot;
}
/* localdecomp:end func_L05_00323AC0 */
