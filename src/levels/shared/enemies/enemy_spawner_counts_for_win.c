#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);


/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern s32 enemy_spawner_counts_for_win(struct Moby *);
extern s32 enemy_spawner_counts_for_loss(struct Moby *);

/* localdecomp:start func_L01_003B5B40 */
/* Returns 1 for a spawner whose objective is kills and counts toward winning the mission. */
s32 enemy_spawner_counts_for_win(struct Moby *self) {
    struct EnemySpawnerCountsForWinVars *spawner = self->pvar;
    if (spawner->unk_44 != 0) {
        return 0;
    }
    return spawner->unk_40 == 0;
}
/* localdecomp:end func_L01_003B5B40 */

/* localdecomp:start func_L01_003B5B68 */
/* Returns non-zero for a spawner whose objective is kills and counts toward failing the mission. */
s32 enemy_spawner_counts_for_loss(struct Moby *self) {
    struct EnemySpawnerCountsForLossVars *spawner = self->pvar;
    if (spawner->unk_44 != 0) {
        return 0;
    }
    return spawner->unk_40;
}
/* localdecomp:end func_L01_003B5B68 */

/* localdecomp:start func_L01_003B5B88 */
/*
 * Returns 1 when the spawner's kill goal is met: either the fixed kill target is reached, or the
 * killed share of its enemies reaches the fraction.
 */
s32 enemy_spawner_kill_goal_met(struct Moby *self) {
    struct EnemySpawnerKillGoalMetVars *spawner = self->pvar;
    f32 ratio;
    if (spawner->unk_3C != 0 && spawner->unk_C4 >= spawner->unk_3C) {
        return 1;
    }
    if (spawner->unk_BC < 0) {
        if (spawner->unk_88 != 0) {
            if (spawner->unk_8C >= spawner->unk_88) {
                ratio = (f32)spawner->unk_C4 / (f32)spawner->unk_C0;
                if (spawner->unk_38 <= ratio) {
                    return 1;
                }
            }
            return 0;
        }
        if (spawner->unk_3C == 0) {
            return 1;
        }
    }
    if (spawner->unk_88 != 0 && spawner->unk_8C >= spawner->unk_88) {
        ratio = (f32)spawner->unk_C4 / (f32)spawner->unk_C0;
    } else {
        ratio = (f32)spawner->unk_C4 / (f32)spawner->unk_BC;
    }
    return spawner->unk_38 <= ratio;
}
/* localdecomp:end func_L01_003B5B88 */
