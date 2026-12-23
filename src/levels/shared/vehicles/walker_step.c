#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"

/* localdecomp:start func_L01_0045A898 */
#include "vu0.h"
extern s32 frame_counter;
extern u8 *moby_get_walker(u8 *);
extern void func_L01_0045B908(u8 *, u8 *);
extern void walker_probe_ground(u8 *, u8 *, f32);
extern void walker_save_position(u8 *, u8 *);
extern void walker_move_to(u8 *, u8 *, u8 *, void *, void *, f32);
extern void walker_apply_velocity(u8 *, u8 *);
extern void walker_check_ground(u8 *, u8 *, u8 *);
extern void walker_lean_into_turn(u8 *, u8 *, f32);
extern void walker_timer_stop(void);

/* Moves a walking moby one frame towards goal, turning to yaw: steering, collision, ground
   checks and animation. Runs once per game frame and returns the walker's status flags, or 8 for
   a moby without a walker. */
s32 walker_step(f32 *moby, f32 *goal, f32 yaw) {
    u8 *moby_bytes = (u8 *)moby;
    u8 *goal_bytes = (u8 *)goal;
    u8 *walker;
    f32 v1[4] __attribute__((aligned(16)));
    f32 v2[4] __attribute__((aligned(16)));
    f32 zero;

    walker = moby_get_walker(moby_bytes);
    if (walker == 0) {
        return 8;
    }
    if (frame_counter != *(s32 *)(walker + 0xBC)) {
        *(s32 *)(walker + 0x98) = *(s32 *)(walker + 0x94);
        *(s32 *)(walker + 0x94) = 0;
        if (!(*(s32 *)(walker + 0x38) & 0x100)) {
            func_L01_0045B908(moby_bytes, walker);
        }
        if (frame_counter - *(s32 *)(walker + 0xBC) >= 2 || *(s32 *)(walker + 0xBC) == 0) {
            zero = 0.0f;
            walker_probe_ground(moby_bytes, walker, zero);
            *(s32 *)(walker + 0x9C) &= ~2;
            *(u8 *)(walker + 0xEA) = 0xFF;
            *(f32 *)(walker + 0xB4) = zero;
            qzero(walker + 0xA0);
            *(s32 *)(walker + 0x80) = 0;
        }
        *(s32 *)(walker + 0xBC) = frame_counter;
        walker_save_position(moby_bytes, walker);
        walker_move_to(moby_bytes, walker, goal_bytes, v1, v2, yaw);
        walker_apply_velocity(moby_bytes, walker);
        walker_check_ground(moby_bytes, walker, goal_bytes);
        walker_lean_into_turn(moby_bytes, walker, yaw);
        walker_timer_stop();
    }
    return *(s32 *)(walker + 0x94);
}
/* localdecomp:end func_L01_0045A898 */
