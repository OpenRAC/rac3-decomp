#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `arena_homing_shot_animate` in
 * src/levels/07_annihilation_nation/weapons/arena_homing_shot_spawn.c. Constants changed from PAL
 * to NTSC-U: 0.036 -> 0.03; 0.18 -> 0.15.
 */
/* localdecomp:start func_L07_003BDEE8 */

extern void draw_callback2_add(void (*)(void *), void *);
void arena_homing_shot_draw(void *);

/* Advances a counter in the moby's vars by 0.03 each call, wrapping by 0.15 when it exceeds 1.0,
 * then registers `arena_homing_shot_draw` with draw_callback2_add. */
void arena_homing_shot_animate_us(struct Moby *moby) {
    struct ArenaHomingShotVars *p = moby->pvar;
    f32 t = p->phase + 0.0299999993f;

    p->phase = t;
    if (t > 1.0f) {
        p->phase = t - 0.150000006f;
    }
    draw_callback2_add(arena_homing_shot_draw, moby);
}
/* localdecomp:end func_L07_003BDEE8 */
