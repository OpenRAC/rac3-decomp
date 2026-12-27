#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_enemies_records.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/hero_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `nav_goal_update` in
 * src/levels/shared/gameplay/navigation/nav_find_waypoint.c: the count limit is 8 instead of 7.
 */
/* localdecomp:start func_L01_00455C88 */


extern void nav_try_direct_goal(struct Moby *moby, struct Moby *other);
extern s32 nav_check_drop_ahead(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void nav_find_waypoint(struct OrderActor *a0, struct NavGoal *a1, s32 a2, s32 a3, f32 f12);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} NavGoalUpdateData;


/* Runs one frame of a moby's way to its goal: checks for a drop, follows a goal moby, and
   searches for a new waypoint when the goal has moved, the waypoint is reached or it has gone
   stale. */
void nav_goal_update_us(struct OrderActor *a, struct NavGoal *s, s32 a2, s32 a3) {
    vu0_q tmp;
    NavGoalUpdateData *p;
    u8 *s2;

    s->drop_ahead = nav_check_drop_ahead(a, s);
    if (a2 == 0 && a3 == 0) {
        nav_try_direct_goal((struct Moby *)a, (struct Moby *)s);
    }
    p = (u8 *)s->goal_moby;
    if (p != 0) {
        *(vu0_q *)&s->goal = p->unk_10;
        tmp = p->unk_10;
    } else {
        tmp = *(vu0_q *)&s->goal;
    }
    if (s->goal.x == 0.0f && s->goal.y == 0.0f) {
        return;
    }
    if (vec_distance_xy_us(&s->searched_goal, &tmp) > 1.0f) {
        s->waypoint = s->goal;
        s->searched_goal = s->goal;
        nav_find_waypoint(a, s, a2, a3, 12.0f);
        s->search_position = a->position;
        s->stuck_frames = 0;
    }
    s2 = &a->position;
    if (vec_distance_xy_us(s2, s) < 0.75f) {
        s->waypoint = s->goal;
        s->searched_goal = s->goal;
        nav_find_waypoint(a, s, a2, a3, 12.0f);
        s->search_position = a->position;
        s->stuck_frames = 0;
    }
    if (vec_distance_xy_us(s2, &s->search_position) > 8.0f) {
        s->waypoint = s->goal;
        s->searched_goal = s->goal;
        nav_find_waypoint(a, s, a2, a3, 12.0f);
        s->search_position = a->position;
        s->stuck_frames = 0;
    }
    if (s->stuck_frames >= 8) {
        s->waypoint = s->goal;
        s->searched_goal = s->goal;
        nav_find_waypoint(a, s, a2, a3, 12.0f);
        s->search_position = a->position;
        s->stuck_frames = 0;
    }
}
/* localdecomp:end func_L01_00455C88 */
