#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L03_004495A8 */
extern int map_path_table[];
extern void walker_follow_spline(int, int);

/* Makes the moby's walker follow spline a1; does nothing for -1 or a missing spline. */
void walker_follow_spline_index(int moby, int spline_index) {
    int spline;
    if (spline_index != -1) {
        spline = map_path_table[spline_index];
        if (spline != 0)
            walker_follow_spline(moby, spline);
    }
}
/* localdecomp:end func_L03_004495A8 */

/* localdecomp:start func_L03_004495E8 */
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 pad[3];
    /* 0x10 */ vu0_v4 pts[1];
} WalkerSpline;
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern struct WalkerRecord *moby_get_walker(void *);
extern s32 walker_step_facing_point(void *, void *);
extern void walker_set_spline(s32, s32, s16, s16);
/* Steers the moby's walker towards the current point of a spline (ignoring height unless walker
   flag 0x400 is set) and moves on to the next point, wrapping round, once the moby has passed
   it. */
void walker_follow_spline(int moby_addr, int spline_addr) {
    struct Moby *moby = (struct Moby *)moby_addr;
    WalkerSpline *spline = (WalkerSpline *)spline_addr;
    struct WalkerRecord *walker;
    f32 goal[4];
    f32 segment[4];
    f32 from_previous[4];
    s16 previous;
    f32 pass_distance;
    f32 lookahead;
    walker = moby_get_walker(moby);
    if (walker == 0) {
        return;
    }
    if (spline != walker->path) {
        walker_set_spline(moby_addr, spline_addr, 1, -1);
    }
    lookahead = walker->stop_distance * 10.0f + 1.0f;
    vec_sub_ba(goal, &spline->pts[walker->path_point], &moby->position);
    if (!(walker->flags & 0x400)) {
        goal[2] = 0.0f;
    }
    vec_set_length(goal, goal, lookahead);
    vec_add_ab(goal, goal, &moby->position);
    walker_step_facing_point(moby, goal);
    previous = walker->path_point - walker->path_end_point;
    if (previous < 0) {
        previous += spline->count;
    } else if (previous >= spline->count) {
        previous -= spline->count;
    }
    vec_sub_ba(segment, &spline->pts[walker->path_point], &spline->pts[previous]);
    if (!(walker->flags & 0x400)) {
        segment[2] = 0.0f;
    }
    pass_distance = vec_length(segment) - walker->stop_distance;
    vec_set_length(segment, segment, 1.0f);
    vec_sub_ab(from_previous, &moby->position, &spline->pts[previous]);
    if (pass_distance < vec3_dot(from_previous, segment)) {
        walker->path_point += walker->path_end_point;
        if (walker->path_point < 0) {
            walker->path_point += spline->count;
        } else if (walker->path_point >= spline->count) {
            walker->path_point -= spline->count;
        }
    }
}
/* localdecomp:end func_L03_004495E8 */

/* localdecomp:start func_L03_004497E8 */
extern s32 map_path_table[];
extern void walker_set_spline(s32 a0, s32 a1, s16 a2, s16 a3);
/* Attaches the moby's walker to spline a1 with a step direction and start point; does nothing
   for -1 or a missing spline. */
void walker_set_spline_index(s32 moby, s32 spline_index, s16 direction, s16 point) {
    if (spline_index != -1) {
        s32 spline = map_path_table[spline_index];
        if (spline) {
            walker_set_spline(moby, spline, direction, point);
        }
    }
}
/* localdecomp:end func_L03_004497E8 */

/* localdecomp:start func_L03_00449838 */
extern s32 spline_nearest_point_index(void *, void *, f32);

/* Attaches the moby's walker to a spline with a step direction (hCA) and a current point; a
   point of -1 picks the one nearest the moby. */
void walker_set_spline(s32 moby, s32 spline, s16 direction, s16 point) {
    struct WalkerRecord *walker = moby_get_walker((void *)moby);
    walker->unk_9C |= 4;
    walker->path = spline;
    walker->path_end_point = direction;
    if (point == -1) {
        walker->path_point = spline_nearest_point_index(&((struct Moby *)moby)->position, (void *)spline, 0.0f);
    } else {
        walker->path_point = point;
    }
}
/* localdecomp:end func_L03_00449838 */
