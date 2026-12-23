#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/run_camera_callbacks.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 382780.c's earlier functions (tools/port_from_us.py) */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_37E0F0;
typedef int Q_37E0F0 __attribute__((mode(TI)));
extern u8 *level_cuboids;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 func_0013D3E0(void);
extern s32 func_0013D3E0(void);
extern s32 func_13D3E0(void);
extern s32 func_0013D3E0(void);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; u16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } CameraViewFov;
extern CameraViewFov camera_views_00382BF0[];
typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; s16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } E_0037E630;
extern E_0037E630 camera_views_00382CB8[];
extern f32 render_view_fov_tangent[];
extern void camera_angle_spring(f32 *, f32, f32, f32, f32, f32);
extern s32 timer_tick_short(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 cosine_ease(f32, f32, f32);
extern void view_projection_setup();
void copy_qwords(void *, void *, s32);
typedef struct { u8 pad0[0x50]; void *f50; u8 pad54[0x460 - 0x54]; } CameraViewSlot;
extern CameraViewSlot camera_views[];
extern u8 camera_snapshots[];
extern u8 camera_snapshot_pvars[];

/* localdecomp:start func_00382F00 */
extern s32 camera_callback_counts[2];
extern void (*camera_view_callbacks[2])(s32);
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
