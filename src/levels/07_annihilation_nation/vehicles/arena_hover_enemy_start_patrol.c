#include "common.h"
#include "names/levels/level_07.h"

typedef struct { f32 f0; s16 h4; } EnemyDamageRecord;

typedef struct ArenaAnnouncerVars {
    u8 pad[0xA4];
    u16 flags;
} ArenaAnnouncerVars;


/* localdecomp:start func_L07_003BCBE8 */
void arena_l07_hover_enemy_set_state(void *, s32);

/* Enters state 5 if the enemy has a path at pvars +0x290, else the idle state 4. */
void arena_hover_enemy_start_patrol(void *moby) {
    if ((*(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x290)) != -1) {
        arena_l07_hover_enemy_set_state(moby, 5);
        return;
    }
    arena_l07_hover_enemy_set_state(moby, 0x4);
}
/* localdecomp:end func_L07_003BCBE8 */
