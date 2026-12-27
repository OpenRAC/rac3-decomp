#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `laser_bolt_spawn`. Constants changed from PAL to NTSC-U: 17 -> 20; 0.0588235
 * -> 0.05.
 */
/* localdecomp:start func_L07_003C9438 */
#include "vu0.h"


extern struct Moby *moby_spawn_us(s32, s32);

/* Spawns a bolt (class 0x1B35) at pos with the given velocity and returns it, or 0. owner is the
   moby its collision skips, color_count and colors are used for impact debris, max_step caps the
   movement per frame and damage is what a hit deals. */
struct Moby *laser_bolt_spawn_us(vu0_q *pos, vu0_q *vec, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, f32 fa, f32 fb)
{
    struct Moby *o = moby_spawn_us(0x1B35, 0x80);
    struct LaserBoltVars *v;

    if (o != 0) {
        o->update_dist = 0xFF;
        o->draw_dist = 0xFF;
        o->in_view = 1;
        o->mode_flags |= 0x41;
        *(s32 *)&o->parent = a2;
        o->state = 0;
        v = o->pvar;
        *(vu0_q *)&o->position = *pos;
        v->unk_40 = t1;
        v->damage_flags = t2;
        v->frames_left = 0x14;
        v->alpha_per_frame = 0.0500000007f;
        v->len = fa;
        *(vu0_q *)&v->unk_00 = *vec;
        v->colors = t0;
        qzero(&v->hit_point);
        v->damage = fb;
        v->color_count = a3;
        v->has_hit = 0;
    }
    return o;
}
/* localdecomp:end func_L07_003C9438 */
