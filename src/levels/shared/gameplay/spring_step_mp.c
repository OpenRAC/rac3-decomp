#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00578EA0 */
#include "vu0.h"
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_L39_0024111C, 16");
extern s32 *mp_local_player_count;
extern s32 frame_step_count_mp;

/* One step of a damped spring from current towards target, with *velocity as its state; returns
   the new value. The velocity is limited to max_step (if non-zero) and to the remaining
   distance. In split screen, while the frame-step flag is 1, gain and max_step are doubled. */
f32 spring_step_mp(f32 *velocity, f32 current, f32 target, f32 gain, f32 damping, f32 max_step) {
    /* From here on the second value is the distance still to go. */
    target = target - current;
    if (*mp_local_player_count >= 2) {
        if (frame_step_count_mp == 1) {
            gain = gain * 60.0f / 30.0f;
            if (max_step != 0.0f) {
                max_step = max_step * 60.0f / 30.0f;
            }
        }
    }
    *velocity = *velocity + (gain * target - damping * *velocity);
    if (max_step != 0.0f) {
        if (*velocity > max_step) {
            *velocity = max_step;
        } else if (*velocity < -max_step) {
            *velocity = -max_step;
        }
    }
    target = fabs_asm(target);
    if (*velocity > target) {
        *velocity = target;
    } else if (*velocity < -target) {
        *velocity = -target;
    }
    return current + *velocity;
}
/* localdecomp:end func_L39_00578EA0 */
