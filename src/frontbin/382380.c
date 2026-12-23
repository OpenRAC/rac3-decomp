#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00387268(void);
extern void func_00387F68(void);
extern void func_00388138(void);
/* --- end of declarations from other files --- */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_37E0F0;
typedef int Q_37E0F0 __attribute__((mode(TI)));
extern u8 *D_001D9A20;
extern void func_0038D000_00382380(void *, void *, void *);
/* localdecomp:start func_00382380 */
/* Tests whether a point lies inside cuboid idx by transforming it into the cuboid's local space,
   where the box spans -1 to 1 on each axis. Returns 1 if inside; writes the local position to
   out when out is given. Returns 0 for index -1. */
s32 func_00382380(void *point, s32 cuboid_index, Q_37E0F0 *local_out) {
    V4_37E0F0 offset;
    V4_37E0F0 local;
    u8 *cuboid;
    Q_37E0F0 p, q, t;
    if (cuboid_index == -1) {
        return 0;
    }
    cuboid = D_001D9A20 + cuboid_index * 0x80;
    __asm__("lqc2 %0, %1" : "=j"(p) : "m"(*(V4_37E0F0 *)point));
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(V4_37E0F0 *)(cuboid + 0x30)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(t) : "j"(p), "j"(q));
    __asm__("sqc2 %1, %0" : "=m"(offset) : "j"(t));
    offset.w = 0.0f;
    func_0038D000_00382380(&local, &offset, cuboid + 0x40);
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
s32 func_00382468(s32 n) {
    return func_0013D3E0() % n;
}
/* localdecomp:end func_00382468 */

/* localdecomp:start func_00382498 */
extern s32 func_0013D3E0(void);
/* Returns a random integer from lo to hi inclusive. */
s32 func_00382498(s32 lo, s32 hi) {
    return func_0013D3E0() % (hi - lo + 1) + lo;
}
/* localdecomp:end func_00382498 */

/* localdecomp:start func_003824E0 */
extern s32 func_13D3E0(void);
/* Returns a random float from a to b, using a 15-bit random number. */
f32 func_003824E0(f32 lo, f32 hi) {
    return lo + (f32)func_13D3E0() * (hi - lo) * (1.0f / 32768.0f);
}
/* localdecomp:end func_003824E0 */

extern s32 func_0013D3E0(void);
/* localdecomp:start func_00382538 */
extern s32 func_0013D3E0(void);
/* Returns a random angle between -pi and pi radians. */
f32 func_00382538(void) {
    return (f32)(func_0013D3E0() - 0x4000) * 3.1415927f * (1.0f / 16384.0f);
}
/* localdecomp:end func_00382538 */

/* localdecomp:start func_00382580 */
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
/* Writes to out a vector with a random direction and a random length from min_length to
   max_length. */
void func_00382580(s32 out, f32 min_length, f32 max_length) {
    f32 yaw = func_00382538();
    f32 pitch = func_00382538();
    func_00382760(out, func_003824E0(min_length, max_length), yaw, pitch);
}
/* localdecomp:end func_00382580 */

/* localdecomp:start func_003825F8 */
extern s32 D_001D9D08;
extern s32 D_001D9A28[2];
extern s32 D_001D9A30[2];
__asm__(".extern D_001D9D08, 16");

/* Returns a color that pulses between two colors. The counter for slot idx advances once per
   game frame; mode 0 ramps up and down, mode 1 gives a sharp sine-shaped pulse and other modes
   hold halfway. The period is scaled by 5/6. */
u32 func_003825F8(u32 color_a, u32 color_b, s32 period_frames, s32 slot, s32 reset, s32 mode) {
    extern f32 func_0038D098(f32);
    extern void func_0038DBD8(s32, s32, f32);
    s32 *last_frame = &D_001D9A30[slot];
    s32 *counter = &D_001D9A28[slot];
    s32 period;
    s32 phase;
    f32 blend;

    if (*last_frame != D_001D9D08) {
        *last_frame = D_001D9D08;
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
        blend = func_0038D098((f32)(*counter % period) / (f32)period * 3.1415925f);
        blend = blend * blend;
        blend = blend * blend;
        break;
    default:
        blend = 0.5f;
        break;
    }
    return ((u32 (*)(s32, s32, f32))func_0038DBD8)(color_b, color_a, blend);
}
/* localdecomp:end func_003825F8 */

extern s32 D_001D9A28_0037E368[2];
extern s32 D_001D9A30_0037E368[2];
extern s32 D_001D9D08_0037E368;
extern f32 func_0038D098(f32);
extern void func_0038DBD8(s32, s32, f32);

/* localdecomp:start func_00382760 */
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

/* Writes the vector of the given length pointing at the given yaw and pitch (radians), with z
   up. */
void func_00382760(void *out, f32 length, f32 yaw, f32 pitch) {
    f32 cos_pitch;

    cos_pitch = func_0038D098(pitch);
    (*(f32 *)((u8 *)(out) + 0)) = (f32) (func_0038D098(yaw) * length * cos_pitch);
    (*(f32 *)((u8 *)(out) + 4)) = (f32) (func_0038D0B0(yaw) * length * cos_pitch);
    (*(f32 *)((u8 *)(out) + 8)) = (f32) (func_0038D0B0(pitch) * length);
}
/* localdecomp:end func_00382760 */

LINKER_REMNANT("asm/remnants", func_003827F0);

typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; u16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } E_0037E568;
extern E_0037E568 D_00222480_00382810[];
/* localdecomp:start func_00382810 */
/* Sets a camera view's field of view. Mode 0 snaps to it, modes 1 and 2 blend over a number of
   frames (snapping when that is 0), and mode 3 springs toward it with the given acceleration,
   damping and speed limit. */
void func_00382810(s32 view_index, s32 frames, s32 mode, f32 fov, f32 accel, f32 damping, f32 max_speed) {
    E_0037E568 *view = &D_00222480_00382810[view_index];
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
extern E_0037E630 D_00222480_003828D8[];
extern f32 D_002259B0[];
extern s32 func_0038CB00(void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C3BE8(f32, f32, f32);
extern void func_003873C0();
/* localdecomp:start func_003828D8 */
#include "vu0.h"
extern void func_00382C58(f32 *, f32, f32, f32, f32, f32);
/* Advances a camera view's field of view change by one frame and, while it is changing, updates
   the projection from the tangent of half the angle. */
void func_003828D8(s32 view_index) {
    E_0037E630 *view = &D_00222480_003828D8[view_index];
    f32 half_fov; f32 sine; f32 value;
    if (view->b439 == 1) {
        switch (view->b438) {
        case 0:
            view->b439 = 0;
            view->f428 = view->f424;
            break;
        case 3:
            value = ((f32 (*)(f32 *, f32, f32, f32, f32, f32))func_00382C58)(&view->f424 - 1, view->f428, view->f424, view->f42C, view->f430, view->f434);
            view->f428 = value;
            { f32 error = value - view->f424, abs_error; abs_error = fabs_asm(error); if (abs_error < 0.0001f) view->b439 = 0; }
            break;
        case 1:
            if (func_0038CB00(&view->h43A) != 0) view->b439 = 0;
            { f32 t = (f32)view->h43A * view->f43C; view->f428 = view->f424 + (view->f440 - view->f424) * t; }
            break;
        case 2:
            if (func_0038CB00(&view->h43A) != 0) view->b439 = 0;
            view->f428 = func_003C3BE8(view->f424, view->f440, (f32)view->h43A * view->f43C);
            break;
        }
        half_fov = view->f428 * 0.5f;
        sine = func_0038D0B0(half_fov);
        D_002259B0[0] = sine / func_0038D098(half_fov);
        func_003873C0();
    }
}
/* localdecomp:end func_003828D8 */

LINKER_REMNANT("asm/remnants", func_00382A70);

/* localdecomp:start func_00382A80 */
void func_0038CD28(void *, void *, s32);
typedef struct { u8 pad0[0x50]; void *f50; u8 pad54[0x460 - 0x54]; } S_00222500_0037E7D8;
extern S_00222500_0037E7D8 D_00222480[];
extern u8 D_00224B10[];
extern u8 D_00225450[];

/* Saves a copy of view view_index's current camera (0xB0 bytes) and of its 0x280 bytes of pvars
   in per-view buffers, and points the copy at the copied pvars. */
void func_00382A80(s32 view_index) {
    s32 pvar_offset;
    void *saved_pvars;
    void *saved_camera;

    saved_camera = (view_index * 0xB0) + D_00224B10;
    { S_00222500_0037E7D8 *view = &D_00222480[view_index]; func_0038CD28(saved_camera, view->f50, 0xB0); }
    pvar_offset = view_index * 0x780;
    saved_pvars = pvar_offset + D_00225450;
    func_0038CD28(saved_pvars, pvar_offset + (D_00225450 - 0x500), 0x280);
    (*(void **)((u8 *)(saved_camera) + 0x70)) = saved_pvars;
}
/* localdecomp:end func_00382A80 */
TEXT_PADDING(2);

extern s32 D_001D9A80[2];
extern void (*D_001D9A40[2])(s32);
/* localdecomp:start func_00382B20 */
extern s32 D_001D9A80_00382B20[1];
extern void (*D_001D9A40_00382B20[1])(s32);
/* Calls every callback queued for the given camera view, passing the view index, then empties
   the queue. Each view has 16 slots. */
void func_00382B20(s32 view_index) {
    s32 i;
    for (i = 0; i < D_001D9A80_00382B20[view_index]; i++) D_001D9A40_00382B20[view_index * 16 + i](view_index);
    D_001D9A80_00382B20[view_index] = 0;
}
/* localdecomp:end func_00382B20 */

/* localdecomp:start func_00382BC8 */
/* PAL candidate for func_00382BC8 (frontbin, 0x382BC8). Plain C only. */

/* One step of a damped spring from value toward target: updates the velocity, limits it to
   max_speed (when nonzero) and to the remaining distance, and returns the new value. */
f32 func_00382BC8(f32 *velocity, f32 value, f32 target, f32 accel, f32 damping, f32 max_speed) {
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
extern void func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
/* The angle version of the damped spring step in func_00382BC8: the difference and the sum wrap
   around. Updates the velocity, limits it to max_speed (when nonzero) and to the remaining
   difference, and ends by adding it to the angle. */
void func_00382C58(f32 *velocity, f32 angle, f32 target, f32 accel, f32 damping, f32 max_speed) {
    f32 difference;
    f32 old_velocity;
    f32 new_velocity;
    f32 clamped_velocity;
    f32 distance_limit;
    f32 speed_limit;

    speed_limit = max_speed;
    difference = func_0038DB00(target, angle);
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
    func_0038DAB8(angle, *velocity);
}
/* localdecomp:end func_00382C58 */

LINKER_REMNANT("asm/remnants", func_00382D40);

/* localdecomp:start func_00382D48 */
s32 func_00381D78(void *, s32, s32, s32);           /* extern */
extern void func_003C2880(s32 p);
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
            func_003C2880(handle);
            (*(s32 *)((u8 *)(view) + 0xC4)) = 0;
        }
    }
}
/* localdecomp:end func_00382D48 */
TEXT_PADDING(2);

/* localdecomp:start func_00382DC8 */
typedef struct { s32 a, b, c, d, e; } S_37D000;
extern S_37D000 D_00380F80[];
/* Calls the entry handler of the camera's type, if it has one. */
void func_00382DC8(u8 *camera) {
    void (*handler)(u8 *) = (void (*)(u8 *))D_00380F80[*(s16 *)(camera + 0x8C)].c;
    if (handler != 0) {
        handler(camera);
    }
}
/* localdecomp:end func_00382DC8 */

typedef int u128_37EB68 __attribute__((mode(TI)));
typedef struct { u8 p0[0x2B8]; f32 f2B8; u8 p2BC[0xC]; f32 f2C8; u8 p2CC[0x58]; s32 f324; u8 p328[0x138]; } E_37EB68;
extern E_37EB68 D_00222480_00382E10[];
extern u8 *D_001D9A84;
extern u8 D_002251D0[];
/* localdecomp:start func_00382E10 */
typedef struct { u8 p0[0x2B8]; f32 f2B8; u8 p2BC[0xC]; f32 f2C8; u8 p2CC[0x58]; s32 f324; u8 p328[0x138]; } E_37EB68_xr00382E10;
extern void func_00382A80(s32);
extern void func_00382DC8(u8 *);
extern void func_00382E10(u8 *, s32);

/* Makes camera the active camera of its view. How it takes over depends on the outgoing camera's
   request and the new camera's blend setting: a cut, a timed blend, or starting from the old
   camera's orientation and position. A nonzero force_cut forces the cut. */
