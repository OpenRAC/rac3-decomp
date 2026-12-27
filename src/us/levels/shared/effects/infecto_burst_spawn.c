#include "common.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L01_0038F678 */
extern struct Moby *func_L01_00435E70(s32, s32);

/*
 * Spawns an effect moby (class 0x188B) at the given position, stores the direction and a 30-frame
 * duration in its data block, and returns it (or 0 if none was spawned).
 */
struct Moby *infecto_burst_spawn_us(void *position, void *direction) {
    struct Moby *effect = func_L01_00435E70(0x188B, 0x80);
    if (effect != 0) {
        struct InfectoBurst2Vars *inner;
        s32 duration = 0x1E;
        vu0_q copied;
        effect->state = 0;
        effect->update_dist = 0xFF;
        inner = effect->pvar;
        *(vu0_q *)&effect->position = *(vu0_q *)position;
        copied = *(vu0_q *)direction;
        inner->unk_18 = 0x46;
        *(vu0_q *)&inner->copied = copied;
        inner->duration = duration;
        inner->unk_14 = 0;
    }
    return effect;
}
/* localdecomp:end func_L01_0038F678 */
