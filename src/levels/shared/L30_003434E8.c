#include "common.h"

/* localdecomp:start func_L30_003434E8 */
extern f32 func_0038CF00(void *, void *);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern void func_L30_00343798(u8 *, f32);

/* Eases the platform along its track: turns its current point into a fraction between the start
   and end points, moves that towards 1 or 0 according to the pvars flag at +0x194, clamps it and
   applies it. */
void func_L30_003434E8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 fraction;
    f32 goal;
    s32 to_end;
    f32 a;

    a = func_0038CF00(pvars + 0x130, pvars + 0x140);
    a = a / func_0038CF00(pvars + 0x140, pvars + 0x150);
    to_end = *(s32 *)(pvars + 0x194);
    fraction = a;
    goal = 0.0f;
    if (to_end) {
        goal = 1.0f;
    }
    func_003C41A0(&fraction, pvars + 0x164, goal, *(f32 *)(pvars + 0x170), *(f32 *)(pvars + 0x174), *(f32 *)(pvars + 0x178));
    if (fraction > 1.0f) {
        fraction = 1.0f;
    } else if (fraction < 0.0f) {
        fraction = 0.0f;
    }
    func_L30_00343798(moby, fraction);
}
/* localdecomp:end func_L30_003434E8 */

/* localdecomp:start func_L30_003435C0 */
extern u8 D_001A4C60[];

extern f32 func_0038CF00(void *, void *);
extern void func_L30_003434E8(u8 *);

/* Moves the platform towards whichever end of its track is nearer the hero. When the pvars byte
   at +0x1B7 is set, the stored direction flag is restored afterwards. */
void func_L30_003435C0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    int saved;
    f32 start_dist;
    if (pvars[439]) {
        saved = *(int *)(pvars + 404);
    }
    start_dist = func_0038CF00(D_001A4C60, pvars + 320);
    *(int *)(pvars + 404) = func_0038CF00(D_001A4C60, pvars + 336) < start_dist;
    func_L30_003434E8(moby);
    if (pvars[439]) {
        *(int *)(pvars + 404) = saved;
    }
}
/* localdecomp:end func_L30_003435C0 */
