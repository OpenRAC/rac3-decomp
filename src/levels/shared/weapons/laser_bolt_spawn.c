#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003CAE10 */
#include "vu0.h"


extern struct Moby *moby_spawn(s32, s32);

/* Spawns a bolt (class 0x1B35) at pos with the given velocity and returns it, or 0. owner is the
   moby its collision skips, color_count and colors are used for impact debris, max_step caps the
   movement per frame and damage is what a hit deals. */
struct Moby *laser_bolt_spawn(vu0_q *pos, vu0_q *velocity, s32 owner, s32 color_count, s32 colors, s32 t1, s32 damage_flags, f32 max_step, f32 damage)
{
    struct Moby *moby = moby_spawn(0x1B35, 0x80);
    struct LaserBoltVars *vars;

    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->mode_flags |= 0x41;
        *(s32 *)&moby->parent = owner;
        moby->state = 0;
        vars = moby->pvar;
        *(vu0_q *)&moby->position = *pos;
        vars->unk_40 = t1;
        vars->damage_flags = damage_flags;
        vars->frames_left = 0x11;
        vars->alpha_per_frame = 0.05882353f;
        vars->len = max_step;
        *(vu0_q *)&vars->unk_00 = *velocity;
        vars->colors = colors;
        qzero(&vars->hit_point);
        vars->damage = damage;
        vars->color_count = color_count;
        vars->has_hit = 0;
    }
    return moby;
}
/* localdecomp:end func_L07_003CAE10 */
