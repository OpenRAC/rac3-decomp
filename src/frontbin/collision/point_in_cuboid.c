#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/collision/point_in_cuboid.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void screen_params_init(void);
extern void queue_frame_setup(void);
extern void set_display_registers(void);
/* --- end of declarations from other files --- */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_37E0F0;
typedef int Q_37E0F0 __attribute__((mode(TI)));
extern u8 *front_cuboid_table;
extern void vec_rotate_by_matrix(void *, void *, void *);
/* localdecomp:start func_00382380 */
/* Tests whether a point lies inside cuboid idx by transforming it into the cuboid's local space,
   where the box spans -1 to 1 on each axis. Returns 1 if inside; writes the local position to
   out when out is given. Returns 0 for index -1. */
s32 point_in_cuboid(void *point, s32 cuboid_index, Q_37E0F0 *local_out) {
    V4_37E0F0 offset;
    V4_37E0F0 local;
    u8 *cuboid;
    Q_37E0F0 p, q, t;
    if (cuboid_index == -1) {
        return 0;
    }
    cuboid = front_cuboid_table + cuboid_index * 0x80;
    __asm__("lqc2 %0, %1" : "=j"(p) : "m"(*(V4_37E0F0 *)point));
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(V4_37E0F0 *)(cuboid + 0x30)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(t) : "j"(p), "j"(q));
    __asm__("sqc2 %1, %0" : "=m"(offset) : "j"(t));
    offset.w = 0.0f;
    vec_rotate_by_matrix(&local, &offset, cuboid + 0x40);
    if (local_out != 0) {
        *local_out = *(Q_37E0F0 *)&local;
    }
    if (local.x >= -1.0f && local.x <= 1.0f && local.y >= -1.0f && local.y <= 1.0f && local.z >= -1.0f && local.z <= 1.0f) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_00382380 */

/* localdecomp:start func_00382468 */
extern s32 func_0013D3E0(void);
/* Returns a random integer from 0 to n - 1. */
s32 rand_below(s32 n) {
    return func_0013D3E0() % n;
}
/* localdecomp:end func_00382468 */

/* localdecomp:start func_00382498 */
extern s32 func_0013D3E0(void);
/* Returns a random integer from lo to hi inclusive. */
s32 rand_int(s32 lo, s32 hi) {
    return func_0013D3E0() % (hi - lo + 1) + lo;
}
/* localdecomp:end func_00382498 */

/* localdecomp:start func_003824E0 */
extern s32 func_13D3E0(void);
/* Returns a random float from a to b, using a 15-bit random number. */
f32 rand_range(f32 lo, f32 hi) {
    return lo + (f32)func_13D3E0() * (hi - lo) * (1.0f / 32768.0f);
}
/* localdecomp:end func_003824E0 */

extern s32 func_0013D3E0(void);
/* localdecomp:start func_00382538 */
extern s32 func_0013D3E0(void);
/* Returns a random angle between -pi and pi radians. */
f32 rand_angle(void) {
    return (f32)(func_0013D3E0() - 0x4000) * 3.1415927f * (1.0f / 16384.0f);
}
/* localdecomp:end func_00382538 */

/* localdecomp:start func_00382580 */
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
/* Writes to out a vector with a random direction and a random length from min_length to
   max_length. */
void rand_direction(s32 out, f32 min_length, f32 max_length) {
    f32 yaw = rand_angle();
    f32 pitch = rand_angle();
    dir_from_angles(out, rand_range(min_length, max_length), yaw, pitch);
}
/* localdecomp:end func_00382580 */

/* localdecomp:start func_003825F8 */
extern s32 mode_frame_count;
extern s32 front_pulse_color_counters[2];
extern s32 front_pulse_color_last_frames[2];
__asm__(".extern D_001D9D08, 16");

/* Returns a color that pulses between two colors. The counter for slot idx advances once per
   game frame; mode 0 ramps up and down, mode 1 gives a sharp sine-shaped pulse and other modes
   hold halfway. The period is scaled by 5/6. */
u32 color_pulse_blend(u32 color_a, u32 color_b, s32 period_frames, s32 slot, s32 reset, s32 mode) {
    extern f32 fast_cos(f32);
    extern void colour_lerp(s32, s32, f32);
    s32 *last_frame = &front_pulse_color_last_frames[slot];
    s32 *counter = &front_pulse_color_counters[slot];
    s32 period;
    s32 phase;
    f32 blend;

    if (*last_frame != mode_frame_count) {
        *last_frame = mode_frame_count;
        (*counter)++;
    }
    if (reset) {
        *counter = 0;
    }
    period = (period_frames * 5 + 2) / 6;
    switch (mode) {
    case 0:
        phase = *counter % (period * 2);
        if (phase >= period) {
            blend = 1.0f - (f32)(phase - period) / (f32)period;
        } else {
            blend = (f32)phase / (f32)period;
        }
        break;
    case 1:
        blend = fast_cos((f32)(*counter % period) / (f32)period * 3.1415925f);
        blend = blend * blend;
        blend = blend * blend;
        break;
    default:
        blend = 0.5f;
        break;
    }
    return ((u32 (*)(s32, s32, f32))colour_lerp)(color_b, color_a, blend);
}
/* localdecomp:end func_003825F8 */

extern s32 front_pulse_color_counters_0037E368[2];
extern s32 front_pulse_color_last_frames_0037E368[2];
extern s32 mode_frame_count_0037E368;
extern f32 fast_cos(f32);
extern void colour_lerp(s32, s32, f32);

/* localdecomp:start func_00382760 */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Writes the vector of the given length pointing at the given yaw and pitch (radians), with z
   up. */
void dir_from_angles(void *out, f32 length, f32 yaw, f32 pitch) {
    f32 cos_pitch;

    cos_pitch = fast_cos(pitch);
    (*(f32 *)((u8 *)(out) + 0)) = (f32) (fast_cos(yaw) * length * cos_pitch);
    (*(f32 *)((u8 *)(out) + 4)) = (f32) (fast_sin(yaw) * length * cos_pitch);
    (*(f32 *)((u8 *)(out) + 8)) = (f32) (fast_sin(pitch) * length);
}
/* localdecomp:end func_00382760 */

LINKER_REMNANT("asm/remnants", func_003827F0);

typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; u16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } E_0037E568;
extern E_0037E568 front_camera_views_00382810[];
/* localdecomp:start func_00382810 */
/* Sets a camera view's field of view. Mode 0 snaps to it, modes 1 and 2 blend over a number of
   frames (snapping when that is 0), and mode 3 springs toward it with the given acceleration,
   damping and speed limit. */
void camera_fov_set(s32 view_index, s32 frames, s32 mode, f32 fov, f32 accel, f32 damping, f32 max_speed) {
    E_0037E568 *view = &front_camera_views_00382810[view_index];
    switch (mode) {
    case 0:
        view->f424 = fov;
        view->b439 = 1;
        view->b438 = 0;
        break;
    case 1:
    case 2:
        if (frames == 0) {
            view->f424 = fov;
            view->b438 = 0;
        } else {
            f32 duration = (f32)frames;
            view->b438 = mode;
            view->f440 = view->f428;
            view->h43A = frames;
            view->f43C = 1.0f / duration;
        }
        view->b439 = 1;
        break;
    case 3:
        view->b438 = mode;
        view->f424 = fov;
        view->b439 = 1;
        view->f42C = accel;
        view->f430 = damping;
        view->f434 = max_speed;
        break;
    }
}
/* localdecomp:end func_00382810 */

typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; s16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } E_0037E630;
extern E_0037E630 front_camera_views_003828D8[];
extern f32 render_view_fov_tangent[];
extern s32 timer_tick_short(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 cosine_ease(f32, f32, f32);
extern void view_projection_setup();
/* localdecomp:start func_003828D8 */
#include "vu0.h"
extern void camera_angle_spring(f32 *, f32, f32, f32, f32, f32);
/* Advances a camera view's field of view change by one frame and, while it is changing, updates
   the projection from the tangent of half the angle. */
void update_camera_fov(s32 view_index) {
    E_0037E630 *view = &front_camera_views_003828D8[view_index];
    f32 half_fov; f32 sine; f32 value;
    if (view->b439 == 1) {
        switch (view->b438) {
        case 0:
            view->b439 = 0;
            view->f428 = view->f424;
            break;
        case 3:
            value = ((f32 (*)(f32 *, f32, f32, f32, f32, f32))camera_angle_spring)(&view->f424 - 1, view->f428, view->f424, view->f42C, view->f430, view->f434);
            view->f428 = value;
            { f32 error = value - view->f424, abs_error; abs_error = fabs_asm(error); if (abs_error < 0.0001f) view->b439 = 0; }
            break;
        case 1:
            if (timer_tick_short(&view->h43A) != 0) view->b439 = 0;
            { f32 t = (f32)view->h43A * view->f43C; view->f428 = view->f424 + (view->f440 - view->f424) * t; }
            break;
        case 2:
            if (timer_tick_short(&view->h43A) != 0) view->b439 = 0;
            view->f428 = cosine_ease(view->f424, view->f440, (f32)view->h43A * view->f43C);
            break;
        }
        half_fov = view->f428 * 0.5f;
        sine = fast_sin(half_fov);
        render_view_fov_tangent[0] = sine / fast_cos(half_fov);
        view_projection_setup();
    }
}
/* localdecomp:end func_003828D8 */

LINKER_REMNANT("asm/remnants", func_00382A70);

/* localdecomp:start func_00382A80 */
void copy_qwords(void *, void *, s32);
typedef struct { u8 pad0[0x50]; void *f50; u8 pad54[0x460 - 0x54]; } CameraViewSlot;
extern CameraViewSlot front_camera_views[];
extern u8 front_camera_snapshots[];
extern u8 front_camera_snapshot_pvars[];

/* Saves a copy of view view_index's current camera (0xB0 bytes) and of its 0x280 bytes of pvars
   in per-view buffers, and points the copy at the copied pvars. */
void snapshot_camera(s32 view_index) {
    s32 pvar_offset;
    void *saved_pvars;
    void *saved_camera;

    saved_camera = (view_index * 0xB0) + front_camera_snapshots;
    { CameraViewSlot *view = &front_camera_views[view_index]; copy_qwords(saved_camera, view->f50, 0xB0); }
    pvar_offset = view_index * 0x780;
    saved_pvars = pvar_offset + front_camera_snapshot_pvars;
    copy_qwords(saved_pvars, pvar_offset + (front_camera_snapshot_pvars - 0x500), 0x280);
    (*(void **)((u8 *)(saved_camera) + 0x70)) = saved_pvars;
}
/* localdecomp:end func_00382A80 */
TEXT_PADDING(2);

extern s32 front_camera_callback_counts[2];
extern void (*front_camera_callbacks[2])(s32);
/* localdecomp:start func_00382B20 */
extern s32 front_camera_callback_counts_00382B20[1];
extern void (*front_camera_callbacks_00382B20[1])(s32);
/* Calls every callback queued for the given camera view, passing the view index, then empties
   the queue. Each view has 16 slots. */
void run_camera_callbacks(s32 view_index) {
    s32 i;
    for (i = 0; i < front_camera_callback_counts_00382B20[view_index]; i++) front_camera_callbacks_00382B20[view_index * 16 + i](view_index);
    front_camera_callback_counts_00382B20[view_index] = 0;
}
/* localdecomp:end func_00382B20 */

/* localdecomp:start func_00382BC8 */
/* PAL candidate for `camera_spring` (frontbin, 0x382BC8). Plain C only. */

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
/* localdecomp:end func_00382BC8 */

/* localdecomp:start func_00382C58 */
extern void angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
/* The angle version of the damped spring step in `camera_spring`: the difference and the sum wrap
   around. Updates the velocity, limits it to max_speed (when nonzero) and to the remaining
   difference, and ends by adding it to the angle. */
void camera_angle_spring(f32 *velocity, f32 angle, f32 target, f32 accel, f32 damping, f32 max_speed) {
    f32 difference;
    f32 old_velocity;
    f32 new_velocity;
    f32 clamped_velocity;
    f32 distance_limit;
    f32 speed_limit;

    speed_limit = max_speed;
    difference = angle_sub(target, angle);
    old_velocity = *velocity;
    new_velocity = old_velocity + ((accel * difference) - (damping * old_velocity));
    *velocity = new_velocity;
    if (speed_limit != 0.0f) {
        if (speed_limit < new_velocity) {
            *velocity = speed_limit;
        } else {
            f32 n = -speed_limit;
            if (new_velocity < n) {
                *velocity = n;
            }
        }
    }
    clamped_velocity = *velocity;
    distance_limit = fabs_asm(difference);
    if ((distance_limit < clamped_velocity) || (distance_limit = -distance_limit, (clamped_velocity < distance_limit))) {
        *velocity = distance_limit;
    }
    angle_add(angle, *velocity);
}
/* localdecomp:end func_00382C58 */

LINKER_REMNANT("asm/remnants", func_00382D40);

/* localdecomp:start func_00382D48 */
s32 func_00381D78(void *, s32, s32, s32);           /* extern */
extern void moby_remove(s32 p);
extern u8 D_002224E0[];

/* Keeps a per-view handle in step with the camera's halfword at +0x86: when it is zero and no
   handle exists one is requested, otherwise an existing handle is released. */
void func_00382D48(s32 view_index, void *camera) {
    s32 handle;
    s32 view_offset;
    void *view;

    view_offset = view_index * 0x460;
    view = view_offset + D_002224E0;
    if ((*(s16 *)((u8 *)(camera) + 0x86)) == 0) {
        if ((*(s32 *)((u8 *)(view) + 0xC4)) == 0) {
            (*(s32 *)((u8 *)(view) + 0xC4)) = func_00381D78(view_offset + (D_002224E0 - 0x60), view_index, view_offset, view_index);
        }
    } else {
        handle = (*(s32 *)((u8 *)(view) + 0xC4));
        if (handle != 0) {
            moby_remove(handle);
            (*(s32 *)((u8 *)(view) + 0xC4)) = 0;
        }
    }
}
/* localdecomp:end func_00382D48 */
TEXT_PADDING(2);

/* localdecomp:start func_00382DC8 */
typedef struct { s32 a, b, c, d, e; } CameraClassHandlers;
extern CameraClassHandlers front_camera_class_table[];
/* Calls the entry handler of the camera's type, if it has one. */
void front_camera_class_init(u8 *camera) {
    void (*handler)(u8 *) = (void (*)(u8 *))front_camera_class_table[*(s16 *)(camera + 0x8C)].c;
    if (handler != 0) {
        handler(camera);
    }
}
/* localdecomp:end func_00382DC8 */

typedef int u128_37EB68 __attribute__((mode(TI)));
typedef struct { u8 p0[0x2B8]; f32 f2B8; u8 p2BC[0xC]; f32 f2C8; u8 p2CC[0x58]; s32 f324; u8 p328[0x138]; } E_37EB68;
extern E_37EB68 front_camera_views_00382E10[];
extern u8 *front_camera_def_table;
extern u8 front_camera_outgoing_pvars[];
/* localdecomp:start func_00382E10 */
typedef struct { u8 p0[0x2B8]; f32 f2B8; u8 p2BC[0xC]; f32 f2C8; u8 p2CC[0x58]; s32 f324; u8 p328[0x138]; } E_37EB68_xr00382E10;
extern void snapshot_camera(s32);
extern void front_camera_class_init(u8 *);
extern void camera_switch(u8 *, s32);

/* Makes camera the active camera of its view. How it takes over depends on the outgoing camera's
   request and the new camera's blend setting: a cut, a timed blend, or starting from the old
   camera's orientation and position. A nonzero force_cut forces the cut. */
void camera_switch(u8 *camera, s32 force_cut) {
    s32 view_index = *(s32 *)(camera + 0x94);
    s32 view_slot = view_index;
    u8 *view = (u8 *)front_camera_views + view_index * 0x460;
    u8 *previous = *(u8 **)(view + 0x50);
    s32 transition = *(s16 *)(previous + 0x7E);
    u8 *settings;
    s32 blend_mode;
    s32 pvar_offset;
    f32 blend_speed;
    if (force_cut != 0 || *(s32 *)(view + 0x458) > 0) transition = 4;
    settings = *(u8 **)((u8 *)((*(s16 *)(camera + 0x84) << 5) + (s32)front_camera_def_table) + 0x1C);
    blend_mode = 0;
    if (settings != 0) blend_mode = settings[0x1D];
    if (transition == 4) {
        *(s16 *)(view + 0x2A0) = 0;
        *(s16 *)(camera + 0x8E) = 1;
    } else if (transition == 2 || blend_mode == 1 || blend_mode == 5) {
        if (blend_mode == 1) {
            blend_speed = *(f32 *)(camera + 0x78);
            view[0x2A3] = 0;
            if (0.0f < blend_speed) {
                ((E_37EB68_xr00382E10 *)((u8 *)front_camera_views + view_slot * 0x460))->f2C8 = blend_speed;
                ((E_37EB68_xr00382E10 *)((u8 *)front_camera_views + view_slot * 0x460))->f2B8 = blend_speed;
            } else {
                ((E_37EB68_xr00382E10 *)((u8 *)front_camera_views + view_slot * 0x460))->f2C8 = 0.018f;
                ((E_37EB68_xr00382E10 *)((u8 *)front_camera_views + view_slot * 0x460))->f2B8 = 0.018f;
            }
        } else if (blend_mode == 5) {
            blend_speed = *(f32 *)(camera + 0x78);
            view[0x2A3] = 2;
            if (0.0f < blend_speed) {
                ((E_37EB68_xr00382E10 *)((u8 *)front_camera_views + view_slot * 0x460))->f324 = blend_speed;
            } else {
                ((E_37EB68_xr00382E10 *)((u8 *)front_camera_views + view_slot * 0x460))->f324 = 0x28;
            }
        }
        if (*(s16 *)(view + 0x2A0) == 0) {
            *(s16 *)(view + 0x2A0) = 1;
        } else {
            *(s16 *)(view + 0x2A0) = 2;
        }
    } else if (*(s16 *)(previous + 0x7E) == 3 || *(s16 *)(previous + 0x7E) == 5 || blend_mode == 3 || blend_mode == 6) {
        *(u128_37EB68 *)(camera + 0x30) = *(u128_37EB68 *)(previous + 0x30);
        *(u128_37EB68 *)(camera + 0x00) = *(u128_37EB68 *)(previous + 0x00);
        *(u128_37EB68 *)(camera + 0x10) = *(u128_37EB68 *)(previous + 0x10);
        *(u128_37EB68 *)(camera + 0x20) = *(u128_37EB68 *)(previous + 0x20);
        camera[0x7D] = 2;
        if (*(s16 *)(previous + 0x7E) == 5 || blend_mode == 6) {
            blend_speed = *(f32 *)(camera + 0x78);
            view[0x2A3] = 0;
            if (0.0f < blend_speed) {
                ((E_37EB68_xr00382E10 *)((u8 *)front_camera_views + view_slot * 0x460))->f2C8 = blend_speed;
                ((E_37EB68_xr00382E10 *)((u8 *)front_camera_views + view_slot * 0x460))->f2B8 = blend_speed;
            } else {
                ((E_37EB68_xr00382E10 *)((u8 *)front_camera_views + view_slot * 0x460))->f2C8 = 0.018f;
                ((E_37EB68_xr00382E10 *)((u8 *)front_camera_views + view_slot * 0x460))->f2B8 = 0.018f;
            }
        }
    } else {
        *(s16 *)(camera + 0x8E) = 1;
    }
    pvar_offset = view_slot * 0x780;
    *(s16 *)(previous + 0x7E) = 0;
    previous[0x7D] = 0;
    *(s16 *)(previous + 0x8E) = 0;
    *(u8 **)(view + 0x54) = previous;
    copy_qwords(front_camera_outgoing_pvars + pvar_offset, front_camera_outgoing_pvars - 0x280 + pvar_offset, 0x280);
    *(u8 **)(*(u8 **)(view + 0x54) + 0x70) = front_camera_outgoing_pvars + pvar_offset;
    *(u8 **)(view + 0x50) = camera;
    *(u8 **)(camera + 0x70) = front_camera_outgoing_pvars - 0x280 + pvar_offset;
    /* From here on the variable refers to the new camera. */
    previous = camera;
    *(s32 *)(view + 0x454) = 0;
    front_camera_class_init(previous);
    snapshot_camera(view_index);
    *(u128_37EB68 *)view = *(u128_37EB68 *)(previous + 0x30);
    {
        f32 *src = (f32 *)(previous + 0x30);
        f32 *dst = (f32 *)(previous + 0x64);
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
    }
}
/* localdecomp:end func_00382E10 */

typedef struct { u8 p0[0xC]; s32 fC; u8 p10[0x24 - 0x10]; s32 f24; } T_37EE80;
typedef struct { u8 p0[0x1C]; T_37EE80 *f1C; } R_37EE80;
typedef struct { u8 p0[0x5D0]; s32 f5D0; u8 p5D4[0x5E0 - 0x5D4]; s32 f5E0; u8 p5E4[0x690 - 0x5E4]; s32 f690; u8 p694[0x6A0 - 0x694]; s32 f6A0; u8 p6A4[0x25CC - 0x6A4]; s32 f25CC; } A_37EE80;
typedef struct { u8 p0[0x24C]; s32 f24C; u8 p250[0x460 - 0x250]; } E_37EE80;
extern u8 *front_camera_def_table_00383128;
typedef struct { u8 p0[0x10]; s32 f10; u8 p14[0xC]; } G2_37EE80;
extern G2_37EE80 *D_001D9E50;
extern A_37EE80 hero_00383128;
extern E_37EE80 front_camera_views_00383128[];
extern u8 front_view_basis[];
extern s32 point_in_cuboid_00383128(void *, s32, s32);
/* localdecomp:start func_00383128 */
/* Decides whether a camera may take over a view from the current one, using its type's own check
   and then its activation rule (priority at +0x7C, a trigger cuboid, or hero state). Returns 1
   if it may. */
s32 camera_mode_eligible(s32 view_index, u8 *camera, u8 *current) {
    u8 *rule = camera + 0x74;
    s32 (*type_check)(u8 *, u8 *);
    s32 verdict;
    if (camera[0x7C] == 0) return 0;
    type_check = (s32 (*)(u8 *, u8 *))front_camera_class_table[*(s16 *)(camera + 0x8C)].b;
    if (type_check != 0) {
        verdict = type_check(camera, current);
        if (verdict == -1) return 0;
        if (verdict == 1) return 1;
    }
    switch (*(s32 *)rule) {
    case 1:
    case 2:
        if (rule[9] == 0) break;
    case 0:
        if (current == 0) return 1;
        if (*(s16 *)(current + 0x7E) != 0) return 1;
        if (rule[8] > current[0x7C]) return 1;
        break;
    case 4: {
        T_37EE80 *e = ((R_37EE80 *)(front_camera_def_table_00383128 + *(s16 *)(camera + 0x84) * 32))->f1C;
        if (current != 0 && *(s16 *)(current + 0x7E) == 0 && !(rule[8] > current[0x7C])) break;
        { u8 *p = front_view_basis + view_index * 0x460; if (point_in_cuboid_00383128(p + 0x40, e->fC, 0) != 0) return 1; }
        break;
    }
    case 7: {
        s32 kind = *(s16 *)(camera + 0x86);
        T_37EE80 *e;
        s32 a5, a7, k;
        if (kind != ((E_37EE80 *)(view_index * 0x460 + (s32)front_camera_views_00383128))->f24C) break;

        if (*(s16 *)(current + 0x7E) == 0 && !(rule[8] > current[0x7C])) break;
        if (kind != 3) return 1;
        e = ((R_37EE80 *)((s32)front_camera_def_table_00383128 + (*(s16 *)(camera + 0x84) << 5)))->f1C;
        if (hero_00383128.f25CC == 0x1A) {
            a5 = hero_00383128.f690;
            a7 = hero_00383128.f6A0;
        } else {
            a5 = hero_00383128.f5D0;
            a7 = hero_00383128.f5E0;
        }
        k = e->f24;
        if (k < 0) return 1;
        if (a5 != D_001D9E50[k].f10) break;
        if (a7 == 0) return 1;
        break;
    }
    }
    return 0;
}
/* localdecomp:end func_00383128 */

/* localdecomp:start func_00383338 */
extern CameraClassHandlers front_camera_class_table[];
/* Calls the camera type's first per-frame handler, if it has one. */
void front_camera_class_pre_update(u8 *camera) {
    void (*handler)(u8 *) = (void (*)(u8 *))front_camera_class_table[*(s16 *)(camera + 0x8C)].e;
    if (handler != 0) {
        handler(camera);
    }
}
/* localdecomp:end func_00383338 */

extern u8 D_00222A10_00383380[];
extern u8 D_001D9B10_00383380[8];
extern s32 camera_mode_eligible(s32, u8 *, u8 *);
extern void camera_switch(u8 *, s32);
extern void run_camera_callbacks(s32);
/* localdecomp:start func_00383380 */
/* Runs one frame of the given camera view: pre-updates the current camera, switches to any of
   the 48 camera slots that may take over, updates it, stores its position and runs the view's
   queued callbacks. Returns -1. */
s32 camera_select(s32 view_index) {
    s32 changed = 0;
    s32 i;
    u8 *current = (u8 *)((CameraViewSlot *)(view_index * 0x460 + (s32)front_camera_views))->f50;
    u8 *candidate;
    u8 *slot_in_use;
    void (*handler)(u8 *);
    f32 *src;
    f32 *dst;
    front_camera_class_pre_update(current);
    candidate = (u8 *)(view_index * 0x2100 + (s32)D_00222A10_00383380);
    slot_in_use = (u8 *)(view_index * 0x30 + (s32)D_001D9B10_00383380);
    for (i = 0; i < 48; i++) {
        if (*slot_in_use != 0 && candidate != current && camera_mode_eligible(view_index, candidate, current) != 0) {
            current = candidate;
            changed = 1;
        }
        candidate += 0xB0;
        slot_in_use++;
    }
    if (changed != 0) {
        camera_switch(current, 0);
    }
    handler = (void (*)(u8 *))front_camera_class_table[*(s16 *)(current + 0x8C)].d;
    func_00382D48(view_index, current);
    if (handler != 0) {
        handler(current);
    }
    src = (f32 *)(current + 0x30);
    dst = (f32 *)(current + 0x64);
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    run_camera_callbacks(view_index);
    return -1;
}
/* localdecomp:end func_00383380 */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_37F228;
typedef int Q_37F228 __attribute__((mode(TI)));
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(s32 a, s32 b, f32 x);
/* localdecomp:start func_003834D0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003834D0;
/* Expresses the offset from b to a as angles: out[0] is the yaw from forward c around up n
   (signed using d4), out[1] the pitch above that heading, and out[2] the distance. */
void camera_blend_orbit_setup(f32 *out, V_003834D0 *target, V_003834D0 *origin, V_003834D0 *forward, V_003834D0 *side, V_003834D0 *up) {
    V_003834D0 offset, vertical, flat, unit, heading;
    f32 dot, length, angle, half_pi;
    vec_sub_ba(&offset, target, origin);
    dot = vec3_dot(&offset, up);
    vec_set_length((s32)&vertical, (s32)up, dot);
    vec_sub_ab(&flat, &offset, &vertical);
    dot = vec3_dot(forward, &flat);
    length = vec_length(&flat);
    if (length == 0.0f) length = 0.0001f;
    half_pi = 1.5707964f;
    angle = half_pi - fast_asin(dot / length);
    vec_set_length((s32)&unit, (s32)&flat, 1.0f);
    if (vec3_dot(side, &unit) < 0.0f) angle = -angle;
    out[0] = angle;
    vec_rotate_axis(&heading, forward, up, angle);
    dot = vec3_dot(&heading, &offset);
    length = vec_length(&offset);
    if (length == 0.0f) length = 0.0001f;
    half_pi = half_pi - fast_asin(dot / length);
    vec_set_length((s32)&unit, (s32)&offset, 1.0f);
    angle = -half_pi;
    if (vec3_dot(up, &unit) < 0.0f) angle = half_pi;
    out[1] = angle;
    out[2] = vec_length(&offset);
}
/* localdecomp:end func_003834D0 */

/* localdecomp:start func_003836C8 */
typedef int u128_37F420 __attribute__((mode(TI)));
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void camera_blend_orbit_setup();
extern u8 front_camera_views_003836C8[];
/* Re-expresses a player's blend target position (camera+0x360) relative to the hero: takes the
   hero object's three rotation axes, stores its forward and up, and turns the position into yaw,
   pitch and distance around the hero (camera+0x310). */
void camera_blend_to_hero_relative(s32 player) {
    u128_37F420 axes[3];
    u8 *camera = front_camera_views_003836C8 + player * 0x460;
    u8 *hero_info = camera + 0x150;
    vec_set_length((s32)&axes[0], *(s32 *)(hero_info + 0xF0) + 0xC0, 1.0f);
    vec_set_length((s32)&axes[1], *(s32 *)(hero_info + 0xF0) + 0xD0, 1.0f);
    vec_set_length((s32)&axes[2], *(s32 *)(hero_info + 0xF0) + 0xE0, 1.0f);
    *(u128_37F420 *)(camera + 0x330) = axes[0];
    *(u128_37F420 *)(camera + 0x340) = axes[2];
    camera_blend_orbit_setup(camera + 0x310, camera + 0x360, camera + 0x190, &axes[0], &axes[1], &axes[2]);
    *(u128_37F420 *)(camera + 0x350) = *(u128_37F420 *)(camera + 0x370);
}
/* localdecomp:end func_003836C8 */

/* localdecomp:start func_003837A0 */
typedef int u128_37F4F8 __attribute__((mode(TI)));
typedef struct { u8 p0[2]; u8 b2; u8 b3; u8 p4[0x50 - 4]; u128_37F4F8 q50; u128_37F4F8 q60; u8 p70[0xC0 - 0x70]; u128_37F4F8 qC0; u128_37F4F8 qD0; u8 pE0[0x460 - 0xE0]; } E_37F4F8;
extern E_37F4F8 D_00222720_003837A0[];
/* When the previous blend mode was 0, copies the stored world-space position and rotation into
   the target slots used by the other modes. If the current mode is 2, the hero's per-frame
   movement (camera+0x1C0, probably) is added to the position. */
void camera_blend_pose_from_world(s32 player) {
    s32 offset = player * 0x460;
    E_37F4F8 *blend = (E_37F4F8 *)((u8 *)D_00222720_003837A0 + offset);
    u8 *player_base;
    if (blend->b2 == 0) {
        blend->qC0 = blend->q50;
        if (blend->b3 == 2) {
            player_base = (u8 *)D_00222720_003837A0 - 0xE0;
            __asm__ __volatile__("lqc2 $vf2, 0xC0(%0)" : : "r"(blend));
            __asm__ __volatile__("lqc2 $vf1, 0(%0)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0xC0(%1)" : : "r"((u8 *)(offset + (s32)player_base)), "r"(blend) : "memory");
        }
        blend->qD0 = blend->q60;
    }
}
/* localdecomp:end func_003837A0 */

/* localdecomp:start func_003837F8 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 D_00222720[];
/* The reverse of `camera_blend_pose_from_world`: when the previous blend mode was not 0, copies the position and
   rotation from the relative-mode slots back into the mode 0 slots. */
void camera_blend_pose_to_world(s32 player) {
    u8 *blend = D_00222720 + player * 0x460;
    if (blend[2] != 0) {
        *(u128_t *)(blend + 0x50) = *(u128_t *)(blend + 0xC0);
        *(u128_t *)(blend + 0x60) = *(u128_t *)(blend + 0xD0);
    }
}
/* localdecomp:end func_003837F8 */

/* localdecomp:start func_00383830 */
/* from boot_elf's twin func_00383C10 */
typedef struct { f32 f0,f4,f8,fC,f10,f14,f18,f1C; } Floats_00383830;
typedef struct { s32 pad[3]; s32 ticks; f32 rate; s32 counter; } Rate_00383830;
typedef struct { s16 state; u8 previous, mode; u8 pad[12]; Floats_00383830 a; u128_t q30,q40,q50,q60; Rate_00383830 r; } State_00383830;
extern void camera_blend_to_hero_relative(s32);
extern void camera_blend_pose_from_world(s32);
extern void camera_blend_pose_to_world(s32);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void camera_blend_orbit_setup();
extern void matrix_rotation_to_quaternion(void *, void *);
/* Sets up the current blend for the player of camera cam. A newly requested blend (state 1)
   records cam's pose as the target of its mode; a change of mode on a running blend converts the
   stored pose. The blend is then marked running, and the pending progress values (mode 0) or the
   frame count (modes 1 and 2) are set. */
void camera_blend_start(u8 *cam) {
    u128_t axes[3];
    s32 player = *(s32 *)(cam+0x94);
    u8 *camera = (u8 *)&front_camera_views[player];
    State_00383830 *blend = (State_00383830 *)(camera+0x2A0);
    if (blend->state == 1) {
        if (blend->mode == 0) {
            *(u128_t *)(camera+0x2F0)=*(u128_t *)(cam+0x30);
            matrix_rotation_to_quaternion(camera+0x300,cam);
        } else if (blend->mode == 2) {
            *(u128_t *)(camera+0x360)=*(u128_t *)(cam+0x30);
            matrix_rotation_to_quaternion(camera+0x370,cam);
            camera_blend_to_hero_relative(player);
        } else {
            vec_set_length((s32)&axes[0],*(s32 *)(camera+0x240)+0xC0,1.0f);
            vec_set_length((s32)&axes[1],*(s32 *)(camera+0x240)+0xD0,1.0f);
            vec_set_length((s32)&axes[2],*(s32 *)(camera+0x240)+0xE0,1.0f);
            camera_blend_orbit_setup(camera+0x310,cam+0x30,*(s32 *)(camera+0x50)+0x30,&axes[0],&axes[1],&axes[2]);
            matrix_rotation_to_quaternion(camera+0x350,cam);
            *(u128_t *)(camera+0x370)=*(u128_t *)(camera+0x350);
        }
    } else {
        if (blend->mode==2) {
            camera_blend_pose_from_world(player);
            camera_blend_to_hero_relative(player);
        } else if (blend->mode==1) {
            camera_blend_pose_from_world(player);
            *(u128_t *)(camera+0x350)=*(u128_t *)(camera+0x370);
        } else if (blend->mode==0) {
            camera_blend_pose_to_world(player);
        }
    }
    blend->state=3;
    blend->previous=blend->mode;
    if(blend->mode==0) {
        Floats_00383830 *pending=&blend->a;
        pending->f10=pending->f1C;
        pending->f14=pending->f18;
        pending->f1C=0;
        blend->q40=blend->q50;
        blend->a.f0=pending->fC;
        pending->fC=0;
        pending->f4=pending->f8;
        blend->q30=blend->q60;
    } else {
        Rate_00383830 *timing=&blend->r;
        /* The duration grows by 5/6 of a frame per request, rounded up: the 60 to 50 Hz ratio,
           probably. */
        timing->counter++;
        timing->ticks=(timing->counter*5+2)/6;
        timing->rate=1.0f/timing->ticks;
    }
}
/* localdecomp:end func_00383830 */

/* localdecomp:start func_00383A68 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00383A68;
typedef struct { u8 p0[0x30]; f32 f30, f34, f38; u8 p3C[0x94 - 0x3C]; s32 f94; } O_00383A68;
typedef struct { f32 f0, f4; u8 p8[8]; f32 f10, f14; u8 p18[8]; V_00383A68 v20; V_00383A68 v30; V_00383A68 v40; u8 m50[0x40]; } B_00383A68;
typedef struct { V_00383A68 v0; u8 p10[0x1C0 - 0x10]; V_00383A68 v1C0; u8 p1D0[0x380 - 0x1D0]; u8 m380[0x40]; u8 p3C0[0x460 - 0x3C0]; } E_00383A68;
extern E_00383A68 front_camera_views_00383A68[];
extern void matrix_rotation_to_quaternion(void *, void *);
extern void quat_nlerp_shortest(void *, void *, void *, f32);
extern void mat4_from_quat_frontbin(void *, void *);
extern void copy_matrix_rows3(void *, void *);

/* a vector assignment (the vector type's copy) */
static __inline__ void vcopy_00383A68(V_00383A68 *dst, V_00383A68 *src) { *dst = *src; }

/* from boot_elf's draft of its twin func_00383E48 (nonmatching/boot_elf/func_00383E48.c) */
/* Advances a mode 0 camera blend by one frame: eases the position from the stored start (which
   moves along with the hero) to cam's position, and interpolates the rotation towards cam's.
   Writes the result into the player's camera. Returns 1 once both progress values have reached
   1, else 0. */
s32 camera_blend_lerp(void *cam_ptr, void *blend_ptr)
{
    f32 cam_rotation[4] __attribute__((aligned(16)));
    u128_t matrix[4];
    O_00383A68 *cam = cam_ptr;
    B_00383A68 *blend = blend_ptr;
    f32 ease;

    if (blend->f10 == 1.0f && blend->f0 == 1.0f) return 1;
    ease = cosine_ease(0.0f, 1.0f, blend->f10);
    vec_add_ba(&blend->v30, &front_camera_views_00383A68[cam->f94].v1C0, &blend->v30);
    blend->v40.x = blend->v30.x + (cam->f30 - blend->v30.x) * ease;
    blend->v40.y = blend->v30.y + (cam->f34 - blend->v30.y) * ease;
    blend->v40.z = blend->v30.z + (cam->f38 - blend->v30.z) * ease;
    vcopy_00383A68(&front_camera_views_00383A68[cam->f94].v0, &blend->v40);
    matrix_rotation_to_quaternion(cam_rotation, cam);
    ease = cosine_ease(0.0f, 1.0f, blend->f0);
    quat_nlerp_shortest(blend->m50, &blend->v20, cam_rotation, ease);
    mat4_from_quat_frontbin(blend->m50, matrix);
    copy_matrix_rows3(front_camera_views_00383A68[cam->f94].m380, matrix);
    blend->f10 += blend->f14 * 1.2f;
    if (blend->f10 > 1.0f) blend->f10 = 1.0f;
    blend->f0 += blend->f4 * 1.2f;
    if (blend->f0 > 1.0f) blend->f0 = 1.0f;
    return 0;
}
/* localdecomp:end func_00383A68 */

typedef struct { f32 f0, f4, f8, fC, f10, f14, f18, f1C; } A_37F588;
typedef struct { s32 p0[3]; s32 fC; f32 f10; s32 f14; } R_37F588;
typedef struct {
    s16 f0; u8 b2; u8 b3; u8 p4[0xC]; A_37F588 a; u128_t q30; u128_t q40; u128_t q50; u128_t q60; R_37F588 r;
} E_37F588;
extern u8 front_camera_views_0037F588[];
extern void matrix_rotation_to_quaternion();
typedef int Q_37F7A8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_37F7A8;
typedef struct { f32 f0, f4; u8 p8[8]; f32 f10, f14; u8 p18[8]; V_37F7A8 v20; V_37F7A8 v30; u128_t q40; u8 m50[0x40]; } B_37F7A8;
typedef struct { u8 p0[0x30]; f32 f30, f34, f38; u8 p3C[0x94 - 0x3C]; s32 f94; } O_37F7A8;
typedef struct { u128_t q0; u8 p10[0x1C0 - 0x10]; V_37F7A8 v1C0; u8 p1D0[0x380 - 0x1D0]; u8 m380[0x40]; u8 p3C0[0x460 - 0x3C0]; } E_37F7A8;
extern E_37F7A8 front_camera_views_0037F7A8[];
extern void matrix_rotation_to_quaternion(void *, void *);
extern void copy_matrix_rows3(void *, void *);
extern void quat_nlerp_shortest_0037F7A8(void *, void *, void *, f32);
extern void mat4_from_quat_frontbin_0037F7A8(void *, void *);
extern f32 cosine_ease(f32, f32, f32);
/* localdecomp:start func_00383C48 */
/* from the boot_elf twin's near miss, nonmatching/boot_elf/func_00384028.c */
#include "vu0.h"
typedef struct { f32 f0, f4, f8; s32 iC; f32 f10; s32 i14; u8 p18[8]; vu0_v4 v20, v30; u8 m40[0x10]; vu0_v4 v50; u8 m60[0x10]; } S_00383C48;
extern u8 front_camera_views_00383C48[];
extern void vec3_cross();
extern void front_mat3_from_quat(void *, void *);
extern void quaternion_from_axis_angle(f32 *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern s32 timer_tick(void *);
extern void vec_scale(f32 *, void *, f32);
/* Advances a hero-relative camera blend by one frame: eases the stored yaw, pitch and distance
   towards cam's, rebuilds the camera position from them, and turns the camera axes towards
   cam's. Returns 1 if no frames remain, else 0. */
s32 camera_blend_orbit(u8 *cam, S_00383C48 *blend) {
    vu0_v4 orbit, a, side, b, centre, orbit_offset, flat_offset, plane_point;
    vu0_v4 basis[3], ta, tb, full, rot;
    f32 step_fraction, yaw_diff, angle, sign, step, dot;
    u8 *camera, *hero_info;
    if (blend->iC <= 0) return 1;
    camera = front_camera_views_00383C48 + *(s32 *)(cam + 0x94) * 0x460;
    step_fraction = 1.0f / cosine_ease(1.0f, (f32)blend->i14, (f32)blend->iC * blend->f10);
    hero_info = camera + 0x150;
    if (camera[0x2A2] == 2) {
        centre = *(vu0_v4 *)(camera + 0x190);
        a = blend->v20;
        b = blend->v30;
        vec3_cross(&side, &a, &b);
        camera_blend_orbit_setup(&orbit, cam + 0x30, &centre, &a, &side, &b);
    } else {
        centre = *(vu0_v4 *)(cam + 0x30);
        vec_set_length((s32)&a, *(s32 *)(hero_info + 0xF0) + 0xC0, 1.0f);
        vec_set_length((s32)&b, *(s32 *)(hero_info + 0xF0) + 0xE0, 1.0f);
        orbit.z = 0.0f; orbit.x = 3.1415927f; orbit.y = 0.0f;
    }
    yaw_diff = angle_sub(orbit.x, blend->f0);
    blend->f0 = ((f32 (*)(f32, f32))angle_add)(blend->f0, yaw_diff * step_fraction);
    blend->f4 = ((f32 (*)(f32, f32))angle_add)(blend->f4, angle_sub(orbit.y, blend->f4) * step_fraction);
    blend->f8 += (orbit.z - blend->f8) * step_fraction;
    vec_set_length((s32)&orbit_offset, (s32)&a, blend->f8);
    vec_rotate_axis(&orbit_offset, &orbit_offset, &b, blend->f0);
    vec3_cross(&side, &orbit_offset, &b);
    vec_set_length((s32)&side, (s32)&side, 1.0f);
    vec_rotate_axis(&orbit_offset, &orbit_offset, &side, blend->f4);
    vec_add_ba(&blend->v50, &centre, &orbit_offset);
    *(vu0_v4 *)camera = blend->v50;
    front_mat3_from_quat(blend->m40, basis);
    dot = vec3_dot(&basis[2], cam);
    vec_scale((f32 *)&plane_point, &basis[2], dot);
    vec_sub_ba(&flat_offset, cam, &plane_point);
    dot = vec3_dot(&basis[0], &flat_offset);
    angle = 1.5707964f - fast_asin(dot / vec_length(&flat_offset));
    sign = vec3_dot(&flat_offset, &basis[1]) >= 0.0f ? 1.0f : -1.0f;
    angle *= sign;
    if (fabs_asm(yaw_diff) > 1.5707964f && ((yaw_diff >= 0.0f && sign < 0.0f) || (yaw_diff < 0.0f && sign >= 0.0f))) {
        if (angle < 0.0f) angle += 6.2831855f;
        else angle -= 6.2831855f;
    }
    step = angle * step_fraction;
    if (fabs_asm(step) < 0.00001f) {
        ta = basis[0]; tb = basis[1];
    } else {
        quaternion_from_axis_angle((f32 *)&full, &basis[2], step);
        quat_rotate_vec(&ta, &basis[0], &full);
        quat_rotate_vec(&tb, &basis[1], &full);
    }
    if (fabs_asm(angle) < 0.00001f) full = basis[0];
    else {
        quaternion_from_axis_angle((f32 *)&rot, &basis[2], angle);
        quat_rotate_vec(&full, &basis[0], &rot);
    }
    angle = 1.5707964f - fast_asin(vec3_dot(&full, cam));
    dot = vec3_dot(&full, cam + 0x20);
    sign = -1.0f;
    if (dot >= 0.0f) sign = 1.0f;
    angle *= sign;
    vec_rotate_axis(&ta, &ta, &tb, angle * step_fraction);
    vec_set_length((s32)(camera + 0x380), (s32)&ta, 1.0f);
    vec3_cross(camera + 0x390, camera + 0x380, hero_info + 0x80);
    vec_set_length((s32)(camera + 0x390), (s32)(camera + 0x390), -1.0f);
    vec3_cross(camera + 0x3A0, camera + 0x390, camera + 0x380);
    matrix_rotation_to_quaternion(blend->m60, camera + 0x380);
    matrix_rotation_to_quaternion(blend->m40, camera + 0x380);
    timer_tick(&blend->iC);
    return 0;
}
/* localdecomp:end func_00383C48 */

extern u8 D_00222720[];
extern u8 front_camera_views_003841B8[];
extern s32 camera_blend_orbit();
/* localdecomp:start func_003841B8 */
typedef int Q_003841B8 __attribute__((mode(TI)));
extern u8 front_camera_views_003841B8[];
extern s32 camera_blend_lerp(void *, void *);
extern s32 camera_blend_orbit();

/* Runs one frame of the player's camera blend, using the world-space step when the previous mode
   is 0 and the hero-relative step otherwise. When the blend finishes, copies cam's matrix and
   position into the player's camera and clears the blend state. */
void camera_blend_step(u8 *cam) {
    u8 *blend = front_camera_views_003841B8 + 0x2A0 + *(s32 *)(cam + 0x94) * 0x460;
    s32 finished;
    if (blend[2] == 0) finished = camera_blend_lerp(cam, blend + 0x10);
    else finished = camera_blend_orbit(cam, blend + 0x70);
    if (finished) {
        u8 *camera = front_camera_views_003841B8 + *(s32 *)(cam + 0x94) * 0x460;
        *(Q_003841B8 *)(camera + 0x380) = *(Q_003841B8 *)(cam + 0);
        *(Q_003841B8 *)(camera + 0x390) = *(Q_003841B8 *)(cam + 0x10);
        *(Q_003841B8 *)(camera + 0x3A0) = *(Q_003841B8 *)(cam + 0x20);
        *(Q_003841B8 *)(camera) = *(Q_003841B8 *)(cam + 0x30);
        *(s16 *)blend = 0;
        blend[2] = 0;
    }
}
/* localdecomp:end func_003841B8 */

/* localdecomp:start func_00384260 */
/* the copy of func_00384640 */
#include "vu0.h"
typedef struct { f32 strength, value; s32 timer, duration; } CameraShake;
extern f32 D_001D57B4;
__asm__(".extern D_001D57B4, 4");
extern s32 timer_tick(void *);
extern f32 angle_wrap_front(f32);
extern void quaternion_from_axis_sine(void *, void *, f32);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);
/* Applies one of a player's camera shakes for this frame and counts its timer down; the
   amplitude fades as the timer runs out. Mode 0 moves the camera along its third axis (up), mode
   1 along its first (forward), and mode 2 rolls it about the first axis with a decaying sine.
   Camera type 6 cancels the shake. */
void camera_shake_apply(s32 player, CameraShake *shake, s32 mode) {
    vu0_v4 offset;
    vu0_v4 matrix[3];
    u8 *camera = (u8 *)&front_camera_views[player];
    f32 ratio, cube, elapsed, fade, angle;
    if (*(u8 **)(camera + 0x50) && *(s16 *)(*(u8 **)(camera + 0x50) + 0x86) == 6) {
        shake->timer = 0;
        shake->duration = 0;
    } else if (shake->timer != 0) {
        if (shake->duration < shake->timer) shake->duration = shake->timer;
        timer_tick(&shake->timer);
        ratio = (f32)shake->timer / (f32)shake->duration;
        switch (mode) {
        case 0:
            shake->value = shake->strength * fast_cos(angle_wrap_front((f32)shake->timer * 2.0f)) * ratio * ratio;
            vec_set_length((s32)&offset, (s32)(camera + 0x3A0), shake->value);
            vec_add_ab(camera, camera, &offset);
            break;
        case 1:
            shake->value = shake->strength * fast_cos(angle_wrap_front((f32)shake->timer * 2.0f)) * ratio * ratio;
            vec_set_length((s32)&offset, (s32)(camera + 0x380), shake->value);
            vec_add_ab(camera, camera, &offset);
            break;
        case 2:
            cube = ratio * ratio * ratio;
            elapsed = (f32)(shake->duration - shake->timer) / 50.33333206176758f;
            fade = elapsed * 6.0f;
            angle = D_001D57B4 * 0.01745329238474369f;
            if (fade > 1.0f) fade = 1.0f;
            shake->value = shake->strength * fast_sin(angle_wrap_front(elapsed * angle - angle * 8.0f)) * cube * fade;
            quaternion_from_axis_sine(&offset, camera + 0x380, shake->value);
            front_mat3_from_quat(&offset, matrix);
            matrix_multiply(camera + 0x380, matrix, camera + 0x380);
            break;
        }
    } else {
        shake->duration = 0;
    }
}
/* localdecomp:end func_00384260 */

typedef struct { u8 p0[0x86]; s16 h86; } P_37FF90;
typedef struct { u8 p0[0x50]; P_37FF90 *p50; u8 p54[0x380 - 0x54]; u8 v380[0x20]; u8 v3A0[0x460 - 0x3A0]; } E_37FF90;
typedef struct { f32 f0, f4; s32 f8, fC; } A_37FF90;
extern E_37FF90 front_camera_views_0037FF90[];
extern f32 D_001D57B4;
extern s32 timer_tick(void *);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void quaternion_from_axis_sine_0037FF90(void *, void *, f32);
extern void front_mat3_from_quat_0037FF90(void *, void *);
extern void matrix_multiply_0037FF90(void *, void *, void *);
typedef int Q_3801C0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3801C0;
typedef union { V_3801C0 v; u128_t q; f32 f[4]; } U_3801C0;
typedef struct { u8 p0[0x86]; s16 h86; } P_3801C0;
typedef struct {
    f32 f0, f4, f8, fC;
    f32 f10[4];
    U_3801C0 u20;
    u128_t q30;
    u128_t q40;
    U_3801C0 u50;
    U_3801C0 u60;
    V_3801C0 v70;
    V_3801C0 v80;
    u128_t q90;
    f32 fA0, fA4, fA8;
    f32 fAC[5];
    u8 pC0[0x30];
} B_3801C0;
typedef struct {
    u8 p0[0x40];
    U_3801C0 u40;
    u8 p50[8];
    f32 f58;
    u8 p5C[0x24];
    V_3801C0 v80;
    u8 p90[0x6C];
    s32 iFC;
    s32 i100;
    u8 p104[0x460 - 0x150 - 0x104];
} A_3801C0;
typedef struct {
    u8 p0[0x50];
    P_3801C0 *f50;
    u8 p54[0xC];
    B_3801C0 b;
    A_3801C0 a;
} E_3801C0;
extern f32 D_001D57B8, D_001D57BC, D_001D57C4;
extern E_3801C0 front_camera_views_00384498[];
extern void vec_scale(f32 *, void *, f32);
extern f32 camera_spring(f32 *, f32, f32, f32, f32, f32);
/* localdecomp:start func_00384498 */
/* from boot_elf's twin func_00384878 (src/boot_elf/text/384878.c) */
__asm__(".extern D_001D57B8, 4");
__asm__(".extern D_001D57BC, 4");
__asm__(".extern D_001D57C4, 4");
/* Updates the player's camera tracking data from the hero: a smoothed down direction, the hero's
   movement since last frame split into parts along and across it, a smoothed height, and a
   five-frame history of one hero value (+0x58). reset snaps the down direction instead of
   smoothing it. */
void camera_track_hero_update(s32 player,s32 reset) {
 E_3801C0 *camera=&front_camera_views_00384498[player];
 A_3801C0 *hero_info=&camera->a;
 B_3801C0 *track=&camera->b;
 U_3801C0 down,along_vec;
 f32 damping,stiffness;
 s32 i;
 vec_set_length((s32)&down,(s32)&hero_info->v80,-1.0f);
 camera->b.q40=camera->b.q30;
 camera->b.q30=down.q;
 if(reset) {
  camera->b.u20.q=down.q;
  qzero(&camera->b.u50);
 } else {
  /* Nearly opposite directions: nudge the target so the spring has a way to turn. */
  if(vec3_dot(&track->u20,&down)<-0.98f) {
   down.v.x+=0.2f;down.v.y+=0.2f;down.v.z+=0.2f;
  }
  stiffness=D_001D57BC;damping=D_001D57B8;
  if(camera->f50->h86==32) stiffness=damping=D_001D57C4;
  track->u20.v.x=camera_spring(&track->u50.v.x,track->u20.v.x,down.v.x,stiffness,damping,0.0f);
  track->u20.v.y=camera_spring(&track->u50.v.y,track->u20.v.y,down.v.y,stiffness,damping,0.0f);
  track->u20.v.z=camera_spring(&track->u50.v.z,track->u20.v.z,down.v.z,stiffness,damping,0.0f);
  vec_set_length((s32)&track->u20,(s32)&track->u20,1.0f);
 }
 vec_sub_ba(&track->v70,&hero_info->u40,&track->u60);
 track->fA0=vec_length(&track->v70);
 track->fA8=vec3_dot(&track->v70,&down);
 vec_set_length((s32)&along_vec,(s32)&down,track->fA8);
 track->q90=along_vec.q;
 vec_sub_ba(&track->v80,&track->v70,&along_vec);
 track->fA4=vec_length(&track->v80);
 vec_scale((f32 *)&track->v80,&track->v80,1.0f/track->fA4);
 track->u60.q=hero_info->u40.q;
 if(hero_info->iFC!=80 || hero_info->i100==17) {
  track->f0=hero_info->u40.v.x;
  track->f4=hero_info->u40.v.y;
  track->f8=camera_spring(track->f10,track->f8,hero_info->u40.v.z,0.0075f,0.175f,0.0f);
  track->fC=hero_info->u40.v.z;
 } else {track->f0=hero_info->u40.v.x;track->f4=hero_info->u40.v.y;}
 for(i=0;i<4;i++) track->fAC[i]=track->fAC[i+1];
 track->fAC[i]=hero_info->f58;
}
/* localdecomp:end func_00384498 */

typedef struct { f32 x, y, z, w; } V_3804A0;
typedef union { u128_t q; V_3804A0 v; } Q_3804A0;
typedef struct { Q_3804A0 q0; u8 pad10[0x40]; u8 *f50; u8 pad54[0x3FC]; s32 f450; u8 pad454[0xC]; } E_3804A0;
extern E_3804A0 front_camera_views_00384778[];
extern s32 game_mode;
extern u128_t front_line_hit_point[];
extern s32 coll_line();
extern s32 collision_hit_material(void);
extern f32 surface_height_at_00384778(void *, s32);
/* localdecomp:start func_00384778 */
typedef struct { f32 x, y, z, w; } V_3804A0_00384778;
typedef union { u128_t q; V_3804A0_00384778 v; } Q_3804A0_00384778;
typedef struct { Q_3804A0_00384778 q0; u8 pad10[0x40]; u8 *f50; u8 pad54[0x3FC]; s32 f450; u8 pad454[0xC]; } E_3804A0_00384778;
extern E_3804A0_00384778 front_camera_views_00384778_00384778[];
extern s32 game_mode_00384778;
extern u128_t front_line_hit_point_00384778[];
extern s32 coll_line_00384778();
extern s32 collision_hit_material_00384778(void);
extern f32 surface_height_at_00384778_00384778(void *, s32);
/* Sets the player's underwater flag (camera+0x450) by casting a short vertical line through the
   camera position, following up to six hits until one is of surface type 0 (probably water), and
   checking whether the camera is below the surface there. Camera type 6, or `game_mode`, clears
   it. */
void camera_underwater_update(s32 player) {
    E_3804A0_00384778 *camera = &front_camera_views_00384778_00384778[player];
    Q_3804A0_00384778 top, bottom;
    s32 i;
    if (*(s16 *)(camera->f50 + 0x86) == 6 || game_mode_00384778 != 0) {
        camera->f450 = 0;
        return;
    }
    top.q = camera->q0.q;
    bottom.q = camera->q0.q;
    bottom.v.z -= 0.75f;
    top.v.z += 0.75f;
    i = 0;
    while (i < 6 && coll_line_00384778(&top, &bottom, 0x12, 0, 0)) {
        if (collision_hit_material_00384778() == 0) {
            f32 surface_z = surface_height_at_00384778_00384778(front_line_hit_point_00384778, 0);
            if (front_camera_views_00384778_00384778[player].q0.v.z < surface_z + 0.04f) {
                front_camera_views_00384778_00384778[player].f450 = 1;
            } else {
                front_camera_views_00384778_00384778[player].f450 = 0;
            }
            return;
        }
        i++;
        top.q = front_line_hit_point_00384778[0];
        top.v.z -= 0.01f;
    }
}
/* localdecomp:end func_00384778 */

typedef struct { u8 p0[8]; f32 f8; u8 pC[0x460 - 0xC]; } E_00380600;
typedef struct { u8 p0[0x40]; f32 f40, f44; u8 p48[0x100 - 0x48]; s32 f100, f104; u8 p108[0x118 - 0x108]; f32 f118; u8 p11C[0x12E - 0x11C]; u8 b12E, b12F, b130, b131, b132; } R_00380600;
typedef struct { u8 p0[0xC0]; s32 fC0; } Q_00380600;
extern E_00380600 front_camera_views_003848D8[];
extern s32 D_001D9A90_003848D8[2];
extern s32 D_001D9A98_003848D8[2];
extern s32 D_001D9AA0_003848D8[2];
/* localdecomp:start func_003848D8 */
extern s32 level_current;
/* Chooses the player's camera collision flag words (D_001D9A90, D_001D9A98, D_001D9AA0) from the
   hero's state, height and surroundings. Level 6 has a special rectangular area, and hero flags
   at +0x12E to +0x132 select an extra mask that stays until another flag replaces it. */
void camera_collision_flags_update(s32 player) {
    E_00380600 *camera = (E_00380600 *)(player * 0x460 + (s32)front_camera_views_003848D8);
    R_00380600 *hero_info = (R_00380600 *)((u8 *)camera + 0x150);
    Q_00380600 *track = (Q_00380600 *)((u8 *)camera + 0x60);
    s32 base_flags;
    s32 *flags = &D_001D9A98_003848D8[player];

    *flags = 0x14;
    if ((u32)(hero_info->f104 - 0x11) < 2 || hero_info->f100 == 0x75) {
        *flags = 0x34;
    }
    if (hero_info->f104 != 0x11 && hero_info->f118 < camera->f8) {
        D_001D9A98_003848D8[player] = 0x14;
    }
    if (level_current == 6) {
        if (hero_info->f40 > 485.7f && hero_info->f40 < 570.7f) {
            if (hero_info->f44 > 250.0f && hero_info->f44 < 334.5f) {
                D_001D9A98_003848D8[player] = 0x34;
            }
        }
    }
    base_flags = D_001D9A98_003848D8[player];
    D_001D9A98_003848D8[player] = base_flags | 0x80;
    D_001D9AA0_003848D8[player] = base_flags;
    D_001D9A90_003848D8[player] = 0xB4;
    if (hero_info->b12E != 0) {
        track->fC0 = 0x100;
        D_001D9A90_003848D8[player] = 0x100 | 0xB4;
    } else if (hero_info->b12F != 0) {
        track->fC0 = 0xB00;
        D_001D9A90_003848D8[player] = 0xB00 | 0xB4;
    } else if (hero_info->b130 != 0) {
        track->fC0 = 0x300;
        D_001D9A90_003848D8[player] = 0x300 | 0xB4;
    } else if (hero_info->b131 != 0) {
        track->fC0 = 0xD00;
        D_001D9A90_003848D8[player] = 0xD00 | 0xB4;
    } else if (hero_info->b132 != 0) {
        D_001D9A90_003848D8[player] = 0xB4;
        track->fC0 = 0;
    } else {
        D_001D9A90_003848D8[player] = track->fC0 | 0xB4;
    }
}
/* localdecomp:end func_003848D8 */
TEXT_PADDING(2);

/* localdecomp:start func_00384AC8 */
extern f32 front_screen_black_fade_00384AC8; __asm__(".extern D_001D9BD0_00384AC8, 16");
typedef struct { u8 pad[0xC8]; f32 fC8; f32 fCC; u8 fD0[0x460 - 0xD0]; } CameraBlackFadeTrack;
extern f32 approach_float(f32 *, f32, f32);
extern s32 timer_tick(void *);
/* Moves the player's eased value `front_screen_black_fade` towards a target (camera+0x12C) by at most the step
   at camera+0x128. After reaching it, waits out a timer (+0x130) and then sets the target to 0;
   once both are back to zero or below, the step is cleared. Does nothing while the step is 0. */
void front_camera_black_fade_update(s32 player) {
    CameraBlackFadeTrack *track = (CameraBlackFadeTrack *)(D_002224E0 + player * 0x460);
    if (track->fC8 != 0.0f) {
        approach_float(&front_screen_black_fade_00384AC8 + player, track->fCC, track->fC8);
        if ((&front_screen_black_fade_00384AC8)[player] == track->fCC) {
            if (timer_tick(track->fD0) == 1) {
                track->fCC = 0.0f;
            }
        }
        if (track->fCC <= 0.0f && (&front_screen_black_fade_00384AC8)[player] <= 0.0f) {
            track->fC8 = 0.0f;
        }
    }
}
/* localdecomp:end func_00384AC8 */
TEXT_PADDING(2);

/* localdecomp:start func_00384BB8 */
extern f32 front_screen_white_flash_00384BB8; __asm__(".extern D_001D9BD8_00384BB8, 16");
typedef struct { u8 pad[0xD4]; f32 fD4; f32 fD8; f32 fDC; u8 fE0[0x460 - 0xE0]; } CameraWhiteFlashTrack;
extern f32 approach_float(f32 *, f32, f32);
extern s32 timer_tick(void *);
/* Like `front_camera_black_fade_update` for a second value, `front_screen_white_flash`, with separate steps for moving towards a
   nonzero target (camera+0x134) and back to zero (+0x138). */
void front_camera_white_flash_update(s32 player) {
    CameraWhiteFlashTrack *track = (CameraWhiteFlashTrack *)(D_002224E0 + player * 0x460);
    if (track->fD4 != 0.0f) {
        if (track->fDC != 0.0f) {
            approach_float(&front_screen_white_flash_00384BB8 + player, track->fDC, track->fD4);
        } else {
            approach_float(&front_screen_white_flash_00384BB8 + player, track->fDC, track->fD8);
        }
        if ((&front_screen_white_flash_00384BB8)[player] == track->fDC) {
            if (timer_tick(track->fE0) == 1) {
                track->fDC = 0.0f;
            }
        }
        if (track->fDC <= 0.0f && (&front_screen_white_flash_00384BB8)[player] <= 0.0f) {
            track->fD4 = 0.0f;
        }
    }
}
/* localdecomp:end func_00384BB8 */

/* localdecomp:start func_00384CC8 */
typedef struct { u128_t q0; u128_t q1; u8 pad[0x360]; f32 f380[4]; f32 f390[4]; f32 f3a0[4]; f32 f3b0[4]; f32 f3c0[4]; f32 f3d0[4]; u128_t q3e0; u8 pad2[0x70]; } PublishedCameraView;
extern PublishedCameraView front_camera_views_00384CC8[];
extern u128_t front_published_camera[];
extern void copy_qwords();
/* Builds the camera-to-view axis matrix from the player's camera axes, then copies the camera
   position, angles and three axis rows to the global view record at `front_published_camera`. */
void camera_publish_view(s32 player) {
    PublishedCameraView *camera = &front_camera_views_00384CC8[player];
    u128_t position;
    camera->f3b0[0] = -camera->f390[0];
    camera->f3c0[0] = -camera->f390[1];
    camera->f3d0[0] = -camera->f390[2];
    camera->f3b0[1] = -camera->f3a0[0];
    camera->f3c0[1] = -camera->f3a0[1];
    camera->f3d0[1] = -camera->f3a0[2];
    camera->f3b0[2] = camera->f380[0];
    camera->f3c0[2] = camera->f380[1];
    camera->f3d0[2] = camera->f380[2];
    position = camera->q0;
    camera->q3e0 = position;
    front_published_camera[0] = position;
    front_published_camera[1] = front_camera_views_00384CC8[player].q1;
    copy_qwords(&front_published_camera[2], front_camera_views_00384CC8[player].f380, 0x30);
}
/* localdecomp:end func_00384CC8 */

extern u8 front_camera_views_0037F588[];
extern u8 *D_001D9B40[2];
extern s32 D_001D9B00[2];
extern s32 D_001D5B98;
extern s32 D_001D90B8;
extern s32 D_001D90B0;
extern void camera_collision_flags_update(s32);
extern void camera_track_hero_update(s32, s32);
extern void camera_select_00384D88(s32);
extern void matrix_to_angles();
extern void fog_update_from_volume();
extern void update_camera_fov(s32);
/* localdecomp:start func_00384D88 */
/* from boot_elf's twin func_00385168 */
typedef int Q_00384D88 __attribute__((mode(TI)));
__asm__(".extern D_001D9B40, 64");
__asm__(".extern D_001D9B00, 32");
extern u8 front_camera_views_00384D88[];
extern void front_camera_black_fade_update(s32);
extern void front_camera_white_flash_update(s32);
extern void camera_blend_start(u8 *);
extern void camera_blend_step(u8 *);
extern void camera_shake_apply_00384D88(s32, void *, s32);
extern void camera_underwater_update(s32);
extern void camera_publish_view(s32);
/* Per-frame camera update. Zeroes a field (+0x98, probably collision) of the listed mobys for
   the duration, runs the player's tracking, blend or direct copy from the active camera, shakes,
   underwater and fog checks, then restores the field and publishes the view. */
void camera_manager_update(void) {
    s32 saved_collision[16];
    s32 i;
    {
    s32 j;
    for(j=0;j<16;j++) {
        u8 *moby=D_001D9B40[j];
        if(moby) {
            if(moby[0x20]==0xFE) {
                D_001D9B40[j]=0;
            } else if(moby[0x20]==0xFD) {
                D_001D9B40[j]=0;
            } else {
                saved_collision[j]=*(s32 *)(moby+0x98);
                *(s32 *)(moby+0x98)=0;
            }
        }
    }
    }
    for(i=0;i<=0;i++) {
        u8 *camera=front_camera_views_00384D88+i*0x460;
        u8 *hero_info=camera+0x150;
        u8 *active_cam;
        if(*(s32 *)(hero_info+0x100)==0x31) {
            u8 *moby=*(u8 **)(hero_info+0xF4);
            if(moby) *(s32 *)(moby+0x98)=0;
        }
        (*(s32 *)(camera+0x454))++;
        front_camera_black_fade_update(i);
        front_camera_white_flash_update(i);
        camera_collision_flags_update(i);
        camera_track_hero_update(i,0);
        camera_select_00384D88(i);
        active_cam=*(u8 **)(camera+0x50);
        if(*(s32 *)(camera+0x458)>0) *(s16 *)(camera+0x2A0)=0;
        if((u32)(*(u16 *)(camera+0x2A0)-1)<2)camera_blend_start(*(u8 **)(camera+0x54));
        if(*(s16 *)(camera+0x2A0)==3) {
            camera_blend_step(active_cam);
        } else {
            *(Q_00384D88 *)camera=*(Q_00384D88 *)(active_cam+0x30);
            *(Q_00384D88 *)(camera+0x380)=*(Q_00384D88 *)active_cam;
            *(Q_00384D88 *)(camera+0x390)=*(Q_00384D88 *)(active_cam+0x10);
            *(Q_00384D88 *)(camera+0x3A0)=*(Q_00384D88 *)(active_cam+0x20);
        }
        matrix_to_angles(camera+0x380,camera+0x10);
        camera_shake_apply_00384D88(i,camera+0x20,0);
        camera_shake_apply_00384D88(i,camera+0x30,1);
        camera_shake_apply_00384D88(i,camera+0x40,2);
        camera_underwater_update(i);
        fog_update_from_volume(camera);
        update_camera_fov(i);
        qzero(camera+0x410);
        if(*(s32 *)(hero_info+0x100)==0x31) {
            u8 *moby=*(u8 **)(hero_info+0xF4);
            if(moby) *(s32 *)(moby+0x98)=*(s32 *)(*(u8 **)(moby+0x24)+0x10);
        }
        *(Q_00384D88 *)(D_001D9B00+i*4)=*(Q_00384D88 *)camera;
        timer_tick(camera+0x458);
    }
    if(!D_001D5B98) {
        D_001D90B0=D_001D90B8;
        camera_publish_view(0);
    }
    {
    s32 k;
    for(k=0;k<16;k++) {
        if(D_001D9B40[k]) *(s32 *)(D_001D9B40[k]+0x98)=saved_collision[k];
    }
    }
}
/* localdecomp:end func_00384D88 */
TEXT_PADDING(2);

LINKER_REMNANT("asm/remnants", func_00385000);

typedef struct { u8 p0[0x10]; u8 pos[0x10]; u8 b20; } LensFlareSource;
typedef struct {
    LensFlareSource *obj; s32 state; f32 f8; s32 pC;
    s16 h10[16]; s16 h30[16]; s32 c50[16]; f32 f90[16]; f32 fD0[16];
} LensFlare;
extern LensFlare D_00222900;
extern s32 screen_center_x_00385020, screen_center_y_00385020, front_screen_offset_x_00385020, front_screen_offset_y_00385020;
extern f32 vec_distance(void *, void *);
extern void world_to_screen(f32 *, void *);
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
/* localdecomp:start func_00385020 */
/* Draws a lens flare while D_00222900 is active and a strength was requested this frame: 16
   sprites spaced along the line between the screen center and the source object's screen
   position, fading near the screen edges and when the camera is close. Clears the request
   afterwards. */
void lens_flare_draw(void) {
    f32 source_screen[2];
    f32 center[2];
    f32 to_center[2];
    f32 offset[2];
    f32 sprite_pos[2];
    f32 dist, fade, fade_x, fade_y, half, max_alpha;
    s32 i, size, width, color;
    long tex;
    if (D_00222900.state != 1 || (D_00222900.obj->b20 & 0x80)) {
        D_00222900.state = 0;
        return;
    }
    if (D_00222900.f8 <= 0.0f) return;
    dist = vec_distance(front_camera_views, D_00222900.obj->pos);
    center[0] = (f32)screen_center_x_00385020;
    center[1] = (f32)screen_center_y_00385020;
    world_to_screen(source_screen, D_00222900.obj->pos);
    source_screen[0] = (source_screen[0] - (f32)front_screen_offset_x_00385020) * 0.0625f;
    source_screen[1] = (source_screen[1] - (f32)front_screen_offset_y_00385020) * 0.0625f;
    to_center[0] = center[0] - source_screen[0];
    to_center[1] = center[1] - source_screen[1];
    for (i = 0; i < 16; i++) {
        tex = fx_tex0(D_00222900.h30[i] + 6);
        offset[0] = to_center[0] * D_00222900.f90[i];
        offset[1] = to_center[1] * D_00222900.f90[i];
        sprite_pos[0] = center[0] + offset[0];
        sprite_pos[1] = center[1] + offset[1];
        size = 0x40;
        if (i != 0) size = 0x20;
        fade = dist - 5.0f;
        if (fade > 1.0f) fade = 1.0f;
        else if (fade < 0.0f) fade = 0.0f;
        fade_x = __builtin_fabsf(to_center[0]) / center[0] * -5.0f + 5.5f;
        if (fade_x > 1.0f) fade_x = 1.0f;
        else if (fade_x < 0.0f) fade_x = 0.0f;
        fade_y = __builtin_fabsf(to_center[1]) / center[1] * -5.0f + 5.5f;
        if (fade_y > 1.0f) fade_y = 1.0f;
        else if (fade_y < 0.0f) fade_y = 0.0f;
        fade *= fade_x * fade_y;
        max_alpha = (f32)D_00222900.h10[i];
        color = D_00222900.c50[i] & 0xFFFFFF;
        width = (s32)((f32)size * D_00222900.fD0[i]);
        half = (f32)(width >> 1);
        fx_screen_rect_textured((s32)(sprite_pos[0] - half), (s32)(sprite_pos[1] - half), width, width, 0, 0, size, size,
                      ((s32)(fade * max_alpha) << 24) | color, tex);
    }
    D_00222900.f8 = 0.0f;
}
/* localdecomp:end func_00385020 */

typedef struct {
    u8 p0[0x10]; f32 f10; s32 f14; s32 f18; f32 f1C; u8 p20[6]; s16 h26; f32 f28; s32 f2C;
    u8 p30[8]; f32 f38; f32 f3C;
} HudSprite;
extern void hud_sprite(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
extern long fx_tex0(s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
/* localdecomp:start func_00385398 */
/* Draws one queued HUD sprite record at screen position (x, y). Its mode (+0x2C) selects several
   copies stepped in rotation (0), four mirrored quadrants around the point (1), or one sprite
   anchored at its middle (2). */
void reticle_marker_draw(HudSprite *sprite, f32 x, f32 y) {
    long tex;
    f32 w, h, angle;
    f32 down_step[4], across_step[4];
    s32 i;
    if (sprite == 0) return;
    w = sprite->f38;
    h = sprite->f3C;
    tex = fx_tex0(sprite->f18);
    angle = sprite->f1C;
    switch (sprite->f2C) {
    case 0:
        for (i = 0; i < sprite->h26; i++) {
            hud_sprite(x, y, w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 0, 0, 0.0f, 0.0f);
            angle = ((f32 (*)(f32, f32))angle_add)(angle, sprite->f28);
        }
        break;
    case 1:
        down_step[0] = h * fast_sin(angle) * sprite->f10;
        down_step[1] = h * fast_cos(angle) * sprite->f10;
        across_step[0] = w * fast_cos(angle) * sprite->f10;
        across_step[1] = -w * fast_sin(angle) * sprite->f10;
        hud_sprite(x, y, w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 0, 0, 0.0f, 0.0f);
        hud_sprite(x + across_step[0], y + across_step[1], w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 1, 0, 0.0f, 0.0f);
        hud_sprite(x - down_step[0], y - down_step[1], w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 0, 1, 0.0f, 0.0f);
        hud_sprite(x + across_step[0] - down_step[0], y + across_step[1] - down_step[1], w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 1, 1, 0.0f, 0.0f);
        break;
    case 2:
        hud_sprite(x, y, w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 0, 0, 0.5f, 0.5f);
        break;
    }
}
/* localdecomp:end func_00385398 */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3813E0;
typedef int Q_3813E0 __attribute__((mode(TI)));
typedef struct {
    u8 p0[0x1430];
    s32 f1430;
    u8 p1434[0x2C];
    u8 *f1460;
    f32 f1464;
    f32 f1468;
} S_3813E0;
typedef struct { f32 f0; s16 h4; u8 p6[0xA]; f32 f10; } TargetHealth;
extern S_3813E0 hero;
extern f32 D_001D57C8, D_001D57CC, D_001D57D0, D_001D57D4, D_001D5804, D_001D5808, D_001D5830, D_001D5834;
extern s32 D_001D57D8, D_001D57E8;
extern f32 D_001D57F8;
extern s32 D_001D580C, D_001D5810, D_001D5814, D_001D5818, D_001D581C, D_001D5820, D_001D5824, D_001D5828, D_001D582C;
extern s32 front_screen_offset_x_003856B8, front_screen_offset_y_003856B8;
extern TargetHealth *moby_damage_record(u8 *);
extern void world_to_screen(f32 *, void *);
extern f32 vec_distance(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void hud_sprite(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
extern void hud_arc(s32, s32, s32, s32, s32 *, s32 *, s32, s32, f32, f32);
extern long fx_tex0(s32);
/* localdecomp:start func_003856B8 */
__asm__(".extern D_001D57C8, 4");
__asm__(".extern D_001D57CC, 4");
__asm__(".extern D_001D57D0, 4");
__asm__(".extern D_001D57D4, 4");
__asm__(".extern D_001D57D8, 4");
__asm__(".extern D_001D57E8, 4");
__asm__(".extern D_001D57F8, 4");
__asm__(".extern D_001D5804, 4");
__asm__(".extern D_001D5808, 4");
__asm__(".extern D_001D580C, 4");
__asm__(".extern D_001D5810, 4");
__asm__(".extern D_001D5814, 4");
__asm__(".extern D_001D5818, 4");
__asm__(".extern D_001D581C, 4");
__asm__(".extern D_001D5820, 4");
__asm__(".extern D_001D5824, 4");
__asm__(".extern D_001D5828, 4");
__asm__(".extern D_001D582C, 4");
__asm__(".extern D_001D5830, 4");
__asm__(".extern D_001D5834, 4");
/* Draws the targeting reticle on the hero's current target: three spinning, four-part rings that
   fade in and out as the target changes, sized by camera distance. If the target has a health
   record, also draws an arc gauge showing how much of its maximum remains, probably. */
void lock_reticle(void) {
    f32 scr[4];
    f32 pos[2];
    V4_3813E0 v;
    s32 rgb4[4];
    s32 clr2[4];
    u8 *target;
    TargetHealth *target_info;
    f32 max_health, health, radius, size;
    s32 i;
    if (hero.f1430 == 0 && hero.f1464 == 0.0f) return;
    if (hero.f1430 != (s32)hero.f1460) {
        approach_float(&hero.f1464, 0.0f, D_001D57D4 * 0.020000001f);
        if (hero.f1464 <= 0.0f) hero.f1460 = (u8 *)hero.f1430;
    } else if (hero.f1430 != 0 && hero.f1464 < 1.0f) {
        approach_float(&hero.f1464, 1.0f, D_001D57D4 * 0.020000001f);
        hero.f1468 = ((f32 (*)(f32, f32))angle_add)(hero.f1468, D_001D5808 * 0.017453292f * 0.020000001f);
    }
    hero.f1468 = ((f32 (*)(f32, f32))angle_add)(hero.f1468, D_001D5808 * 0.017453292f * 0.020000001f);
    target = hero.f1460;
    if (target == 0) return;
    if (hero.f1464 == 0.0f) return;
    health = 0.0f;
    target_info = moby_damage_record(target);
    max_health = health;
    if (target_info != 0) {
        vec_set_length((s32)&v, (s32)(target + 0xE0), target_info->f10);
        vec_add_ab(&v, &v, target + 0x10);
        max_health = (f32)target_info->h4;
        health = target_info->f0;
    } else {
        v = *(V4_3813E0 *)(target + 0x10);
    }
    radius = 0.75f;
    world_to_screen(scr, &v);
    pos[0] = (scr[0] - (f32)front_screen_offset_x_003856B8) * 0.0625f;
    pos[1] = (scr[1] - (f32)front_screen_offset_y_003856B8) * 0.0625f;
    if (target_info != 0) radius = target_info->f10;
    if (radius > 2.0f) radius = 2.0f;
    size = fast_atan2(vec_distance(front_camera_views, target + 0x10), radius) * D_001D57C8;
    if (size > D_001D57CC) size = D_001D57CC;
    else if (size < D_001D57D0) size = D_001D57D0;
    for (i = 0; i < 3; i++) {
        f32 ring_angle, ring_size;
        long tex;
        s32 rgba;
        switch (i) {
        case 0: ring_angle = hero.f1468; break;
        case 1: ring_angle = -hero.f1468; break;
        case 2: default: ring_angle = D_001D5804 * 0.017453292f; break;
        }
        tex = fx_tex0(i + 0x33);
        rgba = ((s32 (*)(s32, s32, f32))colour_lerp)((&D_001D57E8)[i], (&D_001D57D8)[i], hero.f1464);
        ring_size = (((&D_001D57F8)[i] - 1.0f) * (1.0f - hero.f1464) + 1.0f) * size;
        hud_sprite(pos[0], pos[1], ring_size, ring_size, ring_angle, 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        hud_sprite(pos[0], pos[1], ring_size, ring_size, ((f32 (*)(f32, f32))angle_add)(ring_angle, 1.5707964f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        hud_sprite(pos[0], pos[1], ring_size, ring_size, ((f32 (*)(f32, f32))angle_add)(ring_angle, 3.1415927f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        hud_sprite(pos[0], pos[1], ring_size, ring_size, angle_sub(ring_angle, 1.5707964f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
    }
    if (max_health != 0.0f) {
        long x, y;
        f32 arc_half;
        f32 health_end;
        s32 rgba;
        clr2[0] = D_001D5810;
        clr2[1] = D_001D5814;
        clr2[2] = D_001D5818;
        clr2[3] = D_001D581C;
        rgba = ((s32 (*)(s32, s32, f32))colour_lerp)(D_001D5828 & 0xFFFFFF, D_001D5828, hero.f1464);
        rgb4[3] = rgba;
        rgb4[2] = rgba;
        rgb4[1] = rgba;
        rgb4[0] = rgba;
        x = (s32)scr[0];
        y = (s32)scr[1];
        arc_half = D_001D5834 * fast_atan2(D_001D5830, max_health);
        hud_arc(x, y, (s32)(size * (f32)D_001D5820), (s32)(size * (f32)D_001D5824), rgb4, clr2, D_001D580C, 0x10, arc_half, -arc_half);
        rgba = ((s32 (*)(s32, s32, f32))colour_lerp)(D_001D582C & 0xFFFFFF, D_001D582C, hero.f1464);
        rgb4[3] = rgba;
        rgb4[2] = rgba;
        rgb4[1] = rgba;
        rgb4[0] = rgba;
        health_end = arc_half - (arc_half + arc_half) * (health / max_health);
        hud_arc(x, y, (s32)(size * (f32)D_001D5820), (s32)(size * (f32)D_001D5824), rgb4, clr2, D_001D580C, 0x10, arc_half, health_end);
    }
}
/* localdecomp:end func_003856B8 */

LINKER_REMNANT("asm/remnants", func_00385D20);

/* localdecomp:start func_00385D28 */
typedef struct {
    u8 p0[0x20];
    u8 b20;
} HudSpriteOwner;

typedef struct {
    u8 p0[0x10];
    f32 f10;
    u8 p14[0xC];
    HudSpriteOwner *f20;
    u8 b24;
    u8 b25;
    u8 p26[0xA];
    f32 f30, f34;
    u8 p38[8];
} QueuedHudSprite;

typedef struct {
    QueuedHudSprite e[14];
    s32 n;
} HudSpriteQueue;

extern HudSpriteQueue D_00224BC0_00385D28;
extern s32 hero_state[];
extern s32 D_001D5B98;
extern s32 front_screen_width_00385D28, front_screen_height_00385D28;
extern s32 front_screen_offset_x_00385D28, front_screen_offset_y_00385D28;
extern void lock_reticle(void);
extern void world_to_screen(f32 *, void *);
extern void reticle_marker_draw(HudSprite *, f32, f32);

/* Draws the reticle, then the queued HUD sprites that belong to view a and whose owner object is
   still alive; each is placed either at a projected world position or at a fraction of the
   screen size. Hero state 0x74 discards the queue instead. The queue is emptied afterwards
   unless D_001D5B98 is set. */
void reticle_markers_draw(s32 view) {
    f32 screen_pos[2];
    s32 i;
    QueuedHudSprite *sprite;

    if (hero_state[0] == 0x74) {
        D_00224BC0_00385D28.n = 0;
        return;
    }

    lock_reticle();
    if (D_00224BC0_00385D28.n == 0) return;

    for (i = 0; i < D_00224BC0_00385D28.n; i++) {
        sprite = &D_00224BC0_00385D28.e[i];
        if (sprite->b25 != view || sprite->f20 == 0 ||
            sprite->f20->b20 == 0xFE || sprite->f20->b20 == 0xFD)
            continue;

        if (sprite->b24 != 0) {
            world_to_screen(screen_pos, sprite);
            screen_pos[0] = (screen_pos[0] - (f32)front_screen_offset_x_00385D28) * 0.0625f;
            screen_pos[1] = (screen_pos[1] - (f32)front_screen_offset_y_00385D28) * 0.0625f;
        } else {
            screen_pos[0] = (f32)front_screen_width_00385D28 * sprite->f30;
            screen_pos[1] = (f32)front_screen_height_00385D28 * sprite->f34;
        }

        if (D_001D5B98 != 0) sprite->f10 *= 0.75f;
        reticle_marker_draw((HudSprite *)sprite, screen_pos[0], screen_pos[1]);
    }

    if (D_001D5B98 == 0) D_00224BC0_00385D28.n = 0;
}
/* localdecomp:end func_00385D28 */

/* PAL candidate for `fog_update_from_volume` (frontbin).
 *
 * Started from the US draft (rac3-uya-decomp func_00381C18, commit 13cf5c5). The US
 * matched it only with @ps2as; here the file's own flags must produce the retail bytes.
 *
 * Retail reaches the seven globals with `lui`/`%lo`, rematerialised at each store
 * (`lui $at, %hi(addr)` + `sb`/`swc1` `%lo(addr)($at)`): the assembler's expansion. A plain
 * sized `extern u8`/`extern f32` would give the `$gp` form and an unsized one gcc's own split,
 * so each is declared sized with an `.extern X, 16` hint (see the block).
 */

/* localdecomp:start func_00385EF0 */
typedef struct {
    u8 p0[0x50];
    s32 f50;
    s32 c0;
    s32 c1;
    f32 f5C, f60, f64, f68;
    f32 f6C, f70, f74, f78;
    u8 p7C[4];
} EnvFogVolume;
extern EnvFogVolume front_env_volume_table[];
extern s32 find_camera_environment_region(void *, f32 *, s32 *);
/* Retail stores these through `lui $at`: the assembler's expansion of a store to a global it
   does not know to be small (SN's single-pass Ps2EeAs had not seen their sizes yet). Each is
   declared sized (gcc leaves the store to the assembler as one macro) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). */
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
__asm__(".extern D_001D9C44, 16");
__asm__(".extern D_001D9C45, 16");
__asm__(".extern D_001D9C46, 16");
__asm__(".extern D_001D9C48, 16");
__asm__(".extern D_001D9C4C, 16");
__asm__(".extern D_001D9C50, 16");
__asm__(".extern D_001D9C54, 16");

/* Sets the fog color, distances and intensities for position pos: if it lies in an environment
   volume that has fog, blends that volume's two fog settings by how far through it pos is.
   Otherwise the current values are kept. */
void fog_update_from_volume(void *pos) {
    f32 blend;
    s32 idx;
    EnvFogVolume *volume;
    u32 weight1, weight0;
    s32 c0, c1;
    f32 inv_blend;
    u32 a, b;
    u32 r1, r0, g1, g0, b1, b0;
    f32 p6C, p5C, p74, p64, p70, p60, p78, p68;

    if (find_camera_environment_region(pos, &blend, &idx) == 0) {
        return;
    }
    volume = &front_env_volume_table[idx];
    if (!(volume->f50 & 2)) {
        return;
    }
    weight1 = (s32)(blend * 255.0f);
    weight0 = 255 - weight1;
    inv_blend = 1.0f - blend;
    c1 = volume->c1;
    c0 = volume->c0;
    r1 = (c1 & 0xFF) * weight1;
    g1 = ((c1 >> 8) & 0xFF) * weight1;
    b1 = (c1 >> 16) & 0xFF;
    r0 = (c0 & 0xFF) * weight0;
    g0 = ((c0 >> 8) & 0xFF) * weight0;
    b0 = (c0 >> 16) & 0xFF;
    p6C = volume->f6C * blend;
    p5C = volume->f5C * inv_blend;
    p74 = volume->f74 * blend;
    p64 = volume->f64 * inv_blend;
    p70 = volume->f70 * blend;
    p60 = volume->f60 * inv_blend;
    p78 = volume->f78 * blend;
    p68 = volume->f68 * inv_blend;
    a = (s32)(r1 + r0) >> 8;
    b = (s32)(g1 + g0) >> 8;
    fog_color_b = (s32)(b1 * weight1 + b0 * weight0) >> 8;
    fog_color_r = a;
    fog_color_g = b;
    fog_near_distance = (p6C + p5C) * 1024.0f;
    fog_far_distance = (p74 + p64) * 1024.0f;
    fog_near_intensity = 255.0f - (p70 + p60) * 255.0f;
    fog_far_intensity = 255.0f - (p78 + p68) * 255.0f;
}
/* localdecomp:end func_00385EF0 */

LINKER_REMNANT("asm/remnants", func_00386068);

typedef struct { u8 p0[0x140]; f32 f140, f144, f148; } S_222340_381DD0;
typedef struct { u8 p0[0x1A0]; f32 f1A0, f1A4; u8 p1A8[0x220 - 0x1A8]; f32 f220; } S_225980_381DD0;
extern S_222340_381DD0 front_render_camera_003860A8;
extern S_225980_381DD0 front_render_view_003860A8;
extern void mat4_identity();
extern void mat4_multiply();
extern void vec_scale(f32 *, void *, f32);
extern void vec4_transform();
/* localdecomp:start func_003860A8 */
typedef struct {
    float unk0;
    float unk4;
    float unk8;
} ScreenPoint279BD8_3860A8;
typedef struct {
    char pad_0[0x30];
    float v30;
    float v34;
    float v38;
    char pad_3C[4];
    float v40;
    char pad_44[0x3C];
    char blk80[0x0C];
    float v8C;
    float v90;
    float v94;
    float v98;
    float v9C;
} Locals279BD8_3860A8;


/* Projects a world position to the screen: writes x and y in 1/16 pixel units and the depth
   divided by 1024 into the three floats at the first argument. */
void world_to_screen(f32 *screen_out_f, void *world_pos)
{
    ScreenPoint279BD8_3860A8 *screen_out = (ScreenPoint279BD8_3860A8 *)screen_out_f;
    Locals279BD8_3860A8 L;
    float scale;
    float y;
    float x;
    mat4_identity(&L);
    L.v30 = -front_render_camera_003860A8.f140 * 1024.0f;
    L.v34 = -front_render_camera_003860A8.f144 * 1024.0f;
    L.v38 = -front_render_camera_003860A8.f148 * 1024.0f;
    mat4_multiply(&L.v40, (char *)&front_render_camera_003860A8 + 0x40, &L);
    vec_scale((f32 *)&L.blk80, world_pos, 1024.0f);
    L.v8C = 1.0f;
    vec4_transform(&L.v90, &L.blk80, &L.v40);
    scale = front_render_view_003860A8.f220 / L.v9C;
    x = L.v90 * scale + front_render_view_003860A8.f1A0;
    y = L.v94 * scale + front_render_view_003860A8.f1A4;
    screen_out->unk8 = L.v98 * 0.0009765625f;
    L.v90 = x;
    L.v94 = y;
    screen_out->unk0 = x * 16.0f;
    screen_out->unk4 = y * 16.0f;
}
/* localdecomp:end func_003860A8 */

LINKER_REMNANT("asm/remnants", func_003861E8);

typedef struct { f32 x, y, z, w; } V_381F18;
typedef union { u128_t q; V_381F18 v; } Q_381F18;
extern u8 front_render_camera_003861F0[];
extern u8 front_render_view_003861F0[];
extern u8 D_00225B80[];
extern u8 mirror_mode_enabled_003861F0;
extern void vec3_cross();
extern void vec4_scale_003861F0(void *, void *, f32);
/* localdecomp:start func_003861F0 */
extern EnvFogVolume front_env_volume_table_003861F0[];
extern u8 fog_color_r_003861F0, fog_color_g, fog_color_b;
extern f32 fog_near_distance_003861F0, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 func_003CD1D8_003862D0(void *, f32 *, s32 *);
typedef struct { u8 p0[0x140]; f32 f140, f144, f148; } S_222340_381DD0_003861F0;
typedef struct { u8 p0[0x1A0]; f32 f1A0, f1A4; u8 p1A8[0x220 - 0x1A8]; f32 f220; } S_225980_381DD0_003861F0;
extern S_222340_381DD0_003861F0 front_render_camera_00386488;
extern S_225980_381DD0_003861F0 front_render_view_00386488;
extern void func_0038D680();
extern void mat4_multiply_003861F0();
extern void vec_scale_003861F0(f32 *, void *, f32);
extern void func_0038D408();

typedef struct { f32 x, y, z, w; } V_381F18_003861F0;
typedef union { u128_t q; V_381F18_003861F0 v; } Q_381F18_003861F0;
extern u8 front_render_camera_003861F0_003861F0[];
extern u8 front_render_view_003861F0_003861F0[];
extern u8 D_00225B80_003861F0[];
extern u8 mirror_mode_enabled_003861F0_003861F0;
extern void vec3_cross_003861F0();
extern void vec4_scale_003861F0_003861F0(void *, void *, f32);
/* Rebuilds the renderer's view matrices from the camera position and axes at `front_render_camera`: makes
   the view rotation, combines it with the projection matrices, applies the screen offset, and
   saves the rotation and scaled camera position to D_00225B80. If `mirror_mode_enabled` is set, the second
   camera axis is first recomputed as a cross product of the other two. */
void view_matrices_update(void) {
    Q_381F18_003861F0 axes[4];
    f32 *view;
    f32 sx, sy, sz;
    u8 *proj;
    if (mirror_mode_enabled_003861F0_003861F0 != 0) {
        vec3_cross_003861F0(front_render_camera_003861F0_003861F0 + 0x170, front_render_camera_003861F0_003861F0 + 0x180, front_render_camera_003861F0_003861F0 + 0x160);
    }
    axes[0].q = *(u128_t *)(front_render_camera_003861F0_003861F0 + 0x160);
    axes[1].q = *(u128_t *)(front_render_camera_003861F0_003861F0 + 0x170);
    axes[2].q = *(u128_t *)(front_render_camera_003861F0_003861F0 + 0x180);
    view = (f32 *)front_render_camera_003861F0_003861F0;
    view[0] = -axes[1].v.x;
    view[4] = -axes[1].v.y;
    view[8] = -axes[1].v.z;
    view[1] = -axes[2].v.x;
    view[5] = -axes[2].v.y;
    view[9] = -axes[2].v.z;
    view[2] = axes[0].v.x;
    view[6] = axes[0].v.y;
    view[10] = axes[0].v.z;
    view[15] = 1.0f;
    view[12] = 0;
    view[13] = 0;
    view[14] = 0;
    view[3] = 0;
    view[7] = 0;
    view[11] = 0;
    mat4_multiply_003861F0(front_render_camera_003861F0_003861F0 + 0x40, front_render_view_003861F0_003861F0 + 0xC0, view);
    mat4_multiply_003861F0(front_render_camera_003861F0_003861F0 + 0x80, front_render_view_003861F0_003861F0 + 0x100, view);
    proj = front_render_view_003861F0_003861F0;
    sx = *(f32 *)(proj + 0x1A0);
    sy = *(f32 *)(proj + 0x1A4);
    sz = *(f32 *)(proj + 0x1A8);
    view[32] += view[35] * sx;
    view[33] += view[35] * sy;
    view[34] += view[35] * sz;
    view[36] += view[39] * sx;
    view[37] += view[39] * sy;
    view[38] += view[39] * sz;
    view[40] += view[43] * sx;
    view[41] += view[43] * sy;
    view[42] += view[43] * sz;
    view[44] += view[47] * sx;
    view[45] += view[47] * sy;
    view[46] += view[47] * sz;
    mat4_multiply_003861F0(front_render_camera_003861F0_003861F0 + 0xC0, front_render_view_003861F0_003861F0 + 0x140, view);
    vec4_scale_003861F0_003861F0(front_render_camera_003861F0_003861F0 + 0x100, front_render_view_003861F0_003861F0 + 0x140, *(f32 *)(proj + 0x1C0));
    vec4_scale_003861F0_003861F0(front_render_camera_003861F0_003861F0 + 0x110, front_render_view_003861F0_003861F0 + 0x150, *(f32 *)(proj + 0x1C4));
    *(u128_t *)((u8 *)view + 0x120) = *(u128_t *)(proj + 0x160);
    *(u128_t *)((u8 *)view + 0x130) = *(u128_t *)(proj + 0x170);
    mat4_multiply_003861F0(front_render_camera_003861F0_003861F0 + 0x100, front_render_camera_003861F0_003861F0 + 0x100, view);
    *(u128_t *)(D_00225B80_003861F0 + 0x00) = *(u128_t *)(front_render_camera_003861F0_003861F0 + 0x00);
    *(u128_t *)(D_00225B80_003861F0 + 0x10) = *(u128_t *)(front_render_camera_003861F0_003861F0 + 0x10);
    *(u128_t *)(D_00225B80_003861F0 + 0x20) = *(u128_t *)(front_render_camera_003861F0_003861F0 + 0x20);
    vec_scale_003861F0((f32 *)(D_00225B80_003861F0 + 0x30), front_render_camera_003861F0_003861F0 + 0x140, 1024.0f);
    *(f32 *)(D_00225B80_003861F0 + 0x3C) = 1024.0f;
}
/* localdecomp:end func_003861F0 */

/* localdecomp:start func_003864C0 */
typedef struct {
    u8 pad[0x450];
    s32 f450;
} E_3821E8;

typedef struct {
    u8 p0[0x228];
    f32 f228;
    f32 f22C;
    u8 p230[8];
    f32 f238;
    f32 f23C;
    u8 p240[0x10];
    s32 f250;
    s32 f254;
    s32 f258;
} FogRenderView;

extern u8 front_camera_views_003864C0[];
extern FogRenderView front_render_view;
extern u8 front_underwater_fog_red, front_underwater_fog_green, front_underwater_fog_blue;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 front_underwater_fog_near_distance, front_underwater_fog_far_distance, front_underwater_fog_near_intensity, front_underwater_fog_far_intensity;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 D_001DA5D0, D_001D9C58;
extern void view_projection_setup();

/* Copies the fog color, distances and intensities into the renderer, using the underwater set
   when the player's camera is underwater and the current level set otherwise, then rebuilds the
   renderer state. */
void fog_apply(s32 player) {
    s32 c;

    if (((E_3821E8 *)(player * 0x460 + (s32)front_camera_views_003864C0))->f450 != 0) {
        front_render_view.f250 = front_underwater_fog_red;
        front_render_view.f254 = front_underwater_fog_green;
        front_render_view.f258 = front_underwater_fog_blue;
        front_render_view.f228 = front_underwater_fog_near_distance;
        front_render_view.f22C = front_underwater_fog_far_distance;
        front_render_view.f238 = front_underwater_fog_near_intensity;
        front_render_view.f23C = front_underwater_fog_far_intensity;
        c = 0x40000;
    } else {
        front_render_view.f250 = fog_color_r;
        front_render_view.f254 = fog_color_g;
        front_render_view.f258 = fog_color_b;
        front_render_view.f228 = fog_near_distance;
        front_render_view.f22C = fog_far_distance;
        front_render_view.f238 = fog_near_intensity;
        front_render_view.f23C = fog_far_intensity;
        c = 0x7D0000;
    }

    D_001DA5D0 = c;
    view_projection_setup();
    D_001D9C58 = 0;
}
/* localdecomp:end func_003864C0 */

extern u8 *front_occlusion_grid[];
/* localdecomp:start func_003865A0 */
extern unsigned char *front_occlusion_grid_003865A0 __attribute__((section(".sdata")));


/* Looks up cell (x, y, z) in the sparse three-level grid at `front_occlusion_grid` (z first, then y, then
   x). Returns the address of the cell's 0x80-byte record, or 0 when the cell is outside the grid
   or empty. */
int occlusion_cell_lookup(int cell_x, int cell_y, int cell_z)
{
    unsigned char *grid = front_occlusion_grid_003865A0;
    unsigned char *cells = grid + *(int *)grid;
    unsigned short *node = (unsigned short *)(grid + 4);
    int i2;
    int i1;
    int i0;
    i2 = cell_z - node[0];
    if (i2 < 0) return 0;
    if (!(i2 < node[1])) return 0;
    if (!node[i2 + 2]) return 0;
    node = (unsigned short *)(grid + node[i2 + 2] * 4);
    i1 = cell_y - node[0];
    if (i1 < 0) return 0;
    if (!(i1 < node[1])) return 0;
    if (!node[i1 + 2]) return 0;
    node = (unsigned short *)(grid + node[i1 + 2] * 4);
    i0 = cell_x - node[0];
    if (i0 < 0 || !(i0 < node[1])) return 0;
    if (node[i0 + 2] == 0xFFFF) return 0;
    return (int)(cells + node[i0 + 2] * 128);
}
/* localdecomp:end func_003865A0 */

/* localdecomp:start func_00386678 */
extern s32 occlusion_cell_lookup();
/* Looks up two grid cells, trying first (x0, y0, z0) if frac is below 0.5 and (x1, y1, z1)
   otherwise, and the other one if that is empty. The result of the last lookup is left as the
   return value. */
void occlusion_cell_lookup_pair(s32 x0, s32 y0, s32 z0, s32 x1, s32 y1, s32 z1, f32 frac) {
    s32 other_x;
    s32 other_y;
    s32 other_z;

    if (frac < 0.5f) {
        /* The empty argument list passes x0, y0 and z0 straight through in their registers. */
        if (((s32 (*)())occlusion_cell_lookup)() == 0) {
            other_x = x1;
            other_y = y1;
            other_z = z1;
            goto block_5;
        }
    } else if (((s32 (*)())occlusion_cell_lookup)(x1, y1, z1) == 0) {
        other_x = x0;
        other_y = y0;
        other_z = z0;
block_5:
        ((s32 (*)())occlusion_cell_lookup)(other_x, other_y, other_z);
    }
}
/* localdecomp:end func_00386678 */

typedef struct { u8 pad[0x140]; f32 x, y, z; } S_382458;
typedef struct { f32 x, y, z, w; u8 d[1][0x80]; } G_382458;
extern S_382458 front_render_camera;
extern G_382458 *front_occlusion_octant_table, *front_occlusion_direction_table, *front_occlusion_direction_table_alt;
extern u8 *front_occlusion_last_cells[2];
extern s32 front_occlusion_cell_missing;
extern s32 visibility_fallback_mode_00386730;
extern s32 front_view_index;
extern u8 front_occlusion_merged_mask[];
extern s32 front_occlusion_mask[];
extern void fill_words();
extern void zero_qwords();
extern void or_qwords();
extern f32 vec_distance_xy();
extern f32 fast_atan2(f32, f32);
/* localdecomp:start func_00386730 */
extern void occlusion_cell_lookup_pair(s32, s32, s32, s32, s32, s32, f32);

/* Fills the visibility mask at `front_occlusion_mask` for the camera position, using the grid cell (4 units
   per side) that holds it. Without one, it ORs together the neighboring cells, or falls back as
   `visibility_fallback_mode` says: last cell found, everything visible, or a table picked by the camera's
   direction from a center point. The last bit is always set. */
s32 occlusion_mask_update(void) {
    f32 center[4];
    f32 rel[4];
    s32 x = front_render_camera.x * 0.25f;
    s32 y = front_render_camera.y * 0.25f;
    s32 z = front_render_camera.z * 0.25f;
    u8 *mask = (u8 *)occlusion_cell_lookup(x, y, z);
    if (mask != 0) {
        front_occlusion_cell_missing = 0;
        copy_qwords(front_occlusion_mask, mask, 0x80);
        front_occlusion_last_cells[front_view_index] = mask;
    } else {
        front_occlusion_cell_missing = 1;
        if (visibility_fallback_mode_00386730 == 0) {
            s32 a = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))occlusion_cell_lookup_pair)(x - 1, y, z, x + 1, y, z, front_render_camera.x * 0.25f - x);
            s32 b = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))occlusion_cell_lookup_pair)(x, y - 1, z, x, y + 1, z, front_render_camera.y * 0.25f - y);
            s32 c = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))occlusion_cell_lookup_pair)(x, y, z - 1, x, y, z + 1, front_render_camera.z * 0.25f - z);
            if (a != 0 || b != 0 || c != 0) {
                zero_qwords(front_occlusion_merged_mask, 0x80);
                if (a != 0) or_qwords(front_occlusion_merged_mask, front_occlusion_merged_mask, a, 0x80);
                if (b != 0) or_qwords(front_occlusion_merged_mask, front_occlusion_merged_mask, b, 0x80);
                if (c != 0) or_qwords(front_occlusion_merged_mask, front_occlusion_merged_mask, c, 0x80);
                mask = front_occlusion_merged_mask;
                front_occlusion_last_cells[front_view_index] = mask;
                copy_qwords(front_occlusion_mask, mask, 0x80);
            }
        }
        if (mask == 0) {
            switch (visibility_fallback_mode_00386730) {
            /* One mask per octant around the table's center. */
            case 2:
                if (front_occlusion_octant_table != 0) {
                    G_382458 *table = front_occlusion_octant_table;
                    s32 a = front_render_camera.x - table->x > 0.0f;
                    s32 b = front_render_camera.y - table->y > 0.0f;
                    s32 c = front_render_camera.z - table->z > 0.0f;
                    copy_qwords(front_occlusion_mask, table->d[c + b * 2 + a * 4], 0x80);
                    break;
                }
                goto case0;
            /* One mask per direction from the center: 64 azimuth steps of 64 elevation steps. */
            case 3:
                if (front_occlusion_direction_table != 0) {
                    s32 idx = 0;
                    center[0] = front_occlusion_direction_table->x;
                    center[1] = front_occlusion_direction_table->y;
                    center[2] = front_occlusion_direction_table->z;
                    center[3] = 0.0f;
                    rel[0] = front_render_camera.x - center[0];
                    rel[1] = front_render_camera.y - center[1];
                    rel[2] = front_render_camera.z - center[2];
                    rel[3] = 0.0f;
                    if (rel[0] > 0.0f && rel[1] > 0.0f) {
                        idx = (s32)(fast_atan2(rel[0], rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = vec_distance_xy(&front_render_camera.x, center);
                    } else if (rel[0] <= 0.0f && rel[1] > 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(fast_atan2(rel[1], 0.0f - rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = vec_distance_xy(front_published_camera, center);
                        }
                    } else if (rel[0] < 0.0f && rel[1] < 0.0f) {
                        idx = (s32)(fast_atan2(0.0f - rel[0], 0.0f - rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = 0.0f - vec_distance_xy(front_published_camera, center);
                    } else if (rel[0] >= 0.0f && rel[1] < 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(fast_atan2(0.0f - rel[1], rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = 0.0f - vec_distance_xy(front_published_camera, center);
                        }
                    }
                    if (rel[2] > 0.0f && rel[0] > 0.0f) {
                        idx += (s32)(fast_atan2(rel[2], rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] <= 0.0f && rel[0] > 0.0f) {
                        idx += 0x10;
                        if (rel[2] != 0.0f) idx += (s32)(fast_atan2(rel[0], 0.0f - rel[2]) * 32.0f / 3.1415927f);
                    } else if (rel[2] < 0.0f && rel[0] <= 0.0f) {
                        idx += 0x20;
                        if (rel[0] != 0.0f) idx += (s32)(fast_atan2(0.0f - rel[2], 0.0f - rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] >= 0.0f && rel[0] < 0.0f) {
                        idx += 0x30;
                        if (rel[2] != 0.0f) idx += (s32)(fast_atan2(0.0f - rel[0], rel[2]) * 32.0f / 3.1415927f);
                    }
                    copy_qwords(front_occlusion_mask, front_occlusion_direction_table->d[idx], 0x80);
                    break;
                }
            case0:
            case 0:
                if (front_occlusion_last_cells[front_view_index] != 0) {
                    copy_qwords(front_occlusion_mask, front_occlusion_last_cells[front_view_index], 0x80);
                    break;
                }
            case 1:
                fill_words(front_occlusion_mask, -1, 0x80);
                break;
            case 4:
                if (front_occlusion_direction_table_alt != 0) {
                    s32 idx = 0;
                    center[0] = front_occlusion_direction_table_alt->x;
                    center[1] = front_occlusion_direction_table_alt->y;
                    center[2] = front_occlusion_direction_table_alt->z;
                    center[3] = 0.0f;
                    rel[0] = front_render_camera.x - center[0];
                    rel[1] = front_render_camera.y - center[1];
                    rel[2] = front_render_camera.z - center[2];
                    rel[3] = 0.0f;
                    if (rel[0] > 0.0f && rel[1] > 0.0f) {
                        idx = (s32)(fast_atan2(rel[0], rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = vec_distance_xy(&front_render_camera.x, center);
                    } else if (rel[0] <= 0.0f && rel[1] > 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(fast_atan2(rel[1], 0.0f - rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = vec_distance_xy(front_published_camera, center);
                        }
                    } else if (rel[0] < 0.0f && rel[1] < 0.0f) {
                        idx = (s32)(fast_atan2(0.0f - rel[0], 0.0f - rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = 0.0f - vec_distance_xy(front_published_camera, center);
                    } else if (rel[0] >= 0.0f && rel[1] < 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(fast_atan2(0.0f - rel[1], rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = 0.0f - vec_distance_xy(front_published_camera, center);
                        }
                    }
                    if (rel[2] > 0.0f && rel[0] > 0.0f) {
                        idx += (s32)(fast_atan2(rel[2], rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] <= 0.0f && rel[0] > 0.0f) {
                        idx += 0x10;
                        if (rel[2] != 0.0f) idx += (s32)(fast_atan2(rel[0], 0.0f - rel[2]) * 32.0f / 3.1415927f);
                    } else if (rel[2] < 0.0f && rel[0] <= 0.0f) {
                        idx += 0x20;
                        if (rel[0] != 0.0f) idx += (s32)(fast_atan2(0.0f - rel[2], 0.0f - rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] >= 0.0f && rel[0] < 0.0f) {
                        idx += 0x30;
                        if (rel[2] != 0.0f) idx += (s32)(fast_atan2(0.0f - rel[0], rel[2]) * 32.0f / 3.1415927f);
                    }
                    copy_qwords(front_occlusion_mask, front_occlusion_direction_table_alt->d[idx], 0x80);
                } else if (front_occlusion_last_cells[front_view_index] != 0) {
                    copy_qwords(front_occlusion_mask, front_occlusion_last_cells[front_view_index], 0x80);
                } else {
                    fill_words(front_occlusion_mask, -1, 0x80);
                }
                break;
            }
        }
    }
    {
        u8 *mask_bytes = (u8 *)front_occlusion_mask;
        mask_bytes[0x7F] |= 0x80;
    }
}
/* localdecomp:end func_00386730 */

extern s32 occlusion_mask_update();
extern void fill_words();
extern s32 front_occlusion_mode;
extern s32 front_occlusion_mask[];
/* localdecomp:start func_00387218 */
__asm__(".extern D_001D9D54, 16");
extern s32 front_occlusion_mode;
extern s32 front_occlusion_mask[];

extern void fill_words(void *, s32, s32);
extern s32 occlusion_mask_update(void);

/* Updates the visibility mask according to `front_occlusion_mode`: 0 marks everything visible, 2 computes it
   from the camera position, and any other value leaves it alone. */
void occlusion_update(void)
{
    if (front_occlusion_mode == 0) {
        fill_words(front_occlusion_mask, -1, 0x80);
    } else if (front_occlusion_mode == 2) {
        occlusion_mask_update();
    }
}
/* localdecomp:end func_00387218 */


/* localdecomp:start func_00387268 */
typedef struct {
    u8 p0[0x150];
    u16 f150, f152;
} DisplaySizeView;

extern DisplaySizeView front_display_settings_00387268;

typedef struct {
    u8 p0[0xA0]; f32 fA0; f32 fA4; u8 pA8[8]; f32 fB0;
    u8 pB4[0x1A0 - 0xB4]; f32 f1A0; f32 f1A4;
    u8 p1A8[0x210 - 0x1A8]; f32 f210; f32 f214; f32 f218; f32 f21C;
    u8 p220[8]; f32 f228; f32 f22C; u8 p230[8]; f32 f238; f32 f23C;
    s32 f240; s32 f244; s32 f248; s32 f24C; u8 p250[0x18]; s32 f268;
} ViewConstantsBlock;

extern ViewConstantsBlock front_render_view_00387268;
extern s32 front_screen_width_00387268, front_screen_height_00387268;
extern s32 screen_center_x_00387268, screen_center_y_00387268;
extern s32 front_screen_offset_x_00387268, front_screen_offset_y_00387268;
extern s32 front_screen_gs_right_00387268, front_screen_gs_bottom_00387268;

/* Derives the screen center and GS offsets from the display width and height, and resets the
   renderer's projection, clip and fog constants to their defaults. */
void screen_params_init(void) {
    front_screen_width_00387268 = (s16)front_display_settings_00387268.f150;
    front_screen_height_00387268 = (s16)front_display_settings_00387268.f152;
    screen_center_x_00387268 = front_screen_width_00387268 >> 1;
    screen_center_y_00387268 = front_screen_height_00387268 >> 1;
    front_screen_offset_x_00387268 = (0x800 - screen_center_x_00387268) << 4;
    front_screen_offset_y_00387268 = (0x800 - screen_center_y_00387268) << 4;
    front_screen_gs_right_00387268 = (screen_center_x_00387268 + 0x800) << 4;
    front_screen_gs_bottom_00387268 = (screen_center_y_00387268 + 0x800) << 4;
    front_render_view_00387268.fA0 = 32.0f;
    front_render_view_00387268.fA4 = 1048576.0f;
    front_render_view_00387268.fB0 = 0.62f;
    front_render_view_00387268.f210 = (f32)front_screen_width_00387268 * 0.5f;
    front_render_view_00387268.f214 = (f32)front_screen_height_00387268 * 0.5f;
    front_render_view_00387268.f1A0 = 2048.0f;
    front_render_view_00387268.f1A4 = 2048.0f;
    front_render_view_00387268.f218 = front_render_view_00387268.f210 * 4.0f;
    front_render_view_00387268.f21C = front_render_view_00387268.f214 * 4.0f;
    front_render_view_00387268.f22C = 524288.0f;
    front_render_view_00387268.f238 = 255.0f;
    front_render_view_00387268.f244 = front_screen_width_00387268 - 1;
    front_render_view_00387268.f24C = front_screen_height_00387268 - 1;
    front_render_view_00387268.f228 = 0.0f;
    front_render_view_00387268.f23C = 0.0f;
    front_render_view_00387268.f240 = 0;
    front_render_view_00387268.f248 = 0;
    front_render_view_00387268.f268 = 0;
}
/* localdecomp:end func_00387268 */

/* localdecomp:start func_003873C0 */
/* from rac2-decomp's func_0027AB40 */
typedef int Q_003873C0 __attribute__((mode(TI)));
typedef union { Q_003873C0 q; f32 f[4]; s32 i[4]; } V_003873C0;
typedef struct {
    s32 fog_color; s32 unk4; s32 unk8; s32 unkC;     /* 0x00 */
    V_003873C0 regs[5];                               /* 0x10 */
    V_003873C0 gif[4];                                /* 0x60 */
    f32 near_clip, far_clip, aspect_x, aspect_y;      /* 0xA0 */
    V_003873C0 fov;                                   /* 0xB0 */
    f32 proj[16];                                     /* 0xC0 */
    f32 proj2[16];                                    /* 0x100 */
    f32 proj3[16];                                    /* 0x140 */
    V_003873C0 inverse_screen_scale;                  /* 0x180 */
    V_003873C0 screen_scale;                          /* 0x190 */
    V_003873C0 screen_bias;                           /* 0x1A0 */
    V_003873C0 inverse_projection_scale;              /* 0x1B0 */
    V_003873C0 viewport_aspect;                       /* 0x1C0 */
    V_003873C0 inverse_viewport_aspect;               /* 0x1D0 */
    V_003873C0 aspect_scale;                          /* 0x1E0 */
    V_003873C0 clip_scale;                            /* 0x1F0 */
    V_003873C0 clip_distances;                        /* 0x200 */
    f32 half_width, half_height, scr_x, scr_y;        /* 0x210 */
    f32 fog_mul, fog_add, fog_near_dist, fog_far_dist; /* 0x220 */
    f32 fog_slope, fog_base, fog_near_int, fog_far_int; /* 0x230 */
    u8 pad240[0x28];
    s32 f268;                                         /* 0x268 */
} S_003873C0;
typedef struct { s32 pal; u8 pad4[0xA9]; u8 fAD; } P_003873C0;
typedef struct { u8 pad[0x28]; s32 mul, max, far_int, near_int; u8 pad38[8]; V_003873C0 scale, bias; } F_003873C0;
typedef struct { u8 pad[0x10]; s32 mul, far_int, near_int; u8 pad1c[0x44]; V_003873C0 constants[3]; u8 pad90[0x10]; s32 x, y; } T_003873C0;

extern S_003873C0 front_render_view_003873C0;
extern P_003873C0 game_settings_003873C0;
extern s32 D_001D5B98;
extern s32 game_mode;
extern V_003873C0 D_00225BC0[4];
extern f32 D_001D9A10[];
extern f32 D_00335D50[];
extern f32 D_001D7B10;
__asm__(".extern D_001D7B10, 16");
extern F_003873C0 D_00335150;
extern F_003873C0 D_00335100;
extern T_003873C0 D_00334F00;
extern f32 D_001D75A0[4];
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern void tfrag_build_distance_blend_table(void);
extern void copy_memory_aligned();

/* Recomputes the view's derived values from its field of view, screen size and fog range: the
   vertical field of view (adjusted for PAL and widescreen), the clip scales, the fog ramp and
   the projection matrices. It then copies the results into the constant blocks that the
   renderers read. */
void view_projection_setup(void) {
    S_003873C0 *view;
    S_003873C0 *clip_view;
    f32 depth_scale;
    f32 depth_bias;
    f32 horizontal_clip_scale;
    f32 vertical_clip_scale;
    f32 fog_distance_range;
    f32 fog_intensity_range;
    f32 fog_distance_slope;
    f32 near_clip;
    f32 far_clip;
    f32 fog_multiplier;
    f32 projection_fog_multiplier;
    f32 horizontal_fov;
    f32 vertical_fov;
    f32 viewport_width;
    f32 viewport_height;
    s32 near_bits;
    s32 far_bits;
    s32 mul_bits;

    depth_scale = -8388080.0f;
    depth_bias = 8388112.0f;
    if (game_settings_003873C0.pal != 0) {
        front_render_view_003873C0.fov.f[1] = front_render_view_003873C0.fov.f[0] * 0.756f;
    } else {
        front_render_view_003873C0.fov.f[1] = front_render_view_003873C0.fov.f[0] * 0.775f;
    }
    if (game_settings_003873C0.fAD || (D_001D5B98 == 1 && front_render_view_003873C0.f268 != 0)) {
        front_render_view_003873C0.fov.f[1] /= 1.3333333f;
    }
    view = &front_render_view_003873C0;
    view->aspect_x = view->scr_x / view->half_width;
    view->aspect_y = view->scr_y / view->half_height;
    view->fov.f[2] = 1.0f / fast_cos(fast_atan2(1.0f, view->fov.f[0]));
    view->fov.f[3] = 1.0f / fast_cos(fast_atan2(1.0f, view->fov.f[1]));
    horizontal_clip_scale = 1.0f / fast_cos(fast_atan2(1.0f, view->fov.f[0] * view->aspect_x));
    vertical_clip_scale = 1.0f / fast_cos(fast_atan2(1.0f, view->fov.f[1] * view->aspect_y));
    horizontal_clip_scale /= view->fov.f[2];
    vertical_clip_scale /= view->fov.f[3];
    horizontal_clip_scale += vertical_clip_scale;
    horizontal_clip_scale *= 0.5f;
    if (game_mode == 2 && view->fov.f[0] < 0.62f)
        horizontal_clip_scale *= 1.15f;
    clip_view = &front_render_view_003873C0;
    clip_view->aspect_scale.f[2] = 1.0f / clip_view->aspect_x;
    clip_view->aspect_scale.f[3] = 1.0f / clip_view->aspect_y;
    clip_view->clip_scale.f[0] = clip_view->fov.f[2];
    clip_view->clip_scale.f[1] = clip_view->fov.f[3];
    clip_view->clip_scale.f[2] = horizontal_clip_scale;
    clip_view->clip_distances.f[0] = clip_view->far_clip;
    clip_view->clip_distances.f[1] = clip_view->near_clip;
    clip_view->aspect_scale.f[0] = clip_view->aspect_x;
    clip_view->aspect_scale.f[1] = clip_view->aspect_y;
    D_00225BC0[0].q = clip_view->fov.q;
    D_00225BC0[1].q = clip_view->aspect_scale.q;
    D_00225BC0[2].q = clip_view->clip_scale.q;
    D_00225BC0[3].q = clip_view->clip_distances.q;

    if (clip_view->fog_far_dist < clip_view->fog_near_dist + 1024.0f)
        clip_view->fog_far_dist = clip_view->fog_near_dist + 1024.0f;

    far_bits = *(s32 *)&clip_view->fog_far_int;
    near_bits = *(s32 *)&clip_view->fog_near_int;
    fog_distance_range = clip_view->fog_far_dist - clip_view->fog_near_dist;
    fog_intensity_range = clip_view->fog_far_int - clip_view->fog_near_int;
    fog_multiplier = fog_intensity_range * clip_view->near_clip / fog_distance_range;
    fog_distance_slope = fog_intensity_range / (fog_distance_range / 1024.0f);
    clip_view->fog_add =
        (clip_view->fog_near_int * clip_view->fog_far_dist - clip_view->fog_far_int * clip_view->fog_near_dist) /
        fog_distance_range;
    clip_view->fog_slope = fog_distance_slope;
    clip_view->fog_base = clip_view->fog_near_int - clip_view->fog_near_dist / 1024.0f * fog_distance_slope;
    clip_view->fog_mul = fog_multiplier;
    D_001D7B10 = fog_multiplier;
    D_00335D50[0] = fog_multiplier;
    D_001D9A10[0] = fog_multiplier;
    mul_bits = *(s32 *)&clip_view->fog_mul;
    D_00334F00.mul = mul_bits;
    D_00334F00.far_int = far_bits;
    D_00334F00.near_int = near_bits;
    D_00335100.mul = mul_bits;
    D_00335100.far_int = far_bits;
    D_00335100.near_int = near_bits;
    D_00335150.mul = mul_bits;
    D_00335150.far_int = far_bits;
    D_00335150.near_int = near_bits;
    D_00335100.max = 0x437EFFFF;
    D_00335150.max = 0x437EFFFF;
    tfrag_build_distance_blend_table();

    near_clip = clip_view->near_clip;
    far_clip = clip_view->far_clip;
    horizontal_fov = clip_view->fov.f[0];
    vertical_fov = clip_view->fov.f[1];
    viewport_width = clip_view->half_width;
    viewport_height = clip_view->half_height;
    projection_fog_multiplier = clip_view->fog_mul;
    D_001D75A0[0] = 0.5f / 210000.0f;
    D_001D75A0[1] = -0.5f / 210000.0f;
    D_001D75A0[2] = 0.5f;
    D_001D75A0[3] = viewport_width / (horizontal_fov * 210000.0f);
    clip_view->proj[0] = viewport_width / (horizontal_fov * near_clip);
    clip_view->proj[1] = 0.0f;
    clip_view->proj[2] = 0.0f;
    clip_view->proj[3] = 0.0f;
    clip_view->proj[4] = 0.0f;
    clip_view->proj[5] = viewport_height / (vertical_fov * near_clip);
    clip_view->proj[6] = 0.0f;
    clip_view->proj[7] = 0.0f;
    clip_view->proj[8] = 0.0f;
    clip_view->proj[9] = 0.0f;
    clip_view->proj[10] = (far_clip + near_clip) / (near_clip * (far_clip - near_clip)) * depth_scale;
    clip_view->proj[11] = 1.0f / near_clip * projection_fog_multiplier;
    clip_view->proj[12] = 0.0f;
    clip_view->proj[13] = 0.0f;
    clip_view->proj[14] = -2.0f * near_clip * far_clip / (near_clip * (far_clip - near_clip)) * depth_scale;
    clip_view->proj[15] = 0.0f;
    copy_memory_aligned(clip_view->proj2, clip_view->proj, 0x40);
    clip_view->proj2[11] = 1.0f / clip_view->near_clip;
    copy_memory_aligned(clip_view->proj3, clip_view->proj2, 0x40);
    clip_view->proj3[0] /= clip_view->scr_x;
    clip_view->proj3[5] /= clip_view->scr_y;
    clip_view->proj3[10] /= depth_scale;
    clip_view->proj3[14] /= depth_scale;
    clip_view->inverse_screen_scale.f[0] = 1.0f / clip_view->scr_x;
    clip_view->inverse_screen_scale.f[1] = 1.0f / clip_view->scr_y;
    clip_view->inverse_screen_scale.f[2] = 1.0f / depth_scale;
    clip_view->inverse_screen_scale.f[3] = 1.0f / clip_view->fog_mul;
    clip_view->screen_scale.f[0] = clip_view->scr_x;
    clip_view->screen_scale.f[1] = clip_view->scr_y;
    clip_view->screen_scale.f[2] = depth_scale;
    clip_view->screen_scale.f[3] = clip_view->fog_mul;
    clip_view->inverse_projection_scale.f[0] = clip_view->scr_x / clip_view->proj[0];
    clip_view->inverse_projection_scale.f[1] = clip_view->scr_y / clip_view->proj[5];
    clip_view->inverse_projection_scale.f[2] = depth_scale / clip_view->proj[10];
    clip_view->inverse_projection_scale.f[3] = clip_view->fog_mul;
    clip_view->screen_bias.f[2] = depth_bias;
    clip_view->screen_bias.f[3] = clip_view->fog_add;
    clip_view->viewport_aspect.f[0] = clip_view->scr_x / clip_view->half_width;
    clip_view->viewport_aspect.f[1] = clip_view->scr_y / clip_view->half_height;
    clip_view->viewport_aspect.f[2] = 1.0f;
    clip_view->viewport_aspect.f[3] = 1.0f;
    clip_view->inverse_viewport_aspect.f[0] = 1.0f / clip_view->viewport_aspect.f[0];
    clip_view->inverse_viewport_aspect.f[1] = 1.0f / clip_view->viewport_aspect.f[1];
    clip_view->inverse_viewport_aspect.f[2] = 1.0f;
    clip_view->inverse_viewport_aspect.f[3] = 1.0f;
    clip_view->fog_color = *(s32 *)&clip_view->fog_far_int;
    clip_view->unk4 = 0x103E4000;
    clip_view->unk8 = 0xE;
    clip_view->unkC = 0;

    clip_view->gif[0].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[0].i[1] = 0x303E4000;
    clip_view->gif[0].i[2] = 0x412;
    clip_view->gif[0].i[3] = 0x303EC000;
    clip_view->gif[1].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[1].i[1] = 0x302E4000;
    clip_view->gif[1].i[2] = 0x412;
    clip_view->gif[1].i[3] = 0x302EC000;
    clip_view->gif[2].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[2].i[1] = 0x20364000;
    clip_view->gif[2].i[2] = 0x41;
    clip_view->gif[2].i[3] = 0;
    clip_view->gif[3].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[3].i[1] = 0x20264000;
    clip_view->gif[3].i[2] = 0x41;
    clip_view->gif[3].i[3] = 0;
    clip_view->regs[0].q = clip_view->gif[0].q;
    clip_view->regs[1].q = clip_view->viewport_aspect.q;
    clip_view->regs[2].q = clip_view->inverse_screen_scale.q;
    clip_view->regs[3].q = clip_view->screen_scale.q;
    clip_view->regs[4].q = clip_view->screen_bias.q;
    D_00334F00.constants[0].q = clip_view->screen_bias.q;
    D_00334F00.constants[1].q = clip_view->inverse_screen_scale.q;
    D_00334F00.constants[2].q = clip_view->screen_scale.q;
    D_00334F00.x = clip_view->viewport_aspect.i[0];
    D_00334F00.y = clip_view->viewport_aspect.i[1];
    D_00335150.scale.q = clip_view->screen_scale.q;
    D_00335150.bias.q = clip_view->screen_bias.q;
}
/* localdecomp:end func_003873C0 */

/* localdecomp:start func_00387B18 */
typedef struct { s32 display, depth, draw, tex_base, f10, f14, f18, f1C, f20; } VramLayout;
typedef struct { u8 pad[0x150]; s16 display_width, display_height, psm, fbp0, storage_width, storage_height; } DisplayBufferSettings;
typedef struct { s32 x0, x1, y0, y1; } ScissorRect;
typedef struct { u8 pad[0x240]; ScissorRect scissor; } ScissorRenderView;
typedef struct {
    unsigned long pad0[2];
    unsigned long frame1, pad18, frame2, pad28, zbuf1, pad38, zbuf2, pad48, xyoffset1, pad58, xyoffset2;
} FrontDrawEnv;
typedef struct { u8 b[0x60]; } LoadImagePacket;

extern VramLayout front_vram_layout_00387B18 __asm__("D_001A1ED0");
extern DisplayBufferSettings front_display_settings_00387B18 __asm__("D_001CFEC0");
extern s32 game_settings[];
extern s32 display_wide_buffer_enabled; __asm__(".extern D_001D5520, 16");
extern FrontDrawEnv draw_env_packet_00387B18 __asm__("D_00142120");
extern unsigned long D_001422F0[];
extern unsigned long D_00142360[];
extern unsigned long scissor_packet[];
extern u8 front_vram_clear_buffer[];
extern s32 front_vram_next_free; __asm__(".extern D_001D4BB0, 16");
extern s32 front_vram_free_start; __asm__(".extern D_001D4BB4, 16");
typedef struct { s32 width, height, half_width, half_height, left, top, right, bottom; } ScreenExtent;
extern ScreenExtent front_screen_width_00387B18 __asm__("D_001D4BC0") __attribute__((section(".sdata")));
extern void flush_cache_syscall(s32);
extern s32 WaitGsPathsIdle(s32, s32);
extern void sceGsSetDefLoadImage(LoadImagePacket *, s16, s16, s16, s16, s16, s16, s16);
extern void sceGsExecLoadImage(LoadImagePacket *, u8 *);
extern void gfx_init_buffers(s32, s32, s32, s32, s32, s32);
extern void gfx_put_draw_env(void);
extern void queue_clear_packet(s32);
extern void display_env_apply(void);
extern void fill_words(void *, s32, s32);
extern void screen_effects_init(void);

/* the front end's copy of func_L39_00587A30 (from rac2-decomp's func_0027B440, SetPalMode) */
/* Sets up the video mode: chooses the video memory addresses of the frame, depth and texture
   areas for PAL (or for `display_wide_buffer_enabled`), derives the screen size and GS offsets, and fills the
   scissor, frame and depth registers of the draw environment. A nonzero clear also zeroes video
   memory in 32 by 32 blocks. */
void front_video_mode_setup(s32 clear) {
    LoadImagePacket load_image;
    s32 block_count;
    s32 i;
    unsigned long zbuf;
    unsigned long frame;

    flush_cache_syscall(0);
    if (game_settings[0] != 0) {
        front_vram_layout_00387B18.draw = 0x100000;
        front_vram_layout_00387B18.depth = 0x1E0000;
        front_vram_layout_00387B18.display = 0;
        front_vram_layout_00387B18.tex_base = 0x2C0000;
        gfx_init_buffers(0x200, 0x1C0, 0x200, 0x200, 4, 0);
    } else if (display_wide_buffer_enabled != 0) {
        front_vram_layout_00387B18.draw = 0x118000;
        front_vram_layout_00387B18.depth = 0x1E8000;
        front_vram_layout_00387B18.display = 0;
        front_vram_layout_00387B18.tex_base = 0x2C0000;
        gfx_init_buffers(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    } else {
        front_vram_layout_00387B18.draw = 0x118000;
        front_vram_layout_00387B18.depth = 0x1E8000;
        front_vram_layout_00387B18.display = 0;
        front_vram_layout_00387B18.tex_base = 0x2C0000;
        gfx_init_buffers(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
    }
    front_vram_layout_00387B18.f10 = front_vram_layout_00387B18.tex_base;
    front_vram_layout_00387B18.f14 = front_vram_layout_00387B18.tex_base + 0x1000;
    front_vram_layout_00387B18.f18 = front_vram_layout_00387B18.tex_base + 0x1400;
    front_vram_layout_00387B18.f1C = front_vram_layout_00387B18.tex_base + 0x1800;
    front_vram_layout_00387B18.f20 = front_vram_layout_00387B18.tex_base + 0x1C00;
    front_screen_width_00387B18.width = front_display_settings_00387B18.display_width;
    front_screen_width_00387B18.height = front_display_settings_00387B18.display_height;
    front_screen_width_00387B18.half_width = front_screen_width_00387B18.width >> 1;
    front_screen_width_00387B18.half_height = front_screen_width_00387B18.height >> 1;
    front_screen_width_00387B18.left = (0x800 - front_screen_width_00387B18.half_width) << 4;
    front_screen_width_00387B18.top = (0x800 - front_screen_width_00387B18.half_height) << 4;
    front_screen_width_00387B18.right = (front_screen_width_00387B18.half_width + 0x800) << 4;
    front_screen_width_00387B18.bottom = (front_screen_width_00387B18.half_height + 0x800) << 4;
    ((ScissorRenderView *)&front_render_view)->scissor.x0 = 0;
    ((ScissorRenderView *)&front_render_view)->scissor.x1 = front_screen_width_00387B18.width - 1;
    ((ScissorRenderView *)&front_render_view)->scissor.y0 = 0;
    ((ScissorRenderView *)&front_render_view)->scissor.y1 = front_screen_width_00387B18.height - 1;
    frame = (front_vram_layout_00387B18.depth >> 13) | ((unsigned long)(front_screen_width_00387B18.width >> 6) << 16);
    draw_env_packet_00387B18.frame1 = frame;
    zbuf = (front_vram_layout_00387B18.draw >> 13) | 0x1000000;
    draw_env_packet_00387B18.frame2 = frame;
    draw_env_packet_00387B18.xyoffset1 = front_screen_width_00387B18.left | ((unsigned long)front_screen_width_00387B18.top << 32);
    draw_env_packet_00387B18.zbuf1 = zbuf;
    draw_env_packet_00387B18.zbuf2 = zbuf;
    draw_env_packet_00387B18.xyoffset2 = front_screen_width_00387B18.left | ((unsigned long)front_screen_width_00387B18.top << 32);
    scissor_packet[2] = ((ScissorRenderView *)&front_render_view)->scissor.x0 | ((unsigned long)((ScissorRenderView *)&front_render_view)->scissor.x1 << 16) | ((unsigned long)((ScissorRenderView *)&front_render_view)->scissor.y0 << 32) | ((unsigned long)((ScissorRenderView *)&front_render_view)->scissor.y1 << 48);
    D_00142360[0] = zbuf | ((unsigned long)0x8000 << 17);
    D_001422F0[0] = zbuf;
    scissor_packet[4] = ((ScissorRenderView *)&front_render_view)->scissor.x0 | ((unsigned long)((ScissorRenderView *)&front_render_view)->scissor.x1 << 16) | ((unsigned long)((ScissorRenderView *)&front_render_view)->scissor.y0 << 32) | ((unsigned long)((ScissorRenderView *)&front_render_view)->scissor.y1 << 48);
    if (clear) {
        front_vram_next_free = front_vram_layout_00387B18.tex_base;
        front_vram_free_start = front_vram_layout_00387B18.tex_base;
        flush_cache_syscall(0);
        WaitGsPathsIdle(0, 0);
        flush_cache_syscall(0);
        gfx_put_draw_env();
        queue_clear_packet(0);
        flush_cache_syscall(0);
        WaitGsPathsIdle(0, 0);
        display_env_apply();
        fill_words(front_vram_clear_buffer, 0, 0x1000);
        block_count = (front_display_settings_00387B18.storage_width * front_display_settings_00387B18.storage_height) >> 10;
        for (i = 0; i < block_count; i++) {
            sceGsSetDefLoadImage(&load_image, i << 4, 1, 0, 0, 0, 32, 32);
            flush_cache_syscall(0);
            sceGsExecLoadImage(&load_image, front_vram_clear_buffer);
            WaitGsPathsIdle(0, 0);
        }
    }
    screen_effects_init();
}
/* localdecomp:end func_00387B18 */

/* PAL: `reset_draw_queues` zeroes a set of globals.  Retail reaches the twelve
   word-sized ones through lui $at, %hi(X) + sw $zero, %lo(X)($at), the
   assembler's expansion of a store to a global it does not know to be small;
   an unsized symbol would be split by gcc itself into lui $reg / sw %lo($reg)
   with a register of its own, so they are declared sized with an `.extern X, 16` hint (see the block).  The three bytes and the last word are
   small data and go through $gp. */

extern u8 front_banded_overlay_active, D_001D58C0, front_screen_fill;
extern s32 flat_surface_enabled;

/* localdecomp:start func_00387EF0 */
extern u8 front_banded_overlay_active, D_001D58C0, front_screen_fill;
extern s32 flat_surface_enabled;
/* Stored through `lui $at` in retail, as in `fog_update_from_volume`: declared sized, then with a section
   attribute that keeps gcc's `.extern` size hint out of the assembly. */
extern s32 front_draw_callback_count, front_early_draw_callback_count, front_pre_moby_draw_callback_count, front_draw_callback2_count, front_frame_draw_callback_count, front_flat_decal_count;
extern s32 front_letterbox_requested, front_letterbox_height, visibility_fallback_mode, D_001D99D4, D_001D99D8, surface_height_hook_active;
__asm__(".extern D_001D5884, 1");
__asm__(".extern D_001D58C0, 1");
__asm__(".extern D_001D58D0, 1");
__asm__(".extern D_001D9C08, 16");
__asm__(".extern D_001D9C10, 16");
__asm__(".extern D_001D9C14, 16");
__asm__(".extern D_001D9C0C, 16");
__asm__(".extern D_001D9C38, 16");
__asm__(".extern D_001D9C40, 16");
__asm__(".extern D_001D9BDC, 16");
__asm__(".extern D_001D9BE0, 16");
__asm__(".extern D_001D9D50, 16");
__asm__(".extern D_001D99D4, 16");
__asm__(".extern D_001D99D8, 16");
__asm__(".extern D_001D99C0, 16");
/* Zeroes the draw callback counts, the flags of the optional screen overlays and a few related
   frame globals. */
void reset_draw_queues(void) {
    front_draw_callback_count = 0;
    front_early_draw_callback_count = 0;
    front_pre_moby_draw_callback_count = 0;
    front_draw_callback2_count = 0;
    front_frame_draw_callback_count = 0;
    front_flat_decal_count = 0;
    front_letterbox_requested = 0;
    front_letterbox_height = 0;
    front_banded_overlay_active = 0;
    D_001D58C0 = 0;
    front_screen_fill = 0;
    visibility_fallback_mode = 0;
    D_001D99D4 = 0;
    D_001D99D8 = 0;
    surface_height_hook_active = 0;
    flat_surface_enabled = 0;
}
/* localdecomp:end func_00387EF0 */

/* localdecomp:start func_00387F68 */
extern u32 *front_dma_cursor_00387F68;
__asm__(".extern D_001DA050_g, 4");
extern u32 *front_dma_cursor_g;
extern u8 gfx_frame_start_packet[];
extern u8 draw_env_packet[];
extern long scissor_packet_00387F68[];
typedef struct { u8 p0[0x240]; s32 f240, f244, f248, f24C, f250, f254, f258; } S_225980_3838C0;
extern S_225980_3838C0 front_render_view_00387F68;
extern void copy_memory_aligned();
extern void packet_set_gs_register(s32, unsigned long);
/* Appends the commands that start a frame's drawing to the DMA chain: the data at `gfx_frame_start_packet`,
   the draw environment at `draw_env_packet`, the view's scissor rectangle for both drawing contexts and
   the view's fog color. */
void queue_frame_setup(void) {
    front_dma_cursor_00387F68[0] = 0x30000013;
    front_dma_cursor_00387F68[1] = (u32)gfx_frame_start_packet;
    front_dma_cursor_00387F68[2] = 0;
    front_dma_cursor_00387F68[3] = 0x50000013;
    front_dma_cursor_00387F68 += 4;
    front_dma_cursor_00387F68[0] = 0x30000009;
    front_dma_cursor_00387F68[1] = (u32)draw_env_packet;
    front_dma_cursor_00387F68[2] = 0;
    front_dma_cursor_00387F68[3] = 0x50000009;
    front_dma_cursor_00387F68 += 4;
    front_dma_cursor_00387F68[0] = 0x10000003;
    front_dma_cursor_00387F68[1] = 0;
    front_dma_cursor_00387F68[2] = 0;
    front_dma_cursor_00387F68[3] = 0x50000003;
    scissor_packet_00387F68[2] = (long)front_render_view_00387F68.f240 | ((long)front_render_view_00387F68.f244 << 16) | ((long)front_render_view_00387F68.f248 << 32) | ((long)front_render_view_00387F68.f24C << 48);
    front_dma_cursor_00387F68 += 4;
    scissor_packet_00387F68[4] = (long)front_render_view_00387F68.f240 | ((long)front_render_view_00387F68.f244 << 16) | ((long)front_render_view_00387F68.f248 << 32) | ((long)front_render_view_00387F68.f24C << 48);
    copy_memory_aligned(front_dma_cursor_00387F68, scissor_packet_00387F68, 0x30);
    front_dma_cursor_g = (u32 *)((u8 *)front_dma_cursor_00387F68 + 0x30);
    packet_set_gs_register(0x3D, (long)front_render_view_00387F68.f250 | ((long)front_render_view_00387F68.f254 << 8) | ((long)front_render_view_00387F68.f258 << 16));
    packet_set_gs_register(0x51, 0);
}
/* localdecomp:end func_00387F68 */


/* localdecomp:start func_00388138 */
extern unsigned long gfx_display_register_values[];
/* Writes the display registers of the GS (the chip's video output) from the three values at
   `gfx_display_register_values`, using the same framebuffer and display settings for both read circuits. */
void set_display_registers(void) {
    *(volatile unsigned long *)0x120000E0 = 0;
    *(volatile unsigned long *)0x12000000 = 0xFFA1;
    *(volatile unsigned long *)0x12000020 = gfx_display_register_values[0];
    *(volatile unsigned long *)0x12000070 = gfx_display_register_values[1];
    *(volatile unsigned long *)0x12000090 = gfx_display_register_values[1];
    *(volatile unsigned long *)0x12000080 = gfx_display_register_values[2];
    *(volatile unsigned long *)0x120000A0 = gfx_display_register_values[2];
    *(volatile unsigned long *)0x120000D0 = 0;
}
/* localdecomp:end func_00388138 */

extern void render_target_begin(s32, s32, s32, s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void gfx_draw_center_mask_rect(s32, s32);
/* localdecomp:start func_003881B0 */
extern void render_target_begin(s32, s32, s32, s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void gfx_draw_center_mask_rect(s32, s32);
/* Redirects drawing to an offscreen texture of 2^width_log2 by 2^height_log2 pixels at the top
   of video memory, then draws over a 256 by 256 area, probably to clear it. */
void begin_texture_render(s32 width_log2, s32 height_log2) {
    s32 size_log2 = width_log2 + height_log2;
    if (size_log2 > 16) {
        size_log2 = 16;
    }
    render_target_begin(width_log2, height_log2, ((0x3FF000 - (4 << size_log2)) >> 13) << 13, 1);
    packet_set_gs_register(0x47, 0x30000);
    packet_set_gs_register(0x42, 0x8000000044UL);
    gfx_draw_center_mask_rect(0x100, 0x100);
    packet_set_gs_register(0x42, 0x8000000044UL);
}
/* localdecomp:end func_003881B0 */

/* localdecomp:start func_00388238 */
extern void gfx_put_draw_env(void);
/* Switches drawing back to the normal draw environment, for example after rendering into a
   texture. */
void restore_draw_environment(void) {
    gfx_put_draw_env();
}
/* localdecomp:end func_00388238 */

/* localdecomp:start func_00388258 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00388258;
typedef struct { V_00388258 pos[4]; s32 rgba[4]; f32 uv[4][2]; long clamp, tex, tex1, alpha; } P_00388258;
typedef struct { u8 p0[0x24]; f32 uv_scale_x, uv_scale_y; u8 p2C[8]; f32 glint_speed, glint_position; s32 glint_delay; } O_00388258;
extern f32 D_001D59B0, D_001D59B4, D_001D59BC;
extern s32 D_001D59B8;
extern f32 D_001D5948, D_001D5958;
extern f32 D_001D594C, D_001D5950, D_001D5954, D_001D595C, D_001D5960, D_001D5964;
__asm__(".extern D_001D59B0, 4");
__asm__(".extern D_001D59B4, 4");
__asm__(".extern D_001D59B8, 4");
__asm__(".extern D_001D59BC, 4");
__asm__(".extern D_001D5948, 4");
__asm__(".extern D_001D5958, 4");
extern V_00388258 front_camera_views_00388258;
extern s32 timer_tick(void *);
extern void math_lerp_vec4_00388258(V_00388258 *, V_00388258, V_00388258, f32);
extern void vec3_cross_00388258(V_00388258 *, V_00388258, V_00388258);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern f32 lerp(f32, f32, f32);
extern void fx_quad_draw(void *, s32, s32);
extern s32 rand_int(s32 lo, s32 hi);
/* Draws a textured band across the surface spanned by the four corners, lifted slightly towards
   the camera, and slides it along by the object's speed; probably a glint sweeping over a
   screen. When the band reaches the end it wraps around and waits a random delay, and nothing is
   drawn while that timer runs. */
void draw_screen_glint(void *display_ptr, void *corners_ptr, long tex) {
    O_00388258 *display = display_ptr;
    V_00388258 *corners = corners_ptr;
    P_00388258 packet;
    V_00388258 point_a, point_b;
    V_00388258 normal, to_camera;
    f32 lift, facing;
    if (timer_tick(&display->glint_delay) == 0) {
        return;
    }
    packet.tex1 = 0xFF90UL << 32 | 0x260;
    packet.tex = tex;
    packet.clamp = 5;
    packet.alpha = 0x8000UL << 24 | 0x44;
    packet.rgba[3] = D_001D59B8;
    packet.rgba[2] = D_001D59B8;
    packet.rgba[1] = D_001D59B8;
    packet.rgba[0] = D_001D59B8;
    point_a = corners[0]; point_b = corners[1];
    math_lerp_vec4_00388258(&packet.pos[0], point_a, point_b, display->glint_position - D_001D59B0);
    point_a = corners[0]; point_b = corners[1];
    math_lerp_vec4_00388258(&packet.pos[1], point_a, point_b, display->glint_position + D_001D59B0);
    point_a = corners[2]; point_b = corners[3];
    math_lerp_vec4_00388258(&packet.pos[2], point_a, point_b, display->glint_position - D_001D59B0);
    point_a = corners[2]; point_b = corners[3];
    math_lerp_vec4_00388258(&packet.pos[3], point_a, point_b, display->glint_position + D_001D59B0);
    {
        vu0_q q0, q1, q2, q3, edge_a, edge_b;
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(corners[1]));
        __asm__("lqc2 %0, %1" : "=j"(q0) : "m"(corners[0]));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(corners[2]));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(edge_a) : "j"(q1), "j"(q0));
        __asm__("lqc2 %0, %1" : "=j"(q3) : "m"(corners[0]));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(edge_b) : "j"(q2), "j"(q3));
        __asm__("sqc2 %1, %0" : "=m"(point_a) : "j"(edge_a));
        __asm__("sqc2 %1, %0" : "=m"(point_b) : "j"(edge_b));
    }
    vec3_cross_00388258(&normal, point_a, point_b);
    vec_sub_ba(&to_camera, &front_camera_views_00388258, &corners[0]);
    facing = vec3_dot(&normal, &to_camera);
    lift = D_001D59BC;
    if (!(facing > 0.0f)) {
        lift = -lift;
    }
    vec_set_length((s32)&normal, (s32)&normal, lift);
    vec_add_ab(&packet.pos[0], &packet.pos[0], &normal);
    vec_add_ab(&packet.pos[1], &packet.pos[1], &normal);
    vec_add_ba(&packet.pos[2], &packet.pos[2], &normal);
    vec_add_ab(&packet.pos[3], &packet.pos[3], &normal);
    packet.uv[0][0] = display->uv_scale_x * D_001D5948 + 0.5f + D_001D59B4;
    packet.uv[1][0] = display->uv_scale_x * D_001D594C + 0.5f + D_001D59B4;
    packet.uv[2][0] = display->uv_scale_x * D_001D5950 + 0.5f - D_001D59B4;
    packet.uv[3][0] = display->uv_scale_x * D_001D5954 + 0.5f - D_001D59B4;
    packet.uv[0][1] = display->uv_scale_y * lerp(D_001D5958, D_001D595C, display->glint_position - D_001D59B0) + 0.5f;
    packet.uv[1][1] = display->uv_scale_y * lerp(D_001D595C, D_001D5958, display->glint_position - D_001D59B0) + 0.5f;
    packet.uv[2][1] = display->uv_scale_y * lerp(D_001D5960, D_001D5964, display->glint_position - D_001D59B0) + 0.5f;
    packet.uv[3][1] = display->uv_scale_y * lerp(D_001D5964, D_001D5960, display->glint_position - D_001D59B0) + 0.5f;
    fx_quad_draw(&packet, 0, 0);
    display->glint_position += display->glint_speed;
    if (display->glint_speed > 0.0f) {
        if (display->glint_position >= 1.0f - D_001D59B0) {
            display->glint_position -= 1.0f;
            display->glint_delay = (rand_int(30, 120) * 5 + 2) / 6;
        }
        if (display->glint_position < D_001D59B0) {
            display->glint_position = D_001D59B0;
        }
    } else {
        if (display->glint_position <= D_001D59B0) {
            display->glint_position += 1.0f;
            display->glint_delay = (rand_int(30, 120) * 5 + 2) / 6;
        }
        if (display->glint_position >= 1.0f - D_001D59B0) {
            display->glint_position = 1.0f - D_001D59B0;
        }
    }
}
/* localdecomp:end func_00388258 */

typedef int Q_383BB0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_383BB0;
typedef struct { V_383BB0 pos[4]; s32 rgba[4]; f32 uv[4][2]; long a, tex, c, d; } P_383BB0;
typedef struct { u8 p0[0x24]; f32 f24, f28; u8 p2C[8]; f32 f34, f38; s32 f3C; } O_383BB0;
extern f32 D_001D59B0_00383BB0, D_001D59B4_00383BB0, D_001D59BC_00383BB0;
extern s32 D_001D59B8_00383BB0;
extern f32 D_001D5948_00383BB0, D_001D594C_00383BB0, D_001D5950_00383BB0, D_001D5954_00383BB0;
extern f32 D_001D5958_00383BB0, D_001D595C_00383BB0, D_001D5960_00383BB0, D_001D5964_00383BB0;
extern V_383BB0 front_camera_views_00383BB0;
extern s32 timer_tick(void *);
extern void math_lerp_vec4_00383BB0(V_383BB0 *, V_383BB0, V_383BB0, f32);
extern void vec3_cross_00383BB0(V_383BB0 *, V_383BB0, V_383BB0);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern f32 lerp(f32, f32, f32);
extern void fx_quad_draw();
/* localdecomp:start func_003886B0 */
typedef int Q_003886B0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003886B0;
typedef struct { u8 p[0x34]; u16 flags; u8 tail[0xCA]; } M_003886B0;
typedef struct {
    u128_t pos;
    f32 rot[4];
    Q_003886B0 *verts;
    f32 uv_scale_x, uv_scale_y;
    s32 panel_count;
    s32 has_glint;
    u8 p34[0xC];
    M_003886B0 *mobys[4];
} O_003886B0;
typedef struct { u8 p[0x50]; O_003886B0 *obj; } C_003886B0;
typedef struct { Q_003886B0 pos[4]; s32 rgba[4]; f32 uv[4][2]; long clamp, tex, tex1, alpha; } P_003886B0;
extern C_003886B0 moby_display_holder_003886B0;
extern f32 front_render_view_003886B0[];
extern V_003886B0 D_002FF580_003886B0[];
extern V_003886B0 D_001D5970_003886B0[] __attribute__((section(".sdata")));
extern V_003886B0 D_001D5980_003886B0[] __attribute__((section(".sdata")));
extern V_003886B0 D_001D5990_003886B0[] __attribute__((section(".sdata")));
extern V_003886B0 D_001D59A0_003886B0[] __attribute__((section(".sdata")));
extern f32 D_001D5948_003886B0[] __attribute__((section(".sdata")));
extern f32 D_001D5958_003886B0[] __attribute__((section(".sdata")));
extern s32 D_001D59C0;
__asm__(".extern D_001D59C0, 4");
__asm__(".extern D_001D5970_003886B0, 4");
__asm__(".extern D_001D5980_003886B0, 4");
__asm__(".extern D_001D5990_003886B0, 4");
__asm__(".extern D_001D59A0_003886B0, 4");
__asm__(".extern D_001D5948_003886B0, 4");
__asm__(".extern D_001D5958_003886B0, 4");
extern s32 moby_array_begin;
__asm__(".extern D_001DA49C_003886B0, 16");
extern long offscreen_target_tex0;
__asm__(".extern D_001D4C30_003886B0, 16");
extern void func_00381C98_003886B0(void);
extern s32 func_00381CA0(void);
extern void moby_draw_setup(void);
extern void moby_clear_scratch_table(void);
extern void moby_save_scratch_table(void);
extern void moby_restore_scratch_table(void);
extern void moby_draw_finish(void);
extern void moby_draw_all(void);
extern void moby_pack_render_fields(u8 *, s32, s32, s32, s32);
extern void moby_draw_list(s32, s32);
extern void func_0012FF40(void *);
extern void func_00130088(void *, void *, f32);
extern void func_00130130(void *, void *, f32);
extern void func_0012FFE0(void *, void *, f32);
extern void draw_screen_glint(void *, void *, long);
extern void packet_add_texflush_tex0(void);
extern void view_projection_setup();
extern void begin_texture_render(s32, s32);
extern void restore_draw_environment(void);
extern void view_matrices_update(void);

/* a vector assignment (the vector type's copy) */
static __inline__ void qcopy_003886B0(Q_003886B0 *dst, Q_003886B0 *src) { *dst = *src; }

/* Draws the mobys, and when `moby_display_holder` holds a display object, renders that object's up to four
   mobys from its own viewpoint into an offscreen texture and draws the texture on its panels.
   The mobys are flagged while the rest of the scene is drawn, probably to hide them there, and
   the camera is restored afterwards. */
void draw_moby_display(void) {
    M_003886B0 moby_copies[4];
    f32 saved_camera_matrix[16];
    union { u128_t q; f32 f[4]; } saved_camera_pos;
    f32 view_matrix[16];
    P_003886B0 packet;
    O_003886B0 *display;
    M_003886B0 *moby;
    M_003886B0 *copy;
    s32 i, moby_count, first_vertex, panel, corner;
    f32 saved_fov;

    func_00381C98_003886B0();
    display = moby_display_holder_003886B0.obj;
    if (display != 0) {
        moby_draw_setup();
        moby_count = 0;
        moby_clear_scratch_table();
        moby_save_scratch_table();
        for (i = 0; i < 4; i++) {
            moby = display->mobys[i];
            if (moby != 0) {
                moby_pack_render_fields((u8 *)moby, 0x404040, 14, 0, 0);
                moby_count++;
                moby->flags |= 1;
            } else {
                break;
            }
        }
        moby_draw_list(moby_array_begin, -1);
        for (i = 0; i < 4; i++) {
            moby = display->mobys[i];
            if (moby != 0) {
                moby->flags &= ~1;
            } else {
                break;
            }
        }
        copy_qwords(saved_camera_matrix, &front_published_camera[2], 0x40);
        saved_camera_pos.q = front_published_camera[0];
        saved_fov = front_render_view_003886B0[0xB0 / 4];
        ((void (*)(s32, s32, f32))begin_texture_render)(8, 8, 1.0f);
        func_0012FF40(view_matrix);
        func_00130088(view_matrix, view_matrix, display->rot[0]);
        func_00130130(view_matrix, view_matrix, display->rot[1]);
        func_0012FFE0(view_matrix, view_matrix, display->rot[2]);
        copy_qwords(&front_published_camera[2], view_matrix, 0x40);
        front_published_camera[0] = display->pos;
        view_matrices_update();
        D_002FF580_003886B0[0] = D_001D5970_003886B0[0];
        D_002FF580_003886B0[2] = D_001D5980_003886B0[0];
        D_002FF580_003886B0[1] = D_001D5990_003886B0[0];
        D_002FF580_003886B0[3] = D_001D59A0_003886B0[0];
        if (moby_count == 1) {
            moby_draw_list((s32)display->mobys[0], 1);
        } else {
            copy = moby_copies;
            for (i = 0; i < 4; i++) {
                moby = display->mobys[i];
                if (moby != 0) {
                    copy_qwords(copy, moby, 0x100);
                    copy++;
                }
            }
            moby_draw_list((s32)moby_copies, moby_count);
        }
        restore_draw_environment();
        front_render_view_003886B0[0xB0 / 4] = saved_fov;
        view_projection_setup();
        copy_qwords(&front_published_camera[2], saved_camera_matrix, 0x40);
        front_published_camera[0] = saved_camera_pos.q;
        view_matrices_update();
        packet_set_gs_register(0x42, 0x8000000044UL);
        packet_set_gs_register(8, 5);
        packet_add_texflush_tex0();
        moby_restore_scratch_table();
        moby_draw_finish();
        first_vertex = 0;
        for (panel = 0; panel < moby_display_holder_003886B0.obj->panel_count; panel++) {
            packet.tex = offscreen_target_tex0;
            packet.tex1 = 0xFF9000000260UL;
            packet.clamp = 5;
            packet.alpha = 0x8000000044UL;
            packet.rgba[3] = D_001D59C0;
            packet.rgba[2] = D_001D59C0;
            packet.rgba[1] = D_001D59C0;
            packet.rgba[0] = D_001D59C0;
            for (corner = 0; corner < 4; corner++) {
                packet.uv[corner][0] = display->uv_scale_x * D_001D5948_003886B0[corner] + 0.5f;
                packet.uv[corner][1] = display->uv_scale_y * D_001D5958_003886B0[corner] + 0.5f;
                qcopy_003886B0(&packet.pos[corner], &display->verts[first_vertex + corner]);
            }
            fx_quad_draw(&packet, 0, 0);
            if (display->has_glint) {
                draw_screen_glint(display, display->verts + first_vertex, offscreen_target_tex0);
            }
            first_vertex += 4;
        }
    } else {
        moby_draw_all();
    }
    func_00381CA0();
}
/* localdecomp:end func_003886B0 */

LINKER_REMNANT("asm/remnants", func_00388AF0);

typedef int u128_00384420 __attribute__((mode(TI)));
typedef struct { u8 pad[0x450]; s32 x450; u8 pad454[0xC]; } P_00384420;
typedef struct { u8 pad0[4]; s16 x4; } C_00384420;
typedef struct { u128_00384420 q[4]; } Q_00384420;
extern C_00384420 *sky_data;
extern s32 front_draw_layer_mask;
extern s32 loaded_vu1_program;
extern s32 glow_draw_requested;
extern s32 D_001D934C;
extern s32 front_early_draw_callback_count_00388AF8;
extern s32 front_pre_moby_draw_callback_count_00388AF8;
extern u8 front_screen_fill;
extern s32 game_mode;
extern s32 front_draw_callback_count_00388AF8;
extern s32 front_draw_callback2_count_00388AF8;
extern s32 depth_blur_requested;
extern s32 D_001D9368;
extern s32 front_frame_draw_callback_count_00388AF8;
extern volatile s32 front_gui_hidden;
extern s32 front_view_index;
extern P_00384420 front_camera_views_00388AF8[];
extern u8 front_screen_tint_red;
extern u8 front_screen_tint_green;
extern u8 front_screen_tint_blue;
extern u8 front_screen_tint_alpha;
extern f32 front_screen_black_fade;
extern f32 front_screen_white_flash[2];
extern s32 D_001D5B98;
extern u8 front_banded_overlay_active;
extern s32 front_banded_overlay;
extern u8 D_100AE0[];
extern s32 game_settings[];
extern f32 front_frame_draw_time;
extern s32 visibility_fallback_mode_00388AF8;
extern u8 tfrag_work_buffer[];
extern u8 shrub_draw_buffer[];
extern Q_00384420 D_00225AA0;
extern Q_00384420 D_00334EC0;
extern void queue_clear_packet(s32);
extern void view_matrices_update(void);
extern void anim_pose_slots_update(void);
extern void occlusion_update(void);
extern void queue_frame_setup(void);
extern void tfrag_draw(void);
extern void packet_add_irq_tag(s32);
extern void tie_display_list_build(void);
extern void packet_add_test_alpha_tex1(void);
extern void begin_dma_section(s32);
extern void front_early_draw_callbacks_run(void);
extern void dma_close_draw_section(void);
extern void packet_add_test_alpha(void);
extern void front_shrubs_draw(void);
extern void fill_screen_00388AF8(u8 *);
extern void front_pre_moby_draw_callbacks_run(void);
extern void draw_moby_display(void);
extern void moby_draw_all(void);
extern void front_draw_callbacks_run(void);
extern void packet_set_gs_register(s32, unsigned long);
extern void lens_flare_draw(void);
extern void front_flat_decals_draw(void);
extern void flush_cache_syscall_short(s32);
extern void particle_draw_all(void);
extern void front_draw_callbacks2_run(void);
extern void glow_draw_blur(s32);
extern void glow_draw_composite(void);
extern void depth_blur_draw(s32);
extern void front_frame_draw_callbacks_run(void);
extern void reticle_markers_draw(s32);
extern void gfx_queue_fs_aa_resolve(void);
extern s32 screen_is_pending(s32);
extern void update_letterbox(void);
extern void widget3d_set_aspect_correction(s32);
extern void gui_draw_hooks(void);
extern void hud_widgets_draw(void);
extern void gui_run_deferred_calls(void);
extern void front_gui_draw_context(s32);
extern void gui_run_deferred_calls_2(void);
extern void func_00381D60(void);
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void draw_banded_overlay(void);
extern void vif0_send_chain(void *);
extern void packet_wait_flags(s32);
extern void tfrag_lights_apply(void *);
extern void patch_tfrag_gifs(void);
extern void tie_proc(void);
extern void patch_tie_gifs(void);
extern void moby_lights_apply(void *);
extern void shrub_patch_packet_textures(void);
extern void patch_moby_gifs(void);
extern void fog_apply(s32);
/* localdecomp:start func_00388AF8 */
__asm__(".extern D_001D58D0, 4");
__asm__(".extern D_001D5884, 1");
extern void sky_draw_pass(void);
extern void draw_subtitles(void);

/* Builds and runs one frame's drawing for the given view: each scene layer enabled in
   `front_draw_layer_mask`, the registered draw callbacks, the overlays and the full-screen tint and fades. It
   records the frame time in `front_frame_draw_time`, then waits on each group of the chain and does that
   group's follow-up work. */
void draw_frame(s32 view) {
    s32 saved_d9ec0;
    s32 pending;
    f32 d, timer_count;
    u128_00384420 *src, *dst;

    if (sky_data == 0 || sky_data->x4 != 0 || ((*(u8 *)&front_draw_layer_mask ^ 1) & 1)) {
        queue_clear_packet(0);
    }
    view_matrices_update();
    anim_pose_slots_update();
    occlusion_update();
    queue_frame_setup();
    loaded_vu1_program = -1;
    glow_draw_requested = 0;
    D_001D934C = 0;
    if (sky_data != 0 && (front_draw_layer_mask & 1)) {
        sky_draw_pass();
    }
    if (front_draw_layer_mask & 2) {
        tfrag_draw();
    }
    packet_add_irq_tag(0x2010000);
    if (front_draw_layer_mask & 4) {
        tie_display_list_build();
    }
    packet_add_irq_tag(0x2020000);
    if ((front_draw_layer_mask & 0x20) && front_early_draw_callback_count_00388AF8 != 0) {
        packet_add_test_alpha_tex1();
        begin_dma_section(1);
        front_early_draw_callbacks_run();
        dma_close_draw_section();
        packet_add_test_alpha();
    }
    if (front_draw_layer_mask & 8) {
        front_shrubs_draw();
    }
    packet_add_irq_tag(0x2040000);
    if (front_screen_fill) {
        fill_screen_00388AF8(&front_screen_fill);
    }
    if ((front_draw_layer_mask & 0x20) && front_pre_moby_draw_callback_count_00388AF8 != 0) {
        packet_add_test_alpha_tex1();
        begin_dma_section(1);
        front_pre_moby_draw_callbacks_run();
        dma_close_draw_section();
        packet_add_test_alpha();
    }
    if (front_draw_layer_mask & 0x10) {
        if (game_mode == 2) {
            draw_moby_display();
        } else {
            moby_draw_all();
        }
    }
    packet_add_irq_tag(0x2080000);
    begin_dma_section(0);
    if (front_draw_layer_mask & 0x20) {
        packet_add_test_alpha_tex1();
        if (front_draw_callback_count_00388AF8 != 0) {
            front_draw_callbacks_run();
        }
        packet_set_gs_register(0x42, 0x8000000048);
        lens_flare_draw();
        packet_add_test_alpha_tex1();
        front_flat_decals_draw();
        packet_set_gs_register(8, 5);
        packet_add_test_alpha_tex1();
        packet_set_gs_register(0x47, 0x53001);
        flush_cache_syscall_short(0);
        particle_draw_all();
        loaded_vu1_program = 9;
        packet_set_gs_register(0x47, 0x5360B);
        if (front_draw_callback2_count_00388AF8 != 0) {
            packet_add_test_alpha_tex1();
            front_draw_callbacks2_run();
        }
        dma_close_draw_section();
        if (glow_draw_requested != 0) {
            glow_draw_blur(0);
            if (glow_draw_requested != 0) {
                glow_draw_composite();
            }
        }
        if (depth_blur_requested != 0) {
            depth_blur_draw(0);
        }
        pending = depth_blur_requested;
        depth_blur_requested = 0;
        D_001D9368 = pending;
        begin_dma_section(0);
        if (front_frame_draw_callback_count_00388AF8 != 0) {
            packet_add_test_alpha_tex1();
            front_frame_draw_callbacks_run();
        }
        packet_set_gs_register(0x42, 0x8000000044);
        reticle_markers_draw(view);
        dma_close_draw_section();
    }
    gfx_queue_fs_aa_resolve();
    begin_dma_section(0);
    packet_add_test_alpha_tex1();
    if ((front_draw_layer_mask & 0x180) && screen_is_pending(3) == 0) {
        packet_set_gs_register(0x47, 0x33001);
        update_letterbox();
        if (front_draw_layer_mask & 0x80) {
            widget3d_set_aspect_correction(0);
            gui_draw_hooks();
            saved_d9ec0 = front_gui_hidden;
            hud_widgets_draw();
            front_gui_hidden = saved_d9ec0;
            gui_run_deferred_calls();
            front_gui_draw_context(front_view_index);
            gui_run_deferred_calls_2();
            func_00381D60();
        }
    }
    if (game_mode == 2) {
        draw_subtitles();
    }
    dma_close_draw_section();
    if (front_draw_layer_mask & 0x40) {
        packet_set_gs_register(0x42, 0x8000000044);
        if (((P_00384420 *)((u8 *)front_camera_views_00388AF8 + view * sizeof(P_00384420)))->x450 != 0) {
            fill_screen_rgba(front_screen_tint_red, front_screen_tint_green, front_screen_tint_blue, front_screen_tint_alpha);
        }
        if (front_screen_black_fade > 0.0f && D_001D5B98 == 0) {
            if (front_screen_black_fade > 1.0f) {
                front_screen_black_fade = 1.0f;
            }
            fill_screen_rgba(0, 0, 0, front_screen_black_fade * 128.0f);
        }
        if (front_screen_white_flash[0] > 0.0f && D_001D5B98 == 0) {
            if (front_screen_white_flash[0] > 1.0f) {
                front_screen_white_flash[0] = 1.0f;
            }
            fill_screen_rgba(0xFF, 0xFF, 0xFF, front_screen_white_flash[view] * 128.0f);
        }
        if (front_banded_overlay_active && front_banded_overlay != 0) {
            draw_banded_overlay();
        }
    }
    vif0_send_chain(D_100AE0);
    flush_cache_syscall_short(0);
    timer_count = *(volatile u32 *)0x10000800;
    front_frame_draw_time = timer_count / (game_settings[0] != 0 ? 11520.0f : 9600.0f);
    packet_wait_flags(2);
    if (front_draw_layer_mask & 2) {
        tfrag_lights_apply(tfrag_work_buffer);
        patch_tfrag_gifs();
    }
    packet_wait_flags(4);
    if (front_draw_layer_mask & 4) {
        src = (u128_00384420 *)&D_00225AA0;
        dst = (u128_00384420 *)&D_00334EC0;
        dst[0] = src[0];
        dst[1] = src[-1];
        dst[2] = src[2];
        tie_proc();
        patch_tie_gifs();
    }
    packet_wait_flags(8);
    if (front_draw_layer_mask & 8) {
        moby_lights_apply(shrub_draw_buffer);
        shrub_patch_packet_textures();
    }
    packet_wait_flags(0x10);
    if (front_draw_layer_mask & 0x10) {
        patch_moby_gifs();
    }
    fog_apply(view);
    visibility_fallback_mode_00388AF8 = 0;
}
/* localdecomp:end func_00388AF8 */

LINKER_REMNANT("asm/remnants", func_00389220);

extern s32 D_001D9BF4_00389240;
extern s32 front_dma_cursor_00389240;
extern s32 D_001D9C00;
extern long texture_cache_entries_00389240[];
extern s32 D_001D9EA0_00389240;
extern s32 hud_image_pages;
extern volatile s32 hud_palette_pages;
extern s32 texture_upload_count;
extern s32 front_vram_free_start_00389240;
extern s32 front_vram_next_free_00389240;
extern unsigned long D_001D58E0, D_001D58E8;
extern s32 D_001D58F0;
extern s32 front_vram_layout_00389240[];
extern void font_textures_invalidate(void);
/* localdecomp:start func_00389240 */
extern s32 D_001D9BF4_00389240;
extern s32 front_dma_cursor_00389240;
extern s32 D_001D9C00;
extern long texture_cache_entries_00389240[];
extern s32 D_001D9EA0_00389240;
extern s32 hud_image_pages;
extern volatile s32 hud_palette_pages;
extern s32 texture_upload_count;
extern s32 front_vram_free_start_00389240;
extern s32 front_vram_next_free_00389240;
extern unsigned long D_001D58E0, D_001D58E8;
extern s32 D_001D58F0;
extern s32 front_vram_layout_00389240[];

__asm__(".extern D_001D9BFC, 4");
__asm__(".extern D_001D58E0, 8");
__asm__(".extern D_001D58E8, 8");
__asm__(".extern D_001D58F0, 4");

extern void font_textures_invalidate(void);

/* Starts a section of the DMA chain: reserves a quadword for the tag that `dma_close_draw_section` fills
   in, and resets the texture upload state. When keep_textures is 0 it also forgets the cached
   video memory addresses, probably of textures that are no longer resident. */
void begin_dma_section(s32 keep_textures) {
    s32 entry_count;
    s32 chain;
    s32 upload_start;
    s32 i;
    s32 remaining;
    s32 j;
    long *entry;

    chain = front_dma_cursor_00389240;
    D_001D9BF4_00389240 = chain;
    chain += 0x10;
    front_dma_cursor_00389240 = chain;
    upload_start = front_vram_free_start_00389240;
    entry_count = D_001D9C00;
    front_vram_next_free_00389240 = upload_start;
    texture_upload_count = 0;

    if (entry_count > 0) {
        entry = texture_cache_entries_00389240;
        for (remaining = entry_count; remaining != 0; remaining--) {
            *entry = 0;
            entry += 2;
        }
    }

    D_001D58E0 = 0;
    D_001D58E8 = 0;
    D_001D58F0 = 0;

    if (keep_textures == 0) {
        for (i = 0; i < *(s32 *)(D_001D9EA0_00389240 + 0x44); i++) {
            u16 *vram_address = (u16 *)((i << 3) + hud_image_pages + 4);
            if (*vram_address >= (front_vram_layout_00389240[1] >> 8)) {
                *vram_address = 0;
            }
        }

        for (j = 0; j < *(s32 *)(D_001D9EA0_00389240 + 0x24); j++) {
            *(u16 *)(hud_palette_pages + j * 8 + 4) = 0;
        }
    }

    font_textures_invalidate();
}
/* localdecomp:end func_00389240 */

extern u32 *front_dma_cursor_00389370;
extern u32 *D_001D9BF4_00389370;
extern u32 *D_001D9BF8_00389370;
extern void texture_upload_queue_flush();
extern s32 packet_add_texflush_tex0_00389370();
/* localdecomp:start func_00389370 */
/* from boot_elf's func_00389750 */
/* Closes the DMA chain section opened by `begin_dma_section`: appends the data the section needs after
   its drawing commands and writes link tags so that this data is transferred first, then the
   commands, then whatever follows. */
void dma_close_draw_section(void) {
    u32 *p = front_dma_cursor_00389370;
    D_001D9BF8_00389370 = p;
    p += 4;
    front_dma_cursor_00389370 = p;
    D_001D9BF4_00389370[0] = 0x20000000;
    D_001D9BF4_00389370[1] = (u32)front_dma_cursor_00389370;
    D_001D9BF4_00389370[2] = 0;
    D_001D9BF4_00389370[3] = 0;
    texture_upload_queue_flush();
    packet_add_texflush_tex0_00389370();
    front_dma_cursor_00389370[0] = 0x20000000;
    front_dma_cursor_00389370[1] = (u32)(D_001D9BF4_00389370 + 4);
    front_dma_cursor_00389370[2] = 0;
    front_dma_cursor_00389370[3] = 0;
    front_dma_cursor_00389370 += 4;
    D_001D9BF8_00389370[0] = 0x20000000;
    D_001D9BF8_00389370[1] = (u32)front_dma_cursor_00389370;
    D_001D9BF8_00389370[2] = 0;
    D_001D9BF8_00389370[3] = 0;
}
/* localdecomp:end func_00389370 */

/* localdecomp:start func_00389478 */
extern s8 D_00225B20[];

extern s32 front_screen_width;
extern s32 front_screen_height;

/* Projects a world position to the screen through the camera and stores its horizontal and
   vertical position as fractions of the screen size. */
void world_to_screen_uv(f32 *world_pos, f32 *out_x, f32 *out_y) {
    f32 clip[4];
    s8 *camera_pos;
    f32 w;
    f32 screen_x;
    f32 screen_y;
    camera_pos = (s8 *)front_published_camera;
    vec_sub_ba(clip, world_pos, camera_pos);
    vec_scale(clip, clip, 1024.0f);
    clip[3] = 1.0f;
    vec4_transform(clip, clip, camera_pos - 0x100);
    w = clip[3];
    vec_scale(clip, clip, *(f32 *)D_00225B20 / w);
    screen_x = clip[0] + (f32)(front_screen_width >> 1);
    *out_x = screen_x;
    *out_x = screen_x / (f32)front_screen_width;
    screen_y = clip[1] + (f32)(front_screen_height >> 1);
    *out_y = screen_y;
    *out_y = screen_y / (f32)front_screen_height;
}
/* localdecomp:end func_00389478 */
TEXT_PADDING(2);

typedef int Q_384DA0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_384DA0;
typedef struct { u8 p0[0x220]; f32 f220; } S_225980_384DA0;
extern V4_384DA0 front_published_camera_00384DA0;
extern S_225980_384DA0 front_render_view_00384DA0;
extern s32 front_screen_width_00384DA0, front_screen_height_00384DA0;
extern void vec_scale(f32 *, void *, f32);
extern void vec4_transform();

LINKER_REMNANT("asm/remnants", func_00389588);

typedef struct { unsigned long tex0; u16 pixel_offset; u16 palette_offset; u8 width_log2; u8 height_log2; s16 psm; } TextureEntry;
typedef struct { s32 palette_src; s16 h4; s16 palette_block; s32 pixel_src; u8 width_log2; u8 height_log2; s16 pixel_block; } TextureUpload;
extern TextureEntry texture_cache_entries[];
extern TextureUpload texture_upload_queue[];
extern s32 front_vram_layout[];
extern s32 front_vram_next_free;
extern s32 texture_upload_count;
extern s32 D_001D9C04;
extern unsigned long D_001D58E0;
extern unsigned long D_001D58E8;
extern s32 D_001D58F0;
extern u32 *front_dma_cursor_00389598[1];
extern u8 screen_copy_256_packet[];
extern u8 screen_copy_64_packet[];
/* localdecomp:start func_00389598 */
extern s32 front_vram_layout[];
extern s32 front_vram_next_free;
extern s32 texture_upload_count_00389598;
extern s32 D_001D9C04;
__asm__(".extern D_001D58E0, 8");
__asm__(".extern D_001D58E8, 8");
__asm__(".extern D_001D58F0, 4");
extern unsigned long D_001D58E0;
extern unsigned long D_001D58E8;
extern s32 D_001D58F0;
/* the packet pointer, reloaded after every store */
extern u32 *front_dma_cursor_00389598[1];
extern u8 screen_copy_256_packet[];
extern u8 screen_copy_64_packet[];
/* Returns the GS TEX0 value for texture texture_id, allocating video memory and queuing the
   pixel and palette upload on first use. Negative ids are screen buffers: -5 to -8 sample the
   frame or depth buffers directly, while -1/-2 (256x256) and -3/-4 (64x64) are reduced copies of
   the screen that are rendered once and then cached. */
long fx_tex0(s32 texture_id) {
    if (texture_id < 0) {
        if (texture_id == -5) {
            return ((unsigned long)(front_vram_layout[2] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0x30) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
        } else if (texture_id == -8) {
            return ((unsigned long)(front_vram_layout[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0x1B) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(D_001D58F0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(1) << 61));
        } else if (texture_id == -7) {
            return ((unsigned long)(front_vram_layout[0] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
        } else if (texture_id == -6) {
            return ((unsigned long)(front_vram_layout[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
        } else if (texture_id == -2 || texture_id == -1) {
            s32 buffer_addr;
            unsigned long value;
            if (D_001D58E0 != 0) return D_001D58E0;
            buffer_addr = (front_vram_next_free + 0x1FFF) & ~0x1FFF;
            front_vram_next_free = buffer_addr + 0x20000;
            front_dma_cursor_00389598[0][0] = 0x10000003;
            front_dma_cursor_00389598[0][1] = 0;
            front_dma_cursor_00389598[0][2] = 0;
            front_dma_cursor_00389598[0][3] = 0x50000003;
            front_dma_cursor_00389598[0][4] = 0x8001;
            front_dma_cursor_00389598[0][5] = 0x20000000;
            front_dma_cursor_00389598[0][6] = 0xEE;
            front_dma_cursor_00389598[0][7] = 0;
            *(unsigned long *)&front_dma_cursor_00389598[0][8] = (long)(buffer_addr >> 13) | 0x2040000;
            front_dma_cursor_00389598[0][10] = 0x4D;
            front_dma_cursor_00389598[0][11] = 0;
            *(unsigned long *)&front_dma_cursor_00389598[0][12] = ((unsigned long)(front_vram_layout[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            front_dma_cursor_00389598[0][14] = 7;
            front_dma_cursor_00389598[0][15] = 0;
            front_dma_cursor_00389598[0][16] = 0x3000002F;
            front_dma_cursor_00389598[0][17] = (u32)screen_copy_256_packet;
            front_dma_cursor_00389598[0][18] = 0;
            front_dma_cursor_00389598[0][19] = 0x5000002F;
            value = ((unsigned long)(buffer_addr >> 8) | ((unsigned long)(4) << 14) | ((unsigned long)(2) << 20) | ((unsigned long)(8) << 26) |
                ((unsigned long)(8) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            D_001D58E0 = value;
            front_dma_cursor_00389598[0] += 0x14;
            return value;
        } else if (texture_id == -4 || texture_id == -3) {
            s32 buffer_addr;
            unsigned long value;
            if (D_001D58E8 != 0) return D_001D58E8;
            buffer_addr = (front_vram_next_free + 0x1FFF) & ~0x1FFF;
            front_vram_next_free = buffer_addr + 0x2000;
            front_dma_cursor_00389598[0][0] = 0x10000003;
            front_dma_cursor_00389598[0][1] = 0;
            front_dma_cursor_00389598[0][2] = 0;
            front_dma_cursor_00389598[0][3] = 0x50000003;
            front_dma_cursor_00389598[0][4] = 0x8002;
            front_dma_cursor_00389598[0][5] = 0x10000000;
            front_dma_cursor_00389598[0][6] = 0xEE;
            front_dma_cursor_00389598[0][7] = 0;
            *(unsigned long *)&front_dma_cursor_00389598[0][8] = (long)(buffer_addr >> 13) | 0x2010000;
            front_dma_cursor_00389598[0][10] = 0x4D;
            front_dma_cursor_00389598[0][11] = 0;
            *(unsigned long *)&front_dma_cursor_00389598[0][12] = ((unsigned long)(front_vram_layout[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            front_dma_cursor_00389598[0][14] = 7;
            front_dma_cursor_00389598[0][15] = 0;
            front_dma_cursor_00389598[0][16] = 0x3000002F;
            front_dma_cursor_00389598[0][17] = (u32)screen_copy_64_packet;
            front_dma_cursor_00389598[0][18] = 0;
            front_dma_cursor_00389598[0][19] = 0x5000002F;
            value = ((unsigned long)(buffer_addr >> 8) | ((unsigned long)(1) << 14) | ((unsigned long)(2) << 20) | ((unsigned long)(6) << 26) |
                ((unsigned long)(6) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            D_001D58E8 = value;
            front_dma_cursor_00389598[0] += 0x14;
            return value;
        }
    } else {
        TextureEntry *entry = &texture_cache_entries[texture_id];
        if (entry->tex0 == 0) {
            s32 vram_addr = front_vram_next_free;
            s32 buffer_width_log2;
            s32 palette_block, pixel_block, upload_count;
            unsigned long value;
            buffer_width_log2 = entry->width_log2;
            buffer_width_log2 -= 6;
            if (buffer_width_log2 < 0) buffer_width_log2 = 0;
            palette_block = vram_addr >> 8;
            vram_addr += 0x400;
            pixel_block = vram_addr >> 8;
            value = ((unsigned long)(pixel_block) | ((unsigned long)(1 << buffer_width_log2) << 14) | ((unsigned long)(entry->psm) << 20) | ((unsigned long)(entry->width_log2) << 26) |
                ((unsigned long)(entry->height_log2) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(palette_block) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(4) << 61));
            front_vram_next_free = vram_addr + (1 << (entry->width_log2 + entry->height_log2));
            entry->tex0 = value;
            /* No room left in video memory: the value is returned but no upload is queued. */
            if (0x3FF000 - D_001D934C < front_vram_next_free) return value;
            upload_count = texture_upload_count_00389598;
            if (upload_count < 0x40) {
                TextureUpload *upload = &texture_upload_queue[upload_count];
                upload->palette_src = D_001D9C04 + (entry->palette_offset << 6);
                upload->h4 = 0;
                upload->palette_block = palette_block;
                texture_upload_queue[upload_count].pixel_src = D_001D9C04 + (entry->pixel_offset << 6);
                upload->width_log2 = entry->width_log2;
                upload->height_log2 = entry->height_log2;
                upload->pixel_block = pixel_block;
                texture_upload_count_00389598 = upload_count + 1;
            }
        }
    }
    return texture_cache_entries[texture_id].tex0;
}
/* localdecomp:end func_00389598 */

extern s32 front_vram_next_free;
extern s32 front_dma_cursor;
extern u8 D_003353C0[];
extern u8 D_00335430[];
extern void copy_memory_aligned();
extern void packet_add_texflush_tex0();
/* localdecomp:start func_00389B10 */
/* rac3 src/boot_elf/text/389978.c: func_00389EF0, matched on master */
extern s32 front_vram_next_free;
extern s32 front_dma_cursor;
extern u8 D_003353C0[];
extern u8 D_00335430[];
extern void copy_memory_aligned();
extern void packet_add_texflush_tex0();
/* Uploads a 2^width_log2 by 2^height_log2 texture from src to the next free video memory using a
   prepared transfer packet (a separate one for 4-bit pixels, psm 0x14). Returns the destination
   block number. */
s32 upload_texture(s32 src, s32 width_log2, s32 height_log2, s32 psm) {
    s32 buffer_width = width_log2 - 6;
    s32 quadwords;
    s32 vram_addr;
    s32 block;
    u8 *packet;
    if (buffer_width < 0) buffer_width = 0;
    quadwords = (1 << (width_log2 + height_log2)) >> 4;
    buffer_width = 1 << buffer_width;
    if (psm == 0x14) {
        quadwords = (1 << (width_log2 + height_log2)) >> 5;
        copy_memory_aligned(front_dma_cursor, D_003353C0, 0x70);
    } else {
        copy_memory_aligned(front_dma_cursor, D_00335430, 0x70);
    }
    vram_addr = front_vram_next_free;
    block = vram_addr >> 8;
    front_vram_next_free = vram_addr + (quadwords << 4);
    packet = (u8 *)front_dma_cursor;
    *(u8 *)(packet + 0x26) = buffer_width;
    *(s32 *)(packet + 0x64) = src;
    *(s16 *)(packet + 0x24) = block;
    *(s32 *)(packet + 0x30) = 1 << width_log2;
    *(s32 *)(packet + 0x34) = 1 << height_log2;
    *(s32 *)(packet + 0x50) = quadwords | 0x8000;
    *(s32 *)(packet + 0x60) = quadwords | 0x30000000;
    *(s32 *)(packet + 0x6C) = quadwords | 0x50000000;
    front_dma_cursor = front_dma_cursor + 0x70;
    packet_add_texflush_tex0();
    return block;
}
/* localdecomp:end func_00389B10 */

extern s32 front_vram_next_free;
extern s32 front_dma_cursor;
extern u8 D_003354A0[];
extern u8 D_00335510[];
extern void copy_memory_aligned();
extern void packet_add_texflush_tex0();
/* localdecomp:start func_00389C48 */
extern s32 front_vram_next_free;
extern s32 front_dma_cursor;
extern u8 D_003354A0[];
extern u8 D_00335510[];
extern void copy_memory_aligned();
extern void packet_add_texflush_tex0();

/* Uploads a palette from src to the next free video memory: 0x100 bytes when psm is 0x14 (4-bit
   pixels), otherwise 0x400. Returns the destination block number. */
s32 upload_palette(s32 src, s32 psm) {
    u8 *packet;
    s32 block = front_vram_next_free >> 8;

    if (psm == 0x14) {
        copy_memory_aligned(front_dma_cursor, D_003354A0, 0x70);
        front_vram_next_free = front_vram_next_free + 0x100;
    } else {
        copy_memory_aligned(front_dma_cursor, D_00335510, 0x70);
        front_vram_next_free = front_vram_next_free + 0x400;
    }

    packet = (u8 *)front_dma_cursor;
    *(s32 *)(packet + 0x64) = src;
    *(s16 *)(packet + 0x24) = block;
    front_dma_cursor = front_dma_cursor + 0x70;
    packet_add_texflush_tex0();
    return block;
}
/* localdecomp:end func_00389C48 */

/* localdecomp:start func_00389D00 */
/* Builds a GS TEX0 register value from the texture block, palette block, log2 width and height
   and pixel format, with the palette load control set to 4. */
unsigned long make_tex0(s32 texture_block, s32 palette_block, s32 width_log2, s32 height_log2, s32 psm) {
    s32 buffer_width = width_log2 - 6;
    if (buffer_width < 0) buffer_width = 0;
    buffer_width = 1 << buffer_width;
    return ((unsigned long)(texture_block) | ((unsigned long)(buffer_width) << 14) | ((unsigned long)(psm) << 20) | ((unsigned long)(width_log2) << 26) |
        ((unsigned long)(height_log2) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(palette_block) << 37) |
        ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(4) << 61));
}
/* localdecomp:end func_00389D00 */


extern s32 front_draw_callback_count_00389D60;
extern s32 front_draw_callback_funcs_00389D60[];
extern s32 front_draw_callback_args[];
/* localdecomp:start func_00389D60 */
__asm__(".extern D_001D9C08_00389D60, 16");
extern s32 front_draw_callback_count_00389D60;
extern void (*front_draw_callback_funcs[])(s32);
extern s32 front_draw_callback_args[];

/* Appends a callback and its argument to the first per-frame callback list (at most 64 entries). */
void front_draw_callback_add(void (*callback)(s32), s32 argument)
{
    s32 index = front_draw_callback_count_00389D60;

    if (index < 0x40) {
        front_draw_callback_funcs[index] = callback;
        front_draw_callback_args[index] = argument;
        front_draw_callback_count_00389D60 = index + 1;
    }
}
/* localdecomp:end func_00389D60 */

extern s32 front_draw_callback_count_00389DB0;
extern void (*front_draw_callback_funcs[])(s32);
extern s32 front_draw_callback_args[];
/* localdecomp:start func_00389DB0 */
extern s32 front_draw_callback_count_00389DB0;
extern void (*front_draw_callback_funcs[])(s32);
extern s32 front_draw_callback_args[];

/* Calls every entry of the first callback list with its argument. The list is not cleared here. */
void front_draw_callbacks_run(void) {
    s32 i;

    for (i = 0; i < front_draw_callback_count_00389DB0; i++) {
        front_draw_callback_funcs[i](front_draw_callback_args[i]);
    }
}
/* localdecomp:end func_00389DB0 */

extern s32 front_early_draw_callback_count_00389E28;
extern void (*front_early_draw_callback_funcs[])(s32);
extern s32 front_early_draw_callback_args[];
/* localdecomp:start func_00389E28 */
extern s32 front_early_draw_callback_count_00389E28;
extern void (*front_early_draw_callback_funcs[])(s32);
extern s32 front_early_draw_callback_args[];
/* Calls every entry of the callback list at `front_early_draw_callback_funcs` with its argument. The list is not
   cleared here. */
void front_early_draw_callbacks_run(void) {
    s32 i;
    for (i = 0; i < front_early_draw_callback_count_00389E28; i++) front_early_draw_callback_funcs[i](front_early_draw_callback_args[i]);
}
/* localdecomp:end func_00389E28 */


extern s32 front_pre_moby_draw_callback_count_00389EA0;
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern s32 front_pre_moby_draw_callback_args[];
/* localdecomp:start func_00389EA0 */
extern s32 front_pre_moby_draw_callback_count_00389EA0;
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern s32 front_pre_moby_draw_callback_args[];

/* Calls every entry of the callback list at `front_pre_moby_draw_callback_funcs` with its argument. The list is not
   cleared here. */
void front_pre_moby_draw_callbacks_run(void) {
    s32 i;

    for (i = 0; i < front_pre_moby_draw_callback_count_00389EA0; i++) {
        front_pre_moby_draw_callback_funcs[i](front_pre_moby_draw_callback_args[i]);
    }
}
/* localdecomp:end func_00389EA0 */

extern s32 front_draw_callback2_count_00389F18;
extern s32 front_draw_callback2_args[];
extern s32 front_draw_callback2_funcs_00389F18[];
/* localdecomp:start func_00389F18 */
__asm__(".extern D_001D9C0C_00389F18, 16");
extern s32 front_draw_callback2_count_00389F18;
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 front_draw_callback2_args[];

/* Appends a callback and its argument to the callback list at `front_draw_callback2_funcs` (at most 64 entries). */
void front_draw_callback2_add(void (*callback)(s32), s32 argument)
{
    s32 index = front_draw_callback2_count_00389F18;

    if (index < 0x40) {
        front_draw_callback2_funcs[index] = callback;
        front_draw_callback2_args[index] = argument;
        front_draw_callback2_count_00389F18 = index + 1;
    }
}
/* localdecomp:end func_00389F18 */

/* PAL candidate for `front_draw_callbacks2_run` (frontbin).
   Retail reaches the counter global `front_draw_callback2_count` through lui/lw, not through $gp.
   The counter is a small scalar, so gcc addresses it gp-relative; the .extern
   size hint (16 bytes) tells the assembler the global is not small data, so the
   gp-relative macro expands to retail's lui/lw pair (the same pattern the
   matched `hud_heap_alloc` uses for `hud_heap_cursor`). */

/* localdecomp:start func_00389F68 */
__asm__(".extern D_001D9C0C_00389F68, 16");
extern s32 front_draw_callback2_count_00389F68;
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 front_draw_callback2_args[];
/* Calls every entry of the callback list at `front_draw_callback2_funcs` with its argument. The list is not
   cleared here. */
void front_draw_callbacks2_run(void) {
    s32 i;
    for (i = 0; i < front_draw_callback2_count_00389F68; i++) front_draw_callback2_funcs[i](front_draw_callback2_args[i]);
}
/* localdecomp:end func_00389F68 */

extern int front_frame_draw_callback_count_00389FE0;
extern void (*front_frame_draw_callback_funcs[])(int);
extern int front_frame_draw_callback_args[];
/* localdecomp:start func_00389FE0 */
__asm__(".extern D_001D9C38_00389FE0, 16");
extern s32 front_frame_draw_callback_count_00389FE0;

/* Aliases for the first entries of the two tables. */
extern void (*front_frame_draw_callback_funcs_00389FE0)(s32);
extern s32 front_frame_draw_callback_args_00389FE0;

/* Calls every entry of the callback list at `front_frame_draw_callback_funcs` with its argument. The list is not
   cleared here. */
void front_frame_draw_callbacks_run(void)
{
    s32 index;

    for (index = 0; index < front_frame_draw_callback_count_00389FE0; index++) {
        (&front_frame_draw_callback_funcs_00389FE0)[index](
            (&front_frame_draw_callback_args_00389FE0)[index]);
    }
}
/* localdecomp:end func_00389FE0 */

typedef struct { f32 x, y, z, w; } V_385980;
typedef union { u128_t q; V_385980 v; } DecalVec4;
typedef struct { f32 x, y, u, v; } T_385980;
typedef struct { DecalVec4 v[4]; s32 col[4]; f32 uv[4][2]; long f70, f78, f80, f88; } DecalQuad;
extern long fx_tex0(s32);
extern void fx_quad_draw();
extern s32 front_flat_decal_corners[2];
extern s32 front_flat_decal_count_0038A058;
extern DecalVec4 front_flat_decal_axes[];
/* localdecomp:start func_0038A058 */
typedef struct { f32 x, y, z, w; } DecalVector;
typedef union { u128_t q; DecalVector v; } DecalQuadword;
typedef struct { f32 x, y, u, v; } DecalCorner;
typedef struct { DecalQuadword v[4]; s32 col[4]; f32 uv[4][2]; long f70, f78, f80, f88; } DecalQuadPacket;
extern long fx_tex0_0038A058(s32);
extern void fx_quad_draw_0038A058();
__asm__(".extern D_001D5900_0038A058, 8");
extern s32 front_flat_decal_corners_0038A058[2];
extern s32 front_flat_decal_count_0038A058_0038A058;
extern DecalQuadword front_flat_decal_axes_0038A058[];
/* Draws the queued flat decals (probably blob shadows) with texture 0: each entry of the table
   at D_00227000 is a position with a size in w, followed by an axis, and becomes a quad lying in
   the plane perpendicular to that axis. */
void front_flat_decals_draw(void) {
    DecalQuadPacket quad;
    DecalQuadword axis;
    s32 i, j, k;
    f32 along_axis, size;
    if (front_flat_decal_count_0038A058_0038A058 == 0) return;
    quad.f78 = fx_tex0_0038A058(0);
    quad.f80 = 0xFF9000000260UL;
    quad.f70 = 5;
    quad.f88 = 0x8000000044UL;
    for (j = 0; j < 4; j++) {
        quad.uv[j][0] = ((DecalCorner *)front_flat_decal_corners_0038A058)[j].u;
        quad.uv[j][1] = ((DecalCorner *)front_flat_decal_corners_0038A058)[j].v;
        quad.col[j] = 0x40808080;
    }
    for (i = 0; i < front_flat_decal_count_0038A058_0038A058; i++) {
        axis.q = front_flat_decal_axes_0038A058[i * 2].q;
        vec_set_length((s32)&axis, (s32)&axis, 1.0f);
        size = ((DecalQuadword *)((u8 *)front_flat_decal_axes_0038A058 + i * 32 - 16))->v.w;
        for (k = 0; k < 4; k++) {
            DecalCorner *corner = &((DecalCorner *)front_flat_decal_corners_0038A058)[k];
            along_axis = corner->x * axis.v.x + corner->y * axis.v.y;
            quad.v[k].q = ((DecalQuadword *)((u8 *)front_flat_decal_axes_0038A058 + i * 32 - 16))->q;
            quad.v[k].v.x += (corner->x - axis.v.x * along_axis) * size;
            quad.v[k].v.y += (corner->y - axis.v.y * along_axis) * size;
            quad.v[k].v.z -= axis.v.z * along_axis * size;
        }
        fx_quad_draw_0038A058(&quad, 0, 0);
    }
}
/* localdecomp:end func_0038A058 */

extern u32 *front_dma_cursor_0038A238;
extern u32 *front_dma_cursor_g;
extern s32 frame_counter_g;
extern s32 frame_counter_0038A238;
extern u8 fade_frame_packet[];
extern void packet_wait_flags(s32);
extern s32 sce_gs_sync_v(s32);
extern void packet_buffers_reset(void);
extern void packet_buffer_kick(void);
extern void packet_buffer_swap();
extern void gfx_put_draw_env(void);
extern void queue_clear_packet(s32);
extern void gfx_queue_second_draw_env(void);
extern void packet_set_gs_register(s32, unsigned long);
/* localdecomp:start func_0038A238 */
extern u32 *front_dma_cursor_0038A238;
__asm__(".extern D_001DA050_g, 4");
extern u32 *front_dma_cursor_g;
__asm__(".extern D_001D9BC8_g, 4");
extern s32 frame_counter_g;
extern s32 frame_counter_0038A238;
extern u8 fade_frame_packet[];
extern void packet_wait_flags(s32);
extern s32 sce_gs_sync_v(s32);
extern void packet_buffers_reset(void);
extern void packet_buffer_kick(void);
extern void packet_buffer_swap();
extern void gfx_put_draw_env(void);
extern void queue_clear_packet(s32);
extern void gfx_queue_second_draw_env(void);
extern void packet_set_gs_register(s32, unsigned long);

/* Fades the screen to black over the given number of frames, waiting for each one, then presents
   one more frame. */
void fade_to_black(s32 frames) {
    s32 i;
    s32 keep_alpha;

    packet_wait_flags(1);
    i = frames - 1;
    sce_gs_sync_v(0);
    frame_counter_g = frame_counter_0038A238 + 1;
    packet_buffers_reset();

    while (i >= 0) {
        gfx_put_draw_env();
        queue_clear_packet(1);
        gfx_queue_second_draw_env();
        packet_set_gs_register(0x42, 0x8000000044UL);
        keep_alpha = (i << 7) / (i + 1);
        i--;
        packet_set_gs_register(1, (long)(0x80 - keep_alpha) << 24);

        front_dma_cursor_0038A238[0] = 0x30000014;
        front_dma_cursor_0038A238[1] = (u32)fade_frame_packet;
        front_dma_cursor_0038A238[2] = 0;
        front_dma_cursor_0038A238[3] = 0x50000014;
        front_dma_cursor_g = front_dma_cursor_0038A238 + 4;

        packet_wait_flags(1);
        sce_gs_sync_v(0);
        frame_counter_g = frame_counter_0038A238 + 1;
        packet_buffer_kick();
        packet_buffer_swap();
    }

    packet_wait_flags(1);
    sce_gs_sync_v(0);
    frame_counter_g = frame_counter_0038A238 + 1;
    packet_buffers_reset();
    gfx_put_draw_env();
    queue_clear_packet(1);
}
/* localdecomp:end func_0038A238 */

extern s32 movie_play_flags;
extern s32 scene_frame_count[];
extern s32 font_current_index;
extern s32 game_settings[];
extern f32 fast_cos(f32);
extern void colour_lerp(s32, s32, f32);
extern void font_select(s32);
extern s32 text_get(s32);
extern void font_draw_string_0038A3B8(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
/* localdecomp:start func_0038A3B8 */
extern s32 movie_play_flags;
extern s32 scene_frame_count[];
extern s32 font_current_index;
extern s32 game_settings[];
extern f32 fast_cos(f32);
extern void colour_lerp(s32, s32, f32);
extern void font_select(s32);
extern s32 text_get(s32);
extern void font_draw_string_0038A3B8(
    f32, f32, f32, unsigned long, s32, s32,
    f32, s32, s32, unsigned long, f32, f32
);

/* When `movie_play_flags` is 1, draws text string 0x244 near the top of the screen, pulsing between two
   colors over a 100-tick cycle. It sits higher in widescreen. */
void front_pulsing_top_message_draw(void) {
    f32 pulse, text_y;
    s32 saved_state, n;

    if (movie_play_flags == 1) {
        n = ((u8 *)game_settings)[0xAD] ? 0x30 : 0x5A;
        pulse = (f32)(scene_frame_count[0] % 100) / 50.0f - 1.0f;
        if (pulse < -1.0f) pulse = -1.0f;
        if (1.0f < pulse) pulse = 1.0f;

        text_y = n;
        pulse = fast_cos(pulse * 3.1415927f);
        n = ((s32 (*)(s32, s32, f32))colour_lerp)(
            0x7FE0E0E0, 0x5F66CCFF, (pulse + 1.0f) * 0.5f
        );

        saved_state = font_current_index;
        font_select(0);
        font_draw_string_0038A3B8(
            480.0f, text_y, 1.0f, n, text_get(0x244), -1,
            1.0f, 2, 1, 0x80000000, 1.0f, 1.0f
        );
        font_select(saved_state);
    }
}
/* localdecomp:end func_0038A3B8 */

/* localdecomp:start func_0038A518 */
typedef struct { s16 start, end, text[7]; } SubtitleCue;
typedef struct { u8 pad[0x34]; s32 time; u8 pad38[0x14]; u8 *subs; } S_0038A518;
extern S_0038A518 moby_display_holder_0038A518;
extern u8 game_settings_0038A518[];
typedef struct { s32 w, h; } Z_0038A518;
extern Z_0038A518 front_screen_width_0038A518;
extern void font1_draw_centered(s32, s32, unsigned long, u8 *, s32);
extern void font1_draw_string(s32, s32, s32, u8 *, s32);
extern void font_set_window_forward(u16 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void font1_text_box_draw(u16 *, unsigned long, u8 *, s32);
extern u32 libc_strlen(u8 *);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);

/* Draws the subtitle lines that are active at the current playback time, in the selected
   language. Cue times are converted from 60 Hz to 50 Hz ticks. Lines starting with '*' show even
   with subtitles off ('**' ones at the upper left); a normal line gets a fading backing box, and
   only the first one active is drawn. */
void draw_subtitles(void) {
    SubtitleCue *cues_end;
    SubtitleCue *cue;
    s32 language;
    s32 line_y;
    s32 now_ticks, show_from, show_until;

    if (!moby_display_holder_0038A518.subs) return;
    language = 0;
    if (game_settings_0038A518[0xB7] == 5) language = game_settings_0038A518[0xB7] - 2;
    else if (game_settings_0038A518[0xB7] == 4) language = game_settings_0038A518[0xB7];
    else if (game_settings_0038A518[0xB7] >= 2 && game_settings_0038A518[0xB7] < 6) language = game_settings_0038A518[0xB7] - 1;

    cues_end = (SubtitleCue *)(moby_display_holder_0038A518.subs + ((SubtitleCue *)moby_display_holder_0038A518.subs)->text[0]);
    cue = (SubtitleCue *)moby_display_holder_0038A518.subs;
    line_y = 0xD0;
    for (; cue < cues_end; cue++) {
        now_ticks = moby_display_holder_0038A518.time;
        show_from = (cue->start * 5 + 2) / 6;
        if (now_ticks < show_from) continue;
        show_until = (cue->end * 5 + 2) / 6;
        if (show_until < now_ticks) continue;
        if (!game_settings_0038A518[6] && moby_display_holder_0038A518.subs[cue->text[language]] != '*') continue;
        if (moby_display_holder_0038A518.subs[cue->text[language]] == '*') {
            s32 y = 0x40;
            s32 alpha = 0xB0000000;
            s32 now;
            if (moby_display_holder_0038A518.subs[cue->text[language] + 1] != '*') y = front_screen_width_0038A518.h - 0xC8;
            else if (game_settings_0038A518[0xAD]) y = 0x18;
            now = moby_display_holder_0038A518.time;
            if ((cue->end * 5 + 2) / 6 - now < 0x12)
                alpha = (s32)((cue->end * 5 + 2) / 6 - (long)(now - 1)) << 27;
            else if (now - (cue->start * 5 + 2) / 6 < 0x12)
                alpha = (s32)(now - (long)((cue->start * 5 + 2) / 6 - 1)) << 27;
            if ((moby_display_holder_0038A518.subs + cue->text[language])[1] != '*') {
                font1_draw_centered(0x100, line_y, alpha | 0xE0E0E0, (moby_display_holder_0038A518.subs + cue->text[language]) + 1, -1);
                line_y += 0x14;
            } else {
                font1_draw_string(0x20, y, alpha | 0xE0E0E0, (moby_display_holder_0038A518.subs + cue->text[language]) + 2, -1);
            }
        } else {
            u16 window[16];
            s32 fade = 0x80;
            s32 c, color, half_height, half_box_width, half_width, window_y;
            s32 screen_height = front_screen_width_0038A518.h;
            window_y = game_settings_0038A518[0xAD] ? screen_height - 0x36 : screen_height - 0x64;
            if (show_until - now_ticks < 8) fade = (s32)(show_until - (long)(now_ticks - 1)) << 4;
            else if (now_ticks - show_from < 8) fade = (s32)(now_ticks - (long)(show_from - 1)) << 4;
            font_set_window_forward(window, 0xC8, 0x1A4, 0x28, 0x1D8, 0x100,
                          window_y, 0x12, 7);
            color = fade + (fade >> 1);
            color = color | (color << 8) | (color << 16) | (fade << 24);
            font1_text_box_draw(window, color, moby_display_holder_0038A518.subs + cue->text[language], -1);
            window[5] -= 4;
            half_height = ((s16)window[7] >> 1) + 5;
            half_width = (s16)window[6] >> 1;
            half_box_width = half_width + 10;
            if ((s16)window[5] + half_height > front_screen_width_0038A518.h - 0x14)
                window[5] = front_screen_width_0038A518.h - (((s16)window[7] >> 1) + 0x19);
            /* The first draw call above only sizes the window (probably because of flag 4); the
               text is drawn after the backing box. Strings of 150 characters or more are not
               drawn. */
            window[9] &= ~4;
            if (libc_strlen(moby_display_holder_0038A518.subs + cue->text[language]) < 0x96) {
                draw_rounded_box((s16)window[5] - half_height, (s16)window[5] + half_height, 0x100 - half_box_width, 0x100 + half_box_width,
                              (fade >> 1) + (fade >> 2), 0x40404);
                font1_text_box_draw(window, color, moby_display_holder_0038A518.subs + cue->text[language], -1);
            }
            return;
        }
    }
}
/* localdecomp:end func_0038A518 */

extern s32 front_letterbox_height_0038A948;
extern s32 front_letterbox_requested_0038A948;
extern s32 front_screen_offset_x_0038A948;
extern s32 front_screen_offset_y_0038A948;
extern s32 front_screen_gs_right;
extern s32 front_screen_gs_bottom;
extern u8 option_widescreen[];
extern u8 front_rect_prim_giftag[];
extern u8 front_rect_vertex_giftag[];
/* localdecomp:start func_0038A948 */
extern s32 front_letterbox_height_0038A948_0038A948;
extern s32 front_letterbox_requested_0038A948_0038A948;
extern s32 front_screen_offset_x_0038A948_0038A948;
extern s32 front_screen_offset_y_0038A948_0038A948;
extern s32 front_screen_gs_right_0038A948;
extern s32 front_screen_gs_bottom_0038A948;
extern u8 option_widescreen_0038A948[];
extern u8 front_rect_prim_giftag_0038A948[];
extern u8 front_rect_vertex_giftag_0038A948[];
/* Slides the cinematic letterbox bars in while `front_letterbox_requested` is set and out otherwise, one pixel
   per call up to 52, and draws the black top and bottom bars. Nothing is drawn with the
   widescreen option on. */
void update_letterbox(void) {
    s32 bar_height, t, bar_height_fixed;
    u8 *dma_tag;
    u8 *prim_tag;
    u8 *prim_data;
    u8 *vertex_tag_slot;
    u8 *vertex_tag;
    u8 *vertices;
    if (front_letterbox_requested_0038A948_0038A948 != 0) {
        if (front_letterbox_height_0038A948_0038A948 < 0x34) front_letterbox_height_0038A948_0038A948 = front_letterbox_height_0038A948_0038A948 + 1;
    } else {
        if (front_letterbox_height_0038A948_0038A948 == 0) return;
        front_letterbox_height_0038A948_0038A948 = front_letterbox_height_0038A948_0038A948 - 1;
    }
    bar_height = front_letterbox_height_0038A948_0038A948;
    if (bar_height == 0) return;
    if (option_widescreen_0038A948[0] != 0) return;
    *(s32 *)(front_dma_cursor + 0) = 0x10000007;
    *(s32 *)(front_dma_cursor + 4) = 0;
    *(s32 *)(front_dma_cursor + 8) = 0;
    *(s32 *)(front_dma_cursor + 0xC) = 0x50000007;
    dma_tag = (u8 *)front_dma_cursor;
    front_dma_cursor = (s32)dma_tag + 0x10;
    *(u128_t *)(dma_tag + 0x10) = *(u128_t *)front_rect_prim_giftag_0038A948;
    *(s16 *)front_dma_cursor = -0x7FFF;
    prim_tag = (u8 *)front_dma_cursor;
    prim_data = prim_tag + 0x10;
    front_dma_cursor = (s32)prim_data;
    *(long *)(prim_tag + 0x10) = 0x104;
    *(long *)(prim_data + 8) = 0x80000000UL;
    vertex_tag_slot = (u8 *)front_dma_cursor;
    front_dma_cursor = (s32)vertex_tag_slot + 0x10;
    *(u128_t *)(vertex_tag_slot + 0x10) = *(u128_t *)front_rect_vertex_giftag_0038A948;
    *(s16 *)front_dma_cursor = -0x7FF8;
    bar_height_fixed = bar_height << 4;
    vertex_tag = (u8 *)front_dma_cursor;
    vertices = vertex_tag + 0x10;
    front_dma_cursor = (s32)vertices;
    *(long *)(vertex_tag + 0x10) = front_screen_offset_x_0038A948_0038A948 | ((long)front_screen_offset_y_0038A948_0038A948 << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 8) = front_screen_offset_x_0038A948_0038A948 | ((long)(front_screen_offset_y_0038A948_0038A948 + bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x10) = front_screen_gs_right_0038A948 | ((long)front_screen_offset_y_0038A948_0038A948 << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x18) = front_screen_gs_right_0038A948 | ((long)(front_screen_offset_y_0038A948_0038A948 + bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x20) = front_screen_gs_right_0038A948 | ((long)front_screen_gs_bottom_0038A948 << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x28) = front_screen_gs_right_0038A948 | ((long)(front_screen_gs_bottom_0038A948 - bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x30) = front_screen_offset_x_0038A948_0038A948 | ((long)front_screen_gs_bottom_0038A948 << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x38) = front_screen_offset_x_0038A948_0038A948 | ((long)(front_screen_gs_bottom_0038A948 - bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    front_dma_cursor = front_dma_cursor + 0x40;
}
/* localdecomp:end func_0038A948 */

/* localdecomp:start func_0038ABC0 */
typedef struct {
    s32 f0;
    u32 base_color;
    unsigned long base_blend;
    s32 first_height;
    u32 first_color;
    unsigned long first_blend;
    s32 second_height;
    u32 second_color;
    unsigned long second_blend;
} BandedOverlay;

__asm__(".extern D_001D58B8_0038ABC0, 4");
extern BandedOverlay *front_banded_overlay_0038ABC0;
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);

typedef struct {
    u8 p0[0x150];
    s16 f150, f152;
} OverlayScreenSize;

extern OverlayScreenSize front_display_settings_0038ABC0;

/* Draws the full-screen overlay described by the record at `front_banded_overlay`: a base fill, then two
   kinds of horizontal band alternating down the screen, each with its own height, color and
   blend mode. A color with zero alpha is skipped. */
void draw_banded_overlay(void) {
    s32 band_y = 0;
    s32 screen_height = front_display_settings_0038ABC0.f152;
    s32 band_bottom;

    if (front_banded_overlay_0038ABC0->base_blend) {
        packet_set_gs_register(0x42, front_banded_overlay_0038ABC0->base_blend & 0xFF000000FFUL);
    }
    if (front_banded_overlay_0038ABC0->base_color & 0xFF000000) {
        fx_screen_rect(
            0, screen_height, 0, front_display_settings_0038ABC0.f150,
            front_banded_overlay_0038ABC0->base_color
        );
    }

    if (screen_height > 0) {
        do {
            if (front_banded_overlay_0038ABC0->first_blend) {
                packet_set_gs_register(
                    0x42, front_banded_overlay_0038ABC0->first_blend & 0xFF000000FFUL
                );
            }
            if (front_banded_overlay_0038ABC0->first_color & 0xFF000000) {
                band_bottom = (band_y + front_banded_overlay_0038ABC0->first_height >= screen_height - 1)
                    ? screen_height - 1 : band_y + front_banded_overlay_0038ABC0->first_height;
                fx_screen_rect(
                    band_y, band_bottom, 0, front_display_settings_0038ABC0.f150,
                    front_banded_overlay_0038ABC0->first_color
                );
            }
            band_y += front_banded_overlay_0038ABC0->first_height;

            if (front_banded_overlay_0038ABC0->second_blend) {
                packet_set_gs_register(
                    0x42, front_banded_overlay_0038ABC0->second_blend & 0xFF000000FFUL
                );
            }
            if (front_banded_overlay_0038ABC0->second_color & 0xFF000000) {
                band_bottom = (band_y + front_banded_overlay_0038ABC0->second_height >= screen_height - 1)
                    ? screen_height - 1 : band_y + front_banded_overlay_0038ABC0->second_height;
                fx_screen_rect(
                    band_y, band_bottom, 0, front_display_settings_0038ABC0.f150,
                    front_banded_overlay_0038ABC0->second_color
                );
            }
            band_y += front_banded_overlay_0038ABC0->second_height;
        } while (band_y < screen_height);
    }
}
/* localdecomp:end func_0038ABC0 */

extern void packet_set_gs_register(s32, unsigned long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern s32 front_vram_layout[];
extern s16 front_display_settings[];
/* localdecomp:start func_0038AD40 */
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern s32 front_vram_layout[];
extern s16 front_display_settings[];

typedef struct {
    s32 f0;
    u32 color;
    unsigned long blend;
} ScreenFill;

/* Fills the whole screen with the record's color, using its blend mode if it has one, with depth
   writes off. Does nothing visible when the color's alpha is zero. */
void fill_screen(ScreenFill *fill) {
    if (fill->blend) {
        packet_set_gs_register(0x42, fill->blend & 0xFF000000FFUL);
    }

    if (fill->color & 0xFF000000) {
        packet_set_gs_register(
            0x4E,
            ((front_vram_layout[2] >> 13) | 0x1000000) | 0x100000000UL
        );
        fx_screen_rect(0, front_display_settings[0xA9], 0, front_display_settings[0xA8], fill->color);
        packet_set_gs_register(0x4E, 0x1000000 | (front_vram_layout[2] >> 13));
    }

    if (fill->blend) {
        packet_set_gs_register(0x42, 0x8000000044UL);
    }
}
/* localdecomp:end func_0038AD40 */

extern u32 *front_dma_cursor_0038AE20;
extern u8 screen_cover_packet[];
/* localdecomp:start func_0038AE20 */
extern void packet_set_gs_register(s32, unsigned long);
extern s32 front_vram_layout[];
extern u32 *front_dma_cursor_0038AE20;
extern u8 screen_cover_packet[];

/* Covers the screen with the color (r, g, b, a) by setting it and then sending the prepared
   packet at `screen_cover_packet`, with depth writes off. */
void fill_screen_rgba(s32 r, s32 g, s32 b, s32 a) {
    packet_set_gs_register(
        0x4E,
        ((front_vram_layout[2] >> 13) | 0x31000000) | (0x8000UL << 17)
    );
    packet_set_gs_register(
        1,
        (long)r | ((long)g << 8) | ((long)b << 16) | ((long)a << 24)
    );

    front_dma_cursor_0038AE20[0] = 0x30000014;
    front_dma_cursor_0038AE20[1] = (u32)screen_cover_packet;
    front_dma_cursor_0038AE20[2] = 0;
    front_dma_cursor_0038AE20[3] = 0x50000014;
    front_dma_cursor_0038AE20 += 4;

    packet_set_gs_register(0x4E, 0x31000000 | (front_vram_layout[2] >> 13));
}
/* localdecomp:end func_0038AE20 */

extern s32 front_screen_offset_x_0038AF30;
extern s32 front_screen_offset_y_0038AF30;
extern u8 front_rect_prim_giftag[];
extern u8 front_rect_vertex_giftag[];
/* localdecomp:start func_0038AF30 */
extern s32 front_screen_offset_x_0038AF30_0038AF30;
extern s32 front_screen_offset_y_0038AF30_0038AF30;
extern u8 front_rect_prim_giftag_0038AF30[];
extern u8 front_rect_vertex_giftag_0038AF30[];
/* Draws a flat, untextured rectangle from (x0, y0) to (x1, y1) in screen pixels. Note that the y
   pair comes first in the arguments. */
void fx_screen_rect(s32 y0, s32 y1, s32 x0, s32 x1, unsigned long color) {
    u8 *dma_tag;
    u8 *prim_tag;
    u8 *vertices;
    u8 *vertex_tag_slot;
    u8 *vertex_tag;
    u8 *prim_data;
    *(s32 *)(front_dma_cursor + 0) = 0x10000005;
    *(s32 *)(front_dma_cursor + 4) = 0;
    *(s32 *)(front_dma_cursor + 8) = 0;
    *(s32 *)(front_dma_cursor + 0xC) = 0x50000005;
    dma_tag = (u8 *)front_dma_cursor;
    front_dma_cursor = (s32)dma_tag + 0x10;
    *(u128_t *)(dma_tag + 0x10) = *(u128_t *)front_rect_prim_giftag_0038AF30;
    *(s16 *)front_dma_cursor = -0x7FFF;
    prim_tag = (u8 *)front_dma_cursor;
    prim_data = prim_tag + 0x10;
    front_dma_cursor = (s32)prim_data;
    *(long *)(prim_tag + 0x10) = 0x144;
    *(unsigned long *)(prim_data + 8) = color;
    vertex_tag_slot = (u8 *)front_dma_cursor;
    front_dma_cursor = (s32)vertex_tag_slot + 0x10;
    *(u128_t *)(vertex_tag_slot + 0x10) = *(u128_t *)front_rect_vertex_giftag_0038AF30;
    *(s16 *)front_dma_cursor = -0x7FFC;
    vertex_tag = (u8 *)front_dma_cursor;
    vertices = vertex_tag + 0x10;
    front_dma_cursor = (s32)vertices;
    *(long *)(vertex_tag + 0x10) = ((x0 << 4) + front_screen_offset_x_0038AF30_0038AF30 - 8) | ((long)((y0 << 4) + front_screen_offset_y_0038AF30_0038AF30 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(vertices + 8) = ((x1 << 4) + front_screen_offset_x_0038AF30_0038AF30 - 8) | ((long)((y0 << 4) + front_screen_offset_y_0038AF30_0038AF30 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(vertices + 0x10) = ((x0 << 4) + front_screen_offset_x_0038AF30_0038AF30 - 8) | ((long)((y1 << 4) + front_screen_offset_y_0038AF30_0038AF30 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(vertices + 0x18) = ((x1 << 4) + front_screen_offset_x_0038AF30_0038AF30 - 8) | ((long)((y1 << 4) + front_screen_offset_y_0038AF30_0038AF30 - 8) << 16) | 0xFFFFF000000000UL;
    front_dma_cursor = front_dma_cursor + 0x20;
}
/* localdecomp:end func_0038AF30 */

LINKER_REMNANT("asm/remnants", func_0038B118);
