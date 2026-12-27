#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/math/rand_below.h"
#include "vu0.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 382780.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_00382848 */
extern s32 random_next(void);
/* Returns a random integer from 0 to a0 - 1. */
s32 rand_below(s32 n) {
    return random_next() % n;
}
/* localdecomp:end func_00382848 */

/* localdecomp:start func_00382878 */
/* Returns a random integer from lo to hi inclusive. */
s32 rand_int(s32 lo, s32 hi) {
    return random_next() % (hi - lo + 1) + lo;
}
/* localdecomp:end func_00382878 */

/* localdecomp:start func_003828C0 */
extern s32 random_next_short(void);
/* Returns a random float from a to b, using a 15-bit random number. */
f32 rand_range(f32 lo, f32 hi) {
    return lo + (f32)random_next_short() * (hi - lo) * (1.0f / 32768.0f);
}
/* localdecomp:end func_003828C0 */

/* localdecomp:start func_00382918 */
extern f32 rand_angle(void);
void func_00389D60(void (*callback)(s32), s32 argument);
void func_00389F18(void (*callback)(s32), s32 argument);

/* Returns a random angle between -pi and pi radians. */
f32 rand_angle(void) {
    return (f32)(random_next() - 0x4000) * 3.1415927f * (1.0f / 16384.0f);
}
/* localdecomp:end func_00382918 */

/* localdecomp:start func_00382960 */
extern f32 rand_range(f32, f32);
extern void dir_from_angles(struct DirFromAnglesOut *, f32, f32, f32);
/* Writes to a0 a vector with a random direction and a random length from x to y. */
void rand_direction(s32 out, f32 min_length, f32 max_length) {
    f32 yaw = rand_angle();
    f32 pitch = rand_angle();
    dir_from_angles(out, rand_range(min_length, max_length), yaw, pitch);
}
/* localdecomp:end func_00382960 */

/* localdecomp:start func_003829D8 */
extern s32 D_001D9A28_003829F8[2];
extern s32 D_001D9A30_003829F8[2];
extern s32 mode_frame_count;
extern f32 fast_cos(f32);
extern void colour_lerp(s32, s32, f32);
__asm__(".extern D_001D9D08_003829F8, 16");

/* Returns a color that pulses between two colors. The counter for slot idx advances once per
   game frame; mode 0 ramps up and down, mode 1 gives a sharp sine-shaped pulse and other modes
   hold halfway. The period is scaled by 5/6. Same code as frontbin's `color_pulse_blend`. */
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


/* localdecomp:start func_00382B40 */
extern f32 fast_sin(f32);

/* Writes the vector of the given length pointing at the given yaw and pitch (radians), with z
   up. */
void dir_from_angles(struct DirFromAnglesOut *out, f32 length, f32 yaw, f32 pitch) {
    f32 cos_pitch;

    cos_pitch = fast_cos(pitch);
    (out->unk_00) = (f32) (fast_cos(yaw) * length * cos_pitch);
    (out->unk_04) = (f32) (fast_sin(yaw) * length * cos_pitch);
    (out->unk_08) = (f32) (fast_sin(pitch) * length);
}
/* localdecomp:end func_00382B40 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00382BD0);

/* localdecomp:start func_00382BF0 */
extern struct CameraViews camera_views_xr00382BF0[];
void func_00389D60(void (*callback)(s32), s32 argument);
void func_00389F18(void (*callback)(s32), s32 argument);

/* Sets a camera view's field of view. Mode 0 snaps to it, modes 1 and 2 blend over a number of
   frames (snapping when that is 0), and mode 3 springs toward it with the given acceleration,
   damping and speed limit. */
