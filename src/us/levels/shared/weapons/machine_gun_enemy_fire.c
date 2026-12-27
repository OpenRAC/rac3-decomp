#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `machine_gun_enemy_fire`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667.
 */

/* localdecomp:start func_L05_00323320 */
extern struct Moby *moby_spawn_us(s32, s32);

/* Allocates a moby of class 0xD1B with `moby_spawn`, links it to the given object, copies two
 * vectors and two float parameters into its state (the second scaled by 1/60), and returns it or
 * null. */
struct Moby *machine_gun_enemy_fire_us(struct Moby *object, vu0_q *a1, vu0_q *a2, float f12, float f13) {
    vu0_q v[2];
    struct Moby *s1;
    struct MachineGunEnemyFireVars *pl;

    v[0] = *a1;
    v[1] = *a2;
    s1 = moby_spawn_us(0xD1B, 0x80);

    if (s1 != 0) {
        s1->update_dist = 0xFF;
        s1->draw_dist = 0xFF;
        s1->in_view = 1;
        s1->state = 0;
        s1->parent = object;
        pl = s1->pvar;
        s1->light = object->light;
        s1->position = pl->position;
        *(vu0_q *)&pl->position = v[0];
        *(vu0_q *)&pl->unk_20 = v[1];
        pl->param_a = f12;
        pl->unk_34 = 0;
        pl->unk_38 = 0;
        pl->unk_44 = f13 * 0.0166666675f;
    }
    return s1;
}
/* localdecomp:end func_L05_00323320 */
