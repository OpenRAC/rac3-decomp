#include "common.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L01_0045A898 */
#include "vu0.h"
extern s32 frame_counter;
extern struct WalkerRecord *moby_get_walker(u8 *);
extern void check_moby_ground_mover(u8 *, struct WalkerRecord *);
extern void walker_probe_ground(u8 *, struct WalkerRecord *, f32);
extern void walker_save_position(u8 *, struct WalkerRecord *);
extern void walker_move_to(u8 *, struct WalkerRecord *, u8 *, void *, void *, f32);
extern void walker_apply_velocity(u8 *, struct WalkerRecord *);
extern void walker_check_ground(u8 *, struct WalkerRecord *, u8 *);
extern void walker_lean_into_turn(u8 *, struct WalkerRecord *, f32);
extern void walker_timer_stop(void);

/* Moves a walking moby one frame towards goal, turning to yaw: steering, collision, ground
   checks and animation. Runs once per game frame and returns the walker's status flags, or 8 for
   a moby without a walker. */
s32 walker_step(struct Moby *moby, f32 *goal, f32 yaw) {
    u8 *moby_bytes = (u8 *)moby;
    u8 *goal_bytes = (u8 *)goal;
    struct WalkerRecord *walker;
    f32 v1[4] __attribute__((aligned(16)));
    f32 v2[4] __attribute__((aligned(16)));
    f32 zero;

    walker = moby_get_walker(moby_bytes);
    if (walker == 0) {
        return 8;
    }
    if (frame_counter != walker->last_frame) {
        walker->last_status = walker->status;
        walker->status = 0;
        if (!(walker->flags & 0x100)) {
            check_moby_ground_mover(moby_bytes, walker);
        }
        if (frame_counter - walker->last_frame >= 2 || walker->last_frame == 0) {
            zero = 0.0f;
            walker_probe_ground(moby_bytes, walker, zero);
            walker->state &= ~2;
            walker->unk_EA = 0xFF;
            walker->turn_speed = zero;
            qzero(&walker->velocity);
            walker->blocked_frames = 0;
        }
        walker->last_frame = frame_counter;
        walker_save_position(moby_bytes, walker);
        walker_move_to(moby_bytes, walker, goal_bytes, v1, v2, yaw);
        walker_apply_velocity(moby_bytes, walker);
        walker_check_ground(moby_bytes, walker, goal_bytes);
        walker_lean_into_turn(moby_bytes, walker, yaw);
        walker_timer_stop();
    }
    return walker->status;
}
/* localdecomp:end func_L01_0045A898 */
