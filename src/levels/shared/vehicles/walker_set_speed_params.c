#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/shared_vehicles_records.h"


/* localdecomp:start func_L13_003AF048 */
extern f32 lensq_cc2e8(u8 *);
extern void vec_set_length(void *, void *, f32);

/* Sets the walker's top speed and its acceleration and braking, and cuts the current velocity
   down to the new top speed. */
void walker_set_speed_params(struct WalkerSetSpeedRecord *walker, f32 max_speed, f32 acceleration, f32 deceleration) {
    u8 *velocity = (u8 *)walker + 0xA0;
    f32 speed_squared;

    walker->acceleration = acceleration;
    walker->deceleration = deceleration;
    walker->max_speed = max_speed;
    speed_squared = lensq_cc2e8(velocity);
    if (max_speed * max_speed < speed_squared) {
        vec_set_length(velocity, velocity, max_speed);
    }
}
/* localdecomp:end func_L13_003AF048 */

/* localdecomp:start func_L13_003AF0B0 */
/* Sets the walker's turn acceleration, turn braking and top turn rate, and limits the current
   turn rate to the new top. */
void walker_set_turn_params(struct WalkerSetTurnRecord *walker, f32 max_turn, f32 turn_accel, f32 turn_decel) {
    f32 turn_speed;
    f32 limit;

    limit = max_turn;
    turn_speed = walker->turn_speed;
    walker->turn_accel = turn_accel;
    walker->turn_decel = turn_decel;
    walker->limit = limit;
    if ((limit < turn_speed) || (limit = -limit, (turn_speed < limit))) {
        walker->turn_speed = limit;
    }
}
/* localdecomp:end func_L13_003AF0B0 */
