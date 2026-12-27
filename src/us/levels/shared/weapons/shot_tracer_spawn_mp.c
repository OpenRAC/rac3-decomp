#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0054CCE0 */
#include "vu0.h"

extern struct Moby *moby_spawn_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void shot_impact_sparks_mp_us(void *, u8 *);

/* Spawns a shot tracer (class 0x1093) that runs from the muzzle to hit_pos along dir and fades
   over 20 frames, with impact sparks at hit_pos. */
void *shot_tracer_spawn_mp_us(vu0_v4 *arg0, vu0_v4 *arg1, vu0_v4 *arg2, s32 kind, s32 weapon, u8 *owner) {
    vu0_v4 tmp;
    struct Moby *obj;
    ShotTracerVars *p;
    vu0_v4 *pos;

    obj = moby_spawn_us(0x1093, 0x80);
    if (obj != 0) {
        p = obj->pvar;
        obj->parent = weapon;
        obj->state = 0;
        obj->update_dist = 0xFF;
        obj->draw_dist = 0xFF;
        obj->in_view = 1;
        obj->mode_flags |= 0x41;
        pos = &obj->position;
        vec_set_length_us(&p->unk_20, arg1, 0.13333334f);
        *(vu0_q *)pos = *(vu0_q *)arg2;
        vec_set_length_us(&tmp, &p->unk_20, -1.5f);
        vec_add_ab(&p->unk_50, arg0, &tmp);
        p->kind = kind;
        p->ratchet = owner;
        p->unk_3C = 0.05f;
        p->unk_38 = 20;
        shot_impact_sparks_mp_us(pos, owner);
    }
    return obj;
}
/* localdecomp:end func_L39_0054CCE0 */
