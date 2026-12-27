#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/render_types.h"

/* localdecomp:start func_L07_003DB958 */
#include "vu0.h"


extern SpinningTrapMoby *moby_spawn_us(s32, s32);
extern void moby_update_bounds_us(void *);
extern void quat_from_axis_rotation_us(void *, s32, f32);
extern void fill_words_us(void *, s32, s32);
extern void joint_layer_hook(void *, s32, void *);
extern void spinning_trap_reset(void *);

/* On the first frame spawns the trap's second half (class 0x1D2D), sets up the spinning joint and
   resets the trap. */
void spinning_trap_init_us(SpinningTrapMoby *m)
{
    SpinningTrapInitVars *v;
    SpinningTrapMoby *o;

    if (m->state != 0) return;
    v = m->vars;
    o = moby_spawn_us(0x1D2D, 0x80);
    if (o) {
        o->unk_31 = 1;
        o->unk_32 = m->unk_32;
        o->unk_30 = m->unk_30;
        o->flags38 = m->flags38;
        o->scale = o->cls->scale * 1.1f;
        o->pos = m->pos;
        o->rot = m->rot;
        moby_update_bounds_us(o);
    }
    v->child = o;
    quat_from_axis_rotation_us(v->unk_50, 2, -0.122173056f);
    fill_words_us(v->layer, 0, 0x40);
    joint_layer_hook(m, 0, v->layer);
    v->cb = spinning_trap_reset;
    spinning_trap_reset(m);
}
/* localdecomp:end func_L07_003DB958 */
