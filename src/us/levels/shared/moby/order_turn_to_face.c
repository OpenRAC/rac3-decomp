#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/cuboid.h"
extern struct Hero hero_us;
extern u8 *moby_array_base_veldin_us;


/* localdecomp:start func_L01_00335630 */
extern u8 *level_cuboids_l01_us;


/* Turns the actor to face the orders' cuboid or moby, or the hero when orders +0x8F is set or
   neither is named. */
s32 order_turn_to_face_us(struct Moby *m, struct OrderActorData *d, struct OrderOrders *cfg, struct OrderActorVtable *vt, s32 value)
{
    extern f32 fast_atan2_us(f32, f32);
    extern f32 angle_between_us(f32, f32);
    if (!cfg->unk_8F && cfg->cuboid_index != -1)
        *(vu0_q *)&d->unk_4A0 = *(vu0_q *)&((Cuboid *)(level_cuboids_l01_us + (cfg->cuboid_index << 7)))->position;
    else if (!cfg->unk_8F && cfg->moby_index != -1)
        *(vu0_q *)&d->unk_4A0 = *(vu0_q *)&((struct Moby *)(moby_array_base_veldin_us + (cfg->moby_index << 8)))->position;
    else
        d->unk_4A0 = hero_us.body_moby->position;
    if (angle_between_us(m->rotation.z,fast_atan2_us(d->unk_4A0.x-m->position.x,d->unk_4A0.y-m->position.y)) > DEG_TO_RAD(2.0f)) {
        if ((*(void (**)(u8 *, s32, s32))&vt->unk_2C))
            ((*(void (**)(u8 *, s32, s32))&vt->unk_2C))(m,0,(value));
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00335630 */
