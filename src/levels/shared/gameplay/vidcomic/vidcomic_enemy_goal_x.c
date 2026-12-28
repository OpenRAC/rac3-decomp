#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_31.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L31_00349380 */
#ifdef VERSION_KR
__asm__(".extern D_L31_001DD090, 4");
__asm__(".extern D_L31_001DD094, 4");
#endif
typedef struct {
    u8 pad0[0xB0];
    f32 unk_B0;
    f32 unk_B4;
} VidcomicEnemyGoalVars;

extern f32 vidcomic_enemy_goal_lookahead;
extern f32 vidcomic_enemy_goal_blocker_gap;
extern struct Moby *coll_hit_moby __attribute__((section(".data")));
extern u8 hero_position[];
extern f32 vec_distance(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Returns the x a walking enemy should head for (its patrol target, or the hero's x when
   chasing), stopped short of another enemy of class 0x1644 found in the way. */
f32 vidcomic_enemy_goal_x(struct Moby *moby) {
    vu0_v4 from;
    vu0_v4 goal;
    VidcomicEnemyGoalVars *vars;
    struct Moby *blocker;
    f32 gap;
    f32 e;
    f32 stop_x;

    from = moby->position;
    vars = moby->pvar;
    from.z += vars->unk_B4;
    goal = from;
    if (moby->state == 6) {
        goal.x = vars->unk_B0;
    } else if (moby->state == 8) {
        goal.x = *(f32 *)hero_position;
    }
#ifdef VERSION_KR
    if ((vec_distance(&from, &goal) < vidcomic_enemy_goal_lookahead) == 0) {
#else
    if (!(vec_distance(&from, &goal) < vidcomic_enemy_goal_lookahead)) {
#endif
#ifdef VERSION_KR
        if (from.x >= goal.x) {
            from.x -= vidcomic_enemy_goal_lookahead;
        } else {
            from.x += vidcomic_enemy_goal_lookahead;
        }
#else
        if (from.x < goal.x) {
            from.x += vidcomic_enemy_goal_lookahead;
        } else {
            gap = -vidcomic_enemy_goal_lookahead;
            from.x += gap;
        }
#endif
        if (coll_line(&from, &goal, 1, moby, 0) != 0 && (blocker = coll_hit_moby) != 0 && blocker->oclass == 0x1644) {
            gap = vidcomic_enemy_goal_lookahead + vidcomic_enemy_goal_blocker_gap;
            if (moby->position.x < blocker->position.x) {
                e = -gap;
                stop_x = blocker->position.x + e;
            } else {
                stop_x = blocker->position.x + gap;
            }
            return stop_x;
        }
    }
    return goal.x;
}
/* localdecomp:end func_L31_00349380 */
