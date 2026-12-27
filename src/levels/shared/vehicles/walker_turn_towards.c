#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/variants/levels/shared/vehicles/walker_turn_towards.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/vector.h"
#include "structs/vehicles_types.h"


/* localdecomp:start func_L01_0045BD10 */
extern void angle_approach(char *a0, char *a1, int a2, float f12, float f13,
                          float f14, float f15);

/* from rac2-decomp's func_L01_00322288, renamed */
/* Turns the moby's yaw towards yaw at its walker's turn rate and limits. Returns 0 without a
   walker. */
int walker_turn_towards(int moby, float yaw) {
    struct WalkerTurnTowardsRecord *walker = moby_get_walker(moby);
    if (walker == 0)
        return 0;
    angle_approach((char *)moby + 0xF8, (s8 *)walker + 0xB4, 0, yaw, walker->accel,
                  walker->top, walker->mode);
    return 1;
}
/* localdecomp:end func_L01_0045BD10 */

LINKER_REMNANT("asm/levels", func_L01_0045BD70);

/* localdecomp:start func_L01_0045BD78 */
extern MobyWalker *moby_get_walker(struct Moby *);
/* Sets the walker's acceleration (also used for braking), top speed, turn acceleration (also
   used for turn braking) and top turn rate. */
void walker_set_params(struct Moby *moby, f32 acceleration, f32 max_speed, f32 turn_acceleration, f32 max_turn)
{
    struct WalkerSetParamsRecord *walker = ((u8 * (*)(struct Moby *moby))moby_get_walker)(moby);

    if (walker != 0) {
        walker->acceleration_20 = acceleration;
        walker->acceleration_24 = acceleration;
        walker->max_speed = max_speed;
        walker->turn_acceleration_14 = turn_acceleration;
        walker->turn_acceleration_18 = turn_acceleration;
        walker->max_turn = max_turn;
    }
}
/* localdecomp:end func_L01_0045BD78 */

LINKER_REMNANT("asm/levels", func_L01_0045BDE0);

/* localdecomp:start func_L01_0045BDE8 */
extern s32 map_path_table[];
extern s32 walker_follow_path_0045BDE8(void *a0, s32 a1);
/* Runs walker_follow_path on the path with this index. Returns 0 for index -1 or an empty entry. */
s32 walker_follow_path_by_index(struct Moby *moby, s32 index) {
    s32 path;
    if (index == -1) return 0;
    path = map_path_table[index];
    if (path == 0) return 0;
    return walker_follow_path_0045BDE8(moby, path);
}
/* localdecomp:end func_L01_0045BDE8 */

/* localdecomp:start func_L01_0045BE38 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 n;
    /* 0x04 */ s32 pad[3];
    /* 0x10 */ Vec4f p[1];
} PathT;
typedef struct {
    /* 0x00 */ u8 pad[0x34];
    /* 0x34 */ f32 radius;
    /* 0x38 */ u32 flags;
    /* 0x3C */ u8 pad2[0x9C - 0x3C];
    /* 0x9C */ s32 state_flags;
    /* 0xA0 */ u8 pad3[0xC4 - 0xA0];
    /* 0xC4 */ PathT *path;
    /* 0xC8 */ s16 current;
    /* 0xCA */ s16 destination;
    /* 0xCC */ f32 goal_distance;
} NavT;
extern f32 vec3_dot(void *, void *);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(f32 *, f32 *, f32);
extern s32 walker_step_facing_point(void *, void *);
extern void walker_set_path_0045BE38(void *, void *, s32, s32);
/* Steps a walker along a path, steering at a point a little way ahead and advancing to the next
   point once past the current one. Returns 1 when it has arrived at the end point. */
s32 walker_follow_path(struct Moby *moby, s32 path_address) {
    struct Moby *moby_bytes = moby;
    Vec4f *points = path_address;
    Vec4f aim_point __attribute__((aligned(16)));
    Vec4f segment __attribute__((aligned(16)));
    Vec4f *previous;
    f32 lookahead, end_distance, pass_mark, progress;
    s32 current, destination;
    NavT *walker = (NavT *)moby_get_walker(moby_bytes);
    if (walker == 0) {
        return 0;
    }
    if (points != walker->path || (walker->state_flags & 4) != 0) {
        walker_set_path_0045BE38(moby_bytes, points, -1, 0);
    }
    current = walker->current;
    destination = walker->destination;
    if (current == destination) {
        walker_step_facing_point(moby_bytes, &points[current + 1]);
        if (walker->goal_distance <= walker->radius) {
            return 1;
        }
    } else {
        if (destination < current) {
            if (current < *(s32 *)points - 1) {
                vec_sub_ba(&segment, &points[current + 1], &points[current + 2]);
            } else {
                vec_sub_ba(&segment, &points[current + 1], &moby_bytes->position);
            }
        } else {
            if (current > 0) {
                vec_sub_ba(&segment, &points[current + 1], &points[current]);
            } else {
                vec_sub_ba(&segment, &points[current + 1], &moby_bytes->position);
            }
        }
        if (walker->flags & 0x400) {
            vec_set_length(&segment.x, &segment.x, 1.0f);
            pass_mark = vec3_dot(&segment, &points[walker->current + 1]) - walker->radius;
            end_distance = vec_distance(&moby_bytes->position, &points[walker->destination + 1]);
        } else {
            segment.z = 0.0f;
            vec_set_length(&segment.x, &segment.x, 1.0f);
            previous = &points[walker->current];
            pass_mark = (segment.x * previous[1].x + segment.y * previous[1].y) - walker->radius;
            end_distance = vec_distance_xy(&moby_bytes->position, &points[walker->destination + 1]);
        }
        lookahead = walker->radius * 10.0f + 1.0f;
        if (end_distance < lookahead) {
            lookahead = end_distance;
        }
        vec_sub_ba(&aim_point, &points[walker->current + 1], &moby_bytes->position);
        if ((walker->flags & 0x400) == 0) {
            aim_point.z = 0.0f;
        }
        vec_set_length(&aim_point.x, &aim_point.x, lookahead);
        vec_add_ab(&aim_point, &aim_point, &moby_bytes->position);
        walker_step_facing_point(moby_bytes, &aim_point);
        if (walker->flags & 0x400) {
            progress = vec3_dot(&segment, &moby_bytes->position);
        } else {
            progress = segment.x * moby_bytes->position.x + segment.y * moby_bytes->position.y;
        }
        if (pass_mark <= progress) {
            if (walker->current > walker->destination) {
                walker->current--;
            } else {
                walker->current++;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0045BE38 */

LINKER_REMNANT("asm/levels", func_L01_0045C148);

/* localdecomp:start func_L01_0045C150 */
/* Gives the moby's walker a path, the point to start from and the point to end at (-1 for the
   last). Returns 0 without a walker. */
s32 walker_set_path(struct Moby *moby, u16 *path, s32 end_point, s32 start_point) {
    struct WalkerSetPathRecord *walker;

    walker = ((u8 * (*)(void *))moby_get_walker)(moby);
    if (walker == 0) {
        return 0;
    }
    walker->path = path;
    walker->unk_9C &= ~4;
    if (end_point == -1) {
        walker->end_point = *path - 1;
    } else {
        walker->end_point = end_point;
    }
    walker->start_point = start_point;
    return 1;
}
/* localdecomp:end func_L01_0045C150 */
