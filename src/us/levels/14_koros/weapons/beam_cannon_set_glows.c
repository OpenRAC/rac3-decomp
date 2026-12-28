#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "pvars/koros.h"
#include "structs/koros_records.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L14_003604B8 */
__asm__(".extern D_L14_001DF71C_003604B8, 16");
extern u8 *D_L14_001DF71C_003604B8;
extern char hero_position_us[];
extern s32 point_in_shape_group(void *, s32);
extern f32 cosine_ease_us(f32, f32, f32);
extern void moby_update_bounds_us(void *);
extern s32 timer_tick_short_us(void *);

/* Steps a rotating-target moby: waits for a trigger in state 1, then in state 2 eases the target
 * moby's three rotation angles by the vars amounts over a timer, updates its bounds and moves to
 * state 3 when the timer ends. */
void triggered_rotator_update_us(struct Moby *a0) {
    struct TriggeredRotatorVars *s = a0->pvar;
    struct Moby *o;
    f32 t;
    if (a0->state == 0) {
        a0->state = 1;
    }
    switch (a0->state) {
    case 1:
        if (point_in_shape_group(hero_position_us, s->zone) != 0) {
            a0->state = 2;
            s->timer = s->timer2;
            s->rotation_x = a0->rotation.x;
            s->rotation_y = a0->rotation.y;
            s->rotation_z = a0->rotation.z;
        }
        break;
    case 2:
        o = D_L14_001DF71C_003604B8 + (s->moby_index << 8);
        t = 1.0f - (f32)s->timer / (f32)s->timer2;
        if (s->unk_04 != 0.0f) {
            o->rotation.x = s->rotation_x + cosine_ease_us(0.0f, s->unk_04 * DEG_TO_RAD(1.0f), t);
        }
        if (s->unk_08 != 0.0f) {
            o->rotation.y = s->rotation_y + cosine_ease_us(0.0f, s->unk_08 * DEG_TO_RAD(1.0f), t);
        }
        if (s->unk_0C != 0.0f) {
            o->rotation.z = s->rotation_z + cosine_ease_us(0.0f, s->unk_0C * DEG_TO_RAD(1.0f), t);
        }
        moby_update_bounds_us(o);
        if (timer_tick_short_us(&s->timer) != 0) {
            a0->state = 3;
        }
        break;
    case 3:
        break;
    }
}
/* localdecomp:end func_L14_003604B8 */
