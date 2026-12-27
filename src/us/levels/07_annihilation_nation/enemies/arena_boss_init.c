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
    d->damage.unk_28 = 20;
    d->damage.unk_0F = 0;
    d->damage.unk_2A = 14;
    d->damage.aim_height = 1.0f;
    d->damage.life_state = 3;
    d->max_health2 = d->damage.max_health;
    d->damage.unk_34 = 0;
    d->max_health = a0->xp;
    d->unk_94 = 1.2f;
    d->unk_90 = 2.5f;
    d->unk_98 = 1.2f;
    d->unk_9C = 1.2f;
    d->unk_A0 = 3.1415927f;
    d->damage.unk_09 = 0;
    d->unk_C0 = 0.7853982f;
    d->unk_BC = 0.0027222224f;
    d->unk_C4 = 0.5f;
    walker_set_params(a0, 0.0019444445f, 0.116666675f, 0.0034906587f, 0.104719765f);
    d->unk_194 = arena_boss_start;
    d->unk_198 = arena_boss_reset;
    d->unk_1AD = 0xFF;
    d->unk_19C = -1;
    *(void * *)&d->colour = moby_get_colour_packed(a0);
    arena_boss_reset(a0);
}
/* localdecomp:end func_L07_003B6550 */
