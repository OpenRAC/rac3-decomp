#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
extern void sound_stop_us(s32);
#define slot_free_00366400(self, h) { \
    if ((h) != -1 && (u8 *)((struct SoundSlot *)slot_00366400(h))->owner == (u8 *)(self) && ((struct SoundSlot *)slot_00366400(h))->state != 0) { \
        sound_stop_us(h); \
    } \
    (h) = -1; \
}
#define slot_bad_00366400(self, h) ((h) == -1 || (u8 *)((struct SoundSlot *)slot_00366400(h))->owner != (u8 *)(self) || ((struct SoundSlot *)slot_00366400(h))->state == 0)
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/weapons_types.h"
#include "structs/sound.h"

/* localdecomp:start func_L01_00369B98 */
#include "vu0.h"
/* Spawns a Shock Blaster ray (class 0x1862) ending at `end`, with its tail starting behind
   `muzzle` and creeping along `direction`; it lasts 15 frames. Bursts embers at the far end and
   returns the moby, or 0 if none was free. */
ShockRayMoby *shock_blaster_ray_spawn_us(vu0_q *a, vu0_q *b, vu0_q *c, s32 arg, f32 value) {
    extern struct Moby *moby_spawn_us(s32, s32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void shock_blaster_ray_end_us(void *);
    vu0_q v;
    vu0_q *position;
    struct Moby *m;
    ShockRayVars *d;
    m = moby_spawn_us(0x1862, 0x80);
    if (m) {
        d = m->pvar;
        position = &m->position;
        m->update_dist = 255;
        m->state = 0;
        m->draw_dist = 255;
        m->in_view = 1;
        m->mode_flags |= 0x41;
        vec_set_length_us(&d->velocity, b, 0.13333334f);
        d->pos = *a;
        *(vu0_q *)&m->position = *c;
        vec_set_length_us(&v, &d->velocity, -1.5f);
        vec_add_ab(&d->target, a, &v);
        d->value = value;
        d->arg = arg;
        d->step = 0.0666666701f;
        d->time = 15;
        shock_blaster_ray_end_us(position);
    }
    return m;
}

/* localdecomp:end func_L01_00369B98 */
