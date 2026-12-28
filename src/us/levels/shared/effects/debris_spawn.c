#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `debris_spawn`. Constants changed from PAL to NTSC-U: 0.125664 -> 0.10472;
 * 0.251327 -> 0.20944.
 */
extern void moby_update_bounds_us(u8 *a0);

/* localdecomp:start func_L01_00329470 */
typedef struct {
    vu0_q origin;
    f32 spin_x;
    f32 spin_y;
    s16 life;
    s16 life2;
    s16 size;
    s16 gravity;
    u32 colours[4];
    s32 kind;
    s32 bounce;
    s32 additive;
    s16 puff_size;
    s16 puff_growth;
} DebrisVars;
extern struct Moby *moby_spawn_us(s32, s32);
extern void copy_memory_aligned_us(void *, void *, s32);
extern void moby_set_colour(void *, s32, s32, s32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
/* Spawns a piece of debris (class 0x1A50) at position, moving at velocity, drawn at its class's
   scale times scale and falling at gravity; smoke kind 3 picks one of the three at random;
   smoke_colours 0 gives four greys at alpha 0x2F. Returns the moby or 0. */
u8 *debris_spawn_us(vu0_q *pos, vu0_q *origin, s32 life, s32 kind, s32 a4, s32 a5, void *colours, s32 a7, s16 a8, s16 a9, f32 scale, f32 opacity) {
    struct Moby *moby = moby_spawn_us(0x1A50, 0x80);
    DebrisVars *vars;
    s32 size;
    if (moby) {
        vars = moby->pvar;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->opacity = 0x80;
        vars->bounce = a4;
        vars->additive = a7;
        moby->scale *= scale;
        vars->puff_size = a8;
        vars->puff_growth = a9;
        if (colours) copy_memory_aligned_us(vars->colours, colours, 0x10);
        else {
            vars->colours[0] = 0x2FFFFFFF;
            vars->colours[1] = 0x2F808080;
            vars->colours[2] = 0x2FC0C0C0;
            vars->colours[3] = 0x2F404040;
        }
        moby_set_colour(moby, 0x7F, 0x7F, 0x7F);
        *(vu0_q *)&moby->position = *pos;
        vars->origin = *origin;
        vars->spin_x = rand_range_us(DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        vars->spin_y = rand_range_us(DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        vars->life = life;
        vars->life2 = life;
        vars->kind = kind;
        if (kind == 3) vars->kind = rand_below_us(3);
        size = moby->scale * 128.0f;
        vars->gravity = opacity * 128.0f;
        vars->size = size;
        moby->glow_color = a5;
        moby_update_bounds_us((u8 *)moby);
    }
    return (u8 *)moby;
}
/* localdecomp:end func_L01_00329470 */
