#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void (*camera_view_callbacks[2])(s32);

/* declarations of 382780.c's earlier functions (tools/port_from_us.py) */
void copy_qwords(void *, void *, s32);

/* localdecomp:start func_00382F00 */
extern s32 camera_callback_counts[2];
/* Calls every callback queued for camera view a0, passing the view index, then empties the
   queue. Each view has 16 slots. */
void run_camera_callbacks(s32 view_index) {
    s32 i;
    s32 *counts = camera_callback_counts;
    for (i = 0; i < counts[view_index]; i++) camera_view_callbacks[view_index * 16 + i](view_index);
    camera_callback_counts[view_index] = 0;
}
/* localdecomp:end func_00382F00 */

/* localdecomp:start func_00382FA8 */
#include "vu0.h"
/* One step of a damped spring from value toward target: updates the velocity, limits it to
   max_speed (when nonzero) and to the remaining distance, and returns the new value. */
f32 camera_spring(f32 *velocity, f32 value, f32 target, f32 accel, f32 damping, f32 max_speed) {
    f32 clamped_velocity;
    f32 distance;
    f32 old_velocity;
    f32 new_velocity;
    f32 distance_limit;
    f32 speed_limit;

    speed_limit = max_speed;
    distance = target - value;
    old_velocity = *velocity;
    new_velocity = old_velocity + ((accel * distance) - (damping * old_velocity));
    *velocity = new_velocity;
    if ((speed_limit != 0.0f) && ((speed_limit < new_velocity) || (speed_limit = -speed_limit, (new_velocity < speed_limit)))) {
        *velocity = speed_limit;
    }
    clamped_velocity = *velocity;
    distance_limit = fabs_asm(distance);
    if ((distance_limit < clamped_velocity) || (distance_limit = -distance_limit, (clamped_velocity < distance_limit))) {
        *velocity = distance_limit;
    }
    return value + *velocity;
}
/* localdecomp:end func_00382FA8 */
