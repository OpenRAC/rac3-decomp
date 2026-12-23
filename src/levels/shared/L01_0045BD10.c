#include "common.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } M_4574A0;
typedef struct {
    u8 pad[0xDC];
    f32 fDC;
    s16 hE0;
    s16 hE2;
    s16 hE4;
} S_4574A0;
typedef struct { u8 pad[16]; u8 sub[248 - 16]; f32 f; } S457;
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_0045BD10 */
extern void func_L01_00448890(char *a0, char *a1, int a2, float f12, float f13,
                          float f14, float f15);

/* from rac2-decomp's func_L01_00322288, renamed */
/* Turns the moby's yaw towards yaw at its walker's turn rate and limits. Returns 0 without a
   walker. */
int func_L01_0045BD10(int moby, float yaw) {
    char *walker = func_L01_0045B958(moby);
    if (walker == 0)
        return 0;
    func_L01_00448890((char *)moby + 0xF8, walker + 0xB4, 0, yaw, *(float *)(walker + 0x14),
                  *(float *)(walker + 0x18), *(float *)(walker + 0x1C));
    return 1;
}
/* localdecomp:end func_L01_0045BD10 */

LINKER_REMNANT("asm/levels", func_L01_0045BD70);

/* localdecomp:start func_L01_0045BD78 */
extern S_4574A0 *func_L01_0045B958(M_4574A0 *);
/* Sets the walker's acceleration (also used for braking), top speed, turn acceleration (also
   used for turn braking) and top turn rate. */
void func_L01_0045BD78(u8 *moby, f32 acceleration, f32 max_speed, f32 turn_acceleration, f32 max_turn)
{
    u8 *walker = ((u8 * (*)(u8 *moby))func_L01_0045B958)(moby);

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
extern s32 D_L01_0021F6C0[];
extern s32 func_L01_0045BE38_0045BDE8(void *a0, s32 a1);
/* Runs walker_follow_path on the path with this index. Returns 0 for index -1 or an empty entry. */
s32 func_L01_0045BDE8(void *moby, s32 index) {
    s32 path;
    if (index == -1) return 0;
    path = D_L01_0021F6C0[index];
    if (path == 0) return 0;
    return func_L01_0045BE38_0045BDE8(moby, path);
}
/* localdecomp:end func_L01_0045BDE8 */

/* localdecomp:start func_L01_0045BE38 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } V4;
typedef struct { s32 n; s32 pad[3]; V4 p[1]; } PathT;
typedef struct { u8 pad[0x34]; f32 radius; u32 flags; u8 pad2[0x9C - 0x3C]; s32 state_flags; u8 pad3[0xC4 - 0xA0]; PathT *path; s16 current; s16 destination; f32 goal_distance; } NavT;
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(f32 *, f32 *, f32);
extern s32 func_L01_0045A748(void *, void *);
extern void func_L01_0045C150_0045BE38(void *, void *, s32, s32);
/* Steps a walker along a path, steering at a point a little way ahead and advancing to the next
   point once past the current one. Returns 1 when it has arrived at the end point. */
s32 func_L01_0045BE38(void *moby, s32 path_address) {
    u8 *moby_bytes = (u8 *)moby;
    V4 *points = (V4 *)path_address;
    V4 aim_point __attribute__((aligned(16)));
    V4 segment __attribute__((aligned(16)));
    V4 *previous;
    f32 lookahead, end_distance, pass_mark, progress;
    s32 current, destination;
    NavT *walker = (NavT *)func_L01_0045B958((M_4574A0 *)moby_bytes);
    if (walker == 0) {
        return 0;
    }
    if (points != walker->path || (walker->state_flags & 4) != 0) {
        func_L01_0045C150_0045BE38(moby_bytes, points, -1, 0);
    }
    current = walker->current;
    destination = walker->destination;
    if (current == destination) {
        func_L01_0045A748(moby_bytes, &points[current + 1]);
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
            func_0038CF68(&segment.x, &segment.x, 1.0f);
            pass_mark = func_0038CE68(&segment, &points[walker->current + 1]) - walker->radius;
            end_distance = func_0038CF00(moby_bytes + 16, &points[walker->destination + 1]);
        } else {
            segment.z = 0.0f;
            func_0038CF68(&segment.x, &segment.x, 1.0f);
            previous = &points[walker->current];
            pass_mark = (segment.x * previous[1].x + segment.y * previous[1].y) - walker->radius;
            end_distance = func_0038CF38(moby_bytes + 16, &points[walker->destination + 1]);
        }
        lookahead = walker->radius * 10.0f + 1.0f;
        if (end_distance < lookahead) {
            lookahead = end_distance;
        }
        vec_sub_ba(&aim_point, &points[walker->current + 1], moby_bytes + 16);
        if ((walker->flags & 0x400) == 0) {
            aim_point.z = 0.0f;
        }
        func_0038CF68(&aim_point.x, &aim_point.x, lookahead);
        vec_add_ab(&aim_point, &aim_point, moby_bytes + 16);
        func_L01_0045A748(moby_bytes, &aim_point);
        if (walker->flags & 0x400) {
            progress = func_0038CE68(&segment, moby_bytes + 16);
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
extern S_4574A0 *func_L01_0045B958(M_4574A0 *);
/* Gives the moby's walker a path, the point to start from and the point to end at (-1 for the
   last). Returns 0 without a walker. */
s32 func_L01_0045C150(void *moby, u16 *path, s32 end_point, s32 start_point) {
    u8 *walker;

    walker = ((u8 * (*)(void *))func_L01_0045B958)(moby);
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
