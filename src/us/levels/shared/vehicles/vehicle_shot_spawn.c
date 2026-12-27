#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/vehicles_types.h"
#include "structs/moby.h"

/* NTSC-U version of `vehicle_shot_spawn`. Constants changed from PAL to NTSC-U: 160 -> 190. */
/* localdecomp:start func_L39_00533110 */


extern u8 *moby_spawn_us(s32, s32);
extern f32 func_L39_005B25C8_00533110(void);
extern void moby_sounds_stop_mp(void *, s32);
extern void vehicle_shot_predict_impact_us(void *);

/* Spawns a class 0x1095 moby with moby_spawn, linked to the given owner, places it at the given
 * position and sets its vectors, float and state fields from the arguments, and returns it (null if
 * none is free). */
struct Moby *vehicle_shot_spawn_us(void *a0, s32 *a1, vu0_q *a2, vu0_q *a3, f32 f, s32 a4, s32 a5) {
    struct Moby *o;
    VehicleShotSpawnVars *c;
    s32 ff;

    o = (struct Moby *)moby_spawn_us(0x1095, 0x80);
    if (o != 0) {
        *(void **)&o->parent = a0;
        ff = 0xFF;
        o->draw_dist = ff;
        o->update_dist = ff;
        o->state = 0;
        c = *(VehicleShotSpawnVars **)&o->pvar;
        *(vu0_q *)&o->position = *a2;
        {
            vu0_q w = *a3;
            c->damage_flags = a4;
            c->vel = w;
        }
        c->angle = func_L39_005B25C8_00533110();
        c->damage = f;
        c->unk_14 = 0;
        c->variant = a5;
        c->unk_2C = 0xBE;
        c->unk_24 = 0;
        c->owner_id = a1;
        c->unk_2D = 0;
        c->unk_40 = *a2;
        o->collision = 0;
        o->mode_flags = (o->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(o, 1);
        *(s32 *)&o->guber = *a1;
        vehicle_shot_predict_impact_us(o);
    }
    return o;
}
/* localdecomp:end func_L39_00533110 */
