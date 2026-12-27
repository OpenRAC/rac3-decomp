#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);


/* localdecomp:start func_L01_003B5C80 */
/* Returns the spawner's progress toward its kill goal, 1.0 being complete, or -1 for an endless
   spawner with no measurable goal unless allow_endless is set. When done_out is non-null it also
   stores the current and required counts in done_out and total_out. */
f32 enemy_spawner_kill_progress(struct Moby *self, s32 a1, s32 allow_endless, f32 *done_out, f32 *total_out) {
    struct EnemySpawnerKillProgressVars *spawner = self->pvar;
    f32 progress;
    f32 required_share;

    if (spawner->unk_3C != 0) {
        if (done_out != 0) {
            *total_out = (f32)spawner->unk_3C;
            if (spawner->unk_C4 >= spawner->unk_3C) {
                *done_out = (f32)spawner->unk_3C;
            } else {
                *done_out = (f32)spawner->unk_C4;
            }
        }
        progress = (f32)spawner->unk_C4 / (f32)spawner->unk_3C;
        if (progress > 1.0f) {
            progress = 1.0f;
        }
        return progress;
    }
    if (spawner->unk_BC < 0) {
        if (spawner->unk_88 != 0) {
            if (spawner->unk_8C < spawner->unk_88) {
                if (done_out != 0) {
                    *done_out = (f32)spawner->unk_8C;
                    *total_out = (f32)spawner->unk_88;
                }
                return (f32)spawner->unk_8C / (f32)spawner->unk_88;
            }
            if (done_out != 0) {
                *done_out = (f32)spawner->unk_C4;
                *total_out = (f32)spawner->unk_C0;
            }
            required_share = spawner->required_share;
            progress = (f32)spawner->unk_C4 / (f32)spawner->unk_C0;
            if (required_share > 0.0f) {
                if (done_out != 0) {
                    *done_out = *done_out * required_share;
                    *total_out = *total_out * spawner->required_share;
                    if (*total_out < *done_out) {
                        *done_out = *total_out;
                    }
                }
                return progress / spawner->required_share;
            }
            return progress;
        }
        if (allow_endless == 0) {
            return -1.0f;
        }
    }
    if (allow_endless != 0) {
        if (done_out != 0) {
            *done_out = (f32)spawner->unk_C4;
            *total_out = (f32)spawner->unk_C0;
        }
        progress = (f32)spawner->unk_C4 / (f32)spawner->unk_C0;
    } else {
        if (done_out != 0) {
            *done_out = (f32)spawner->unk_C4;
            *total_out = (f32)spawner->unk_BC;
        }
        progress = (f32)spawner->unk_C4 / (f32)spawner->unk_BC;
    }
    {
    f32 share = spawner->required_share;
    if (share > 0.0f) {
        if (done_out != 0) {
            *done_out = *done_out * share;
            *total_out = *total_out * spawner->required_share;
            if (*total_out < *done_out) {
                *done_out = *total_out;
            }
        }
        return progress / spawner->required_share;
    }
    }
    return progress;
}
/* localdecomp:end func_L01_003B5C80 */