void func_00382E10(u8 *camera, s32 force_cut) {
    s32 view_index = *(s32 *)(camera + 0x94);
    s32 view_slot = view_index;
    u8 *view = (u8 *)D_00222480 + view_index * 0x460;
    u8 *previous = *(u8 **)(view + 0x50);
    s32 transition = *(s16 *)(previous + 0x7E);
    u8 *settings;
    s32 blend_mode;
    s32 pvar_offset;
    f32 blend_speed;
    if (force_cut != 0 || *(s32 *)(view + 0x458) > 0) transition = 4;
    settings = *(u8 **)((u8 *)((*(s16 *)(camera + 0x84) << 5) + (s32)D_001D9A84) + 0x1C);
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
                ((E_37EB68_xr00382E10 *)((u8 *)D_00222480 + view_slot * 0x460))->f2C8 = blend_speed;
                ((E_37EB68_xr00382E10 *)((u8 *)D_00222480 + view_slot * 0x460))->f2B8 = blend_speed;
            } else {
                ((E_37EB68_xr00382E10 *)((u8 *)D_00222480 + view_slot * 0x460))->f2C8 = 0.018f;
                ((E_37EB68_xr00382E10 *)((u8 *)D_00222480 + view_slot * 0x460))->f2B8 = 0.018f;
            }
        } else if (blend_mode == 5) {
            blend_speed = *(f32 *)(camera + 0x78);
            view[0x2A3] = 2;
            if (0.0f < blend_speed) {
                ((E_37EB68_xr00382E10 *)((u8 *)D_00222480 + view_slot * 0x460))->f324 = blend_speed;
            } else {
                ((E_37EB68_xr00382E10 *)((u8 *)D_00222480 + view_slot * 0x460))->f324 = 0x28;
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
                ((E_37EB68_xr00382E10 *)((u8 *)D_00222480 + view_slot * 0x460))->f2C8 = blend_speed;
                ((E_37EB68_xr00382E10 *)((u8 *)D_00222480 + view_slot * 0x460))->f2B8 = blend_speed;
            } else {
                ((E_37EB68_xr00382E10 *)((u8 *)D_00222480 + view_slot * 0x460))->f2C8 = 0.018f;
                ((E_37EB68_xr00382E10 *)((u8 *)D_00222480 + view_slot * 0x460))->f2B8 = 0.018f;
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
    func_0038CD28(D_002251D0 + pvar_offset, D_002251D0 - 0x280 + pvar_offset, 0x280);
    *(u8 **)(*(u8 **)(view + 0x54) + 0x70) = D_002251D0 + pvar_offset;
    *(u8 **)(view + 0x50) = camera;
    *(u8 **)(camera + 0x70) = D_002251D0 - 0x280 + pvar_offset;
    /* From here on the variable refers to the new camera. */
    previous = camera;
    *(s32 *)(view + 0x454) = 0;
    func_00382DC8(previous);
    func_00382A80(view_index);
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
extern u8 *D_001D9A84_00383128;
typedef struct { u8 p0[0x10]; s32 f10; u8 p14[0xC]; } G2_37EE80;
extern G2_37EE80 *D_001D9E50;
extern A_37EE80 D_001A4BE0_00383128;
extern E_37EE80 D_00222480_00383128[];
extern u8 D_002225D0[];
extern s32 func_00382380_00383128(void *, s32, s32);
/* localdecomp:start func_00383128 */
/* Decides whether a camera may take over a view from the current one, using its type's own check
   and then its activation rule (priority at +0x7C, a trigger cuboid, or hero state). Returns 1
   if it may. */
s32 func_00383128(s32 view_index, u8 *camera, u8 *current) {
    u8 *rule = camera + 0x74;
    s32 (*type_check)(u8 *, u8 *);
    s32 verdict;
    if (camera[0x7C] == 0) return 0;
    type_check = (s32 (*)(u8 *, u8 *))D_00380F80[*(s16 *)(camera + 0x8C)].b;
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
        T_37EE80 *e = ((R_37EE80 *)(D_001D9A84_00383128 + *(s16 *)(camera + 0x84) * 32))->f1C;
        if (current != 0 && *(s16 *)(current + 0x7E) == 0 && !(rule[8] > current[0x7C])) break;
        { u8 *p = D_002225D0 + view_index * 0x460; if (func_00382380_00383128(p + 0x40, e->fC, 0) != 0) return 1; }
        break;
    }
    case 7: {
        s32 kind = *(s16 *)(camera + 0x86);
        T_37EE80 *e;
        s32 a5, a7, k;
        if (kind != ((E_37EE80 *)(view_index * 0x460 + (s32)D_00222480_00383128))->f24C) break;

        if (*(s16 *)(current + 0x7E) == 0 && !(rule[8] > current[0x7C])) break;
        if (kind != 3) return 1;
        e = ((R_37EE80 *)((s32)D_001D9A84_00383128 + (*(s16 *)(camera + 0x84) << 5)))->f1C;
        if (D_001A4BE0_00383128.f25CC == 0x1A) {
            a5 = D_001A4BE0_00383128.f690;
            a7 = D_001A4BE0_00383128.f6A0;
        } else {
            a5 = D_001A4BE0_00383128.f5D0;
            a7 = D_001A4BE0_00383128.f5E0;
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
extern S_37D000 D_00380F80[];
/* Calls the camera type's first per-frame handler, if it has one. */
void func_00383338(u8 *camera) {
    void (*handler)(u8 *) = (void (*)(u8 *))D_00380F80[*(s16 *)(camera + 0x8C)].e;
    if (handler != 0) {
        handler(camera);
    }
}
/* localdecomp:end func_00383338 */

extern u8 D_00222A10_00383380[];
extern u8 D_001D9B10_00383380[8];
extern s32 func_00383128(s32, u8 *, u8 *);
extern void func_00382E10(u8 *, s32);
extern void func_00382B20(s32);
/* localdecomp:start func_00383380 */
/* Runs one frame of the given camera view: pre-updates the current camera, switches to any of
   the 48 camera slots that may take over, updates it, stores its position and runs the view's
   queued callbacks. Returns -1. */
s32 func_00383380(s32 view_index) {
    s32 changed = 0;
    s32 i;
    u8 *current = (u8 *)((S_00222500_0037E7D8 *)(view_index * 0x460 + (s32)D_00222480))->f50;
    u8 *candidate;
    u8 *slot_in_use;
    void (*handler)(u8 *);
    f32 *src;
    f32 *dst;
    func_00383338(current);
    candidate = (u8 *)(view_index * 0x2100 + (s32)D_00222A10_00383380);
    slot_in_use = (u8 *)(view_index * 0x30 + (s32)D_001D9B10_00383380);
    for (i = 0; i < 48; i++) {
        if (*slot_in_use != 0 && candidate != current && func_00383128(view_index, candidate, current) != 0) {
            current = candidate;
            changed = 1;
        }
        candidate += 0xB0;
        slot_in_use++;
    }
    if (changed != 0) {
        func_00382E10(current, 0);
    }
    handler = (void (*)(u8 *))D_00380F80[*(s16 *)(current + 0x8C)].d;
    func_00382D48(view_index, current);
    if (handler != 0) {
        handler(current);
    }
    src = (f32 *)(current + 0x30);
    dst = (f32 *)(current + 0x64);
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    func_00382B20(view_index);
    return -1;
}
/* localdecomp:end func_00383380 */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_37F228;
typedef int Q_37F228 __attribute__((mode(TI)));
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D0C8(f32);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CF68(s32 a, s32 b, f32 x);
/* localdecomp:start func_003834D0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003834D0;
/* Expresses the offset from b to a as angles: out[0] is the yaw from forward c around up n
   (signed using d4), out[1] the pitch above that heading, and out[2] the distance. */
void func_003834D0(f32 *out, V_003834D0 *target, V_003834D0 *origin, V_003834D0 *forward, V_003834D0 *side, V_003834D0 *up) {
    V_003834D0 offset, vertical, flat, unit, heading;
    f32 dot, length, angle, half_pi;
    vec_sub_ba(&offset, target, origin);
    dot = func_0038CE68(&offset, up);
    func_0038CF68((s32)&vertical, (s32)up, dot);
    vec_sub_ab(&flat, &offset, &vertical);
    dot = func_0038CE68(forward, &flat);
    length = func_0038CEA8(&flat);
    if (length == 0.0f) length = 0.0001f;
    half_pi = 1.5707964f;
    angle = half_pi - func_0038D0C8(dot / length);
    func_0038CF68((s32)&unit, (s32)&flat, 1.0f);
    if (func_0038CE68(side, &unit) < 0.0f) angle = -angle;
    out[0] = angle;
    func_0038D890(&heading, forward, up, angle);
    dot = func_0038CE68(&heading, &offset);
    length = func_0038CEA8(&offset);
    if (length == 0.0f) length = 0.0001f;
    half_pi = half_pi - func_0038D0C8(dot / length);
    func_0038CF68((s32)&unit, (s32)&offset, 1.0f);
    angle = -half_pi;
    if (func_0038CE68(up, &unit) < 0.0f) angle = half_pi;
    out[1] = angle;
    out[2] = func_0038CEA8(&offset);
}
/* localdecomp:end func_003834D0 */

/* localdecomp:start func_003836C8 */
typedef int u128_37F420 __attribute__((mode(TI)));
extern void func_0038CF68(s32 a, s32 b, f32 x);
extern void func_003834D0();
extern u8 D_00222480_003836C8[];
/* Re-expresses a player's blend target position (camera+0x360) relative to the hero: takes the
   hero object's three rotation axes, stores its forward and up, and turns the position into yaw,
   pitch and distance around the hero (camera+0x310). */
void func_003836C8(s32 player) {
    u128_37F420 axes[3];
    u8 *camera = D_00222480_003836C8 + player * 0x460;
    u8 *hero_info = camera + 0x150;
    func_0038CF68((s32)&axes[0], *(s32 *)(hero_info + 0xF0) + 0xC0, 1.0f);
    func_0038CF68((s32)&axes[1], *(s32 *)(hero_info + 0xF0) + 0xD0, 1.0f);
    func_0038CF68((s32)&axes[2], *(s32 *)(hero_info + 0xF0) + 0xE0, 1.0f);
    *(u128_37F420 *)(camera + 0x330) = axes[0];
    *(u128_37F420 *)(camera + 0x340) = axes[2];
    func_003834D0(camera + 0x310, camera + 0x360, camera + 0x190, &axes[0], &axes[1], &axes[2]);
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
void func_003837A0(s32 player) {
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
/* The reverse of func_003837A0: when the previous blend mode was not 0, copies the position and
   rotation from the relative-mode slots back into the mode 0 slots. */
void func_003837F8(s32 player) {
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
extern void func_003836C8(s32);
extern void func_003837A0(s32);
extern void func_003837F8(s32);
extern void func_0038CF68(s32 a, s32 b, f32 x);
extern void func_003834D0();
extern void func_003C47E8(void *, void *);
/* Sets up the current blend for the player of camera cam. A newly requested blend (state 1)
   records cam's pose as the target of its mode; a change of mode on a running blend converts the
   stored pose. The blend is then marked running, and the pending progress values (mode 0) or the
   frame count (modes 1 and 2) are set. */
void func_00383830(u8 *cam) {
    u128_t axes[3];
    s32 player = *(s32 *)(cam+0x94);
    u8 *camera = (u8 *)&D_00222480[player];
    State_00383830 *blend = (State_00383830 *)(camera+0x2A0);
    if (blend->state == 1) {
        if (blend->mode == 0) {
            *(u128_t *)(camera+0x2F0)=*(u128_t *)(cam+0x30);
            func_003C47E8(camera+0x300,cam);
        } else if (blend->mode == 2) {
            *(u128_t *)(camera+0x360)=*(u128_t *)(cam+0x30);
            func_003C47E8(camera+0x370,cam);
            func_003836C8(player);
        } else {
            func_0038CF68((s32)&axes[0],*(s32 *)(camera+0x240)+0xC0,1.0f);
            func_0038CF68((s32)&axes[1],*(s32 *)(camera+0x240)+0xD0,1.0f);
            func_0038CF68((s32)&axes[2],*(s32 *)(camera+0x240)+0xE0,1.0f);
            func_003834D0(camera+0x310,cam+0x30,*(s32 *)(camera+0x50)+0x30,&axes[0],&axes[1],&axes[2]);
            func_003C47E8(camera+0x350,cam);
            *(u128_t *)(camera+0x370)=*(u128_t *)(camera+0x350);
        }
    } else {
        if (blend->mode==2) {
            func_003837A0(player);
            func_003836C8(player);
        } else if (blend->mode==1) {
            func_003837A0(player);
            *(u128_t *)(camera+0x350)=*(u128_t *)(camera+0x370);
        } else if (blend->mode==0) {
            func_003837F8(player);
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
extern E_00383A68 D_00222480_00383A68[];
extern void func_003C47E8(void *, void *);
extern void func_0038D6C8(void *, void *, void *, f32);
extern void func_0038D830(void *, void *);
extern void func_0038D590(void *, void *);

/* a vector assignment (the vector type's copy) */
static __inline__ void vcopy_00383A68(V_00383A68 *dst, V_00383A68 *src) { *dst = *src; }

/* from boot_elf's draft of its twin func_00383E48 (nonmatching/boot_elf/func_00383E48.c) */
/* Advances a mode 0 camera blend by one frame: eases the position from the stored start (which
   moves along with the hero) to cam's position, and interpolates the rotation towards cam's.
   Writes the result into the player's camera. Returns 1 once both progress values have reached
   1, else 0. */
s32 func_00383A68(void *cam_ptr, void *blend_ptr)
{
    f32 cam_rotation[4] __attribute__((aligned(16)));
    u128_t matrix[4];
    O_00383A68 *cam = cam_ptr;
    B_00383A68 *blend = blend_ptr;
    f32 ease;

    if (blend->f10 == 1.0f && blend->f0 == 1.0f) return 1;
    ease = func_003C3BE8(0.0f, 1.0f, blend->f10);
    vec_add_ba(&blend->v30, &D_00222480_00383A68[cam->f94].v1C0, &blend->v30);
    blend->v40.x = blend->v30.x + (cam->f30 - blend->v30.x) * ease;
    blend->v40.y = blend->v30.y + (cam->f34 - blend->v30.y) * ease;
    blend->v40.z = blend->v30.z + (cam->f38 - blend->v30.z) * ease;
    vcopy_00383A68(&D_00222480_00383A68[cam->f94].v0, &blend->v40);
    func_003C47E8(cam_rotation, cam);
    ease = func_003C3BE8(0.0f, 1.0f, blend->f0);
    func_0038D6C8(blend->m50, &blend->v20, cam_rotation, ease);
    func_0038D830(blend->m50, matrix);
    func_0038D590(D_00222480_00383A68[cam->f94].m380, matrix);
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
extern u8 D_00222480_0037F588[];
extern void func_003C47E8();
typedef int Q_37F7A8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_37F7A8;
typedef struct { f32 f0, f4; u8 p8[8]; f32 f10, f14; u8 p18[8]; V_37F7A8 v20; V_37F7A8 v30; u128_t q40; u8 m50[0x40]; } B_37F7A8;
typedef struct { u8 p0[0x30]; f32 f30, f34, f38; u8 p3C[0x94 - 0x3C]; s32 f94; } O_37F7A8;
typedef struct { u128_t q0; u8 p10[0x1C0 - 0x10]; V_37F7A8 v1C0; u8 p1D0[0x380 - 0x1D0]; u8 m380[0x40]; u8 p3C0[0x460 - 0x3C0]; } E_37F7A8;
extern E_37F7A8 D_00222480_0037F7A8[];
extern void func_003C47E8(void *, void *);
extern void func_0038D590(void *, void *);
extern void func_0038D6C8_0037F7A8(void *, void *, void *, f32);
extern void func_0038D830_0037F7A8(void *, void *);
extern f32 func_003C3BE8(f32, f32, f32);
/* localdecomp:start func_00383C48 */
/* from the boot_elf twin's near miss, nonmatching/boot_elf/func_00384028.c */
#include "vu0.h"
typedef struct { f32 f0, f4, f8; s32 iC; f32 f10; s32 i14; u8 p18[8]; vu0_v4 v20, v30; u8 m40[0x10]; vu0_v4 v50; u8 m60[0x10]; } S_00383C48;
extern u8 D_00222480_00383C48[];
extern void func_0038CE90();
extern void func_0038D810(void *, void *);
extern void func_003C4840(f32 *, void *, f32);
extern void func_0038D850(void *, void *, void *);
extern s32 func_0038CAD0(void *);
extern void func_0038CE20(f32 *, void *, f32);
/* Advances a hero-relative camera blend by one frame: eases the stored yaw, pitch and distance
   towards cam's, rebuilds the camera position from them, and turns the camera axes towards
   cam's. Returns 1 if no frames remain, else 0. */
s32 func_00383C48(u8 *cam, S_00383C48 *blend) {
    vu0_v4 orbit, a, side, b, centre, orbit_offset, flat_offset, plane_point;
    vu0_v4 basis[3], ta, tb, full, rot;
    f32 step_fraction, yaw_diff, angle, sign, step, dot;
    u8 *camera, *hero_info;
    if (blend->iC <= 0) return 1;
    camera = D_00222480_00383C48 + *(s32 *)(cam + 0x94) * 0x460;
    step_fraction = 1.0f / func_003C3BE8(1.0f, (f32)blend->i14, (f32)blend->iC * blend->f10);
    hero_info = camera + 0x150;
    if (camera[0x2A2] == 2) {
        centre = *(vu0_v4 *)(camera + 0x190);
        a = blend->v20;
        b = blend->v30;
        func_0038CE90(&side, &a, &b);
        func_003834D0(&orbit, cam + 0x30, &centre, &a, &side, &b);
    } else {
        centre = *(vu0_v4 *)(cam + 0x30);
        func_0038CF68((s32)&a, *(s32 *)(hero_info + 0xF0) + 0xC0, 1.0f);
        func_0038CF68((s32)&b, *(s32 *)(hero_info + 0xF0) + 0xE0, 1.0f);
        orbit.z = 0.0f; orbit.x = 3.1415927f; orbit.y = 0.0f;
    }
    yaw_diff = func_0038DB00(orbit.x, blend->f0);
    blend->f0 = ((f32 (*)(f32, f32))func_0038DAB8)(blend->f0, yaw_diff * step_fraction);
    blend->f4 = ((f32 (*)(f32, f32))func_0038DAB8)(blend->f4, func_0038DB00(orbit.y, blend->f4) * step_fraction);
    blend->f8 += (orbit.z - blend->f8) * step_fraction;
    func_0038CF68((s32)&orbit_offset, (s32)&a, blend->f8);
    func_0038D890(&orbit_offset, &orbit_offset, &b, blend->f0);
    func_0038CE90(&side, &orbit_offset, &b);
    func_0038CF68((s32)&side, (s32)&side, 1.0f);
    func_0038D890(&orbit_offset, &orbit_offset, &side, blend->f4);
    vec_add_ba(&blend->v50, &centre, &orbit_offset);
    *(vu0_v4 *)camera = blend->v50;
    func_0038D810(blend->m40, basis);
    dot = func_0038CE68(&basis[2], cam);
    func_0038CE20((f32 *)&plane_point, &basis[2], dot);
    vec_sub_ba(&flat_offset, cam, &plane_point);
    dot = func_0038CE68(&basis[0], &flat_offset);
    angle = 1.5707964f - func_0038D0C8(dot / func_0038CEA8(&flat_offset));
    sign = func_0038CE68(&flat_offset, &basis[1]) >= 0.0f ? 1.0f : -1.0f;
    angle *= sign;
    if (fabs_asm(yaw_diff) > 1.5707964f && ((yaw_diff >= 0.0f && sign < 0.0f) || (yaw_diff < 0.0f && sign >= 0.0f))) {
        if (angle < 0.0f) angle += 6.2831855f;
        else angle -= 6.2831855f;
    }
    step = angle * step_fraction;
    if (fabs_asm(step) < 0.00001f) {
        ta = basis[0]; tb = basis[1];
    } else {
        func_003C4840((f32 *)&full, &basis[2], step);
        func_0038D850(&ta, &basis[0], &full);
        func_0038D850(&tb, &basis[1], &full);
    }
    if (fabs_asm(angle) < 0.00001f) full = basis[0];
    else {
        func_003C4840((f32 *)&rot, &basis[2], angle);
        func_0038D850(&full, &basis[0], &rot);
    }
    angle = 1.5707964f - func_0038D0C8(func_0038CE68(&full, cam));
    dot = func_0038CE68(&full, cam + 0x20);
    sign = -1.0f;
    if (dot >= 0.0f) sign = 1.0f;
    angle *= sign;
    func_0038D890(&ta, &ta, &tb, angle * step_fraction);
    func_0038CF68((s32)(camera + 0x380), (s32)&ta, 1.0f);
    func_0038CE90(camera + 0x390, camera + 0x380, hero_info + 0x80);
    func_0038CF68((s32)(camera + 0x390), (s32)(camera + 0x390), -1.0f);
    func_0038CE90(camera + 0x3A0, camera + 0x390, camera + 0x380);
    func_003C47E8(blend->m60, camera + 0x380);
    func_003C47E8(blend->m40, camera + 0x380);
    func_0038CAD0(&blend->iC);
    return 0;
}
/* localdecomp:end func_00383C48 */

extern u8 D_00222720[];
extern u8 D_00222480_003841B8[];
extern s32 func_00383C48();
/* localdecomp:start func_003841B8 */
typedef int Q_003841B8 __attribute__((mode(TI)));
extern u8 D_00222480_003841B8[];
extern s32 func_00383A68(void *, void *);
extern s32 func_00383C48();

/* Runs one frame of the player's camera blend, using the world-space step when the previous mode
   is 0 and the hero-relative step otherwise. When the blend finishes, copies cam's matrix and
   position into the player's camera and clears the blend state. */
void func_003841B8(u8 *cam) {
    u8 *blend = D_00222480_003841B8 + 0x2A0 + *(s32 *)(cam + 0x94) * 0x460;
    s32 finished;
    if (blend[2] == 0) finished = func_00383A68(cam, blend + 0x10);
    else finished = func_00383C48(cam, blend + 0x70);
    if (finished) {
        u8 *camera = D_00222480_003841B8 + *(s32 *)(cam + 0x94) * 0x460;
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
typedef struct { f32 strength, value; s32 timer, duration; } Shake_00384260;
extern f32 D_001D57B4;
__asm__(".extern D_001D57B4, 4");
extern s32 func_0038CAD0(void *);
extern f32 func_0038DB48(f32);
extern void func_003C4CE8(void *, void *, f32);
extern void func_0038D810(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
/* Applies one of a player's camera shakes for this frame and counts its timer down; the
   amplitude fades as the timer runs out. Mode 0 moves the camera along its third axis (up), mode
   1 along its first (forward), and mode 2 rolls it about the first axis with a decaying sine.
   Camera type 6 cancels the shake. */
void func_00384260(s32 player, Shake_00384260 *shake, s32 mode) {
    vu0_v4 offset;
    vu0_v4 matrix[3];
    u8 *camera = (u8 *)&D_00222480[player];
    f32 ratio, cube, elapsed, fade, angle;
    if (*(u8 **)(camera + 0x50) && *(s16 *)(*(u8 **)(camera + 0x50) + 0x86) == 6) {
        shake->timer = 0;
        shake->duration = 0;
    } else if (shake->timer != 0) {
        if (shake->duration < shake->timer) shake->duration = shake->timer;
        func_0038CAD0(&shake->timer);
        ratio = (f32)shake->timer / (f32)shake->duration;
        switch (mode) {
        case 0:
            shake->value = shake->strength * func_0038D098(func_0038DB48((f32)shake->timer * 2.0f)) * ratio * ratio;
            func_0038CF68((s32)&offset, (s32)(camera + 0x3A0), shake->value);
            vec_add_ab(camera, camera, &offset);
            break;
        case 1:
            shake->value = shake->strength * func_0038D098(func_0038DB48((f32)shake->timer * 2.0f)) * ratio * ratio;
            func_0038CF68((s32)&offset, (s32)(camera + 0x380), shake->value);
            vec_add_ab(camera, camera, &offset);
            break;
        case 2:
            cube = ratio * ratio * ratio;
            elapsed = (f32)(shake->duration - shake->timer) / 50.33333206176758f;
            fade = elapsed * 6.0f;
            angle = D_001D57B4 * 0.01745329238474369f;
            if (fade > 1.0f) fade = 1.0f;
            shake->value = shake->strength * func_0038D0B0(func_0038DB48(elapsed * angle - angle * 8.0f)) * cube * fade;
            func_003C4CE8(&offset, camera + 0x380, shake->value);
            func_0038D810(&offset, matrix);
            func_0038D5F0(camera + 0x380, matrix, camera + 0x380);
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
extern E_37FF90 D_00222480_0037FF90[];
extern f32 D_001D57B4;
extern s32 func_0038CAD0(void *);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_003C4CE8_0037FF90(void *, void *, f32);
extern void func_0038D810_0037FF90(void *, void *);
extern void func_0038D5F0_0037FF90(void *, void *, void *);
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
extern E_3801C0 D_00222480_00384498[];
extern void func_0038CE20(f32 *, void *, f32);
extern f32 func_00382BC8(f32 *, f32, f32, f32, f32, f32);
/* localdecomp:start func_00384498 */
/* from boot_elf's twin func_00384878 (src/boot_elf/text/384878.c) */
__asm__(".extern D_001D57B8, 4");
__asm__(".extern D_001D57BC, 4");
__asm__(".extern D_001D57C4, 4");
/* Updates the player's camera tracking data from the hero: a smoothed down direction, the hero's
   movement since last frame split into parts along and across it, a smoothed height, and a
   five-frame history of one hero value (+0x58). reset snaps the down direction instead of
   smoothing it. */
void func_00384498(s32 player,s32 reset) {
 E_3801C0 *camera=&D_00222480_00384498[player];
 A_3801C0 *hero_info=&camera->a;
 B_3801C0 *track=&camera->b;
 U_3801C0 down,along_vec;
 f32 damping,stiffness;
 s32 i;
 func_0038CF68((s32)&down,(s32)&hero_info->v80,-1.0f);
 camera->b.q40=camera->b.q30;
 camera->b.q30=down.q;
 if(reset) {
  camera->b.u20.q=down.q;
  qzero(&camera->b.u50);
 } else {
  /* Nearly opposite directions: nudge the target so the spring has a way to turn. */
  if(func_0038CE68(&track->u20,&down)<-0.98f) {
   down.v.x+=0.2f;down.v.y+=0.2f;down.v.z+=0.2f;
  }
  stiffness=D_001D57BC;damping=D_001D57B8;
  if(camera->f50->h86==32) stiffness=damping=D_001D57C4;
  track->u20.v.x=func_00382BC8(&track->u50.v.x,track->u20.v.x,down.v.x,stiffness,damping,0.0f);
  track->u20.v.y=func_00382BC8(&track->u50.v.y,track->u20.v.y,down.v.y,stiffness,damping,0.0f);
  track->u20.v.z=func_00382BC8(&track->u50.v.z,track->u20.v.z,down.v.z,stiffness,damping,0.0f);
  func_0038CF68((s32)&track->u20,(s32)&track->u20,1.0f);
 }
 vec_sub_ba(&track->v70,&hero_info->u40,&track->u60);
 track->fA0=func_0038CEA8(&track->v70);
 track->fA8=func_0038CE68(&track->v70,&down);
 func_0038CF68((s32)&along_vec,(s32)&down,track->fA8);
 track->q90=along_vec.q;
 vec_sub_ba(&track->v80,&track->v70,&along_vec);
 track->fA4=func_0038CEA8(&track->v80);
 func_0038CE20((f32 *)&track->v80,&track->v80,1.0f/track->fA4);
 track->u60.q=hero_info->u40.q;
 if(hero_info->iFC!=80 || hero_info->i100==17) {
  track->f0=hero_info->u40.v.x;
  track->f4=hero_info->u40.v.y;
  track->f8=func_00382BC8(track->f10,track->f8,hero_info->u40.v.z,0.0075f,0.175f,0.0f);
  track->fC=hero_info->u40.v.z;
 } else {track->f0=hero_info->u40.v.x;track->f4=hero_info->u40.v.y;}
 for(i=0;i<4;i++) track->fAC[i]=track->fAC[i+1];
 track->fAC[i]=hero_info->f58;
}
/* localdecomp:end func_00384498 */

typedef struct { f32 x, y, z, w; } V_3804A0;
typedef union { u128_t q; V_3804A0 v; } Q_3804A0;
typedef struct { Q_3804A0 q0; u8 pad10[0x40]; u8 *f50; u8 pad54[0x3FC]; s32 f450; u8 pad454[0xC]; } E_3804A0;
extern E_3804A0 D_00222480_00384778[];
extern s32 D_001D5B94;
extern u128_t D_00227660[];
extern s32 func_003D3CB0();
extern s32 func_003D5630(void);
extern f32 func_003C3EC8_00384778(void *, s32);
/* localdecomp:start func_00384778 */
typedef struct { f32 x, y, z, w; } V_3804A0_00384778;
typedef union { u128_t q; V_3804A0_00384778 v; } Q_3804A0_00384778;
typedef struct { Q_3804A0_00384778 q0; u8 pad10[0x40]; u8 *f50; u8 pad54[0x3FC]; s32 f450; u8 pad454[0xC]; } E_3804A0_00384778;
extern E_3804A0_00384778 D_00222480_00384778_00384778[];
extern s32 D_001D5B94_00384778;
extern u128_t D_00227660_00384778[];
extern s32 func_003D3CB0_00384778();
extern s32 func_003D5630_00384778(void);
extern f32 func_003C3EC8_00384778_00384778(void *, s32);
/* Sets the player's underwater flag (camera+0x450) by casting a short vertical line through the
   camera position, following up to six hits until one is of surface type 0 (probably water), and
   checking whether the camera is below the surface there. Camera type 6, or D_001D5B94, clears
   it. */
void func_00384778(s32 player) {
    E_3804A0_00384778 *camera = &D_00222480_00384778_00384778[player];
    Q_3804A0_00384778 top, bottom;
    s32 i;
    if (*(s16 *)(camera->f50 + 0x86) == 6 || D_001D5B94_00384778 != 0) {
        camera->f450 = 0;
        return;
    }
    top.q = camera->q0.q;
    bottom.q = camera->q0.q;
    bottom.v.z -= 0.75f;
    top.v.z += 0.75f;
    i = 0;
    while (i < 6 && func_003D3CB0_00384778(&top, &bottom, 0x12, 0, 0)) {
        if (func_003D5630_00384778() == 0) {
            f32 surface_z = func_003C3EC8_00384778_00384778(D_00227660_00384778, 0);
            if (D_00222480_00384778_00384778[player].q0.v.z < surface_z + 0.04f) {
                D_00222480_00384778_00384778[player].f450 = 1;
            } else {
                D_00222480_00384778_00384778[player].f450 = 0;
            }
            return;
        }
        i++;
        top.q = D_00227660_00384778[0];
        top.v.z -= 0.01f;
    }
}
/* localdecomp:end func_00384778 */

typedef struct { u8 p0[8]; f32 f8; u8 pC[0x460 - 0xC]; } E_00380600;
typedef struct { u8 p0[0x40]; f32 f40, f44; u8 p48[0x100 - 0x48]; s32 f100, f104; u8 p108[0x118 - 0x108]; f32 f118; u8 p11C[0x12E - 0x11C]; u8 b12E, b12F, b130, b131, b132; } R_00380600;
typedef struct { u8 p0[0xC0]; s32 fC0; } Q_00380600;
extern E_00380600 D_00222480_003848D8[];
extern s32 D_001D9A90_003848D8[2];
extern s32 D_001D9A98_003848D8[2];
extern s32 D_001D9AA0_003848D8[2];
/* localdecomp:start func_003848D8 */
extern s32 D_001D545C;
/* Chooses the player's camera collision flag words (D_001D9A90, D_001D9A98, D_001D9AA0) from the
   hero's state, height and surroundings. Level 6 has a special rectangular area, and hero flags
   at +0x12E to +0x132 select an extra mask that stays until another flag replaces it. */
void func_003848D8(s32 player) {
    E_00380600 *camera = (E_00380600 *)(player * 0x460 + (s32)D_00222480_003848D8);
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
    if (D_001D545C == 6) {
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
extern f32 D_001D9BD0_00384AC8; __asm__(".extern D_001D9BD0_00384AC8, 16");
typedef struct { u8 pad[0xC8]; f32 fC8; f32 fCC; u8 fD0[0x460 - 0xD0]; } S_3807F0;
extern f32 func_003C4138(f32 *, f32, f32);
extern s32 func_0038CAD0(void *);
/* Moves the player's eased value D_001D9BD0 towards a target (camera+0x12C) by at most the step
   at camera+0x128. After reaching it, waits out a timer (+0x130) and then sets the target to 0;
   once both are back to zero or below, the step is cleared. Does nothing while the step is 0. */
void func_00384AC8(s32 player) {
    S_3807F0 *track = (S_3807F0 *)(D_002224E0 + player * 0x460);
    if (track->fC8 != 0.0f) {
        func_003C4138(&D_001D9BD0_00384AC8 + player, track->fCC, track->fC8);
        if ((&D_001D9BD0_00384AC8)[player] == track->fCC) {
            if (func_0038CAD0(track->fD0) == 1) {
                track->fCC = 0.0f;
            }
        }
        if (track->fCC <= 0.0f && (&D_001D9BD0_00384AC8)[player] <= 0.0f) {
            track->fC8 = 0.0f;
        }
    }
}
/* localdecomp:end func_00384AC8 */
TEXT_PADDING(2);

/* localdecomp:start func_00384BB8 */
extern f32 D_001D9BD8_00384BB8; __asm__(".extern D_001D9BD8_00384BB8, 16");
typedef struct { u8 pad[0xD4]; f32 fD4; f32 fD8; f32 fDC; u8 fE0[0x460 - 0xE0]; } S_3808E0;
extern f32 func_003C4138(f32 *, f32, f32);
extern s32 func_0038CAD0(void *);
/* Like func_00384AC8 for a second value, D_001D9BD8, with separate steps for moving towards a
   nonzero target (camera+0x134) and back to zero (+0x138). */
void func_00384BB8(s32 player) {
    S_3808E0 *track = (S_3808E0 *)(D_002224E0 + player * 0x460);
    if (track->fD4 != 0.0f) {
        if (track->fDC != 0.0f) {
            func_003C4138(&D_001D9BD8_00384BB8 + player, track->fDC, track->fD4);
        } else {
            func_003C4138(&D_001D9BD8_00384BB8 + player, track->fDC, track->fD8);
        }
        if ((&D_001D9BD8_00384BB8)[player] == track->fDC) {
            if (func_0038CAD0(track->fE0) == 1) {
                track->fDC = 0.0f;
            }
        }
        if (track->fDC <= 0.0f && (&D_001D9BD8_00384BB8)[player] <= 0.0f) {
            track->fD4 = 0.0f;
        }
    }
}
/* localdecomp:end func_00384BB8 */

/* localdecomp:start func_00384CC8 */
typedef struct { u128_t q0; u128_t q1; u8 pad[0x360]; f32 f380[4]; f32 f390[4]; f32 f3a0[4]; f32 f3b0[4]; f32 f3c0[4]; f32 f3d0[4]; u128_t q3e0; u8 pad2[0x70]; } E_003809F0;
extern E_003809F0 D_00222480_00384CC8[];
extern u128_t D_00222400[];
extern void func_0038CD28();
/* Builds the camera-to-view axis matrix from the player's camera axes, then copies the camera
   position, angles and three axis rows to the global view record at D_00222400. */
void func_00384CC8(s32 player) {
    E_003809F0 *camera = &D_00222480_00384CC8[player];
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
    D_00222400[0] = position;
    D_00222400[1] = D_00222480_00384CC8[player].q1;
    func_0038CD28(&D_00222400[2], D_00222480_00384CC8[player].f380, 0x30);
}
/* localdecomp:end func_00384CC8 */

extern u8 D_00222480_0037F588[];
extern u8 *D_001D9B40[2];
extern s32 D_001D9B00[2];
extern s32 D_001D5B98;
extern s32 D_001D90B8;
extern s32 D_001D90B0;
extern void func_003848D8(s32);
extern void func_00384498(s32, s32);
extern void func_00383380_00384D88(s32);
extern void func_003C48A8();
extern void func_00385EF0();
extern void func_003828D8(s32);
/* localdecomp:start func_00384D88 */
/* from boot_elf's twin func_00385168 */
typedef int Q_00384D88 __attribute__((mode(TI)));
__asm__(".extern D_001D9B40, 64");
__asm__(".extern D_001D9B00, 32");
extern u8 D_00222480_00384D88[];
extern void func_00384AC8(s32);
extern void func_00384BB8(s32);
extern void func_00383830(u8 *);
extern void func_003841B8(u8 *);
extern void func_00384260_00384D88(s32, void *, s32);
extern void func_00384778(s32);
extern void func_00384CC8(s32);
/* Per-frame camera update. Zeroes a field (+0x98, probably collision) of the listed mobys for
   the duration, runs the player's tracking, blend or direct copy from the active camera, shakes,
   underwater and fog checks, then restores the field and publishes the view. */
void func_00384D88(void) {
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
        u8 *camera=D_00222480_00384D88+i*0x460;
        u8 *hero_info=camera+0x150;
        u8 *active_cam;
        if(*(s32 *)(hero_info+0x100)==0x31) {
            u8 *moby=*(u8 **)(hero_info+0xF4);
            if(moby) *(s32 *)(moby+0x98)=0;
        }
        (*(s32 *)(camera+0x454))++;
        func_00384AC8(i);
        func_00384BB8(i);
        func_003848D8(i);
        func_00384498(i,0);
        func_00383380_00384D88(i);
        active_cam=*(u8 **)(camera+0x50);
        if(*(s32 *)(camera+0x458)>0) *(s16 *)(camera+0x2A0)=0;
        if((u32)(*(u16 *)(camera+0x2A0)-1)<2)func_00383830(*(u8 **)(camera+0x54));
        if(*(s16 *)(camera+0x2A0)==3) {
            func_003841B8(active_cam);
        } else {
            *(Q_00384D88 *)camera=*(Q_00384D88 *)(active_cam+0x30);
            *(Q_00384D88 *)(camera+0x380)=*(Q_00384D88 *)active_cam;
            *(Q_00384D88 *)(camera+0x390)=*(Q_00384D88 *)(active_cam+0x10);
            *(Q_00384D88 *)(camera+0x3A0)=*(Q_00384D88 *)(active_cam+0x20);
        }
        func_003C48A8(camera+0x380,camera+0x10);
        func_00384260_00384D88(i,camera+0x20,0);
        func_00384260_00384D88(i,camera+0x30,1);
        func_00384260_00384D88(i,camera+0x40,2);
        func_00384778(i);
        func_00385EF0(camera);
        func_003828D8(i);
        qzero(camera+0x410);
        if(*(s32 *)(hero_info+0x100)==0x31) {
            u8 *moby=*(u8 **)(hero_info+0xF4);
            if(moby) *(s32 *)(moby+0x98)=*(s32 *)(*(u8 **)(moby+0x24)+0x10);
        }
        *(Q_00384D88 *)(D_001D9B00+i*4)=*(Q_00384D88 *)camera;
        func_0038CAD0(camera+0x458);
    }
    if(!D_001D5B98) {
        D_001D90B0=D_001D90B8;
        func_00384CC8(0);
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

typedef struct { u8 p0[0x10]; u8 pos[0x10]; u8 b20; } O_380D48;
typedef struct {
    O_380D48 *obj; s32 state; f32 f8; s32 pC;
    s16 h10[16]; s16 h30[16]; s32 c50[16]; f32 f90[16]; f32 fD0[16];
} S_380D48;
extern S_380D48 D_00222900;
extern s32 D_001D4BC8_00385020, D_001D4BCC_00385020, D_001D4BD0_00385020, D_001D4BD4_00385020;
extern f32 func_0038CF00(void *, void *);
extern void func_003860A8(f32 *, void *);
extern long func_00389598(s32);
extern void func_0038B4D0(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
/* localdecomp:start func_00385020 */
/* Draws a lens flare while D_00222900 is active and a strength was requested this frame: 16
   sprites spaced along the line between the screen center and the source object's screen
   position, fading near the screen edges and when the camera is close. Clears the request
   afterwards. */
void func_00385020(void) {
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
    dist = func_0038CF00(D_00222480, D_00222900.obj->pos);
    center[0] = (f32)D_001D4BC8_00385020;
    center[1] = (f32)D_001D4BCC_00385020;
    func_003860A8(source_screen, D_00222900.obj->pos);
    source_screen[0] = (source_screen[0] - (f32)D_001D4BD0_00385020) * 0.0625f;
    source_screen[1] = (source_screen[1] - (f32)D_001D4BD4_00385020) * 0.0625f;
    to_center[0] = center[0] - source_screen[0];
    to_center[1] = center[1] - source_screen[1];
    for (i = 0; i < 16; i++) {
        tex = func_00389598(D_00222900.h30[i] + 6);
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
        func_0038B4D0((s32)(sprite_pos[0] - half), (s32)(sprite_pos[1] - half), width, width, 0, 0, size, size,
                      ((s32)(fade * max_alpha) << 24) | color, tex);
    }
    D_00222900.f8 = 0.0f;
}
/* localdecomp:end func_00385020 */

typedef struct {
    u8 p0[0x10]; f32 f10; s32 f14; s32 f18; f32 f1C; u8 p20[6]; s16 h26; f32 f28; s32 f2C;
    u8 p30[8]; f32 f38; f32 f3C;
} S_3810C0;
extern void func_0038BCD8(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
extern long func_00389598(s32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
/* localdecomp:start func_00385398 */
/* Draws one queued HUD sprite record at screen position (x, y). Its mode (+0x2C) selects several
   copies stepped in rotation (0), four mirrored quadrants around the point (1), or one sprite
   anchored at its middle (2). */
void func_00385398(S_3810C0 *sprite, f32 x, f32 y) {
    long tex;
    f32 w, h, angle;
    f32 down_step[4], across_step[4];
    s32 i;
    if (sprite == 0) return;
    w = sprite->f38;
    h = sprite->f3C;
    tex = func_00389598(sprite->f18);
    angle = sprite->f1C;
    switch (sprite->f2C) {
    case 0:
        for (i = 0; i < sprite->h26; i++) {
            func_0038BCD8(x, y, w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 0, 0, 0.0f, 0.0f);
            angle = ((f32 (*)(f32, f32))func_0038DAB8)(angle, sprite->f28);
        }
        break;
    case 1:
        down_step[0] = h * func_0038D0B0(angle) * sprite->f10;
        down_step[1] = h * func_0038D098(angle) * sprite->f10;
        across_step[0] = w * func_0038D098(angle) * sprite->f10;
        across_step[1] = -w * func_0038D0B0(angle) * sprite->f10;
        func_0038BCD8(x, y, w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 0, 0, 0.0f, 0.0f);
        func_0038BCD8(x + across_step[0], y + across_step[1], w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 1, 0, 0.0f, 0.0f);
        func_0038BCD8(x - down_step[0], y - down_step[1], w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 0, 1, 0.0f, 0.0f);
        func_0038BCD8(x + across_step[0] - down_step[0], y + across_step[1] - down_step[1], w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 1, 1, 0.0f, 0.0f);
        break;
    case 2:
        func_0038BCD8(x, y, w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 0, 0, 0.5f, 0.5f);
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
typedef struct { f32 f0; s16 h4; u8 p6[0xA]; f32 f10; } P_3813E0;
extern S_3813E0 D_001A4BE0;
extern f32 D_001D57C8, D_001D57CC, D_001D57D0, D_001D57D4, D_001D5804, D_001D5808, D_001D5830, D_001D5834;
extern s32 D_001D57D8, D_001D57E8;
extern f32 D_001D57F8;
extern s32 D_001D580C, D_001D5810, D_001D5814, D_001D5818, D_001D581C, D_001D5820, D_001D5824, D_001D5828, D_001D582C;
extern s32 D_001D4BD0_003856B8, D_001D4BD4_003856B8;
extern P_3813E0 *func_00382348(u8 *);
extern void func_003860A8(f32 *, void *);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038D160(f32, f32);
extern void func_0038BCD8(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
extern void func_0038C500(s32, s32, s32, s32, s32 *, s32 *, s32, s32, f32, f32);
extern long func_00389598(s32);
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
void func_003856B8(void) {
    f32 scr[4];
    f32 pos[2];
    V4_3813E0 v;
    s32 rgb4[4];
    s32 clr2[4];
    u8 *target;
    P_3813E0 *target_info;
    f32 max_health, health, radius, size;
    s32 i;
    if (D_001A4BE0.f1430 == 0 && D_001A4BE0.f1464 == 0.0f) return;
    if (D_001A4BE0.f1430 != (s32)D_001A4BE0.f1460) {
        func_003C4138(&D_001A4BE0.f1464, 0.0f, D_001D57D4 * 0.020000001f);
        if (D_001A4BE0.f1464 <= 0.0f) D_001A4BE0.f1460 = (u8 *)D_001A4BE0.f1430;
    } else if (D_001A4BE0.f1430 != 0 && D_001A4BE0.f1464 < 1.0f) {
        func_003C4138(&D_001A4BE0.f1464, 1.0f, D_001D57D4 * 0.020000001f);
        D_001A4BE0.f1468 = ((f32 (*)(f32, f32))func_0038DAB8)(D_001A4BE0.f1468, D_001D5808 * 0.017453292f * 0.020000001f);
    }
    D_001A4BE0.f1468 = ((f32 (*)(f32, f32))func_0038DAB8)(D_001A4BE0.f1468, D_001D5808 * 0.017453292f * 0.020000001f);
    target = D_001A4BE0.f1460;
    if (target == 0) return;
    if (D_001A4BE0.f1464 == 0.0f) return;
    health = 0.0f;
    target_info = func_00382348(target);
    max_health = health;
    if (target_info != 0) {
        func_0038CF68((s32)&v, (s32)(target + 0xE0), target_info->f10);
        vec_add_ab(&v, &v, target + 0x10);
        max_health = (f32)target_info->h4;
        health = target_info->f0;
    } else {
        v = *(V4_3813E0 *)(target + 0x10);
    }
    radius = 0.75f;
    func_003860A8(scr, &v);
    pos[0] = (scr[0] - (f32)D_001D4BD0_003856B8) * 0.0625f;
    pos[1] = (scr[1] - (f32)D_001D4BD4_003856B8) * 0.0625f;
    if (target_info != 0) radius = target_info->f10;
    if (radius > 2.0f) radius = 2.0f;
    size = func_0038D160(func_0038CF00(D_00222480, target + 0x10), radius) * D_001D57C8;
    if (size > D_001D57CC) size = D_001D57CC;
    else if (size < D_001D57D0) size = D_001D57D0;
    for (i = 0; i < 3; i++) {
        f32 ring_angle, ring_size;
        long tex;
        s32 rgba;
        switch (i) {
        case 0: ring_angle = D_001A4BE0.f1468; break;
        case 1: ring_angle = -D_001A4BE0.f1468; break;
        case 2: default: ring_angle = D_001D5804 * 0.017453292f; break;
        }
        tex = func_00389598(i + 0x33);
        rgba = ((s32 (*)(s32, s32, f32))func_0038DBD8)((&D_001D57E8)[i], (&D_001D57D8)[i], D_001A4BE0.f1464);
        ring_size = (((&D_001D57F8)[i] - 1.0f) * (1.0f - D_001A4BE0.f1464) + 1.0f) * size;
        func_0038BCD8(pos[0], pos[1], ring_size, ring_size, ring_angle, 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        func_0038BCD8(pos[0], pos[1], ring_size, ring_size, ((f32 (*)(f32, f32))func_0038DAB8)(ring_angle, 1.5707964f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        func_0038BCD8(pos[0], pos[1], ring_size, ring_size, ((f32 (*)(f32, f32))func_0038DAB8)(ring_angle, 3.1415927f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        func_0038BCD8(pos[0], pos[1], ring_size, ring_size, func_0038DB00(ring_angle, 1.5707964f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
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
        rgba = ((s32 (*)(s32, s32, f32))func_0038DBD8)(D_001D5828 & 0xFFFFFF, D_001D5828, D_001A4BE0.f1464);
        rgb4[3] = rgba;
        rgb4[2] = rgba;
        rgb4[1] = rgba;
        rgb4[0] = rgba;
        x = (s32)scr[0];
        y = (s32)scr[1];
        arc_half = D_001D5834 * func_0038D160(D_001D5830, max_health);
        func_0038C500(x, y, (s32)(size * (f32)D_001D5820), (s32)(size * (f32)D_001D5824), rgb4, clr2, D_001D580C, 0x10, arc_half, -arc_half);
        rgba = ((s32 (*)(s32, s32, f32))func_0038DBD8)(D_001D582C & 0xFFFFFF, D_001D582C, D_001A4BE0.f1464);
        rgb4[3] = rgba;
        rgb4[2] = rgba;
        rgb4[1] = rgba;
        rgb4[0] = rgba;
        health_end = arc_half - (arc_half + arc_half) * (health / max_health);
        func_0038C500(x, y, (s32)(size * (f32)D_001D5820), (s32)(size * (f32)D_001D5824), rgb4, clr2, D_001D580C, 0x10, arc_half, health_end);
    }
}
/* localdecomp:end func_003856B8 */

LINKER_REMNANT("asm/remnants", func_00385D20);

/* localdecomp:start func_00385D28 */
typedef struct {
    u8 p0[0x20];
    u8 b20;
} H_381A50;

typedef struct {
    u8 p0[0x10];
    f32 f10;
    u8 p14[0xC];
    H_381A50 *f20;
    u8 b24;
    u8 b25;
    u8 p26[0xA];
    f32 f30, f34;
    u8 p38[8];
} E_381A50;

typedef struct {
    E_381A50 e[14];
    s32 n;
} T_381A50;

extern T_381A50 D_00224BC0_00385D28;
extern s32 D_001A71A4_00385D28[];
extern s32 D_001D5B98;
extern s32 D_001D4BC0_00385D28, D_001D4BC4_00385D28;
extern s32 D_001D4BD0_00385D28, D_001D4BD4_00385D28;
extern void func_003856B8(void);
extern void func_003860A8(f32 *, void *);
extern void func_00385398(S_3810C0 *, f32, f32);

/* Draws the reticle, then the queued HUD sprites that belong to view a and whose owner object is
   still alive; each is placed either at a projected world position or at a fraction of the
   screen size. Hero state 0x74 discards the queue instead. The queue is emptied afterwards
   unless D_001D5B98 is set. */
void func_00385D28(s32 view) {
    f32 screen_pos[2];
    s32 i;
    E_381A50 *sprite;

    if (D_001A71A4_00385D28[0] == 0x74) {
        D_00224BC0_00385D28.n = 0;
        return;
    }

    func_003856B8();
    if (D_00224BC0_00385D28.n == 0) return;

    for (i = 0; i < D_00224BC0_00385D28.n; i++) {
        sprite = &D_00224BC0_00385D28.e[i];
        if (sprite->b25 != view || sprite->f20 == 0 ||
            sprite->f20->b20 == 0xFE || sprite->f20->b20 == 0xFD)
            continue;

        if (sprite->b24 != 0) {
            func_003860A8(screen_pos, sprite);
            screen_pos[0] = (screen_pos[0] - (f32)D_001D4BD0_00385D28) * 0.0625f;
            screen_pos[1] = (screen_pos[1] - (f32)D_001D4BD4_00385D28) * 0.0625f;
        } else {
            screen_pos[0] = (f32)D_001D4BC0_00385D28 * sprite->f30;
            screen_pos[1] = (f32)D_001D4BC4_00385D28 * sprite->f34;
        }

        if (D_001D5B98 != 0) sprite->f10 *= 0.75f;
        func_00385398((S_3810C0 *)sprite, screen_pos[0], screen_pos[1]);
    }

    if (D_001D5B98 == 0) D_00224BC0_00385D28.n = 0;
}
/* localdecomp:end func_00385D28 */

/* PAL candidate for func_00385EF0 (frontbin).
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
} R_381C18;
extern R_381C18 D_002FE200[];
extern s32 func_003CCE20_00385EF0(void *, f32 *, s32 *);
/* Retail stores these through `lui $at`: the assembler's expansion of a store to a global it
   does not know to be small (SN's single-pass Ps2EeAs had not seen their sizes yet). Each is
   declared sized (gcc leaves the store to the assembler as one macro) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). */
extern u8 D_001D9C44, D_001D9C45, D_001D9C46;
extern f32 D_001D9C48, D_001D9C4C, D_001D9C50, D_001D9C54;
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
void func_00385EF0(void *pos) {
    f32 blend;
    s32 idx;
    R_381C18 *volume;
    u32 weight1, weight0;
    s32 c0, c1;
    f32 inv_blend;
    u32 a, b;
    u32 r1, r0, g1, g0, b1, b0;
    f32 p6C, p5C, p74, p64, p70, p60, p78, p68;

    if (func_003CCE20_00385EF0(pos, &blend, &idx) == 0) {
        return;
    }
    volume = &D_002FE200[idx];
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
    D_001D9C46 = (s32)(b1 * weight1 + b0 * weight0) >> 8;
    D_001D9C44 = a;
    D_001D9C45 = b;
    D_001D9C48 = (p6C + p5C) * 1024.0f;
    D_001D9C4C = (p74 + p64) * 1024.0f;
    D_001D9C50 = 255.0f - (p70 + p60) * 255.0f;
    D_001D9C54 = 255.0f - (p78 + p68) * 255.0f;
}
/* localdecomp:end func_00385EF0 */

LINKER_REMNANT("asm/remnants", func_00386068);

typedef struct { u8 p0[0x140]; f32 f140, f144, f148; } S_222340_381DD0;
typedef struct { u8 p0[0x1A0]; f32 f1A0, f1A4; u8 p1A8[0x220 - 0x1A8]; f32 f220; } S_225980_381DD0;
extern S_222340_381DD0 D_002222C0_003860A8;
extern S_225980_381DD0 D_00225900_003860A8;
extern void func_0038D2A0();
extern void func_0038D640();
extern void func_0038CE20(f32 *, void *, f32);
extern void func_0038D028();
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
void func_003860A8(f32 *screen_out_f, void *world_pos)
{
    ScreenPoint279BD8_3860A8 *screen_out = (ScreenPoint279BD8_3860A8 *)screen_out_f;
    Locals279BD8_3860A8 L;
    float scale;
    float y;
    float x;
    func_0038D2A0(&L);
    L.v30 = -D_002222C0_003860A8.f140 * 1024.0f;
    L.v34 = -D_002222C0_003860A8.f144 * 1024.0f;
    L.v38 = -D_002222C0_003860A8.f148 * 1024.0f;
    func_0038D640(&L.v40, (char *)&D_002222C0_003860A8 + 0x40, &L);
    func_0038CE20((f32 *)&L.blk80, world_pos, 1024.0f);
    L.v8C = 1.0f;
    func_0038D028(&L.v90, &L.blk80, &L.v40);
    scale = D_00225900_003860A8.f220 / L.v9C;
    x = L.v90 * scale + D_00225900_003860A8.f1A0;
    y = L.v94 * scale + D_00225900_003860A8.f1A4;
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
extern u8 D_002222C0_003861F0[];
extern u8 D_00225900_003861F0[];
extern u8 D_00225B80[];
extern u8 D_001D5477_003861F0;
extern void func_0038CE90();
extern void func_0038CE50_003861F0(void *, void *, f32);
/* localdecomp:start func_003861F0 */
extern R_381C18 D_002FE200_003861F0[];
extern u8 D_001D9C44_003861F0, D_001D9C45, D_001D9C46;
extern f32 D_001D9C48_003861F0, D_001D9C4C, D_001D9C50, D_001D9C54;
extern s32 func_003CD1D8_003862D0(void *, f32 *, s32 *);
typedef struct { u8 p0[0x140]; f32 f140, f144, f148; } S_222340_381DD0_003861F0;
typedef struct { u8 p0[0x1A0]; f32 f1A0, f1A4; u8 p1A8[0x220 - 0x1A8]; f32 f220; } S_225980_381DD0_003861F0;
extern S_222340_381DD0_003861F0 D_002222C0_00386488;
extern S_225980_381DD0_003861F0 D_00225900_00386488;
extern void func_0038D680();
extern void func_0038D640_003861F0();
extern void func_0038CE20_003861F0(f32 *, void *, f32);
extern void func_0038D408();

typedef struct { f32 x, y, z, w; } V_381F18_003861F0;
typedef union { u128_t q; V_381F18_003861F0 v; } Q_381F18_003861F0;
extern u8 D_002222C0_003861F0_003861F0[];
extern u8 D_00225900_003861F0_003861F0[];
extern u8 D_00225B80_003861F0[];
extern u8 D_001D5477_003861F0_003861F0;
extern void func_0038CE90_003861F0();
extern void func_0038CE50_003861F0_003861F0(void *, void *, f32);
/* Rebuilds the renderer's view matrices from the camera position and axes at D_002222C0: makes
   the view rotation, combines it with the projection matrices, applies the screen offset, and
   saves the rotation and scaled camera position to D_00225B80. If D_001D5477 is set, the second
   camera axis is first recomputed as a cross product of the other two. */
void func_003861F0(void) {
    Q_381F18_003861F0 axes[4];
    f32 *view;
    f32 sx, sy, sz;
    u8 *proj;
    if (D_001D5477_003861F0_003861F0 != 0) {
        func_0038CE90_003861F0(D_002222C0_003861F0_003861F0 + 0x170, D_002222C0_003861F0_003861F0 + 0x180, D_002222C0_003861F0_003861F0 + 0x160);
    }
    axes[0].q = *(u128_t *)(D_002222C0_003861F0_003861F0 + 0x160);
    axes[1].q = *(u128_t *)(D_002222C0_003861F0_003861F0 + 0x170);
    axes[2].q = *(u128_t *)(D_002222C0_003861F0_003861F0 + 0x180);
    view = (f32 *)D_002222C0_003861F0_003861F0;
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
    func_0038D640_003861F0(D_002222C0_003861F0_003861F0 + 0x40, D_00225900_003861F0_003861F0 + 0xC0, view);
    func_0038D640_003861F0(D_002222C0_003861F0_003861F0 + 0x80, D_00225900_003861F0_003861F0 + 0x100, view);
    proj = D_00225900_003861F0_003861F0;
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
    func_0038D640_003861F0(D_002222C0_003861F0_003861F0 + 0xC0, D_00225900_003861F0_003861F0 + 0x140, view);
    func_0038CE50_003861F0_003861F0(D_002222C0_003861F0_003861F0 + 0x100, D_00225900_003861F0_003861F0 + 0x140, *(f32 *)(proj + 0x1C0));
    func_0038CE50_003861F0_003861F0(D_002222C0_003861F0_003861F0 + 0x110, D_00225900_003861F0_003861F0 + 0x150, *(f32 *)(proj + 0x1C4));
    *(u128_t *)((u8 *)view + 0x120) = *(u128_t *)(proj + 0x160);
    *(u128_t *)((u8 *)view + 0x130) = *(u128_t *)(proj + 0x170);
    func_0038D640_003861F0(D_002222C0_003861F0_003861F0 + 0x100, D_002222C0_003861F0_003861F0 + 0x100, view);
    *(u128_t *)(D_00225B80_003861F0 + 0x00) = *(u128_t *)(D_002222C0_003861F0_003861F0 + 0x00);
    *(u128_t *)(D_00225B80_003861F0 + 0x10) = *(u128_t *)(D_002222C0_003861F0_003861F0 + 0x10);
    *(u128_t *)(D_00225B80_003861F0 + 0x20) = *(u128_t *)(D_002222C0_003861F0_003861F0 + 0x20);
    func_0038CE20_003861F0((f32 *)(D_00225B80_003861F0 + 0x30), D_002222C0_003861F0_003861F0 + 0x140, 1024.0f);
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
} S_3821E8;

extern u8 D_00222480_003864C0[];
extern S_3821E8 D_00225900;
extern u8 D_001D99AC, D_001D99AD, D_001D99AE;
extern u8 D_001D9C44, D_001D9C45, D_001D9C46;
extern f32 D_001D99C4, D_001D99C8, D_001D99CC, D_001D99D0;
extern f32 D_001D9C48, D_001D9C4C, D_001D9C50, D_001D9C54;
extern s32 D_001DA5D0, D_001D9C58;
extern void func_003873C0();

/* Copies the fog color, distances and intensities into the renderer, using the underwater set
   when the player's camera is underwater and the current level set otherwise, then rebuilds the
   renderer state. */
void func_003864C0(s32 player) {
    s32 c;

    if (((E_3821E8 *)(player * 0x460 + (s32)D_00222480_003864C0))->f450 != 0) {
        D_00225900.f250 = D_001D99AC;
        D_00225900.f254 = D_001D99AD;
        D_00225900.f258 = D_001D99AE;
        D_00225900.f228 = D_001D99C4;
        D_00225900.f22C = D_001D99C8;
        D_00225900.f238 = D_001D99CC;
        D_00225900.f23C = D_001D99D0;
        c = 0x40000;
    } else {
        D_00225900.f250 = D_001D9C44;
        D_00225900.f254 = D_001D9C45;
        D_00225900.f258 = D_001D9C46;
        D_00225900.f228 = D_001D9C48;
        D_00225900.f22C = D_001D9C4C;
        D_00225900.f238 = D_001D9C50;
        D_00225900.f23C = D_001D9C54;
        c = 0x7D0000;
    }

    D_001DA5D0 = c;
    func_003873C0();
    D_001D9C58 = 0;
}
/* localdecomp:end func_003864C0 */

extern u8 *D_001D9D40[];
/* localdecomp:start func_003865A0 */
extern unsigned char *D_001D9D40_003865A0 __attribute__((section(".sdata")));


/* Looks up cell (x, y, z) in the sparse three-level grid at D_001D9D40 (z first, then y, then
   x). Returns the address of the cell's 0x80-byte record, or 0 when the cell is outside the grid
   or empty. */
int func_003865A0(int cell_x, int cell_y, int cell_z)
{
    unsigned char *grid = D_001D9D40_003865A0;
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
extern s32 func_003865A0();
/* Looks up two grid cells, trying first (x0, y0, z0) if frac is below 0.5 and (x1, y1, z1)
   otherwise, and the other one if that is empty. The result of the last lookup is left as the
   return value. */
void func_00386678(s32 x0, s32 y0, s32 z0, s32 x1, s32 y1, s32 z1, f32 frac) {
    s32 other_x;
    s32 other_y;
    s32 other_z;

    if (frac < 0.5f) {
        /* The empty argument list passes x0, y0 and z0 straight through in their registers. */
        if (((s32 (*)())func_003865A0)() == 0) {
            other_x = x1;
            other_y = y1;
            other_z = z1;
            goto block_5;
        }
    } else if (((s32 (*)())func_003865A0)(x1, y1, z1) == 0) {
        other_x = x0;
        other_y = y0;
        other_z = z0;
block_5:
        ((s32 (*)())func_003865A0)(other_x, other_y, other_z);
    }
}
/* localdecomp:end func_00386678 */

typedef struct { u8 pad[0x140]; f32 x, y, z; } S_382458;
typedef struct { f32 x, y, z, w; u8 d[1][0x80]; } G_382458;
extern S_382458 D_002222C0;
extern G_382458 *D_001D9D44, *D_001D9D48, *D_001D9D4C;
extern u8 *D_001D9D60[2];
extern s32 D_001D9D58;
extern s32 D_001D9D50_00386730;
extern s32 D_001D52F0;
extern u8 D_00227500[];
extern s32 D_00227480[];
extern void func_0038CB78();
extern void func_0038CBA0();
extern void func_0038CD50();
extern f32 func_0038CF38();
extern f32 func_0038D160(f32, f32);
/* localdecomp:start func_00386730 */
extern void func_00386678(s32, s32, s32, s32, s32, s32, f32);

/* Fills the visibility mask at D_00227480 for the camera position, using the grid cell (4 units
   per side) that holds it. Without one, it ORs together the neighboring cells, or falls back as
   D_001D9D50 says: last cell found, everything visible, or a table picked by the camera's
   direction from a center point. The last bit is always set. */
s32 func_00386730(void) {
    f32 center[4];
    f32 rel[4];
    s32 x = D_002222C0.x * 0.25f;
    s32 y = D_002222C0.y * 0.25f;
    s32 z = D_002222C0.z * 0.25f;
    u8 *mask = (u8 *)func_003865A0(x, y, z);
    if (mask != 0) {
        D_001D9D58 = 0;
        func_0038CD28(D_00227480, mask, 0x80);
        D_001D9D60[D_001D52F0] = mask;
    } else {
        D_001D9D58 = 1;
        if (D_001D9D50_00386730 == 0) {
            s32 a = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))func_00386678)(x - 1, y, z, x + 1, y, z, D_002222C0.x * 0.25f - x);
            s32 b = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))func_00386678)(x, y - 1, z, x, y + 1, z, D_002222C0.y * 0.25f - y);
            s32 c = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))func_00386678)(x, y, z - 1, x, y, z + 1, D_002222C0.z * 0.25f - z);
            if (a != 0 || b != 0 || c != 0) {
                func_0038CBA0(D_00227500, 0x80);
                if (a != 0) func_0038CD50(D_00227500, D_00227500, a, 0x80);
                if (b != 0) func_0038CD50(D_00227500, D_00227500, b, 0x80);
                if (c != 0) func_0038CD50(D_00227500, D_00227500, c, 0x80);
                mask = D_00227500;
                D_001D9D60[D_001D52F0] = mask;
                func_0038CD28(D_00227480, mask, 0x80);
            }
        }
        if (mask == 0) {
            switch (D_001D9D50_00386730) {
            /* One mask per octant around the table's center. */
            case 2:
                if (D_001D9D44 != 0) {
                    G_382458 *table = D_001D9D44;
                    s32 a = D_002222C0.x - table->x > 0.0f;
                    s32 b = D_002222C0.y - table->y > 0.0f;
                    s32 c = D_002222C0.z - table->z > 0.0f;
                    func_0038CD28(D_00227480, table->d[c + b * 2 + a * 4], 0x80);
                    break;
                }
                goto case0;
            /* One mask per direction from the center: 64 azimuth steps of 64 elevation steps. */
            case 3:
                if (D_001D9D48 != 0) {
                    s32 idx = 0;
                    center[0] = D_001D9D48->x;
                    center[1] = D_001D9D48->y;
                    center[2] = D_001D9D48->z;
                    center[3] = 0.0f;
                    rel[0] = D_002222C0.x - center[0];
                    rel[1] = D_002222C0.y - center[1];
                    rel[2] = D_002222C0.z - center[2];
                    rel[3] = 0.0f;
                    if (rel[0] > 0.0f && rel[1] > 0.0f) {
                        idx = (s32)(func_0038D160(rel[0], rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = func_0038CF38(&D_002222C0.x, center);
                    } else if (rel[0] <= 0.0f && rel[1] > 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(func_0038D160(rel[1], 0.0f - rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = func_0038CF38(D_00222400, center);
                        }
                    } else if (rel[0] < 0.0f && rel[1] < 0.0f) {
                        idx = (s32)(func_0038D160(0.0f - rel[0], 0.0f - rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = 0.0f - func_0038CF38(D_00222400, center);
                    } else if (rel[0] >= 0.0f && rel[1] < 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(func_0038D160(0.0f - rel[1], rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = 0.0f - func_0038CF38(D_00222400, center);
                        }
                    }
                    if (rel[2] > 0.0f && rel[0] > 0.0f) {
                        idx += (s32)(func_0038D160(rel[2], rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] <= 0.0f && rel[0] > 0.0f) {
                        idx += 0x10;
                        if (rel[2] != 0.0f) idx += (s32)(func_0038D160(rel[0], 0.0f - rel[2]) * 32.0f / 3.1415927f);
                    } else if (rel[2] < 0.0f && rel[0] <= 0.0f) {
                        idx += 0x20;
                        if (rel[0] != 0.0f) idx += (s32)(func_0038D160(0.0f - rel[2], 0.0f - rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] >= 0.0f && rel[0] < 0.0f) {
                        idx += 0x30;
                        if (rel[2] != 0.0f) idx += (s32)(func_0038D160(0.0f - rel[0], rel[2]) * 32.0f / 3.1415927f);
                    }
                    func_0038CD28(D_00227480, D_001D9D48->d[idx], 0x80);
                    break;
                }
            case0:
            case 0:
                if (D_001D9D60[D_001D52F0] != 0) {
                    func_0038CD28(D_00227480, D_001D9D60[D_001D52F0], 0x80);
                    break;
                }
            case 1:
                func_0038CB78(D_00227480, -1, 0x80);
                break;
            case 4:
                if (D_001D9D4C != 0) {
                    s32 idx = 0;
                    center[0] = D_001D9D4C->x;
                    center[1] = D_001D9D4C->y;
                    center[2] = D_001D9D4C->z;
                    center[3] = 0.0f;
                    rel[0] = D_002222C0.x - center[0];
                    rel[1] = D_002222C0.y - center[1];
                    rel[2] = D_002222C0.z - center[2];
                    rel[3] = 0.0f;
                    if (rel[0] > 0.0f && rel[1] > 0.0f) {
                        idx = (s32)(func_0038D160(rel[0], rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = func_0038CF38(&D_002222C0.x, center);
                    } else if (rel[0] <= 0.0f && rel[1] > 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(func_0038D160(rel[1], 0.0f - rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = func_0038CF38(D_00222400, center);
                        }
                    } else if (rel[0] < 0.0f && rel[1] < 0.0f) {
                        idx = (s32)(func_0038D160(0.0f - rel[0], 0.0f - rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = 0.0f - func_0038CF38(D_00222400, center);
                    } else if (rel[0] >= 0.0f && rel[1] < 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(func_0038D160(0.0f - rel[1], rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = 0.0f - func_0038CF38(D_00222400, center);
                        }
                    }
                    if (rel[2] > 0.0f && rel[0] > 0.0f) {
                        idx += (s32)(func_0038D160(rel[2], rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] <= 0.0f && rel[0] > 0.0f) {
                        idx += 0x10;
                        if (rel[2] != 0.0f) idx += (s32)(func_0038D160(rel[0], 0.0f - rel[2]) * 32.0f / 3.1415927f);
                    } else if (rel[2] < 0.0f && rel[0] <= 0.0f) {
                        idx += 0x20;
                        if (rel[0] != 0.0f) idx += (s32)(func_0038D160(0.0f - rel[2], 0.0f - rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] >= 0.0f && rel[0] < 0.0f) {
                        idx += 0x30;
                        if (rel[2] != 0.0f) idx += (s32)(func_0038D160(0.0f - rel[0], rel[2]) * 32.0f / 3.1415927f);
                    }
                    func_0038CD28(D_00227480, D_001D9D4C->d[idx], 0x80);
                } else if (D_001D9D60[D_001D52F0] != 0) {
                    func_0038CD28(D_00227480, D_001D9D60[D_001D52F0], 0x80);
                } else {
                    func_0038CB78(D_00227480, -1, 0x80);
                }
                break;
            }
        }
    }
    {
        u8 *mask_bytes = (u8 *)D_00227480;
        mask_bytes[0x7F] |= 0x80;
    }
}
/* localdecomp:end func_00386730 */

extern s32 func_00386730();
extern void func_0038CB78();
extern s32 D_001D9D54;
extern s32 D_00227480[];
/* localdecomp:start func_00387218 */
__asm__(".extern D_001D9D54, 16");
extern s32 D_001D9D54;
extern s32 D_00227480[];

extern void func_0038CB78(void *, s32, s32);
extern s32 func_00386730(void);

/* Updates the visibility mask according to D_001D9D54: 0 marks everything visible, 2 computes it
   from the camera position, and any other value leaves it alone. */
void func_00387218(void)
{
    if (D_001D9D54 == 0) {
        func_0038CB78(D_00227480, -1, 0x80);
    } else if (D_001D9D54 == 2) {
        func_00386730();
    }
}
/* localdecomp:end func_00387218 */


/* localdecomp:start func_00387268 */
typedef struct {
    u8 p0[0x150];
    u16 f150, f152;
} C_00382F90;

extern C_00382F90 D_001CFEC0_00387268;

typedef struct {
    u8 p0[0xA0]; f32 fA0; f32 fA4; u8 pA8[8]; f32 fB0;
    u8 pB4[0x1A0 - 0xB4]; f32 f1A0; f32 f1A4;
    u8 p1A8[0x210 - 0x1A8]; f32 f210; f32 f214; f32 f218; f32 f21C;
    u8 p220[8]; f32 f228; f32 f22C; u8 p230[8]; f32 f238; f32 f23C;
    s32 f240; s32 f244; s32 f248; s32 f24C; u8 p250[0x18]; s32 f268;
} S_00382F90;

extern S_00382F90 D_00225900_00387268;
extern s32 D_001D4BC0_00387268, D_001D4BC4_00387268;
extern s32 D_001D4BC8_00387268, D_001D4BCC_00387268;
extern s32 D_001D4BD0_00387268, D_001D4BD4_00387268;
extern s32 D_001D4BD8_00387268, D_001D4BDC_00387268;

/* Derives the screen center and GS offsets from the display width and height, and resets the
   renderer's projection, clip and fog constants to their defaults. */
void func_00387268(void) {
    D_001D4BC0_00387268 = (s16)D_001CFEC0_00387268.f150;
    D_001D4BC4_00387268 = (s16)D_001CFEC0_00387268.f152;
    D_001D4BC8_00387268 = D_001D4BC0_00387268 >> 1;
    D_001D4BCC_00387268 = D_001D4BC4_00387268 >> 1;
    D_001D4BD0_00387268 = (0x800 - D_001D4BC8_00387268) << 4;
    D_001D4BD4_00387268 = (0x800 - D_001D4BCC_00387268) << 4;
    D_001D4BD8_00387268 = (D_001D4BC8_00387268 + 0x800) << 4;
    D_001D4BDC_00387268 = (D_001D4BCC_00387268 + 0x800) << 4;
    D_00225900_00387268.fA0 = 32.0f;
    D_00225900_00387268.fA4 = 1048576.0f;
    D_00225900_00387268.fB0 = 0.62f;
    D_00225900_00387268.f210 = (f32)D_001D4BC0_00387268 * 0.5f;
    D_00225900_00387268.f214 = (f32)D_001D4BC4_00387268 * 0.5f;
    D_00225900_00387268.f1A0 = 2048.0f;
    D_00225900_00387268.f1A4 = 2048.0f;
    D_00225900_00387268.f218 = D_00225900_00387268.f210 * 4.0f;
    D_00225900_00387268.f21C = D_00225900_00387268.f214 * 4.0f;
    D_00225900_00387268.f22C = 524288.0f;
    D_00225900_00387268.f238 = 255.0f;
    D_00225900_00387268.f244 = D_001D4BC0_00387268 - 1;
    D_00225900_00387268.f24C = D_001D4BC4_00387268 - 1;
    D_00225900_00387268.f228 = 0.0f;
    D_00225900_00387268.f23C = 0.0f;
    D_00225900_00387268.f240 = 0;
    D_00225900_00387268.f248 = 0;
    D_00225900_00387268.f268 = 0;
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

extern S_003873C0 D_00225900_003873C0;
extern P_003873C0 D_00143950_003873C0;
extern s32 D_001D5B98;
extern s32 D_001D5B94;
extern V_003873C0 D_00225BC0[4];
extern f32 D_001D9A10[];
extern f32 D_00335D50[];
extern f32 D_001D7B10;
__asm__(".extern D_001D7B10, 16");
extern F_003873C0 D_00335150;
extern F_003873C0 D_00335100;
extern T_003873C0 D_00334F00;
extern f32 D_001D75A0[4];
extern f32 func_0038D160(f32, f32);
extern f32 func_0038D098(f32);
extern void func_003CEDF8(void);
extern void func_0038CC88();

/* Recomputes the view's derived values from its field of view, screen size and fog range: the
   vertical field of view (adjusted for PAL and widescreen), the clip scales, the fog ramp and
   the projection matrices. It then copies the results into the constant blocks that the
   renderers read. */
void func_003873C0(void) {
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
    if (D_00143950_003873C0.pal != 0) {
        D_00225900_003873C0.fov.f[1] = D_00225900_003873C0.fov.f[0] * 0.756f;
    } else {
        D_00225900_003873C0.fov.f[1] = D_00225900_003873C0.fov.f[0] * 0.775f;
    }
    if (D_00143950_003873C0.fAD || (D_001D5B98 == 1 && D_00225900_003873C0.f268 != 0)) {
        D_00225900_003873C0.fov.f[1] /= 1.3333333f;
    }
    view = &D_00225900_003873C0;
    view->aspect_x = view->scr_x / view->half_width;
    view->aspect_y = view->scr_y / view->half_height;
    view->fov.f[2] = 1.0f / func_0038D098(func_0038D160(1.0f, view->fov.f[0]));
    view->fov.f[3] = 1.0f / func_0038D098(func_0038D160(1.0f, view->fov.f[1]));
    horizontal_clip_scale = 1.0f / func_0038D098(func_0038D160(1.0f, view->fov.f[0] * view->aspect_x));
    vertical_clip_scale = 1.0f / func_0038D098(func_0038D160(1.0f, view->fov.f[1] * view->aspect_y));
    horizontal_clip_scale /= view->fov.f[2];
    vertical_clip_scale /= view->fov.f[3];
    horizontal_clip_scale += vertical_clip_scale;
    horizontal_clip_scale *= 0.5f;
    if (D_001D5B94 == 2 && view->fov.f[0] < 0.62f)
        horizontal_clip_scale *= 1.15f;
    clip_view = &D_00225900_003873C0;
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
    func_003CEDF8();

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
    func_0038CC88(clip_view->proj2, clip_view->proj, 0x40);
    clip_view->proj2[11] = 1.0f / clip_view->near_clip;
    func_0038CC88(clip_view->proj3, clip_view->proj2, 0x40);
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
typedef struct { s32 display, depth, draw, tex_base, f10, f14, f18, f1C, f20; } Vram_00387B18;
typedef struct { u8 pad[0x150]; s16 display_width, display_height, psm, fbp0, storage_width, storage_height; } FsAa_00387B18;
typedef struct { s32 x0, x1, y0, y1; } Rect_00387B18;
typedef struct { u8 pad[0x240]; Rect_00387B18 scissor; } View_00387B18;
typedef struct {
    unsigned long pad0[2];
    unsigned long frame1, pad18, frame2, pad28, zbuf1, pad38, zbuf2, pad48, xyoffset1, pad58, xyoffset2;
} DrawEnv_00387B18;
typedef struct { u8 b[0x60]; } LoadImage_00387B18;

extern Vram_00387B18 D_001A1ED0_00387B18 __asm__("D_001A1ED0");
extern FsAa_00387B18 D_001CFEC0_00387B18 __asm__("D_001CFEC0");
extern s32 D_00143950[];
extern s32 D_001D5520; __asm__(".extern D_001D5520, 16");
extern DrawEnv_00387B18 D_00142120_00387B18 __asm__("D_00142120");
extern unsigned long D_001422F0[];
extern unsigned long D_00142360[];
extern unsigned long D_001D5330[];
extern u8 D_002276C0[];
extern s32 D_001D4BB0; __asm__(".extern D_001D4BB0, 16");
extern s32 D_001D4BB4; __asm__(".extern D_001D4BB4, 16");
typedef struct { s32 width, height, half_width, half_height, left, top, right, bottom; } Extent_00387B18;
extern Extent_00387B18 D_001D4BC0_00387B18 __asm__("D_001D4BC0") __attribute__((section(".sdata")));
extern void func_0011F0A0(s32);
extern s32 func_0012A9F0(s32, s32);
extern void func_0012C9A0(LoadImage_00387B18 *, s16, s16, s16, s16, s16, s16, s16);
extern void func_0012CCC8(LoadImage_00387B18 *, u8 *);
extern void func_00391678(s32, s32, s32, s32, s32, s32);
extern void func_003922B8(void);
extern void func_00392350(s32);
extern void func_00392290(void);
extern void func_0038CB78(void *, s32, s32);
extern void func_003D9338(void);

/* the front end's copy of func_L39_00587A30 (from rac2-decomp's func_0027B440, SetPalMode) */
/* Sets up the video mode: chooses the video memory addresses of the frame, depth and texture
   areas for PAL (or for D_001D5520), derives the screen size and GS offsets, and fills the
   scissor, frame and depth registers of the draw environment. A nonzero clear also zeroes video
   memory in 32 by 32 blocks. */
void func_00387B18(s32 clear) {
    LoadImage_00387B18 load_image;
    s32 block_count;
    s32 i;
    unsigned long zbuf;
    unsigned long frame;

    func_0011F0A0(0);
    if (D_00143950[0] != 0) {
        D_001A1ED0_00387B18.draw = 0x100000;
        D_001A1ED0_00387B18.depth = 0x1E0000;
        D_001A1ED0_00387B18.display = 0;
        D_001A1ED0_00387B18.tex_base = 0x2C0000;
        func_00391678(0x200, 0x1C0, 0x200, 0x200, 4, 0);
    } else if (D_001D5520 != 0) {
        D_001A1ED0_00387B18.draw = 0x118000;
        D_001A1ED0_00387B18.depth = 0x1E8000;
        D_001A1ED0_00387B18.display = 0;
        D_001A1ED0_00387B18.tex_base = 0x2C0000;
        func_00391678(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    } else {
        D_001A1ED0_00387B18.draw = 0x118000;
        D_001A1ED0_00387B18.depth = 0x1E8000;
        D_001A1ED0_00387B18.display = 0;
        D_001A1ED0_00387B18.tex_base = 0x2C0000;
        func_00391678(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
    }
    D_001A1ED0_00387B18.f10 = D_001A1ED0_00387B18.tex_base;
    D_001A1ED0_00387B18.f14 = D_001A1ED0_00387B18.tex_base + 0x1000;
    D_001A1ED0_00387B18.f18 = D_001A1ED0_00387B18.tex_base + 0x1400;
    D_001A1ED0_00387B18.f1C = D_001A1ED0_00387B18.tex_base + 0x1800;
    D_001A1ED0_00387B18.f20 = D_001A1ED0_00387B18.tex_base + 0x1C00;
    D_001D4BC0_00387B18.width = D_001CFEC0_00387B18.display_width;
    D_001D4BC0_00387B18.height = D_001CFEC0_00387B18.display_height;
    D_001D4BC0_00387B18.half_width = D_001D4BC0_00387B18.width >> 1;
    D_001D4BC0_00387B18.half_height = D_001D4BC0_00387B18.height >> 1;
    D_001D4BC0_00387B18.left = (0x800 - D_001D4BC0_00387B18.half_width) << 4;
    D_001D4BC0_00387B18.top = (0x800 - D_001D4BC0_00387B18.half_height) << 4;
    D_001D4BC0_00387B18.right = (D_001D4BC0_00387B18.half_width + 0x800) << 4;
    D_001D4BC0_00387B18.bottom = (D_001D4BC0_00387B18.half_height + 0x800) << 4;
    ((View_00387B18 *)&D_00225900)->scissor.x0 = 0;
    ((View_00387B18 *)&D_00225900)->scissor.x1 = D_001D4BC0_00387B18.width - 1;
    ((View_00387B18 *)&D_00225900)->scissor.y0 = 0;
    ((View_00387B18 *)&D_00225900)->scissor.y1 = D_001D4BC0_00387B18.height - 1;
    frame = (D_001A1ED0_00387B18.depth >> 13) | ((unsigned long)(D_001D4BC0_00387B18.width >> 6) << 16);
    D_00142120_00387B18.frame1 = frame;
    zbuf = (D_001A1ED0_00387B18.draw >> 13) | 0x1000000;
    D_00142120_00387B18.frame2 = frame;
    D_00142120_00387B18.xyoffset1 = D_001D4BC0_00387B18.left | ((unsigned long)D_001D4BC0_00387B18.top << 32);
    D_00142120_00387B18.zbuf1 = zbuf;
    D_00142120_00387B18.zbuf2 = zbuf;
    D_00142120_00387B18.xyoffset2 = D_001D4BC0_00387B18.left | ((unsigned long)D_001D4BC0_00387B18.top << 32);
    D_001D5330[2] = ((View_00387B18 *)&D_00225900)->scissor.x0 | ((unsigned long)((View_00387B18 *)&D_00225900)->scissor.x1 << 16) | ((unsigned long)((View_00387B18 *)&D_00225900)->scissor.y0 << 32) | ((unsigned long)((View_00387B18 *)&D_00225900)->scissor.y1 << 48);
    D_00142360[0] = zbuf | ((unsigned long)0x8000 << 17);
    D_001422F0[0] = zbuf;
    D_001D5330[4] = ((View_00387B18 *)&D_00225900)->scissor.x0 | ((unsigned long)((View_00387B18 *)&D_00225900)->scissor.x1 << 16) | ((unsigned long)((View_00387B18 *)&D_00225900)->scissor.y0 << 32) | ((unsigned long)((View_00387B18 *)&D_00225900)->scissor.y1 << 48);
    if (clear) {
        D_001D4BB0 = D_001A1ED0_00387B18.tex_base;
        D_001D4BB4 = D_001A1ED0_00387B18.tex_base;
        func_0011F0A0(0);
        func_0012A9F0(0, 0);
        func_0011F0A0(0);
        func_003922B8();
        func_00392350(0);
        func_0011F0A0(0);
        func_0012A9F0(0, 0);
        func_00392290();
        func_0038CB78(D_002276C0, 0, 0x1000);
        block_count = (D_001CFEC0_00387B18.storage_width * D_001CFEC0_00387B18.storage_height) >> 10;
        for (i = 0; i < block_count; i++) {
            func_0012C9A0(&load_image, i << 4, 1, 0, 0, 0, 32, 32);
            func_0011F0A0(0);
            func_0012CCC8(&load_image, D_002276C0);
            func_0012A9F0(0, 0);
        }
    }
    func_003D9338();
}
/* localdecomp:end func_00387B18 */

/* PAL: func_00387EF0 zeroes a set of globals.  Retail reaches the twelve
   word-sized ones through lui $at, %hi(X) + sw $zero, %lo(X)($at), the
   assembler's expansion of a store to a global it does not know to be small;
   an unsized symbol would be split by gcc itself into lui $reg / sw %lo($reg)
   with a register of its own, so they are declared sized with an `.extern X, 16` hint (see the block).  The three bytes and the last word are
   small data and go through $gp. */

extern u8 D_001D5884, D_001D58C0, D_001D58D0;
extern s32 D_001D99A8;

/* localdecomp:start func_00387EF0 */
extern u8 D_001D5884, D_001D58C0, D_001D58D0;
extern s32 D_001D99A8;
/* Stored through `lui $at` in retail, as in func_00385EF0: declared sized, then with a section
   attribute that keeps gcc's `.extern` size hint out of the assembly. */
extern s32 D_001D9C08, D_001D9C10, D_001D9C14, D_001D9C0C, D_001D9C38, D_001D9C40;
extern s32 D_001D9BDC, D_001D9BE0, D_001D9D50, D_001D99D4, D_001D99D8, D_001D99C0;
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
void func_00387EF0(void) {
    D_001D9C08 = 0;
    D_001D9C10 = 0;
    D_001D9C14 = 0;
    D_001D9C0C = 0;
    D_001D9C38 = 0;
    D_001D9C40 = 0;
    D_001D9BDC = 0;
    D_001D9BE0 = 0;
    D_001D5884 = 0;
    D_001D58C0 = 0;
    D_001D58D0 = 0;
    D_001D9D50 = 0;
    D_001D99D4 = 0;
    D_001D99D8 = 0;
    D_001D99C0 = 0;
    D_001D99A8 = 0;
}
/* localdecomp:end func_00387EF0 */

/* localdecomp:start func_00387F68 */
extern u32 *D_001DA050_00387F68;
__asm__(".extern D_001DA050_g, 4");
extern u32 *D_001DA050_g;
extern u8 D_001421B0[];
extern u8 D_00142120[];
extern long D_001D5330_00387F68[];
typedef struct { u8 p0[0x240]; s32 f240, f244, f248, f24C, f250, f254, f258; } S_225980_3838C0;
extern S_225980_3838C0 D_00225900_00387F68;
extern void func_0038CC88();
extern void func_003A9440(s32, unsigned long);
/* Appends the commands that start a frame's drawing to the DMA chain: the data at D_001421B0,
   the draw environment at D_00142120, the view's scissor rectangle for both drawing contexts and
   the view's fog color. */
void func_00387F68(void) {
    D_001DA050_00387F68[0] = 0x30000013;
    D_001DA050_00387F68[1] = (u32)D_001421B0;
    D_001DA050_00387F68[2] = 0;
    D_001DA050_00387F68[3] = 0x50000013;
    D_001DA050_00387F68 += 4;
    D_001DA050_00387F68[0] = 0x30000009;
    D_001DA050_00387F68[1] = (u32)D_00142120;
    D_001DA050_00387F68[2] = 0;
    D_001DA050_00387F68[3] = 0x50000009;
    D_001DA050_00387F68 += 4;
    D_001DA050_00387F68[0] = 0x10000003;
    D_001DA050_00387F68[1] = 0;
    D_001DA050_00387F68[2] = 0;
    D_001DA050_00387F68[3] = 0x50000003;
    D_001D5330_00387F68[2] = (long)D_00225900_00387F68.f240 | ((long)D_00225900_00387F68.f244 << 16) | ((long)D_00225900_00387F68.f248 << 32) | ((long)D_00225900_00387F68.f24C << 48);
    D_001DA050_00387F68 += 4;
    D_001D5330_00387F68[4] = (long)D_00225900_00387F68.f240 | ((long)D_00225900_00387F68.f244 << 16) | ((long)D_00225900_00387F68.f248 << 32) | ((long)D_00225900_00387F68.f24C << 48);
    func_0038CC88(D_001DA050_00387F68, D_001D5330_00387F68, 0x30);
    D_001DA050_g = (u32 *)((u8 *)D_001DA050_00387F68 + 0x30);
    func_003A9440(0x3D, (long)D_00225900_00387F68.f250 | ((long)D_00225900_00387F68.f254 << 8) | ((long)D_00225900_00387F68.f258 << 16));
    func_003A9440(0x51, 0);
}
/* localdecomp:end func_00387F68 */


/* localdecomp:start func_00388138 */
extern unsigned long D_001CFEC8[];
/* Writes the display registers of the GS (the chip's video output) from the three values at
   D_001CFEC8, using the same framebuffer and display settings for both read circuits. */
void func_00388138(void) {
    *(volatile unsigned long *)0x120000E0 = 0;
    *(volatile unsigned long *)0x12000000 = 0xFFA1;
    *(volatile unsigned long *)0x12000020 = D_001CFEC8[0];
    *(volatile unsigned long *)0x12000070 = D_001CFEC8[1];
    *(volatile unsigned long *)0x12000090 = D_001CFEC8[1];
    *(volatile unsigned long *)0x12000080 = D_001CFEC8[2];
    *(volatile unsigned long *)0x120000A0 = D_001CFEC8[2];
    *(volatile unsigned long *)0x120000D0 = 0;
}
/* localdecomp:end func_00388138 */

extern void func_00392440(s32, s32, s32, s32);
extern void func_003A9440(s32, unsigned long);
extern void func_00392868(s32, s32);
/* localdecomp:start func_003881B0 */
extern void func_00392440(s32, s32, s32, s32);
extern void func_003A9440(s32, unsigned long);
extern void func_00392868(s32, s32);
/* Redirects drawing to an offscreen texture of 2^width_log2 by 2^height_log2 pixels at the top
   of video memory, then draws over a 256 by 256 area, probably to clear it. */
void func_003881B0(s32 width_log2, s32 height_log2) {
    s32 size_log2 = width_log2 + height_log2;
    if (size_log2 > 16) {
        size_log2 = 16;
    }
    func_00392440(width_log2, height_log2, ((0x3FF000 - (4 << size_log2)) >> 13) << 13, 1);
    func_003A9440(0x47, 0x30000);
    func_003A9440(0x42, 0x8000000044UL);
    func_00392868(0x100, 0x100);
    func_003A9440(0x42, 0x8000000044UL);
}
/* localdecomp:end func_003881B0 */

/* localdecomp:start func_00388238 */
extern void func_003922B8(void);
/* Switches drawing back to the normal draw environment, for example after rendering into a
   texture. */
void func_00388238(void) {
    func_003922B8();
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
extern V_00388258 D_00222480_00388258;
extern s32 func_0038CAD0(void *);
extern void func_003C4098_00388258(V_00388258 *, V_00388258, V_00388258, f32);
extern void func_0038CE90_00388258(V_00388258 *, V_00388258, V_00388258);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CF68(s32 a, s32 b, f32 x);
extern f32 func_003C4088(f32, f32, f32);
extern void func_003D2DA0(void *, s32, s32);
extern s32 func_00382498(s32 lo, s32 hi);
/* Draws a textured band across the surface spanned by the four corners, lifted slightly towards
   the camera, and slides it along by the object's speed; probably a glint sweeping over a
   screen. When the band reaches the end it wraps around and waits a random delay, and nothing is
   drawn while that timer runs. */
void func_00388258(void *display_ptr, void *corners_ptr, long tex) {
    O_00388258 *display = display_ptr;
    V_00388258 *corners = corners_ptr;
    P_00388258 packet;
    V_00388258 point_a, point_b;
    V_00388258 normal, to_camera;
    f32 lift, facing;
    if (func_0038CAD0(&display->glint_delay) == 0) {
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
    func_003C4098_00388258(&packet.pos[0], point_a, point_b, display->glint_position - D_001D59B0);
    point_a = corners[0]; point_b = corners[1];
    func_003C4098_00388258(&packet.pos[1], point_a, point_b, display->glint_position + D_001D59B0);
    point_a = corners[2]; point_b = corners[3];
    func_003C4098_00388258(&packet.pos[2], point_a, point_b, display->glint_position - D_001D59B0);
    point_a = corners[2]; point_b = corners[3];
    func_003C4098_00388258(&packet.pos[3], point_a, point_b, display->glint_position + D_001D59B0);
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
    func_0038CE90_00388258(&normal, point_a, point_b);
    vec_sub_ba(&to_camera, &D_00222480_00388258, &corners[0]);
    facing = func_0038CE68(&normal, &to_camera);
    lift = D_001D59BC;
    if (!(facing > 0.0f)) {
        lift = -lift;
    }
    func_0038CF68((s32)&normal, (s32)&normal, lift);
    vec_add_ab(&packet.pos[0], &packet.pos[0], &normal);
    vec_add_ab(&packet.pos[1], &packet.pos[1], &normal);
    vec_add_ba(&packet.pos[2], &packet.pos[2], &normal);
    vec_add_ab(&packet.pos[3], &packet.pos[3], &normal);
    packet.uv[0][0] = display->uv_scale_x * D_001D5948 + 0.5f + D_001D59B4;
    packet.uv[1][0] = display->uv_scale_x * D_001D594C + 0.5f + D_001D59B4;
    packet.uv[2][0] = display->uv_scale_x * D_001D5950 + 0.5f - D_001D59B4;
    packet.uv[3][0] = display->uv_scale_x * D_001D5954 + 0.5f - D_001D59B4;
    packet.uv[0][1] = display->uv_scale_y * func_003C4088(D_001D5958, D_001D595C, display->glint_position - D_001D59B0) + 0.5f;
    packet.uv[1][1] = display->uv_scale_y * func_003C4088(D_001D595C, D_001D5958, display->glint_position - D_001D59B0) + 0.5f;
    packet.uv[2][1] = display->uv_scale_y * func_003C4088(D_001D5960, D_001D5964, display->glint_position - D_001D59B0) + 0.5f;
    packet.uv[3][1] = display->uv_scale_y * func_003C4088(D_001D5964, D_001D5960, display->glint_position - D_001D59B0) + 0.5f;
    func_003D2DA0(&packet, 0, 0);
    display->glint_position += display->glint_speed;
    if (display->glint_speed > 0.0f) {
        if (display->glint_position >= 1.0f - D_001D59B0) {
            display->glint_position -= 1.0f;
            display->glint_delay = (func_00382498(30, 120) * 5 + 2) / 6;
        }
        if (display->glint_position < D_001D59B0) {
            display->glint_position = D_001D59B0;
        }
    } else {
        if (display->glint_position <= D_001D59B0) {
            display->glint_position += 1.0f;
            display->glint_delay = (func_00382498(30, 120) * 5 + 2) / 6;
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
extern V_383BB0 D_00222480_00383BB0;
extern s32 func_0038CAD0(void *);
extern void func_003C4098_00383BB0(V_383BB0 *, V_383BB0, V_383BB0, f32);
extern void func_0038CE90_00383BB0(V_383BB0 *, V_383BB0, V_383BB0);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CF68(s32 a, s32 b, f32 x);
extern f32 func_003C4088(f32, f32, f32);
extern void func_003D2DA0();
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
extern C_003886B0 D_00225700_003886B0;
extern f32 D_00225900_003886B0[];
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
extern s32 D_001DA49C_003886B0;
__asm__(".extern D_001DA49C_003886B0, 16");
extern long D_001D4C30_003886B0;
__asm__(".extern D_001D4C30_003886B0, 16");
extern void func_00381C98_003886B0(void);
extern s32 func_00381CA0(void);
extern void func_003C36C0(void);
extern void func_003C3638(void);
extern void func_003C3660(void);
extern void func_003C3690(void);
extern void func_003C3800(void);
extern void func_003C3860(void);
extern void func_003C6F90_003886B0(u8 *, s32, s32, s32, s32);
extern void func_003C3780(s32, s32);
extern void func_0012FF40(void *);
extern void func_00130088(void *, void *, f32);
extern void func_00130130(void *, void *, f32);
extern void func_0012FFE0(void *, void *, f32);
extern void func_00388258(void *, void *, long);
extern void func_003A9618(void);
extern void func_003873C0();
extern void func_003881B0(s32, s32);
extern void func_00388238(void);
extern void func_003861F0(void);

/* a vector assignment (the vector type's copy) */
static __inline__ void qcopy_003886B0(Q_003886B0 *dst, Q_003886B0 *src) { *dst = *src; }

/* Draws the mobys, and when D_00225700 holds a display object, renders that object's up to four
   mobys from its own viewpoint into an offscreen texture and draws the texture on its panels.
   The mobys are flagged while the rest of the scene is drawn, probably to hide them there, and
   the camera is restored afterwards. */
void func_003886B0(void) {
    M_003886B0 moby_copies[4];
    f32 saved_camera_matrix[16];
    union { u128_t q; f32 f[4]; } saved_camera_pos;
    f32 camera_matrix[16];
    P_003886B0 packet;
    O_003886B0 *display;
    M_003886B0 *moby;
    M_003886B0 *copy;
    s32 i, moby_count, first_vertex, panel, corner;
    f32 saved_fov;

    func_00381C98_003886B0();
    display = D_00225700_003886B0.obj;
    if (display != 0) {
        func_003C36C0();
        moby_count = 0;
        func_003C3638();
        func_003C3660();
        for (i = 0; i < 4; i++) {
            moby = display->mobys[i];
            if (moby != 0) {
                func_003C6F90_003886B0((u8 *)moby, 0x404040, 14, 0, 0);
                moby_count++;
                moby->flags |= 1;
            } else {
                break;
            }
        }
        func_003C3780(D_001DA49C_003886B0, -1);
        for (i = 0; i < 4; i++) {
            moby = display->mobys[i];
            if (moby != 0) {
                moby->flags &= ~1;
            } else {
                break;
            }
        }
        func_0038CD28(saved_camera_matrix, &D_00222400[2], 0x40);
        saved_camera_pos.q = D_00222400[0];
        saved_fov = D_00225900_003886B0[0xB0 / 4];
        ((void (*)(s32, s32, f32))func_003881B0)(8, 8, 1.0f);
        func_0012FF40(camera_matrix);
        func_00130088(camera_matrix, camera_matrix, display->rot[0]);
        func_00130130(camera_matrix, camera_matrix, display->rot[1]);
        func_0012FFE0(camera_matrix, camera_matrix, display->rot[2]);
        func_0038CD28(&D_00222400[2], camera_matrix, 0x40);
        D_00222400[0] = display->pos;
        func_003861F0();
        D_002FF580_003886B0[0] = D_001D5970_003886B0[0];
        D_002FF580_003886B0[2] = D_001D5980_003886B0[0];
        D_002FF580_003886B0[1] = D_001D5990_003886B0[0];
        D_002FF580_003886B0[3] = D_001D59A0_003886B0[0];
        if (moby_count == 1) {
            func_003C3780((s32)display->mobys[0], 1);
        } else {
            copy = moby_copies;
            for (i = 0; i < 4; i++) {
                moby = display->mobys[i];
                if (moby != 0) {
                    func_0038CD28(copy, moby, 0x100);
                    copy++;
                }
            }
            func_003C3780((s32)moby_copies, moby_count);
        }
        func_00388238();
        D_00225900_003886B0[0xB0 / 4] = saved_fov;
        func_003873C0();
        func_0038CD28(&D_00222400[2], saved_camera_matrix, 0x40);
        D_00222400[0] = saved_camera_pos.q;
        func_003861F0();
        func_003A9440(0x42, 0x8000000044UL);
        func_003A9440(8, 5);
        func_003A9618();
        func_003C3690();
        func_003C3800();
        first_vertex = 0;
        for (panel = 0; panel < D_00225700_003886B0.obj->panel_count; panel++) {
            packet.tex = D_001D4C30_003886B0;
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
            func_003D2DA0(&packet, 0, 0);
            if (display->has_glint) {
                func_00388258(display, display->verts + first_vertex, D_001D4C30_003886B0);
            }
            first_vertex += 4;
        }
    } else {
        func_003C3860();
    }
    func_00381CA0();
}
/* localdecomp:end func_003886B0 */

LINKER_REMNANT("asm/remnants", func_00388AF0);

typedef int u128_00384420 __attribute__((mode(TI)));
typedef struct { u8 pad[0x450]; s32 x450; u8 pad454[0xC]; } P_00384420;
typedef struct { u8 pad0[4]; s16 x4; } C_00384420;
typedef struct { u128_00384420 q[4]; } Q_00384420;
extern C_00384420 *D_001DA5F0;
extern s32 D_001D9BC4;
extern s32 D_001D9D1C;
extern s32 D_001D9348;
extern s32 D_001D934C;
extern s32 D_001D9C10_00388AF8;
extern s32 D_001D9C14_00388AF8;
extern u8 D_001D58D0;
extern s32 D_001D5B94;
extern s32 D_001D9C08_00388AF8;
extern s32 D_001D9C0C_00388AF8;
extern s32 D_001D9364;
extern s32 D_001D9368;
extern s32 D_001D9C38_00388AF8;
extern volatile s32 D_001D9EC0;
extern s32 D_001D52F0;
extern P_00384420 D_00222480_00388AF8[];
extern u8 D_001D5780;
extern u8 D_001D5781;
extern u8 D_001D5782;
extern u8 D_001D5783;
extern f32 D_001D9BD0;
extern f32 D_001D9BD8[2];
extern s32 D_001D5B98;
extern u8 D_001D5884;
extern s32 D_001D58B8;
extern u8 D_100AE0[];
extern s32 D_00143950[];
extern f32 D_001D9D10;
extern s32 D_001D9D50_00388AF8;
extern u8 D_002FDC00[];
extern u8 D_003064C0[];
extern Q_00384420 D_00225AA0;
extern Q_00384420 D_00334EC0;
extern void func_00392350(s32);
extern void func_003861F0(void);
extern void func_003C2DC0(void);
extern void func_00387218(void);
extern void func_00387F68(void);
extern void func_003CF0F0(void);
extern void func_003A9C70_00388AF8(s32);
extern void func_003D9CF0(void);
extern void func_003A96D8(void);
extern void func_00389240(s32);
extern void func_00389E28(void);
extern void func_00389370(void);
extern void func_003A9678(void);
extern void func_003DEF28(void);
extern void func_0038AD40_00388AF8(u8 *);
extern void func_00389EA0(void);
extern void func_003886B0(void);
extern void func_003C3860(void);
extern void func_00389DB0(void);
extern void func_003A9440(s32, unsigned long);
extern void func_00385020(void);
extern void func_0038A058(void);
extern void func_11F0A0(s32);
extern void func_003CD3D8(void);
extern void func_00389F68(void);
extern void func_003D85C0_00388AF8(s32);
extern void func_003D8640(void);
extern void func_003D9260_00388AF8(s32);
extern void func_00389FE0(void);
extern void func_00385D28(s32);
extern void func_003926E8(void);
extern s32 func_003A0EA8(s32);
extern void func_0038A948(void);
extern void func_003A9CA8_00388AF8(s32);
extern void func_003AF660(void);
extern void func_00396838(void);
extern void func_003B30E8(void);
extern void func_003B3158(s32);
extern void func_003B3120(void);
extern void func_00381D60(void);
extern void func_0038AE20(s32, s32, s32, s32);
extern void func_0038ABC0(void);
extern void func_003A8F90_00388AF8(void *);
extern void func_003A92F0(s32);
extern void func_003D0180(void *);
extern void func_003CF050(void);
extern void func_003DD768(void);
extern void func_003D9C30(void);
extern void func_003E0B10(void *);
extern void func_003DEE20(void);
extern void func_003C31B0(void);
extern void func_003864C0(s32);
/* localdecomp:start func_00388AF8 */
__asm__(".extern D_001D58D0, 4");
__asm__(".extern D_001D5884, 1");
extern void func_0038C9B0(void);
extern void func_0038A518(void);

/* Builds and runs one frame's drawing for the given view: each scene layer enabled in
   D_001D9BC4, the registered draw callbacks, the overlays and the full-screen tint and fades. It
   records the frame time in D_001D9D10, then waits on each group of the chain and does that
   group's follow-up work. */
void func_00388AF8(s32 view) {
    s32 saved_d9ec0;
    s32 pending;
    f32 d, timer_count;
    u128_00384420 *src, *dst;

    if (D_001DA5F0 == 0 || D_001DA5F0->x4 != 0 || ((*(u8 *)&D_001D9BC4 ^ 1) & 1)) {
        func_00392350(0);
    }
    func_003861F0();
    func_003C2DC0();
    func_00387218();
    func_00387F68();
    D_001D9D1C = -1;
    D_001D9348 = 0;
    D_001D934C = 0;
    if (D_001DA5F0 != 0 && (D_001D9BC4 & 1)) {
        func_0038C9B0();
    }
    if (D_001D9BC4 & 2) {
        func_003CF0F0();
    }
    func_003A9C70_00388AF8(0x2010000);
    if (D_001D9BC4 & 4) {
        func_003D9CF0();
    }
    func_003A9C70_00388AF8(0x2020000);
    if ((D_001D9BC4 & 0x20) && D_001D9C10_00388AF8 != 0) {
        func_003A96D8();
        func_00389240(1);
        func_00389E28();
        func_00389370();
        func_003A9678();
    }
    if (D_001D9BC4 & 8) {
        func_003DEF28();
    }
    func_003A9C70_00388AF8(0x2040000);
    if (D_001D58D0) {
        func_0038AD40_00388AF8(&D_001D58D0);
    }
    if ((D_001D9BC4 & 0x20) && D_001D9C14_00388AF8 != 0) {
        func_003A96D8();
        func_00389240(1);
        func_00389EA0();
        func_00389370();
        func_003A9678();
    }
    if (D_001D9BC4 & 0x10) {
        if (D_001D5B94 == 2) {
            func_003886B0();
        } else {
            func_003C3860();
        }
    }
    func_003A9C70_00388AF8(0x2080000);
    func_00389240(0);
    if (D_001D9BC4 & 0x20) {
        func_003A96D8();
        if (D_001D9C08_00388AF8 != 0) {
            func_00389DB0();
        }
        func_003A9440(0x42, 0x8000000048);
        func_00385020();
        func_003A96D8();
        func_0038A058();
        func_003A9440(8, 5);
        func_003A96D8();
        func_003A9440(0x47, 0x53001);
        func_11F0A0(0);
        func_003CD3D8();
        D_001D9D1C = 9;
        func_003A9440(0x47, 0x5360B);
        if (D_001D9C0C_00388AF8 != 0) {
            func_003A96D8();
            func_00389F68();
        }
        func_00389370();
        if (D_001D9348 != 0) {
            func_003D85C0_00388AF8(0);
            if (D_001D9348 != 0) {
                func_003D8640();
            }
        }
        if (D_001D9364 != 0) {
            func_003D9260_00388AF8(0);
        }
        pending = D_001D9364;
        D_001D9364 = 0;
        D_001D9368 = pending;
        func_00389240(0);
        if (D_001D9C38_00388AF8 != 0) {
            func_003A96D8();
            func_00389FE0();
        }
        func_003A9440(0x42, 0x8000000044);
        func_00385D28(view);
        func_00389370();
    }
    func_003926E8();
    func_00389240(0);
    func_003A96D8();
    if ((D_001D9BC4 & 0x180) && func_003A0EA8(3) == 0) {
        func_003A9440(0x47, 0x33001);
        func_0038A948();
        if (D_001D9BC4 & 0x80) {
            func_003A9CA8_00388AF8(0);
            func_003AF660();
            saved_d9ec0 = D_001D9EC0;
            func_00396838();
            D_001D9EC0 = saved_d9ec0;
            func_003B30E8();
            func_003B3158(D_001D52F0);
            func_003B3120();
            func_00381D60();
        }
    }
    if (D_001D5B94 == 2) {
        func_0038A518();
    }
    func_00389370();
    if (D_001D9BC4 & 0x40) {
        func_003A9440(0x42, 0x8000000044);
        if (((P_00384420 *)((u8 *)D_00222480_00388AF8 + view * sizeof(P_00384420)))->x450 != 0) {
            func_0038AE20(D_001D5780, D_001D5781, D_001D5782, D_001D5783);
        }
        if (D_001D9BD0 > 0.0f && D_001D5B98 == 0) {
            if (D_001D9BD0 > 1.0f) {
                D_001D9BD0 = 1.0f;
            }
            func_0038AE20(0, 0, 0, D_001D9BD0 * 128.0f);
        }
        if (D_001D9BD8[0] > 0.0f && D_001D5B98 == 0) {
            if (D_001D9BD8[0] > 1.0f) {
                D_001D9BD8[0] = 1.0f;
            }
            func_0038AE20(0xFF, 0xFF, 0xFF, D_001D9BD8[view] * 128.0f);
        }
        if (D_001D5884 && D_001D58B8 != 0) {
            func_0038ABC0();
        }
    }
    func_003A8F90_00388AF8(D_100AE0);
    func_11F0A0(0);
    timer_count = *(volatile u32 *)0x10000800;
    D_001D9D10 = timer_count / (D_00143950[0] != 0 ? 11520.0f : 9600.0f);
    func_003A92F0(2);
    if (D_001D9BC4 & 2) {
        func_003D0180(D_002FDC00);
        func_003CF050();
    }
    func_003A92F0(4);
    if (D_001D9BC4 & 4) {
        src = (u128_00384420 *)&D_00225AA0;
        dst = (u128_00384420 *)&D_00334EC0;
        dst[0] = src[0];
        dst[1] = src[-1];
        dst[2] = src[2];
        func_003DD768();
        func_003D9C30();
    }
    func_003A92F0(8);
    if (D_001D9BC4 & 8) {
        func_003E0B10(D_003064C0);
        func_003DEE20();
    }
    func_003A92F0(0x10);
    if (D_001D9BC4 & 0x10) {
        func_003C31B0();
    }
    func_003864C0(view);
    D_001D9D50_00388AF8 = 0;
}
/* localdecomp:end func_00388AF8 */

LINKER_REMNANT("asm/remnants", func_00389220);

extern s32 D_001D9BF4_00389240;
extern s32 D_001DA050_00389240;
extern s32 D_001D9C00;
extern long D_00226000_00389240[];
extern s32 D_001D9EA0_00389240;
extern s32 D_001D9EAC_00389240;
extern volatile s32 D_001D9EB0_00389240;
extern s32 D_001D9BFC;
extern s32 D_001D4BB4_00389240;
extern s32 D_001D4BB0_00389240;
extern unsigned long D_001D58E0, D_001D58E8;
extern s32 D_001D58F0;
extern s32 D_001A1ED0_00389240[];
extern void func_0038E138(void);
/* localdecomp:start func_00389240 */
extern s32 D_001D9BF4_00389240;
extern s32 D_001DA050_00389240;
extern s32 D_001D9C00;
extern long D_00226000_00389240[];
extern s32 D_001D9EA0_00389240;
extern s32 D_001D9EAC_00389240;
extern volatile s32 D_001D9EB0_00389240;
extern s32 D_001D9BFC;
extern s32 D_001D4BB4_00389240;
extern s32 D_001D4BB0_00389240;
extern unsigned long D_001D58E0, D_001D58E8;
extern s32 D_001D58F0;
extern s32 D_001A1ED0_00389240[];

__asm__(".extern D_001D9BFC, 4");
__asm__(".extern D_001D58E0, 8");
__asm__(".extern D_001D58E8, 8");
__asm__(".extern D_001D58F0, 4");

extern void func_0038E138(void);

/* Starts a section of the DMA chain: reserves a quadword for the tag that func_00389370 fills
   in, and resets the texture upload state. When keep_textures is 0 it also forgets the cached
   video memory addresses, probably of textures that are no longer resident. */
void func_00389240(s32 keep_textures) {
    s32 entry_count;
    s32 chain;
    s32 upload_start;
    s32 i;
    s32 remaining;
    s32 j;
    long *entry;

    chain = D_001DA050_00389240;
    D_001D9BF4_00389240 = chain;
    chain += 0x10;
    D_001DA050_00389240 = chain;
    upload_start = D_001D4BB4_00389240;
    entry_count = D_001D9C00;
    D_001D4BB0_00389240 = upload_start;
    D_001D9BFC = 0;

    if (entry_count > 0) {
        entry = D_00226000_00389240;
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
            u16 *vram_address = (u16 *)((i << 3) + D_001D9EAC_00389240 + 4);
            if (*vram_address >= (D_001A1ED0_00389240[1] >> 8)) {
                *vram_address = 0;
            }
        }

        for (j = 0; j < *(s32 *)(D_001D9EA0_00389240 + 0x24); j++) {
            *(u16 *)(D_001D9EB0_00389240 + j * 8 + 4) = 0;
        }
    }

    func_0038E138();
}
/* localdecomp:end func_00389240 */

extern u32 *D_001DA050_00389370;
extern u32 *D_001D9BF4_00389370;
extern u32 *D_001D9BF8_00389370;
extern void func_003A02E8();
extern s32 func_003A9618_00389370();
/* localdecomp:start func_00389370 */
/* from boot_elf's func_00389750 */
/* Closes the DMA chain section opened by func_00389240: appends the data the section needs after
   its drawing commands and writes link tags so that this data is transferred first, then the
   commands, then whatever follows. */
void func_00389370(void) {
    u32 *p = D_001DA050_00389370;
    D_001D9BF8_00389370 = p;
    p += 4;
    D_001DA050_00389370 = p;
    D_001D9BF4_00389370[0] = 0x20000000;
    D_001D9BF4_00389370[1] = (u32)D_001DA050_00389370;
    D_001D9BF4_00389370[2] = 0;
    D_001D9BF4_00389370[3] = 0;
    func_003A02E8();
    func_003A9618_00389370();
    D_001DA050_00389370[0] = 0x20000000;
    D_001DA050_00389370[1] = (u32)(D_001D9BF4_00389370 + 4);
    D_001DA050_00389370[2] = 0;
    D_001DA050_00389370[3] = 0;
    D_001DA050_00389370 += 4;
    D_001D9BF8_00389370[0] = 0x20000000;
    D_001D9BF8_00389370[1] = (u32)D_001DA050_00389370;
    D_001D9BF8_00389370[2] = 0;
    D_001D9BF8_00389370[3] = 0;
}
/* localdecomp:end func_00389370 */

/* localdecomp:start func_00389478 */
extern s8 D_00225B20[];

extern s32 D_001D4BC0;
extern s32 D_001D4BC4;

/* Projects a world position to the screen through the camera and stores its horizontal and
   vertical position as fractions of the screen size. */
void func_00389478(f32 *world_pos, f32 *out_x, f32 *out_y) {
    f32 clip[4];
    s8 *camera_pos;
    f32 w;
    f32 screen_x;
    f32 screen_y;
    camera_pos = (s8 *)D_00222400;
    vec_sub_ba(clip, world_pos, camera_pos);
    func_0038CE20(clip, clip, 1024.0f);
    clip[3] = 1.0f;
    func_0038D028(clip, clip, camera_pos - 0x100);
    w = clip[3];
    func_0038CE20(clip, clip, *(f32 *)D_00225B20 / w);
    screen_x = clip[0] + (f32)(D_001D4BC0 >> 1);
    *out_x = screen_x;
    *out_x = screen_x / (f32)D_001D4BC0;
    screen_y = clip[1] + (f32)(D_001D4BC4 >> 1);
    *out_y = screen_y;
    *out_y = screen_y / (f32)D_001D4BC4;
}
/* localdecomp:end func_00389478 */
TEXT_PADDING(2);

typedef int Q_384DA0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_384DA0;
typedef struct { u8 p0[0x220]; f32 f220; } S_225980_384DA0;
extern V4_384DA0 D_00222400_00384DA0;
extern S_225980_384DA0 D_00225900_00384DA0;
extern s32 D_001D4BC0_00384DA0, D_001D4BC4_00384DA0;
extern void func_0038CE20(f32 *, void *, f32);
extern void func_0038D028();

LINKER_REMNANT("asm/remnants", func_00389588);

typedef struct { unsigned long tex0; u16 pixel_offset; u16 palette_offset; u8 width_log2; u8 height_log2; s16 psm; } TextureEntry;
typedef struct { s32 palette_src; s16 h4; s16 palette_block; s32 pixel_src; u8 width_log2; u8 height_log2; s16 pixel_block; } TextureUpload;
extern TextureEntry D_00226000[];
extern TextureUpload D_00225C00[];
extern s32 D_001A1ED0[];
extern s32 D_001D4BB0;
extern s32 D_001D9BFC;
extern s32 D_001D9C04;
extern unsigned long D_001D58E0;
extern unsigned long D_001D58E8;
extern s32 D_001D58F0;
extern u32 *D_001DA050_00389598[1];
extern u8 D_141AD0[];
extern u8 D_141DC0[];
/* localdecomp:start func_00389598 */
extern s32 D_001A1ED0[];
extern s32 D_001D4BB0;
extern s32 D_001D9BFC_00389598;
extern s32 D_001D9C04;
__asm__(".extern D_001D58E0, 8");
__asm__(".extern D_001D58E8, 8");
__asm__(".extern D_001D58F0, 4");
extern unsigned long D_001D58E0;
extern unsigned long D_001D58E8;
extern s32 D_001D58F0;
/* the packet pointer, reloaded after every store */
extern u32 *D_001DA050_00389598[1];
extern u8 D_141AD0[];
extern u8 D_141DC0[];
/* Returns the GS TEX0 value for texture texture_id, allocating video memory and queuing the
   pixel and palette upload on first use. Negative ids are screen buffers: -5 to -8 sample the
   frame or depth buffers directly, while -1/-2 (256x256) and -3/-4 (64x64) are reduced copies of
   the screen that are rendered once and then cached. */
long func_00389598(s32 texture_id) {
    if (texture_id < 0) {
        if (texture_id == -5) {
            return ((unsigned long)(D_001A1ED0[2] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0x30) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
        } else if (texture_id == -8) {
            return ((unsigned long)(D_001A1ED0[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0x1B) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(D_001D58F0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(1) << 61));
        } else if (texture_id == -7) {
            return ((unsigned long)(D_001A1ED0[0] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
        } else if (texture_id == -6) {
            return ((unsigned long)(D_001A1ED0[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
        } else if (texture_id == -2 || texture_id == -1) {
            s32 buffer_addr;
            unsigned long value;
            if (D_001D58E0 != 0) return D_001D58E0;
            buffer_addr = (D_001D4BB0 + 0x1FFF) & ~0x1FFF;
            D_001D4BB0 = buffer_addr + 0x20000;
            D_001DA050_00389598[0][0] = 0x10000003;
            D_001DA050_00389598[0][1] = 0;
            D_001DA050_00389598[0][2] = 0;
            D_001DA050_00389598[0][3] = 0x50000003;
            D_001DA050_00389598[0][4] = 0x8001;
            D_001DA050_00389598[0][5] = 0x20000000;
            D_001DA050_00389598[0][6] = 0xEE;
            D_001DA050_00389598[0][7] = 0;
            *(unsigned long *)&D_001DA050_00389598[0][8] = (long)(buffer_addr >> 13) | 0x2040000;
            D_001DA050_00389598[0][10] = 0x4D;
            D_001DA050_00389598[0][11] = 0;
            *(unsigned long *)&D_001DA050_00389598[0][12] = ((unsigned long)(D_001A1ED0[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            D_001DA050_00389598[0][14] = 7;
            D_001DA050_00389598[0][15] = 0;
            D_001DA050_00389598[0][16] = 0x3000002F;
            D_001DA050_00389598[0][17] = (u32)D_141AD0;
            D_001DA050_00389598[0][18] = 0;
            D_001DA050_00389598[0][19] = 0x5000002F;
            value = ((unsigned long)(buffer_addr >> 8) | ((unsigned long)(4) << 14) | ((unsigned long)(2) << 20) | ((unsigned long)(8) << 26) |
                ((unsigned long)(8) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            D_001D58E0 = value;
            D_001DA050_00389598[0] += 0x14;
            return value;
        } else if (texture_id == -4 || texture_id == -3) {
            s32 buffer_addr;
            unsigned long value;
            if (D_001D58E8 != 0) return D_001D58E8;
            buffer_addr = (D_001D4BB0 + 0x1FFF) & ~0x1FFF;
            D_001D4BB0 = buffer_addr + 0x2000;
            D_001DA050_00389598[0][0] = 0x10000003;
            D_001DA050_00389598[0][1] = 0;
            D_001DA050_00389598[0][2] = 0;
            D_001DA050_00389598[0][3] = 0x50000003;
            D_001DA050_00389598[0][4] = 0x8002;
            D_001DA050_00389598[0][5] = 0x10000000;
            D_001DA050_00389598[0][6] = 0xEE;
            D_001DA050_00389598[0][7] = 0;
            *(unsigned long *)&D_001DA050_00389598[0][8] = (long)(buffer_addr >> 13) | 0x2010000;
            D_001DA050_00389598[0][10] = 0x4D;
            D_001DA050_00389598[0][11] = 0;
            *(unsigned long *)&D_001DA050_00389598[0][12] = ((unsigned long)(D_001A1ED0[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            D_001DA050_00389598[0][14] = 7;
            D_001DA050_00389598[0][15] = 0;
            D_001DA050_00389598[0][16] = 0x3000002F;
            D_001DA050_00389598[0][17] = (u32)D_141DC0;
            D_001DA050_00389598[0][18] = 0;
            D_001DA050_00389598[0][19] = 0x5000002F;
            value = ((unsigned long)(buffer_addr >> 8) | ((unsigned long)(1) << 14) | ((unsigned long)(2) << 20) | ((unsigned long)(6) << 26) |
                ((unsigned long)(6) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            D_001D58E8 = value;
            D_001DA050_00389598[0] += 0x14;
            return value;
        }
    } else {
        TextureEntry *entry = &D_00226000[texture_id];
        if (entry->tex0 == 0) {
            s32 vram_addr = D_001D4BB0;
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
            D_001D4BB0 = vram_addr + (1 << (entry->width_log2 + entry->height_log2));
            entry->tex0 = value;
            /* No room left in video memory: the value is returned but no upload is queued. */
            if (0x3FF000 - D_001D934C < D_001D4BB0) return value;
            upload_count = D_001D9BFC_00389598;
            if (upload_count < 0x40) {
                TextureUpload *upload = &D_00225C00[upload_count];
                upload->palette_src = D_001D9C04 + (entry->palette_offset << 6);
                upload->h4 = 0;
                upload->palette_block = palette_block;
                D_00225C00[upload_count].pixel_src = D_001D9C04 + (entry->pixel_offset << 6);
                upload->width_log2 = entry->width_log2;
                upload->height_log2 = entry->height_log2;
                upload->pixel_block = pixel_block;
                D_001D9BFC_00389598 = upload_count + 1;
            }
        }
    }
    return D_00226000[texture_id].tex0;
}
/* localdecomp:end func_00389598 */

extern s32 D_001D4BB0;
extern s32 D_001DA050;
extern u8 D_003353C0[];
extern u8 D_00335430[];
extern void func_0038CC88();
extern void func_003A9618();
/* localdecomp:start func_00389B10 */
/* rac3 src/boot_elf/text/389978.c: func_00389EF0, matched on master */
extern s32 D_001D4BB0;
extern s32 D_001DA050;
extern u8 D_003353C0[];
extern u8 D_00335430[];
extern void func_0038CC88();
extern void func_003A9618();
/* Uploads a 2^width_log2 by 2^height_log2 texture from src to the next free video memory using a
   prepared transfer packet (a separate one for 4-bit pixels, psm 0x14). Returns the destination
   block number. */
s32 func_00389B10(s32 src, s32 width_log2, s32 height_log2, s32 psm) {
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
        func_0038CC88(D_001DA050, D_003353C0, 0x70);
    } else {
        func_0038CC88(D_001DA050, D_00335430, 0x70);
    }
    vram_addr = D_001D4BB0;
    block = vram_addr >> 8;
    D_001D4BB0 = vram_addr + (quadwords << 4);
    packet = (u8 *)D_001DA050;
    *(u8 *)(packet + 0x26) = buffer_width;
    *(s32 *)(packet + 0x64) = src;
    *(s16 *)(packet + 0x24) = block;
    *(s32 *)(packet + 0x30) = 1 << width_log2;
    *(s32 *)(packet + 0x34) = 1 << height_log2;
    *(s32 *)(packet + 0x50) = quadwords | 0x8000;
    *(s32 *)(packet + 0x60) = quadwords | 0x30000000;
    *(s32 *)(packet + 0x6C) = quadwords | 0x50000000;
    D_001DA050 = D_001DA050 + 0x70;
    func_003A9618();
    return block;
}
/* localdecomp:end func_00389B10 */

extern s32 D_001D4BB0;
extern s32 D_001DA050;
extern u8 D_003354A0[];
extern u8 D_00335510[];
extern void func_0038CC88();
extern void func_003A9618();
/* localdecomp:start func_00389C48 */
extern s32 D_001D4BB0;
extern s32 D_001DA050;
extern u8 D_003354A0[];
extern u8 D_00335510[];
extern void func_0038CC88();
extern void func_003A9618();

/* Uploads a palette from src to the next free video memory: 0x100 bytes when psm is 0x14 (4-bit
   pixels), otherwise 0x400. Returns the destination block number. */
s32 func_00389C48(s32 src, s32 psm) {
    u8 *packet;
    s32 block = D_001D4BB0 >> 8;

    if (psm == 0x14) {
        func_0038CC88(D_001DA050, D_003354A0, 0x70);
        D_001D4BB0 = D_001D4BB0 + 0x100;
    } else {
        func_0038CC88(D_001DA050, D_00335510, 0x70);
        D_001D4BB0 = D_001D4BB0 + 0x400;
    }

    packet = (u8 *)D_001DA050;
    *(s32 *)(packet + 0x64) = src;
    *(s16 *)(packet + 0x24) = block;
    D_001DA050 = D_001DA050 + 0x70;
    func_003A9618();
    return block;
}
/* localdecomp:end func_00389C48 */

/* localdecomp:start func_00389D00 */
/* Builds a GS TEX0 register value from the texture block, palette block, log2 width and height
   and pixel format, with the palette load control set to 4. */
unsigned long func_00389D00(s32 texture_block, s32 palette_block, s32 width_log2, s32 height_log2, s32 psm) {
    s32 buffer_width = width_log2 - 6;
    if (buffer_width < 0) buffer_width = 0;
    buffer_width = 1 << buffer_width;
    return ((unsigned long)(texture_block) | ((unsigned long)(buffer_width) << 14) | ((unsigned long)(psm) << 20) | ((unsigned long)(width_log2) << 26) |
        ((unsigned long)(height_log2) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(palette_block) << 37) |
        ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(4) << 61));
}
/* localdecomp:end func_00389D00 */


extern s32 D_001D9C08_00389D60;
extern s32 D_00226800_00389D60[];
extern s32 D_00226900[];
/* localdecomp:start func_00389D60 */
__asm__(".extern D_001D9C08_00389D60, 16");
extern s32 D_001D9C08_00389D60;
extern void (*D_00226800[])(s32);
extern s32 D_00226900[];

/* Appends a callback and its argument to the first per-frame callback list (at most 64 entries). */
void func_00389D60(void (*callback)(s32), s32 argument)
{
    s32 index = D_001D9C08_00389D60;

    if (index < 0x40) {
        D_00226800[index] = callback;
        D_00226900[index] = argument;
        D_001D9C08_00389D60 = index + 1;
    }
}
/* localdecomp:end func_00389D60 */

extern s32 D_001D9C08_00389DB0;
extern void (*D_00226800[])(s32);
extern s32 D_00226900[];
/* localdecomp:start func_00389DB0 */
extern s32 D_001D9C08_00389DB0;
extern void (*D_00226800[])(s32);
extern s32 D_00226900[];

/* Calls every entry of the first callback list with its argument. The list is not cleared here. */
void func_00389DB0(void) {
    s32 i;

    for (i = 0; i < D_001D9C08_00389DB0; i++) {
        D_00226800[i](D_00226900[i]);
    }
}
/* localdecomp:end func_00389DB0 */

extern s32 D_001D9C10_00389E28;
extern void (*D_00226C00[])(s32);
extern s32 D_00226D00[];
/* localdecomp:start func_00389E28 */
extern s32 D_001D9C10_00389E28;
extern void (*D_00226C00[])(s32);
extern s32 D_00226D00[];
/* Calls every entry of the callback list at D_00226C00 with its argument. The list is not
   cleared here. */
void func_00389E28(void) {
    s32 i;
    for (i = 0; i < D_001D9C10_00389E28; i++) D_00226C00[i](D_00226D00[i]);
}
/* localdecomp:end func_00389E28 */


extern s32 D_001D9C14_00389EA0;
extern void (*D_00226E00[])(s32);
extern s32 D_00226F00[];
/* localdecomp:start func_00389EA0 */
extern s32 D_001D9C14_00389EA0;
extern void (*D_00226E00[])(s32);
extern s32 D_00226F00[];

/* Calls every entry of the callback list at D_00226E00 with its argument. The list is not
   cleared here. */
void func_00389EA0(void) {
    s32 i;

    for (i = 0; i < D_001D9C14_00389EA0; i++) {
        D_00226E00[i](D_00226F00[i]);
    }
}
/* localdecomp:end func_00389EA0 */

extern s32 D_001D9C0C_00389F18;
extern s32 D_00226B00[];
extern s32 D_00226A00_00389F18[];
/* localdecomp:start func_00389F18 */
__asm__(".extern D_001D9C0C_00389F18, 16");
extern s32 D_001D9C0C_00389F18;
extern void (*D_00226A00[])(s32);
extern s32 D_00226B00[];

/* Appends a callback and its argument to the callback list at D_00226A00 (at most 64 entries). */
void func_00389F18(void (*callback)(s32), s32 argument)
{
    s32 index = D_001D9C0C_00389F18;

    if (index < 0x40) {
        D_00226A00[index] = callback;
        D_00226B00[index] = argument;
        D_001D9C0C_00389F18 = index + 1;
    }
}
/* localdecomp:end func_00389F18 */

/* PAL candidate for func_00389F68 (frontbin).
   Retail reaches the counter global D_001D9C0C through lui/lw, not through $gp.
   The counter is a small scalar, so gcc addresses it gp-relative; the .extern
   size hint (16 bytes) tells the assembler the global is not small data, so the
   gp-relative macro expands to retail's lui/lw pair (the same pattern the
   matched func_003932C0 uses for D_001D9E98). */

/* localdecomp:start func_00389F68 */
__asm__(".extern D_001D9C0C_00389F68, 16");
extern s32 D_001D9C0C_00389F68;
extern void (*D_00226A00[])(s32);
extern s32 D_00226B00[];
/* Calls every entry of the callback list at D_00226A00 with its argument. The list is not
   cleared here. */
void func_00389F68(void) {
    s32 i;
    for (i = 0; i < D_001D9C0C_00389F68; i++) D_00226A00[i](D_00226B00[i]);
}
/* localdecomp:end func_00389F68 */

extern int D_001D9C38_00389FE0;
extern void (*D_001D9C18[])(int);
extern int D_001D9C28[];
/* localdecomp:start func_00389FE0 */
__asm__(".extern D_001D9C38_00389FE0, 16");
extern s32 D_001D9C38_00389FE0;

/* Aliases for the first entries of the two tables. */
extern void (*D_001D9C18_00389FE0)(s32);
extern s32 D_001D9C28_00389FE0;

/* Calls every entry of the callback list at D_001D9C18 with its argument. The list is not
   cleared here. */
void func_00389FE0(void)
{
    s32 index;

    for (index = 0; index < D_001D9C38_00389FE0; index++) {
        (&D_001D9C18_00389FE0)[index](
            (&D_001D9C28_00389FE0)[index]);
    }
}
/* localdecomp:end func_00389FE0 */

typedef struct { f32 x, y, z, w; } V_385980;
typedef union { u128_t q; V_385980 v; } Q_385980;
typedef struct { f32 x, y, u, v; } T_385980;
typedef struct { Q_385980 v[4]; s32 col[4]; f32 uv[4][2]; long f70, f78, f80, f88; } S_385980;
extern long func_00389598(s32);
extern void func_003D2DA0();
extern s32 D_001D5900[2];
extern s32 D_001D9C40_0038A058;
extern Q_385980 D_00227010[];
/* localdecomp:start func_0038A058 */
typedef struct { f32 x, y, z, w; } V_385980_0038A058;
typedef union { u128_t q; V_385980_0038A058 v; } Q_385980_0038A058;
typedef struct { f32 x, y, u, v; } T_385980_0038A058;
typedef struct { Q_385980_0038A058 v[4]; s32 col[4]; f32 uv[4][2]; long f70, f78, f80, f88; } S_385980_0038A058;
extern long func_00389598_0038A058(s32);
extern void func_003D2DA0_0038A058();
__asm__(".extern D_001D5900_0038A058, 8");
extern s32 D_001D5900_0038A058[2];
extern s32 D_001D9C40_0038A058_0038A058;
extern Q_385980_0038A058 D_00227010_0038A058[];
/* Draws the queued flat decals (probably blob shadows) with texture 0: each entry of the table
   at D_00227000 is a position with a size in w, followed by an axis, and becomes a quad lying in
   the plane perpendicular to that axis. */
void func_0038A058(void) {
    S_385980_0038A058 quad;
    Q_385980_0038A058 axis;
    s32 i, j, k;
    f32 along_axis, size;
    if (D_001D9C40_0038A058_0038A058 == 0) return;
    quad.f78 = func_00389598_0038A058(0);
    quad.f80 = 0xFF9000000260UL;
    quad.f70 = 5;
    quad.f88 = 0x8000000044UL;
    for (j = 0; j < 4; j++) {
        quad.uv[j][0] = ((T_385980_0038A058 *)D_001D5900_0038A058)[j].u;
        quad.uv[j][1] = ((T_385980_0038A058 *)D_001D5900_0038A058)[j].v;
        quad.col[j] = 0x40808080;
    }
    for (i = 0; i < D_001D9C40_0038A058_0038A058; i++) {
        axis.q = D_00227010_0038A058[i * 2].q;
        func_0038CF68((s32)&axis, (s32)&axis, 1.0f);
        size = ((Q_385980_0038A058 *)((u8 *)D_00227010_0038A058 + i * 32 - 16))->v.w;
        for (k = 0; k < 4; k++) {
            T_385980_0038A058 *corner = &((T_385980_0038A058 *)D_001D5900_0038A058)[k];
            along_axis = corner->x * axis.v.x + corner->y * axis.v.y;
            quad.v[k].q = ((Q_385980_0038A058 *)((u8 *)D_00227010_0038A058 + i * 32 - 16))->q;
            quad.v[k].v.x += (corner->x - axis.v.x * along_axis) * size;
            quad.v[k].v.y += (corner->y - axis.v.y * along_axis) * size;
            quad.v[k].v.z -= axis.v.z * along_axis * size;
        }
        func_003D2DA0_0038A058(&quad, 0, 0);
    }
}
/* localdecomp:end func_0038A058 */

extern u32 *D_001DA050_0038A238;
extern u32 *D_001DA050_g;
extern s32 D_001D9BC8_g;
extern s32 D_001D9BC8_0038A238;
extern u8 D_00141990[];
extern void func_003A92F0(s32);
extern s32 func_12C908(s32);
extern void func_003A9108(void);
extern void func_003A91D0(void);
extern void func_003A9150();
extern void func_003922B8(void);
extern void func_00392350(s32);
extern void func_003923D0(void);
extern void func_003A9440(s32, unsigned long);
/* localdecomp:start func_0038A238 */
extern u32 *D_001DA050_0038A238;
__asm__(".extern D_001DA050_g, 4");
extern u32 *D_001DA050_g;
__asm__(".extern D_001D9BC8_g, 4");
extern s32 D_001D9BC8_g;
extern s32 D_001D9BC8_0038A238;
extern u8 D_00141990[];
extern void func_003A92F0(s32);
extern s32 func_12C908(s32);
extern void func_003A9108(void);
extern void func_003A91D0(void);
extern void func_003A9150();
extern void func_003922B8(void);
extern void func_00392350(s32);
extern void func_003923D0(void);
extern void func_003A9440(s32, unsigned long);

/* Fades the screen to black over the given number of frames, waiting for each one, then presents
   one more frame. */
void func_0038A238(s32 frames) {
    s32 i;
    s32 keep_alpha;

    func_003A92F0(1);
    i = frames - 1;
    func_12C908(0);
    D_001D9BC8_g = D_001D9BC8_0038A238 + 1;
    func_003A9108();

    while (i >= 0) {
        func_003922B8();
        func_00392350(1);
        func_003923D0();
        func_003A9440(0x42, 0x8000000044UL);
        keep_alpha = (i << 7) / (i + 1);
        i--;
        func_003A9440(1, (long)(0x80 - keep_alpha) << 24);

        D_001DA050_0038A238[0] = 0x30000014;
        D_001DA050_0038A238[1] = (u32)D_00141990;
        D_001DA050_0038A238[2] = 0;
        D_001DA050_0038A238[3] = 0x50000014;
        D_001DA050_g = D_001DA050_0038A238 + 4;

        func_003A92F0(1);
        func_12C908(0);
        D_001D9BC8_g = D_001D9BC8_0038A238 + 1;
        func_003A91D0();
        func_003A9150();
    }

    func_003A92F0(1);
    func_12C908(0);
    D_001D9BC8_g = D_001D9BC8_0038A238 + 1;
    func_003A9108();
    func_003922B8();
    func_00392350(1);
}
/* localdecomp:end func_0038A238 */

extern s32 D_001D4D40_0038A3B8;
extern s32 D_00225734_0038A3B8[];
extern s32 D_001D55E8_0038A3B8;
extern s32 D_00143950[];
extern f32 func_0038D098(f32);
extern void func_0038DBD8(s32, s32, f32);
extern void func_0038E150(s32);
extern s32 func_00381FF0(s32);
extern void func_0038E7E8_0038A3B8(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
/* localdecomp:start func_0038A3B8 */
extern s32 D_001D4D40_0038A3B8;
extern s32 D_00225734_0038A3B8[];
extern s32 D_001D55E8_0038A3B8;
extern s32 D_00143950[];
extern f32 func_0038D098(f32);
extern void func_0038DBD8(s32, s32, f32);
extern void func_0038E150(s32);
extern s32 func_00381FF0(s32);
extern void func_0038E7E8_0038A3B8(
    f32, f32, f32, unsigned long, s32, s32,
    f32, s32, s32, unsigned long, f32, f32
);

/* When D_001D4D40 is 1, draws text string 0x244 near the top of the screen, pulsing between two
   colors over a 100-tick cycle. It sits higher in widescreen. */
void func_0038A3B8(void) {
    f32 pulse, text_y;
    s32 saved_state, n;

    if (D_001D4D40_0038A3B8 == 1) {
        n = ((u8 *)D_00143950)[0xAD] ? 0x30 : 0x5A;
        pulse = (f32)(D_00225734_0038A3B8[0] % 100) / 50.0f - 1.0f;
        if (pulse < -1.0f) pulse = -1.0f;
        if (1.0f < pulse) pulse = 1.0f;

        text_y = n;
        pulse = func_0038D098(pulse * 3.1415927f);
        n = ((s32 (*)(s32, s32, f32))func_0038DBD8)(
            0x7FE0E0E0, 0x5F66CCFF, (pulse + 1.0f) * 0.5f
        );

        saved_state = D_001D55E8_0038A3B8;
        func_0038E150(0);
        func_0038E7E8_0038A3B8(
            480.0f, text_y, 1.0f, n, func_00381FF0(0x244), -1,
            1.0f, 2, 1, 0x80000000, 1.0f, 1.0f
        );
        func_0038E150(saved_state);
    }
}
/* localdecomp:end func_0038A3B8 */

/* localdecomp:start func_0038A518 */
typedef struct { s16 start, end, text[7]; } SubtitleCue;
typedef struct { u8 pad[0x34]; s32 time; u8 pad38[0x14]; u8 *subs; } S_0038A518;
extern S_0038A518 D_00225700_0038A518;
extern u8 D_00143950_0038A518[];
typedef struct { s32 w, h; } Z_0038A518;
extern Z_0038A518 D_001D4BC0_0038A518;
extern void func_00390E60_0038A518(s32, s32, unsigned long, u8 *, s32);
extern void func_00390FB0_0038A518(s32, s32, s32, u8 *, s32);
extern void func_003910C0_0038A518(u16 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00391130_0038A518(u16 *, unsigned long, u8 *, s32);
extern u32 func_11B868_0038A518(u8 *);
extern void func_0038C3B0_0038A518(s32, s32, s32, s32, s32, s32);

/* Draws the subtitle lines that are active at the current playback time, in the selected
   language. Cue times are converted from 60 Hz to 50 Hz ticks. Lines starting with '*' show even
   with subtitles off ('**' ones at the upper left); a normal line gets a fading backing box, and
   only the first one active is drawn. */
void func_0038A518(void) {
    SubtitleCue *cues_end;
    SubtitleCue *cue;
    s32 language;
    s32 line_y;
    s32 now_ticks, show_from, show_until;

    if (!D_00225700_0038A518.subs) return;
    language = 0;
    if (D_00143950_0038A518[0xB7] == 5) language = D_00143950_0038A518[0xB7] - 2;
    else if (D_00143950_0038A518[0xB7] == 4) language = D_00143950_0038A518[0xB7];
    else if (D_00143950_0038A518[0xB7] >= 2 && D_00143950_0038A518[0xB7] < 6) language = D_00143950_0038A518[0xB7] - 1;

    cues_end = (SubtitleCue *)(D_00225700_0038A518.subs + ((SubtitleCue *)D_00225700_0038A518.subs)->text[0]);
    cue = (SubtitleCue *)D_00225700_0038A518.subs;
    line_y = 0xD0;
    for (; cue < cues_end; cue++) {
        now_ticks = D_00225700_0038A518.time;
        show_from = (cue->start * 5 + 2) / 6;
        if (now_ticks < show_from) continue;
        show_until = (cue->end * 5 + 2) / 6;
        if (show_until < now_ticks) continue;
        if (!D_00143950_0038A518[6] && D_00225700_0038A518.subs[cue->text[language]] != '*') continue;
        if (D_00225700_0038A518.subs[cue->text[language]] == '*') {
            s32 y = 0x40;
            s32 alpha = 0xB0000000;
            s32 now;
            if (D_00225700_0038A518.subs[cue->text[language] + 1] != '*') y = D_001D4BC0_0038A518.h - 0xC8;
            else if (D_00143950_0038A518[0xAD]) y = 0x18;
            now = D_00225700_0038A518.time;
            if ((cue->end * 5 + 2) / 6 - now < 0x12)
                alpha = (s32)((cue->end * 5 + 2) / 6 - (long)(now - 1)) << 27;
            else if (now - (cue->start * 5 + 2) / 6 < 0x12)
                alpha = (s32)(now - (long)((cue->start * 5 + 2) / 6 - 1)) << 27;
            if ((D_00225700_0038A518.subs + cue->text[language])[1] != '*') {
                func_00390E60_0038A518(0x100, line_y, alpha | 0xE0E0E0, (D_00225700_0038A518.subs + cue->text[language]) + 1, -1);
                line_y += 0x14;
            } else {
                func_00390FB0_0038A518(0x20, y, alpha | 0xE0E0E0, (D_00225700_0038A518.subs + cue->text[language]) + 2, -1);
            }
        } else {
            u16 window[16];
            s32 fade = 0x80;
            s32 c, color, half_height, half_box_width, half_width, window_y;
            s32 screen_height = D_001D4BC0_0038A518.h;
            window_y = D_00143950_0038A518[0xAD] ? screen_height - 0x36 : screen_height - 0x64;
            if (show_until - now_ticks < 8) fade = (s32)(show_until - (long)(now_ticks - 1)) << 4;
            else if (now_ticks - show_from < 8) fade = (s32)(now_ticks - (long)(show_from - 1)) << 4;
            func_003910C0_0038A518(window, 0xC8, 0x1A4, 0x28, 0x1D8, 0x100,
                          window_y, 0x12, 7);
            color = fade + (fade >> 1);
            color = color | (color << 8) | (color << 16) | (fade << 24);
            func_00391130_0038A518(window, color, D_00225700_0038A518.subs + cue->text[language], -1);
            window[5] -= 4;
            half_height = ((s16)window[7] >> 1) + 5;
            half_width = (s16)window[6] >> 1;
            half_box_width = half_width + 10;
            if ((s16)window[5] + half_height > D_001D4BC0_0038A518.h - 0x14)
                window[5] = D_001D4BC0_0038A518.h - (((s16)window[7] >> 1) + 0x19);
            /* The first draw call above only sizes the window (probably because of flag 4); the
               text is drawn after the backing box. Strings of 150 characters or more are not
               drawn. */
            window[9] &= ~4;
            if (func_11B868_0038A518(D_00225700_0038A518.subs + cue->text[language]) < 0x96) {
                func_0038C3B0_0038A518((s16)window[5] - half_height, (s16)window[5] + half_height, 0x100 - half_box_width, 0x100 + half_box_width,
                              (fade >> 1) + (fade >> 2), 0x40404);
                func_00391130_0038A518(window, color, D_00225700_0038A518.subs + cue->text[language], -1);
            }
            return;
        }
    }
}
/* localdecomp:end func_0038A518 */

extern s32 D_001D9BE0_0038A948;
extern s32 D_001D9BDC_0038A948;
extern s32 D_001D4BD0_0038A948;
extern s32 D_001D4BD4_0038A948;
extern s32 D_001D4BD8;
extern s32 D_001D4BDC;
extern u8 D_001439FD[];
extern u8 D_001D76A0[];
extern u8 D_001D76B0[];
/* localdecomp:start func_0038A948 */
extern s32 D_001D9BE0_0038A948_0038A948;
extern s32 D_001D9BDC_0038A948_0038A948;
extern s32 D_001D4BD0_0038A948_0038A948;
extern s32 D_001D4BD4_0038A948_0038A948;
extern s32 D_001D4BD8_0038A948;
extern s32 D_001D4BDC_0038A948;
extern u8 D_001439FD_0038A948[];
extern u8 D_001D76A0_0038A948[];
extern u8 D_001D76B0_0038A948[];
/* Slides the cinematic letterbox bars in while D_001D9BDC is set and out otherwise, one pixel
   per call up to 52, and draws the black top and bottom bars. Nothing is drawn with the
   widescreen option on. */
void func_0038A948(void) {
    s32 bar_height, t, bar_height_fixed;
    u8 *dma_tag;
    u8 *prim_tag;
    u8 *prim_data;
    u8 *vertex_tag_slot;
    u8 *vertex_tag;
    u8 *vertices;
    if (D_001D9BDC_0038A948_0038A948 != 0) {
        if (D_001D9BE0_0038A948_0038A948 < 0x34) D_001D9BE0_0038A948_0038A948 = D_001D9BE0_0038A948_0038A948 + 1;
    } else {
        if (D_001D9BE0_0038A948_0038A948 == 0) return;
        D_001D9BE0_0038A948_0038A948 = D_001D9BE0_0038A948_0038A948 - 1;
    }
    bar_height = D_001D9BE0_0038A948_0038A948;
    if (bar_height == 0) return;
    if (D_001439FD_0038A948[0] != 0) return;
    *(s32 *)(D_001DA050 + 0) = 0x10000007;
    *(s32 *)(D_001DA050 + 4) = 0;
    *(s32 *)(D_001DA050 + 8) = 0;
    *(s32 *)(D_001DA050 + 0xC) = 0x50000007;
    dma_tag = (u8 *)D_001DA050;
    D_001DA050 = (s32)dma_tag + 0x10;
    *(u128_t *)(dma_tag + 0x10) = *(u128_t *)D_001D76A0_0038A948;
    *(s16 *)D_001DA050 = -0x7FFF;
    prim_tag = (u8 *)D_001DA050;
    prim_data = prim_tag + 0x10;
    D_001DA050 = (s32)prim_data;
    *(long *)(prim_tag + 0x10) = 0x104;
    *(long *)(prim_data + 8) = 0x80000000UL;
    vertex_tag_slot = (u8 *)D_001DA050;
    D_001DA050 = (s32)vertex_tag_slot + 0x10;
    *(u128_t *)(vertex_tag_slot + 0x10) = *(u128_t *)D_001D76B0_0038A948;
    *(s16 *)D_001DA050 = -0x7FF8;
    bar_height_fixed = bar_height << 4;
    vertex_tag = (u8 *)D_001DA050;
    vertices = vertex_tag + 0x10;
    D_001DA050 = (s32)vertices;
    *(long *)(vertex_tag + 0x10) = D_001D4BD0_0038A948_0038A948 | ((long)D_001D4BD4_0038A948_0038A948 << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 8) = D_001D4BD0_0038A948_0038A948 | ((long)(D_001D4BD4_0038A948_0038A948 + bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x10) = D_001D4BD8_0038A948 | ((long)D_001D4BD4_0038A948_0038A948 << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x18) = D_001D4BD8_0038A948 | ((long)(D_001D4BD4_0038A948_0038A948 + bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x20) = D_001D4BD8_0038A948 | ((long)D_001D4BDC_0038A948 << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x28) = D_001D4BD8_0038A948 | ((long)(D_001D4BDC_0038A948 - bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x30) = D_001D4BD0_0038A948_0038A948 | ((long)D_001D4BDC_0038A948 << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x38) = D_001D4BD0_0038A948_0038A948 | ((long)(D_001D4BDC_0038A948 - bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    D_001DA050 = D_001DA050 + 0x40;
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
extern BandedOverlay *D_001D58B8_0038ABC0;
extern void func_003A9440(s32, unsigned long);
extern void func_0038AF30(s32, s32, s32, s32, unsigned long);

typedef struct {
    u8 p0[0x150];
    s16 f150, f152;
} C_00386488;

extern C_00386488 D_001CFEC0_0038ABC0;

/* Draws the full-screen overlay described by the record at D_001D58B8: a base fill, then two
   kinds of horizontal band alternating down the screen, each with its own height, color and
   blend mode. A color with zero alpha is skipped. */
void func_0038ABC0(void) {
    s32 band_y = 0;
    s32 screen_height = D_001CFEC0_0038ABC0.f152;
    s32 band_bottom;

    if (D_001D58B8_0038ABC0->base_blend) {
        func_003A9440(0x42, D_001D58B8_0038ABC0->base_blend & 0xFF000000FFUL);
    }
    if (D_001D58B8_0038ABC0->base_color & 0xFF000000) {
        func_0038AF30(
            0, screen_height, 0, D_001CFEC0_0038ABC0.f150,
            D_001D58B8_0038ABC0->base_color
        );
    }

    if (screen_height > 0) {
        do {
            if (D_001D58B8_0038ABC0->first_blend) {
                func_003A9440(
                    0x42, D_001D58B8_0038ABC0->first_blend & 0xFF000000FFUL
                );
            }
            if (D_001D58B8_0038ABC0->first_color & 0xFF000000) {
                band_bottom = (band_y + D_001D58B8_0038ABC0->first_height >= screen_height - 1)
                    ? screen_height - 1 : band_y + D_001D58B8_0038ABC0->first_height;
                func_0038AF30(
                    band_y, band_bottom, 0, D_001CFEC0_0038ABC0.f150,
                    D_001D58B8_0038ABC0->first_color
                );
            }
            band_y += D_001D58B8_0038ABC0->first_height;

            if (D_001D58B8_0038ABC0->second_blend) {
                func_003A9440(
                    0x42, D_001D58B8_0038ABC0->second_blend & 0xFF000000FFUL
                );
            }
            if (D_001D58B8_0038ABC0->second_color & 0xFF000000) {
                band_bottom = (band_y + D_001D58B8_0038ABC0->second_height >= screen_height - 1)
                    ? screen_height - 1 : band_y + D_001D58B8_0038ABC0->second_height;
                func_0038AF30(
                    band_y, band_bottom, 0, D_001CFEC0_0038ABC0.f150,
                    D_001D58B8_0038ABC0->second_color
                );
            }
            band_y += D_001D58B8_0038ABC0->second_height;
        } while (band_y < screen_height);
    }
}
/* localdecomp:end func_0038ABC0 */

extern void func_003A9440(s32, unsigned long);
extern void func_0038AF30(s32, s32, s32, s32, unsigned long);
extern s32 D_001A1ED0[];
extern s16 D_001CFEC0[];
/* localdecomp:start func_0038AD40 */
extern void func_003A9440(s32, unsigned long);
extern void func_0038AF30(s32, s32, s32, s32, unsigned long);
extern s32 D_001A1ED0[];
extern s16 D_001CFEC0[];

typedef struct {
    s32 f0;
    u32 color;
    unsigned long blend;
} ScreenFill;

/* Fills the whole screen with the record's color, using its blend mode if it has one, with depth
   writes off. Does nothing visible when the color's alpha is zero. */
void func_0038AD40(ScreenFill *fill) {
    if (fill->blend) {
        func_003A9440(0x42, fill->blend & 0xFF000000FFUL);
    }

    if (fill->color & 0xFF000000) {
        func_003A9440(
            0x4E,
            ((D_001A1ED0[2] >> 13) | 0x1000000) | 0x100000000UL
        );
        func_0038AF30(0, D_001CFEC0[0xA9], 0, D_001CFEC0[0xA8], fill->color);
        func_003A9440(0x4E, 0x1000000 | (D_001A1ED0[2] >> 13));
    }

    if (fill->blend) {
        func_003A9440(0x42, 0x8000000044UL);
    }
}
/* localdecomp:end func_0038AD40 */

extern u32 *D_001DA050_0038AE20;
extern u8 D_00141850[];
/* localdecomp:start func_0038AE20 */
extern void func_003A9440(s32, unsigned long);
extern s32 D_001A1ED0[];
extern u32 *D_001DA050_0038AE20;
extern u8 D_00141850[];

/* Covers the screen with the color (r, g, b, a) by setting it and then sending the prepared
   packet at D_00141850, with depth writes off. */
void func_0038AE20(s32 r, s32 g, s32 b, s32 a) {
    func_003A9440(
        0x4E,
        ((D_001A1ED0[2] >> 13) | 0x31000000) | (0x8000UL << 17)
    );
    func_003A9440(
        1,
        (long)r | ((long)g << 8) | ((long)b << 16) | ((long)a << 24)
    );

    D_001DA050_0038AE20[0] = 0x30000014;
    D_001DA050_0038AE20[1] = (u32)D_00141850;
    D_001DA050_0038AE20[2] = 0;
    D_001DA050_0038AE20[3] = 0x50000014;
    D_001DA050_0038AE20 += 4;

    func_003A9440(0x4E, 0x31000000 | (D_001A1ED0[2] >> 13));
}
/* localdecomp:end func_0038AE20 */

extern s32 D_001D4BD0_0038AF30;
extern s32 D_001D4BD4_0038AF30;
extern u8 D_001D76A0[];
extern u8 D_001D76B0[];
/* localdecomp:start func_0038AF30 */
extern s32 D_001D4BD0_0038AF30_0038AF30;
extern s32 D_001D4BD4_0038AF30_0038AF30;
extern u8 D_001D76A0_0038AF30[];
extern u8 D_001D76B0_0038AF30[];
/* Draws a flat, untextured rectangle from (x0, y0) to (x1, y1) in screen pixels. Note that the y
   pair comes first in the arguments. */
void func_0038AF30(s32 y0, s32 y1, s32 x0, s32 x1, unsigned long color) {
    u8 *dma_tag;
    u8 *prim_tag;
    u8 *vertices;
    u8 *vertex_tag_slot;
    u8 *vertex_tag;
    u8 *prim_data;
    *(s32 *)(D_001DA050 + 0) = 0x10000005;
    *(s32 *)(D_001DA050 + 4) = 0;
    *(s32 *)(D_001DA050 + 8) = 0;
    *(s32 *)(D_001DA050 + 0xC) = 0x50000005;
    dma_tag = (u8 *)D_001DA050;
    D_001DA050 = (s32)dma_tag + 0x10;
    *(u128_t *)(dma_tag + 0x10) = *(u128_t *)D_001D76A0_0038AF30;
    *(s16 *)D_001DA050 = -0x7FFF;
    prim_tag = (u8 *)D_001DA050;
    prim_data = prim_tag + 0x10;
    D_001DA050 = (s32)prim_data;
    *(long *)(prim_tag + 0x10) = 0x144;
    *(unsigned long *)(prim_data + 8) = color;
    vertex_tag_slot = (u8 *)D_001DA050;
    D_001DA050 = (s32)vertex_tag_slot + 0x10;
    *(u128_t *)(vertex_tag_slot + 0x10) = *(u128_t *)D_001D76B0_0038AF30;
    *(s16 *)D_001DA050 = -0x7FFC;
    vertex_tag = (u8 *)D_001DA050;
    vertices = vertex_tag + 0x10;
    D_001DA050 = (s32)vertices;
    *(long *)(vertex_tag + 0x10) = ((x0 << 4) + D_001D4BD0_0038AF30_0038AF30 - 8) | ((long)((y0 << 4) + D_001D4BD4_0038AF30_0038AF30 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(vertices + 8) = ((x1 << 4) + D_001D4BD0_0038AF30_0038AF30 - 8) | ((long)((y0 << 4) + D_001D4BD4_0038AF30_0038AF30 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(vertices + 0x10) = ((x0 << 4) + D_001D4BD0_0038AF30_0038AF30 - 8) | ((long)((y1 << 4) + D_001D4BD4_0038AF30_0038AF30 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(vertices + 0x18) = ((x1 << 4) + D_001D4BD0_0038AF30_0038AF30 - 8) | ((long)((y1 << 4) + D_001D4BD4_0038AF30_0038AF30 - 8) << 16) | 0xFFFFF000000000UL;
    D_001DA050 = D_001DA050 + 0x20;
}
/* localdecomp:end func_0038AF30 */

LINKER_REMNANT("asm/remnants", func_0038B118);
