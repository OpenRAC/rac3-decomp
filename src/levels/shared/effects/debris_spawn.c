#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "vu0.h"

/* localdecomp:start func_L01_003298C8 */
#include "structs/moby.h"
/*
 * Spawns a piece of debris (class 0x1A50) at position, moving at velocity, drawn at its class's
 * scale times scale and falling at gravity; smoke kind 3 picks one of the three at random;
 * smoke_colours 0 gives four greys at alpha 0x2F. Returns the moby or 0.
 */
struct Moby *debris_spawn(vu0_q *position, vu0_q *velocity, s32 life, s32 smoke_kind, s32 bounce, s32 glow, u32 *smoke_colours, s32 additive, s16 puff_size, s16 puff_growth, f32 scale, f32 gravity)
{
    extern struct Moby *moby_spawn(s32, s32);
    extern void copy_memory_aligned(void *, void *, s32);
    extern void moby_set_colour(struct Moby *, s32, s32, s32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_below(s32);
    extern void moby_update_bounds(struct Moby *);
    struct Moby *moby = moby_spawn(0x1A50, 0x80);
    struct Debris3Vars *vars;
    if (moby != 0) {
        vars = moby->pvar;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->opacity = 0x80;
        vars->bounce = bounce;
        vars->additive = additive;
        moby->scale *= scale;
        vars->puff_size = puff_size;
        vars->puff_growth = puff_growth;
        if (smoke_colours != 0) {
            copy_memory_aligned(&vars->smoke_colours_20, smoke_colours, 0x10);
        } else {
            vars->smoke_colours_20 = 0x2FFFFFFF;
            vars->smoke_colours_24 = 0x2F808080;
            vars->smoke_colours_28 = 0x2FC0C0C0;
            vars->smoke_colours_2C = 0x2F404040;
        }
        moby_set_colour(moby, 0x7F, 0x7F, 0x7F);
        *(vu0_q *)&moby->position = *position;
        *(vu0_q *)&vars->velocity = *velocity;
        vars->spin_x = rand_range(0.12566371262073517f, 0.25132742524147034f);
        vars->spin_y = rand_range(0.12566371262073517f, 0.25132742524147034f);
        vars->life = life;
        vars->life_start = life;
        vars->smoke_kind = smoke_kind;
        if (smoke_kind == 3) vars->smoke_kind = rand_below(3);
        {
            s32 shrink = moby->scale * 128.0f;
            vars->gravity = (s32)(gravity * 128.0f);
            vars->scale = shrink;
        }
        moby->glow_color = glow;
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_003298C8 */
