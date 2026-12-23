#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_31.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} VidcomicArcPath;
typedef struct {
    u8 pad[0x68];
    VidcomicArcPath *w68;
} VidcomicArcPathMoby;

/* localdecomp:start func_L31_00349380 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V_00349380;
typedef struct {
    u8 pad0[0xB0];
    f32 fB0;
    f32 fB4;
} VidcomicEnemyGoalVars;
typedef struct {
    u8 pad0[0x10];
    V_00349380 pos;
    u8 b20;
    u8 pad21[0x68 - 0x21];
    VidcomicEnemyGoalVars *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} VidcomicGoalMoby;

extern f32 vidcomic_enemy_goal_lookahead;
extern f32 vidcomic_enemy_goal_blocker_gap;
extern VidcomicGoalMoby *coll_hit_moby __attribute__((section(".data")));
extern u8 hero_position[];
extern f32 vec_distance(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Returns the x a walking enemy should head for (its patrol target, or the hero's x when
   chasing), stopped short of another enemy of class 0x1644 found in the way. */
f32 vidcomic_enemy_goal_x(VidcomicGoalMoby *moby) {
    V_00349380 from;
    V_00349380 goal;
    VidcomicEnemyGoalVars *vars;
    VidcomicGoalMoby *blocker;
    f32 gap;
    f32 e;
    f32 stop_x;

    from = moby->pos;
    vars = moby->p68;
    from.z += vars->fB4;
    goal = from;
    if (moby->b20 == 6) {
        goal.x = vars->fB0;
    } else if (moby->b20 == 8) {
        goal.x = *(f32 *)hero_position;
    }
    if (!(vec_distance(&from, &goal) < vidcomic_enemy_goal_lookahead)) {
        if (from.x < goal.x) {
            from.x += vidcomic_enemy_goal_lookahead;
        } else {
            gap = -vidcomic_enemy_goal_lookahead;
            from.x += gap;
        }
        if (coll_line(&from, &goal, 1, moby, 0) != 0 && (blocker = coll_hit_moby) != 0 && blocker->hAA == 0x1644) {
            gap = vidcomic_enemy_goal_lookahead + vidcomic_enemy_goal_blocker_gap;
            if (moby->pos.x < blocker->pos.x) {
                e = -gap;
                stop_x = blocker->pos.x + e;
            } else {
                stop_x = blocker->pos.x + gap;
            }
            return stop_x;
        }
    }
    return goal.x;
}
/* localdecomp:end func_L31_00349380 */
