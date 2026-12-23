#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/math/rand_below.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 382780.c's earlier functions (tools/port_from_us.py) */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_37E0F0;
typedef int Q_37E0F0 __attribute__((mode(TI)));
extern u8 *level_cuboids;
extern void vec_rotate_by_matrix(void *, void *, void *);

/* localdecomp:start func_00382848 */
extern s32 func_0013D3E0(void);
/* Returns a random integer from 0 to a0 - 1. */
s32 rand_below(s32 n) {
    return func_0013D3E0() % n;
}
/* localdecomp:end func_00382848 */

/* localdecomp:start func_00382878 */
extern s32 func_0013D3E0(void);
/* Returns a random integer from lo to hi inclusive. */
s32 rand_int(s32 lo, s32 hi) {
    return func_0013D3E0() % (hi - lo + 1) + lo;
}
/* localdecomp:end func_00382878 */

/* localdecomp:start func_003828C0 */
extern s32 func_13D3E0(void);
/* Returns a random float from a to b, using a 15-bit random number. */
f32 rand_range(f32 lo, f32 hi) {
    return lo + (f32)func_13D3E0() * (hi - lo) * (1.0f / 32768.0f);
}
/* localdecomp:end func_003828C0 */

extern s32 func_0013D3E0(void);
/* localdecomp:start func_00382918 */
extern s32 func_0013D3E0(void);
extern s32 func_0013D3E0(void);
extern s32 func_0013D3E0(void);
extern s32 func_0013D3E0(void);
extern f32 rand_angle(void);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
void func_00389D60(void (*callback)(s32), s32 argument);
extern void (*moby_draw_callbacks[])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
void func_00389F18(void (*callback)(s32), s32 argument);
extern void (*moby_effect_callbacks[])(s32);
extern void (*draw_callbacks_late[])(int);
extern void (*draw_callbacks_late_00389FE0)(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void (*draw_callbacks_late[])(int);
extern void (*camera_view_callbacks[2])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void (*draw_callbacks_late[])(int);

/* Returns a random angle between -pi and pi radians. */
f32 rand_angle(void) {
    return (f32)(func_0013D3E0() - 0x4000) * 3.1415927f * (1.0f / 16384.0f);
}
/* localdecomp:end func_00382918 */

/* localdecomp:start func_00382960 */
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
/* Writes to a0 a vector with a random direction and a random length from x to y. */
void rand_direction(s32 out, f32 min_length, f32 max_length) {
    f32 yaw = rand_angle();
    f32 pitch = rand_angle();
    dir_from_angles(out, rand_range(min_length, max_length), yaw, pitch);
}
/* localdecomp:end func_00382960 */

/* localdecomp:start func_003829D8 */
/* log: frontbin twin func_003825F8 with boot_elf names; the file's _003829F8 aliases and callees declared at file scope */
extern s32 D_001D9A28_003829F8[2];
extern s32 D_001D9A30_003829F8[2];
extern s32 mode_frame_count;
extern f32 fast_cos(f32);
extern void colour_lerp(s32, s32, f32);
__asm__(".extern D_001D9D08_003829F8, 16");

/* Returns a color that pulses between two colors. The counter for slot idx advances once per
   game frame; mode 0 ramps up and down, mode 1 gives a sharp sine-shaped pulse and other modes
   hold halfway. The period is scaled by 5/6. Same code as frontbin's func_003825F8. */
u32 color_pulse_blend(u32 color_a, u32 color_b, s32 period_frames, s32 slot, s32 reset, s32 mode) {
    s32 *last_frame = &D_001D9A30_003829F8[slot];
    s32 *counter = &D_001D9A28_003829F8[slot];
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
/* localdecomp:end func_003829D8 */

extern s32 D_001D9A28_003829F8[2];
extern s32 D_001D9A30_003829F8[2];
extern s32 mode_frame_count;
extern f32 fast_cos(f32);
extern void colour_lerp(s32, s32, f32);

/* localdecomp:start func_00382B40 */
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
/* localdecomp:end func_00382B40 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00382BD0);

typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; u16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } E_0037E568;
extern E_0037E568 camera_views_00382BF0[];
/* localdecomp:start func_00382BF0 */
typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; u16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } CameraViewFov;
extern CameraViewFov camera_views_xr00382BF0[];
extern void (*camera_view_callbacks_00382B20[1])(s32);
void func_00389D60(void (*callback)(s32), s32 argument);
void func_00389F18(void (*callback)(s32), s32 argument);
extern void (*draw_callbacks_late_00389FE0)(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void (*draw_callbacks_late[])(int);

/* Sets a camera view's field of view. Mode 0 snaps to it, modes 1 and 2 blend over a number of
   frames (snapping when that is 0), and mode 3 springs toward it with the given acceleration,
   damping and speed limit. */
void camera_fov_set(s32 view_index, s32 frames, s32 mode, f32 fov, f32 accel, f32 damping, f32 max_speed) {
    CameraViewFov *view = &camera_views_xr00382BF0[view_index];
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
/* localdecomp:end func_00382BF0 */

typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; s16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } E_0037E630;
extern E_0037E630 camera_views_00382CB8[];
extern f32 render_view_fov_tangent[];
extern void camera_angle_spring(f32 *, f32, f32, f32, f32, f32);
extern s32 timer_tick_short(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 cosine_ease(f32, f32, f32);
extern void view_projection_setup();
/* localdecomp:start func_00382CB8 */
/* Advances a camera view's field of view change by one frame and, while it is changing, updates
   the projection from the tangent of half the angle. Same code as frontbin's func_003828D8. */
void update_camera_fov(s32 view_index) {
    E_0037E630 *view = &camera_views_00382CB8[view_index];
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
/* localdecomp:end func_00382CB8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00382E50);

/* localdecomp:start func_00382E60 */
void copy_qwords(void *, void *, s32);
typedef struct { u8 pad0[0x50]; void *f50; u8 pad54[0x460 - 0x54]; } S_00222500_0037E7D8;
extern S_00222500_0037E7D8 camera_views[];
extern u8 camera_snapshots[];
extern u8 camera_snapshot_pvars[];

/* Saves a copy of view arg0's current camera (0xB0 bytes) and of its 0x280 bytes of pvars in
   per-view buffers, and points the copy at the copied pvars. */
void snapshot_camera(s32 view_index) {
    s32 pvar_offset;
    void *saved_pvars;
    void *saved_camera;

    saved_camera = (view_index * 0xB0) + camera_snapshots;
    { S_00222500_0037E7D8 *view = &camera_views[view_index]; copy_qwords(saved_camera, view->f50, 0xB0); }
    pvar_offset = view_index * 0x780;
    saved_pvars = pvar_offset + camera_snapshot_pvars;
    copy_qwords(saved_pvars, pvar_offset + (camera_snapshot_pvars - 0x500), 0x280);
    (*(void **)((u8 *)(saved_camera) + 0x70)) = saved_pvars;
}
/* localdecomp:end func_00382E60 */
TEXT_PADDING(2);
