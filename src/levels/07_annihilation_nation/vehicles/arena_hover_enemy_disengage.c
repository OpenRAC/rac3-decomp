#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef struct { f32 f0; s16 h4; } EnemyDamageRecord;

typedef struct ArenaAnnouncerVars {
    u8 pad[0xA4];
    u16 flags;
} ArenaAnnouncerVars;


/* localdecomp:start func_L07_003BCC30 */
void arena_enemy_queue_leave(s32);
void arena_l07_hover_enemy_set_state(void *, s32);
void arena_hover_enemy_start_patrol(void *);

/* Leaves the attack queue, then follows the path at pvars +0x294 (state 6) or goes back to
   patrolling. */
void arena_hover_enemy_disengage(void *moby) {
    void *vars = *(void **)((u8 *)moby + 0x68);

    arena_enemy_queue_leave((s32)moby);
    if (*(s32 *)((u8 *)vars + 0x294) != -1) {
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
void arena_hover_enemy_engage(void *moby) {
    if ((*(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x294)) != -1) {
        arena_l07_hover_enemy_set_state(moby, 9);
        return;
    }
    arena_l07_hover_enemy_set_state(moby, 0xA);
}
/* localdecomp:end func_L07_003BCC88 */

/* localdecomp:start func_L07_003BCCD0 */
typedef int Quad_003BCCD0 __attribute__((mode(TI)));

extern void arena_l07_enemy_activate(u8 *);
extern void arena_l07_hover_enemy_set_state(void *, s32);
extern void arena_hover_enemy_start_patrol(void *);
extern f32 rand_angle(void);

/* Brings the enemy into play if it is flagged for this challenge: restores its spawn transform,
   then waits to be emitted by its spawner moby or appears at once. */
void arena_hover_enemy_start(u8 *moby, s32 challenge) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if ((vars + challenge)[0x270] != 0) {
        arena_l07_enemy_activate(moby);
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        *(Quad_003BCCD0 *)(moby + 0x10) = *(Quad_003BCCD0 *)(vars + 0x240);
        *(Quad_003BCCD0 *)(moby + 0xF0) = *(Quad_003BCCD0 *)(vars + 0x250);
        *(f32 *)(vars + 0x2A8) = rand_angle();
        if (*(s32 *)(vars + 0x298) != -1) {
            arena_l07_hover_enemy_set_state(moby, 2);
        } else {
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) & 0xFFBE) | 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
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
    arena_l07_enemy_deactivate((u8 *)moby);
    arena_enemy_queue_leave(moby);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003BCD80 */
