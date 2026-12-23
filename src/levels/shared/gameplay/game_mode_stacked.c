#include "common.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } M_4574A0;
typedef struct {
    u8 pad[0xDC];
    f32 weave_angle;
    s16 weave_timer;
    s16 weave_time_min;
    s16 weave_time_max;
} S_4574A0;
typedef struct { u8 pad[16]; u8 sub[248 - 16]; f32 f; } S457;
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_0045A6F0 */
extern s32 D_L01_001D7DC8;
extern s32 D_L01_001E0220[];

/* Returns the game mode on top of the mode stack, or -2 when the stack is empty. */
s32 func_L01_0045A6F0(void) {
    s32 depth = D_L01_001D7DC8;
    if (depth != 0) {
        return D_L01_001E0220[depth - 1];
    }
    return -2;
}
/* localdecomp:end func_L01_0045A6F0 */

/* localdecomp:start func_L01_0045A720 */
__asm__(".extern D_L01_001D668C, 16");
__asm__(".extern D_L01_001D6690, 16");
__asm__(".extern D_L01_001D6694, 16");
extern s32 D_L01_001D668C;
extern s32 D_L01_001D6690;
extern s32 D_L01_001D6694;
extern s32 D_L01_001D7DCC;
extern s32 D_L01_001D7DC8;

/* from rac4-decomp's func_L00_005F53A0 */
/* Makes mode the current game mode at once: no change pending and an empty mode stack. */
void func_L01_0045A720(s32 mode) {
    D_L01_001D6694 = mode;
    D_L01_001D6690 = -2;
    D_L01_001D668C = mode;
    D_L01_001D7DC8 = 0;
    D_L01_001D7DCC = 0;
}
/* localdecomp:end func_L01_0045A720 */

/* localdecomp:start func_L01_0045A748 */
extern f32 func_0038D160(f32, f32);
extern s32 func_L01_0045A898(f32 *, f32 *, f32);
/* Runs walker_step for moby towards point, asking it to face the point. */
void func_L01_0045A748(f32 *moby, f32 *point) {
    func_L01_0045A898(moby, point, func_0038D160(point[0] - moby[4], point[1] - moby[5]));
}
/* localdecomp:end func_L01_0045A748 */

LINKER_REMNANT("asm/levels", func_L01_0045A7A0);

/* localdecomp:start func_L01_0045A7A8 */
extern s32 func_L01_0045A898(f32 *, f32 *, f32);
extern S_4574A0 *func_L01_0045B958(M_4574A0 *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_0038CB00(s16 *);
extern s32 func_00382498(s32, s32);
/* Like walker_step_facing_point, but the yaw is offset by the given angle and by the walker's
   weave angle, which flips sign whenever its random timer runs out. Returns 8 for a moby without
   a walker. */
s32 func_L01_0045A7A8(M_4574A0 *moby, f32 *goal, f32 yaw) {
    S_4574A0 *walker = func_L01_0045B958(moby);
    if (walker == 0) {
        return 8;
    }
    yaw = func_0038DAB8(func_0038D160(goal[0] - moby->x, goal[1] - moby->y), yaw);
    if (walker->weave_angle != 0.0f) {
        yaw = func_0038DAB8(yaw, walker->weave_angle);
        if (func_0038CB00(&walker->weave_timer) != 0) {
            walker->weave_angle = -walker->weave_angle;
            walker->weave_timer = func_00382498(walker->weave_time_min, walker->weave_time_max);
        }
    }
    return ((s32 (*)(M_4574A0 *, f32 *, f32))func_L01_0045A898)(moby, goal, yaw);
}
/* localdecomp:end func_L01_0045A7A8 */

LINKER_REMNANT("asm/levels", func_L01_0045A890);
