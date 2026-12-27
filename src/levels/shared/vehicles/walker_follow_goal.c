#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"

typedef struct Moby Moby;

/* localdecomp:start func_L40_003F1E48 */
extern s32 frame_counter;
extern struct WalkerRecord *moby_get_walker(struct Moby *);
extern f32 vec_distance_xy(void *, void *);
extern void walker_probe_ground(struct Moby *, struct WalkerRecord *, f32);
extern void walker_move_and_collide(struct Moby *, struct WalkerRecord *, vu0_v4 *, vu0_v4 *);
extern void walker_check_ground(struct Moby *, struct WalkerRecord *, void *);
extern void walker_lean_into_turn(struct Moby *, struct WalkerRecord *, f32);
extern void walker_timer_stop(void);

/*
 * One walk step towards a goal: returns 0 when within the walker's arrival distance, 8 for a moby
 * without a walker; else, once a frame, runs the walker (`walker_move_and_collide`, steering,
 * speed, collision) and returns its state.
 * @param moby the walking moby
 * @param goal point to walk to
 * @param speed speed factor.
 */
s32 walker_follow_goal(struct Moby *moby, void *goal, f32 speed) {
    struct WalkerRecord *walker;
    vu0_v4 pos;
    vu0_v4 out;
    s32 flags;
    s32 t;
    s32 g;

    walker = moby_get_walker(moby);
    if (vec_distance_xy(&moby->position, goal) < walker->stop_distance) {
        return 0;
    }
    if (walker == 0) {
        return 8;
    }
    g = frame_counter;
    if (g != walker->last_frame) {
        flags = walker->flags;
        walker->flags = flags | 4;
        *(s32 *)&walker->velocity.z = 0;
        walker->last_status = walker->status;
        walker->status = 0;
        pos = *(vu0_v4 *)&moby->position;
        t = walker->last_frame;
        if (g - t >= 2 || t == 0) {
            walker_probe_ground(moby, walker, 0.0f);
            walker->turn_speed = 0.0f;
            walker->unk_EA = 0xFF;
            walker->state &= ~2;
            walker->blocked_frames = 0;
        }
        walker->last_frame = frame_counter;
        walker_move_and_collide(moby, walker, &pos, &out);
        walker_check_ground(moby, walker, goal);
        walker_lean_into_turn(moby, walker, speed);
        walker_timer_stop();
        walker->flags = flags;
    }
    return walker->status;
}
/* localdecomp:end func_L40_003F1E48 */
