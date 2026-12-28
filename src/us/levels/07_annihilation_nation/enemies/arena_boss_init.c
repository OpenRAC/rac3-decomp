#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003B6550 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void *moby_get_colour_packed(void *);
extern void arena_boss_reset(void *);
extern void arena_boss_start(void);

/* Initialises a walker moby's vars: fixed speed, turn and size fields, calls walker_set_params,
 * installs two callbacks (`arena_boss_start` and `arena_boss_reset`) and runs the second one. */
void arena_boss_init_us(struct Moby *a0) {
    struct ArenaBossVars *d;

    d = a0->pvar;
    d->damage.look_distance = 20;
    d->damage.suckable = 0;
    d->damage.look_height = 14;
    d->damage.aim_height = 1.0f;
    d->damage.life_state = 3;
    d->max_health2 = d->damage.max_health;
    d->damage.riftable = 0;
    d->max_health = a0->xp;
    d->walker.clearance = 1.2f;
    d->walker.radius = 2.5f;
    d->walker.step_up = 1.2f;
    d->walker.step_down = 1.2f;
    d->walker.max_slope = DEG_TO_RAD(180.0f);
    d->damage.hit_sound = 0;
    d->walker.turn_limit = DEG_TO_RAD(45.0f);
    d->walker.gravity = 0.0027222224f;
    d->walker.stop_distance = 0.5f;
    walker_set_params(a0, 0.0019444445f, 0.116666675f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    d->unk_194 = arena_boss_start;
    d->unk_198 = arena_boss_reset;
    d->unk_1AD = 0xFF;
    d->unk_19C = -1;
    *(void * *)&d->colour = moby_get_colour_packed(a0);
    arena_boss_reset(a0);
}
/* localdecomp:end func_L07_003B6550 */
