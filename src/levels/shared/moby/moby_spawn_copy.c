#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_moby_records.h"
#include "vu0.h"

/* localdecomp:start func_L05_003DC4D8 */
extern s32 timer_tick(void *);
extern void jet_emitter_spray(struct Moby *);

/*
 * Update for a particle emitter: ticks the timer at the start of its pvars and, once it has run
 * out and the byte is set (probably when drawn), emits two jets of particles, which restarts the
 * timer.
 */
void jet_emitter_update(struct Moby *moby) {
    if (timer_tick(moby->pvar) && moby->in_view) {
        jet_emitter_spray(moby);
    }
}
/* localdecomp:end func_L05_003DC4D8 */

/* localdecomp:start func_L05_003DC520 */

extern struct MobySpawnCopyRecord2 *moby_spawn(s32, s32);
extern void moby_update_bounds(struct MobySpawnCopyRecord2 *);

/*
 * Spawns a moby of the given class in place of another, copying its relative scale, position,
 * rotation and the 8 bytes. Returns the new moby, or 0.
 */
struct MobySpawnCopyRecord2 *moby_spawn_copy(struct Moby *source, s32 oclass)
{
    struct MobySpawnCopyRecord2 *copy = moby_spawn(oclass, 128);

    if (copy != 0) {
        copy->unk_32 = 255;
        copy->unk_31 = 1;
        copy->unk_2C *= source->scale / source->pclass->scale;
        copy->position = source->position;
        copy->rotation = source->rotation;
        copy->light = source->light;
        copy->unk_34 = 0;
        moby_update_bounds(copy);
        return copy;
    }
    return 0;
}
/* localdecomp:end func_L05_003DC520 */
