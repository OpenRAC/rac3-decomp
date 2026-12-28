#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/render_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003DB958 */
#include "vu0.h"


extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_update_bounds_us(void *);
extern void quat_from_axis_rotation_us(void *, s32, f32);
extern void fill_words_us(void *, s32, s32);
extern void joint_layer_hook(void *, s32, void *);
extern void spinning_trap_reset(void *);

/* On the first frame spawns the trap's second half (class 0x1D2D), sets up the spinning joint and
   resets the trap. */
void spinning_trap_init_us(struct Moby *m)
{
    SpinningTrapInitVars *v;
    struct Moby *o;

    if (m->state != 0) return;
    v = m->pvar;
    o = moby_spawn_us(0x1D2D, 0x80);
    if (o) {
        o->in_view = 1;
        o->draw_dist = m->draw_dist;
        o->update_dist = m->update_dist;
        o->light = m->light;
        o->scale = ((SpinningTrapClass *)o->pclass)->scale * 1.1f;
        *(vu0_q *)&o->position = *(vu0_q *)&m->position;
        *(vu0_q *)&o->rotation = *(vu0_q *)&m->rotation;
        moby_update_bounds_us(o);
    }
    v->child = o;
    quat_from_axis_rotation_us(v->unk_50, 2, -(DEG_TO_RAD(420.0f) * NTSC_FRAME_TIME));
    fill_words_us(v->layer, 0, 0x40);
    joint_layer_hook(m, 0, v->layer);
    v->cb = spinning_trap_reset;
    spinning_trap_reset(m);
}
/* localdecomp:end func_L07_003DB958 */
