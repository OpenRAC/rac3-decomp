#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

typedef struct {
    /* 0x000 */ u8 pad_00[0x294];
    /* 0x294 */ s32 unk_294;
} ArenaHoverEnemyEngageVars;



/* localdecomp:start func_L07_003BCC30 */
void arena_enemy_queue_leave(s32);
void arena_l07_hover_enemy_set_state(void *, s32);
void arena_hover_enemy_start_patrol(void *);

/* Leaves the attack queue, then follows the path at pvars +0x294 (state 6) or goes back to
   patrolling. */
void arena_hover_enemy_disengage(struct Moby *moby) {
    struct ArenaHoverEnemyVars *vars = moby->pvar;

    arena_enemy_queue_leave((s32)moby);
    if (vars->path_index != -1) {
        arena_l07_hover_enemy_set_state(moby, 6);
    } else {
        arena_hover_enemy_start_patrol(moby);
    }
}
/* localdecomp:end func_L07_003BCC30 */

/* localdecomp:start func_L07_003BCC88 */
void arena_l07_hover_enemy_set_state(void *, s32);

/* Starts engaging: state 9 if there is a path at pvars +0x294, else state 10, which moves toward
   the target point. */
void arena_hover_enemy_engage(struct Moby *moby) {
    if ((((ArenaHoverEnemyEngageVars *)moby->pvar)->unk_294) != -1) {
        arena_l07_hover_enemy_set_state(moby, 9);
        return;
    }
    arena_l07_hover_enemy_set_state(moby, 0xA);
}
/* localdecomp:end func_L07_003BCC88 */

/* localdecomp:start func_L07_003BCCD0 */

extern void arena_l07_enemy_activate(u8 *);
extern void arena_l07_hover_enemy_set_state(void *, s32);
extern void arena_hover_enemy_start_patrol(void *);
extern f32 rand_angle(void);

/* Brings the enemy into play if it is flagged for this challenge: restores its spawn transform,
   then waits to be emitted by its spawner moby or appears at once. */
void arena_hover_enemy_start(struct Moby *moby, s32 challenge) {
    struct ArenaL07Vars *vars = moby->pvar;

    if (((u8 *)vars + challenge)[0x270] != 0) {
        arena_l07_enemy_activate(moby);
        moby->scale = moby->pclass->scale;
        moby->position = vars->unk_240;
        moby->rotation = vars->unk_250;
        vars->angle = rand_angle();
        if (vars->unk_298 != -1) {
            arena_l07_hover_enemy_set_state(moby, 2);
        } else {
            moby->mode_flags = (moby->mode_flags & 0xFFBE) | 0x1000;
            moby->collision = moby->pclass->collision;
            arena_hover_enemy_start_patrol(moby);
        }
    }
}
/* localdecomp:end func_L07_003BCCD0 */

/* localdecomp:start func_L07_003BCD80 */
void moby_set_state(s32, s32, s32);
void arena_enemy_queue_leave(s32);
/* Puts the enemy away, leaves the attack queue and returns it to state 1. */
void arena_l07_hover_enemy_reset(s32 moby) {
    arena_l07_enemy_deactivate(moby);
    arena_enemy_queue_leave(moby);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003BCD80 */
