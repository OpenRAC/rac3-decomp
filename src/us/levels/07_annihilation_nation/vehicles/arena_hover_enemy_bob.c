#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `arena_hover_enemy_bob`. Constants changed from PAL to NTSC-U: 0.125664 ->
 * 0.10472.
 */
/* localdecomp:start func_L07_003BB4C0 */
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);

/* Makes the moby bob in Z: removes the last bob offset, advances a phase angle with angle_add by 6
 * degrees, and adds back 0.2 times the sine of the phase. */
void arena_hover_enemy_bob_us(struct Moby *a0) {
    struct ArenaHoverEnemyVars *s = a0->pvar;
    f32 t;
    f32 v;

    a0->position.z -= s->offset;
    t = angle_add_us(s->phase, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    s->phase = t;
    v = fast_sin_us(t) * 0.2f;
    s->offset = v;
    a0->position.z += v;
}
/* localdecomp:end func_L07_003BB4C0 */
