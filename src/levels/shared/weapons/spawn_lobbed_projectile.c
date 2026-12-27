#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L05_0032B880 */

extern struct Moby *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_update_bounds(void *);

/* Spawns a class 0x184D projectile at pos with velocity vel and a random orientation and returns
   it (0 if no moby slot is free). owner, if nonzero, goes to moby +0xB8; the float goes to pvars
   +0x20 (probably the damage). */
struct Moby *spawn_lobbed_projectile(void *pos, void *vel, s32 owner, f32 damage) {
    struct Moby *projectile;
    struct SpawnLobbedProjectileVars *pvars;

    projectile = moby_spawn(0x184D, 0x80);
    if (projectile != 0) {
        projectile->update_dist = 0xFF;
        projectile->draw_dist = 0x1FF;
        projectile->opacity = 0x60;
        projectile->in_view = 1;
        pvars = projectile->pvar;
        projectile->state = 0;
        if (owner != 0) {
            *(s32 *)&projectile->parent = owner;
        }
        *(vu0_q *)&projectile->position = *(vu0_q *)pos;
        *(vu0_q *)&pvars->unk_00 = *(vu0_q *)vel;
        pvars->damage = damage;
        pvars->unk_10 = 25;
        pvars->unk_18 = 250;
        pvars->unk_14 = 0;
        projectile->rotation.x = rand_range(-3.1415927f, 3.1415927f);
        projectile->rotation.y = rand_range(-3.1415927f, 3.1415927f);
        projectile->rotation.z = rand_range(-3.1415927f, 3.1415927f);
        *(s32 *)&projectile->rotation.w = 0;
        moby_update_bounds(projectile);
    }
    return projectile;
}
/* localdecomp:end func_L05_0032B880 */