void camera_fov_set(s32 view_index, s32 frames, s32 mode, f32 fov, f32 accel, f32 damping, f32 max_speed) {
    struct CameraViews *view = &camera_views_xr00382BF0[view_index];
    switch (mode) {
    case 0:
        view->unk_424 = fov;
        view->unk_439 = 1;
        view->unk_438 = 0;
        break;
    case 1:
    case 2:
        if (frames == 0) {
            view->unk_424 = fov;
            view->unk_438 = 0;
        } else {
            f32 duration = (f32)frames;
            view->unk_438 = mode;
            view->unk_440 = view->unk_428;
            view->unk_43A = frames;
            view->unk_43C = 1.0f / duration;
        }
        view->unk_439 = 1;
        break;
    case 3:
        view->unk_438 = mode;
        view->unk_424 = fov;
        view->unk_439 = 1;
        view->unk_42C = accel;
        view->unk_430 = damping;
        view->unk_434 = max_speed;
        break;
    }
}
/* localdecomp:end func_00382BF0 */

extern struct CameraViews camera_views_00382CB8[];
extern f32 render_view_fov_tangent[];
extern void camera_angle_spring(f32 *, f32, f32, f32, f32, f32);
extern s32 timer_tick_short(void *);
extern f32 cosine_ease(f32, f32, f32);
extern void view_projection_setup();
/* localdecomp:start func_00382CB8 */
/* Advances a camera view's field of view change by one frame and, while it is changing, updates
   the projection from the tangent of half the angle. Same code as frontbin's `update_camera_fov`. */
void update_camera_fov(s32 view_index) {
    struct CameraViews *view = &camera_views_00382CB8[view_index];
    f32 half_fov; f32 sine; f32 value;
    if (view->unk_439 == 1) {
        switch (view->unk_438) {
        case 0:
            view->unk_439 = 0;
            view->unk_428 = view->unk_424;
            break;
        case 3:
            value = ((f32 (*)(f32 *, f32, f32, f32, f32, f32))camera_angle_spring)(&view->unk_424 - 1, view->unk_428, view->unk_424, view->unk_42C, view->unk_430, view->unk_434);
            view->unk_428 = value;
            { f32 error = value - view->unk_424, abs_error; abs_error = fabs_asm(error); if (abs_error < 0.0001f) view->unk_439 = 0; }
            break;
        case 1:
            if (timer_tick_short(&view->unk_43A) != 0) view->unk_439 = 0;
            { f32 t = (f32)view->unk_43A * view->unk_43C; view->unk_428 = view->unk_424 + (view->unk_440 - view->unk_424) * t; }
            break;
        case 2:
            if (timer_tick_short(&view->unk_43A) != 0) view->unk_439 = 0;
            view->unk_428 = cosine_ease(view->unk_424, view->unk_440, (f32)view->unk_43A * view->unk_43C);
            break;
        }
        half_fov = view->unk_428 * 0.5f;
        sine = fast_sin(half_fov);
        render_view_fov_tangent[0] = sine / fast_cos(half_fov);
        view_projection_setup();
    }
}
/* localdecomp:end func_00382CB8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00382E50);

/* localdecomp:start func_00382E60 */
void copy_qwords(void *, void *, s32);
extern struct CameraViews camera_views[];
extern u8 camera_snapshots[];
extern u8 camera_snapshot_pvars[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ void *saved_pvars;
} RandBelowSavedCamera;


/* Saves a copy of view arg0's current camera (0xB0 bytes) and of its 0x280 bytes of pvars in
   per-view buffers, and points the copy at the copied pvars. */
void snapshot_camera(s32 view_index) {
    s32 pvar_offset;
    void *saved_pvars;
    RandBelowSavedCamera *saved_camera;

    saved_camera = (view_index * 0xB0) + camera_snapshots;
    { struct CameraViews *view = &camera_views[view_index]; copy_qwords(saved_camera, view->unk_50, 0xB0); }
    pvar_offset = view_index * 0x780;
    saved_pvars = pvar_offset + camera_snapshot_pvars;
    copy_qwords(saved_pvars, pvar_offset + (camera_snapshot_pvars - 0x500), 0x280);
    (saved_camera->saved_pvars) = saved_pvars;
}
/* localdecomp:end func_00382E60 */
TEXT_PADDING(2);
