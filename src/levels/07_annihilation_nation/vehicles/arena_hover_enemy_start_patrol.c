#include "common.h"
#include "names/levels/level_07.h"
#include "structs/moby.h"

typedef struct {
    /* 0x000 */ u8 pad_00[0x290];
    /* 0x290 */ s32 unk_290;
} ArenaHoverEnemyStartPatrolVars;



/* localdecomp:start func_L07_003BCBE8 */
void arena_l07_hover_enemy_set_state(void *, s32);

/* Enters state 5 if the enemy has a path at pvars +0x290, else the idle state 4. */
void arena_hover_enemy_start_patrol(struct Moby *moby) {
    if ((((ArenaHoverEnemyStartPatrolVars *)moby->pvar)->unk_290) != -1) {
        arena_l07_hover_enemy_set_state(moby, 5);
        return;
    }
    arena_l07_hover_enemy_set_state(moby, 0x4);
}
/* localdecomp:end func_L07_003BCBE8 */
