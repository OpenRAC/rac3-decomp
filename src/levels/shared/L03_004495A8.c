#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L03_004495A8 */
extern int D_L03_0021D8C0[];
extern void func_L03_004495E8(int, int);

/* Makes the moby's walker follow spline a1; does nothing for -1 or a missing spline. */
void func_L03_004495A8(int moby, int spline_index) {
    int spline;
    if (spline_index != -1) {
        spline = D_L03_0021D8C0[spline_index];
        if (spline != 0)
            func_L03_004495E8(moby, spline);
    }
}
/* localdecomp:end func_L03_004495A8 */

/* localdecomp:start func_L03_004495E8 */
typedef struct { s32 count; s32 pad[3]; vu0_v4 pts[1]; } P_004495E8;
typedef struct { u8 pad[0x34]; f32 f34; s32 w38; u8 pad3C[0xC4 - 0x3C]; P_004495E8 *wC4; s16 hC8; s16 hCA; } S_004495E8;
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CE68(void *, void *);
extern void *func_L01_0045B958(void *);
extern s32 func_L01_0045A748(void *, void *);
extern void func_L03_00449838(s32, s32, s16, s16);
/* Steers the moby's walker towards the current point of a spline (ignoring height unless walker
   flag 0x400 is set) and moves on to the next point, wrapping round, once the moby has passed
   it. */
void func_L03_004495E8(int moby_addr, int spline_addr) {
    u8 *moby = (u8 *)moby_addr;
    P_004495E8 *spline = (P_004495E8 *)spline_addr;
    S_004495E8 *walker;
    f32 goal[4];
    f32 segment[4];
    f32 from_previous[4];
    s16 previous;
    f32 pass_distance;
    f32 lookahead;
    walker = func_L01_0045B958(moby);
    if (walker == 0) {
        return;
    }
    if (spline != walker->wC4) {
        func_L03_00449838(moby_addr, spline_addr, 1, -1);
    }
    lookahead = walker->f34 * 10.0f + 1.0f;
    vec_sub_ba(goal, &spline->pts[walker->hC8], moby + 0x10);
    if (!(walker->w38 & 0x400)) {
        goal[2] = 0.0f;
    }
    func_0038CF68(goal, goal, lookahead);
    vec_add_ab(goal, goal, moby + 0x10);
    func_L01_0045A748(moby, goal);
    previous = walker->hC8 - walker->hCA;
    if (previous < 0) {
        previous += spline->count;
    } else if (previous >= spline->count) {
        previous -= spline->count;
    }
    vec_sub_ba(segment, &spline->pts[walker->hC8], &spline->pts[previous]);
    if (!(walker->w38 & 0x400)) {
        segment[2] = 0.0f;
    }
    pass_distance = func_0038CEA8(segment) - walker->f34;
    func_0038CF68(segment, segment, 1.0f);
    vec_sub_ab(from_previous, moby + 0x10, &spline->pts[previous]);
    if (pass_distance < func_0038CE68(from_previous, segment)) {
        walker->hC8 += walker->hCA;
        if (walker->hC8 < 0) {
            walker->hC8 += spline->count;
        } else if (walker->hC8 >= spline->count) {
            walker->hC8 -= spline->count;
        }
    }
}
/* localdecomp:end func_L03_004495E8 */

/* localdecomp:start func_L03_004497E8 */
extern s32 D_L03_0021D8C0[];
extern void func_L03_00449838(s32 a0, s32 a1, s16 a2, s16 a3);
/* Attaches the moby's walker to spline a1 with a step direction and start point; does nothing
   for -1 or a missing spline. */
void func_L03_004497E8(s32 moby, s32 spline_index, s16 direction, s16 point) {
    if (spline_index != -1) {
        s32 spline = D_L03_0021D8C0[spline_index];
        if (spline) {
            func_L03_00449838(moby, spline, direction, point);
        }
    }
}
/* localdecomp:end func_L03_004497E8 */

/* localdecomp:start func_L03_00449838 */
extern void *func_L01_0045B958(void *);
extern s32 func_L03_004640A8(void *, void *, f32);
typedef struct { u8 pad[0x9C]; s32 w9C; u8 padA0[0x24]; s32 wC4; s16 hC8; s16 hCA; } S_449838;

/* Attaches the moby's walker to a spline with a step direction (hCA) and a current point; a
   point of -1 picks the one nearest the moby. */
void func_L03_00449838(s32 moby, s32 spline, s16 direction, s16 point) {
    S_449838 *walker = func_L01_0045B958((void *)moby);
    walker->w9C |= 4;
    walker->wC4 = spline;
    walker->hCA = direction;
    if (point == -1) {
        walker->hC8 = func_L03_004640A8((u8 *)moby + 0x10, (void *)spline, 0.0f);
    } else {
        walker->hC8 = point;
    }
}
/* localdecomp:end func_L03_00449838 */
