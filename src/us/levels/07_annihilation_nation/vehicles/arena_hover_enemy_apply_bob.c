#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `arena_hover_enemy_apply_bob` in
 * src/levels/07_annihilation_nation/vehicles/arena_hover_enemy_bob.c. Constants changed from PAL
 * to NTSC-U: 0.125664 -> 0.10472.
 */
/* localdecomp:start func_L07_003BB558 */
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern void arena_hover_enemy_bank_us(void *, void *, f32);

/* Advances a sway angle in the moby's data by 3 degrees, turns it into a vertical offset (scaled
 * 0.2) added to the moby's height, then calls `arena_hover_enemy_bank_us`. */
void arena_hover_enemy_apply_bob_us(struct Moby *a0) {
    struct ArenaHoverEnemyVars *s = a0->pvar;
    f32 t = angle_add_us(s->phase, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    f32 v;
    s->phase = t;
    v = fast_sin_us(t) * 0.2f;
    s->offset = v;
    a0->position.z += v;
    arena_hover_enemy_bank_us(a0, &s->walker.velocity, s->walker.turn_speed);
}
/* localdecomp:end func_L07_003BB558 */
