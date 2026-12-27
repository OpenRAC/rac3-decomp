#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"
/* localdecomp:start func_L05_0032AF58 */

extern struct Moby *moby_spawn_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void moby_update_bounds_us(void *);

/* Spawns a class 0x184D projectile at pos with velocity vel and a random orientation and returns
   it (0 if no moby slot is free). owner, if nonzero, goes to moby +0xB8; the float goes to pvars
   +0x20 (probably the damage). */
struct Moby *spawn_lobbed_projectile_us(void *pos, void *vel, s32 col, f32 f) {
    struct Moby *obj;
    struct SpawnLobbedProjectileVars *p;

    obj = moby_spawn_us(0x184D, 0x80);
    if (obj != 0) {
        obj->update_dist = 0xFF;
        obj->draw_dist = 0x1FF;
        obj->opacity = 0x60;
        obj->in_view = 1;
        p = obj->pvar;
        obj->state = 0;
        if (col != 0) {
            *(s32 *)&obj->parent = col;
        }
        *(vu0_q *)&obj->position = *(vu0_q *)pos;
        *(vu0_q *)&p->unk_00 = *(vu0_q *)vel;
        p->damage = f;
        p->unk_10 = 30;
        p->unk_18 = 300;
        p->unk_14 = 0;
        obj->rotation.x = rand_range_us(-3.1415927f, 3.1415927f);
        obj->rotation.y = rand_range_us(-3.1415927f, 3.1415927f);
        obj->rotation.z = rand_range_us(-3.1415927f, 3.1415927f);
        *(s32 *)&obj->rotation.w = 0;
        moby_update_bounds_us(obj);
    }
    return obj;
}
/* localdecomp:end func_L05_0032AF58 */
