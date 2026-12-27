#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_enemies_records.h"

typedef void (*Fn_003B52B0)(u8 *, s32);


/* localdecomp:start func_L01_003B5EF0 */
/* Returns the spawner's kill count. */
s32 enemy_spawner_kill_count(struct Moby *self) {
    return ((struct EnemySpawnerIsMarkObjectiveVars *)self->pvar)->unk_C4;
}
/* localdecomp:end func_L01_003B5EF0 */

/* localdecomp:start func_L01_003B5F00 */
/*
 * Returns the spawner's flag: non-zero when its objective is marking its mobys rather than killing
 * them.
 */
s32 enemy_spawner_is_mark_objective(struct Moby *self) {
    return ((struct EnemySpawnerIsMarkObjectiveVars *)self->pvar)->unk_44;
}
/* localdecomp:end func_L01_003B5F00 */

/* localdecomp:start func_L01_003B5F10 */
/*
 * Returns 1 for a marking spawner that also has +0x48 set, which makes its marks count toward
 * failing the mission.
 */
s32 enemy_spawner_mark_counts_for_loss(struct Moby *self) {
    struct EnemySpawnerMarkCountsForLossVars *spawner = self->pvar;
    s32 result = 0;
    if (spawner->unk_44 != 0) {
        result = spawner->unk_48 != 0;
    }
    return result;
}
/* localdecomp:end func_L01_003B5F10 */

/* localdecomp:start func_L01_003B5F30 */
/* Returns 1 when every living spawned moby is marked. Returns 0 before anything has spawned. */
int enemy_spawner_all_marked(struct Moby *self) {
    struct EnemySpawnerAllMarkedVars *spawner = self->pvar;
    int spawned = spawner->spawned;
    if (spawned == 0) {
        return 0;
    }
    return spawner->unk_4C == spawned - spawner->unk_C4;
}
/* localdecomp:end func_L01_003B5F30 */

/* localdecomp:start func_L01_003B5F60 */
typedef struct {
    u8 pad0[0x4C];
    s32 marked;
    u8 pad50[0x70];
    s32 unk_C0;
    s32 unk_C4;
} EnemySpawnerKillVars;

/* Returns the fraction of the living spawned mobys that are marked. */
f32 enemy_spawner_marked_fraction(struct Moby *self) {
    EnemySpawnerKillVars *spawner = self->pvar;
    s32 marked = spawner->marked;
    s32 alive;
    if (marked == 0) return 0.0f;
    alive = spawner->unk_C0 - spawner->unk_C4;
    if (marked == alive) return 1.0f;
    return (f32)marked / (f32)alive;
}
/* localdecomp:end func_L01_003B5F60 */

/* localdecomp:start func_L01_003B5FC8 */
/* Returns the number of marked spawned mobys. */
s32 enemy_spawner_marked_count(struct Moby *self) {
    return ((struct EnemySpawnerIsMarkObjectiveVars *)self->pvar)->unk_4C;
}
/* localdecomp:end func_L01_003B5FC8 */
