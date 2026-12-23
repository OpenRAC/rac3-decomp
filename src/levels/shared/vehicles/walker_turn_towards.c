#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/variants/levels/shared/vehicles/walker_turn_towards.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } WalkerMoby;
typedef struct {
    u8 pad[0xDC];
    f32 fDC;
    s16 hE0;
    s16 hE2;
    s16 hE4;
} MobyWalker;
typedef struct { u8 pad[16]; u8 sub[248 - 16]; f32 f; } S457;
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_0045BD10 */
extern void angle_approach(char *a0, char *a1, int a2, float f12, float f13,
                          float f14, float f15);

/* from rac2-decomp's func_L01_00322288, renamed */
/* Turns the moby's yaw towards yaw at its walker's turn rate and limits. Returns 0 without a
   walker. */
int walker_turn_towards(int moby, float yaw) {
    char *walker = moby_get_walker(moby);
    if (walker == 0)
        return 0;
    angle_approach((char *)moby + 0xF8, walker + 0xB4, 0, yaw, *(float *)(walker + 0x14),
                  *(float *)(walker + 0x18), *(float *)(walker + 0x1C));
    return 1;
}
/* localdecomp:end func_L01_0045BD10 */

LINKER_REMNANT("asm/levels", func_L01_0045BD70);

/* localdecomp:start func_L01_0045BD78 */
extern MobyWalker *moby_get_walker(WalkerMoby *);
/* Sets the walker's acceleration (also used for braking), top speed, turn acceleration (also
   used for turn braking) and top turn rate. */
void walker_set_params(u8 *moby, f32 acceleration, f32 max_speed, f32 turn_acceleration, f32 max_turn)
{
    u8 *walker = ((u8 * (*)(u8 *moby))moby_get_walker)(moby);

    if (walker != 0) {
        *(f32 *)(walker + 32) = acceleration;
        *(f32 *)(walker + 36) = acceleration;
        *(f32 *)(walker + 40) = max_speed;
        *(f32 *)(walker + 20) = turn_acceleration;
        *(f32 *)(walker + 24) = turn_acceleration;
        *(f32 *)(walker + 28) = max_turn;
    }
}
/* localdecomp:end func_L01_0045BD78 */

LINKER_REMNANT("asm/levels", func_L01_0045BDE0);

/* localdecomp:start func_L01_0045BDE8 */
extern s32 map_path_table[];
extern s32 walker_follow_path_0045BDE8(void *a0, s32 a1);
/* Runs walker_follow_path on the path with this index. Returns 0 for index -1 or an empty entry. */
s32 walker_follow_path_by_index(void *moby, s32 index) {
    s32 path;
    if (index == -1) return 0;
    path = map_path_table[index];
    if (path == 0) return 0;
    return walker_follow_path_0045BDE8(moby, path);
}
/* localdecomp:end func_L01_0045BDE8 */

/* localdecomp:start func_L01_0045BE38 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } V4;
typedef struct { s32 n; s32 pad[3]; V4 p[1]; } PathT;
typedef struct { u8 pad[0x34]; f32 radius; u32 flags; u8 pad2[0x9C - 0x3C]; s32 state_flags; u8 pad3[0xC4 - 0xA0]; PathT *path; s16 current; s16 destination; f32 goal_distance; } NavT;
extern f32 vec3_dot(void *, void *);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(f32 *, f32 *, f32);
extern s32 walker_step_facing_point(void *, void *);
extern void walker_set_path_0045BE38(void *, void *, s32, s32);
/* Steps a walker along a path, steering at a point a little way ahead and advancing to the next
   point once past the current one. Returns 1 when it has arrived at the end point. */
s32 walker_follow_path(void *moby, s32 path_address) {
    u8 *moby_bytes = (u8 *)moby;
    V4 *points = (V4 *)path_address;
    V4 aim_point __attribute__((aligned(16)));
    V4 segment __attribute__((aligned(16)));
    V4 *previous;
    f32 lookahead, end_distance, pass_mark, progress;
    s32 current, destination;
    NavT *walker = (NavT *)moby_get_walker((WalkerMoby *)moby_bytes);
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
                vec_sub_ba(&segment, &points[current + 1], moby_bytes + 16);
            }
        } else {
            if (current > 0) {
                vec_sub_ba(&segment, &points[current + 1], &points[current]);
            } else {
                vec_sub_ba(&segment, &points[current + 1], moby_bytes + 16);
            }
        }
        if (walker->flags & 0x400) {
            vec_set_length(&segment.x, &segment.x, 1.0f);
            pass_mark = vec3_dot(&segment, &points[walker->current + 1]) - walker->radius;
            end_distance = vec_distance(moby_bytes + 16, &points[walker->destination + 1]);
        } else {
            segment.z = 0.0f;
            vec_set_length(&segment.x, &segment.x, 1.0f);
            previous = &points[walker->current];
            pass_mark = (segment.x * previous[1].x + segment.y * previous[1].y) - walker->radius;
            end_distance = vec_distance_xy(moby_bytes + 16, &points[walker->destination + 1]);
        }
        lookahead = walker->radius * 10.0f + 1.0f;
        if (end_distance < lookahead) {
            lookahead = end_distance;
        }
        vec_sub_ba(&aim_point, &points[walker->current + 1], moby_bytes + 16);
        if ((walker->flags & 0x400) == 0) {
            aim_point.z = 0.0f;
        }
        vec_set_length(&aim_point.x, &aim_point.x, lookahead);
        vec_add_ab(&aim_point, &aim_point, moby_bytes + 16);
        walker_step_facing_point(moby_bytes, &aim_point);
        if (walker->flags & 0x400) {
            progress = vec3_dot(&segment, moby_bytes + 16);
        } else {
            progress = segment.x * ((V4 *)(moby_bytes + 16))->x + segment.y * ((V4 *)(moby_bytes + 16))->y;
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
extern MobyWalker *moby_get_walker(WalkerMoby *);
/* Gives the moby's walker a path, the point to start from and the point to end at (-1 for the
   last). Returns 0 without a walker. */
s32 walker_set_path(void *moby, u16 *path, s32 end_point, s32 start_point) {
    u8 *walker;

    walker = ((u8 * (*)(void *))moby_get_walker)(moby);
    if (walker == 0) {
        return 0;
    }
    *(u16 **)(walker + 196) = path;
    *(s32 *)(walker + 156) &= ~4;
    if (end_point == -1) {
        *(s16 *)(walker + 202) = *path - 1;
    } else {
        *(s16 *)(walker + 202) = end_point;
    }
    *(s16 *)(walker + 200) = start_point;
    return 1;
}
/* localdecomp:end func_L01_0045C150 */
