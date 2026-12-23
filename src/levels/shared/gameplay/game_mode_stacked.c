#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } WalkerMoby;
typedef struct {
    u8 pad[0xDC];
    f32 weave_angle;
    s16 weave_timer;
    s16 weave_time_min;
    s16 weave_time_max;
} MobyWalker;
typedef struct { u8 pad[16]; u8 sub[248 - 16]; f32 f; } S457;
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_0045A6F0 */
extern s32 game_mode_stack_depth_l01;
extern s32 game_mode_stack_l01[];

/* Returns the game mode on top of the mode stack, or -2 when the stack is empty. */
s32 game_mode_stacked(void) {
    s32 depth = game_mode_stack_depth_l01;
    if (depth != 0) {
        return game_mode_stack_l01[depth - 1];
    }
    return -2;
}
/* localdecomp:end func_L01_0045A6F0 */

/* localdecomp:start func_L01_0045A720 */
__asm__(".extern D_L01_001D668C, 16");
__asm__(".extern D_L01_001D6690, 16");
__asm__(".extern D_L01_001D6694, 16");
extern s32 game_mode_previous_l01;
extern s32 game_mode_requested;
extern s32 game_mode_current;
extern s32 game_mode_done_flag_l01;
extern s32 game_mode_stack_depth_l01;

/* from rac4-decomp's func_L00_005F53A0 */
/* Makes mode the current game mode at once: no change pending and an empty mode stack. */
void game_mode_reset(s32 mode) {
    game_mode_current = mode;
    game_mode_requested = -2;
    game_mode_previous_l01 = mode;
    game_mode_stack_depth_l01 = 0;
    game_mode_done_flag_l01 = 0;
}
/* localdecomp:end func_L01_0045A720 */

/* localdecomp:start func_L01_0045A748 */
extern f32 fast_atan2(f32, f32);
extern s32 walker_step(f32 *, f32 *, f32);
/* Runs walker_step for moby towards point, asking it to face the point. */
void walker_step_facing_point(f32 *moby, f32 *point) {
    walker_step(moby, point, fast_atan2(point[0] - moby[4], point[1] - moby[5]));
}
/* localdecomp:end func_L01_0045A748 */

LINKER_REMNANT("asm/levels", func_L01_0045A7A0);

/* localdecomp:start func_L01_0045A7A8 */
extern s32 walker_step(f32 *, f32 *, f32);
extern MobyWalker *moby_get_walker(WalkerMoby *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 timer_tick_short(s16 *);
extern s32 rand_int(s32, s32);
/* Like walker_step_facing_point, but the yaw is offset by the given angle and by the walker's
   weave angle, which flips sign whenever its random timer runs out. Returns 8 for a moby without
   a walker. */
s32 walker_step_weaving(WalkerMoby *moby, f32 *goal, f32 yaw) {
    MobyWalker *walker = moby_get_walker(moby);
    if (walker == 0) {
        return 8;
    }
    yaw = angle_add(fast_atan2(goal[0] - moby->x, goal[1] - moby->y), yaw);
    if (walker->weave_angle != 0.0f) {
        yaw = angle_add(yaw, walker->weave_angle);
        if (timer_tick_short(&walker->weave_timer) != 0) {
            walker->weave_angle = -walker->weave_angle;
            walker->weave_timer = rand_int(walker->weave_time_min, walker->weave_time_max);
        }
    }
    return ((s32 (*)(WalkerMoby *, f32 *, f32))walker_step)(moby, goal, yaw);
}
/* localdecomp:end func_L01_0045A7A8 */

LINKER_REMNANT("asm/levels", func_L01_0045A890);
