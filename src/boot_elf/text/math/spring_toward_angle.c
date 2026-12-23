#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/math/spring_toward_angle.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void camera_angle_spring(f32 *, f32, f32, f32, f32, f32);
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
extern s32 camera_callback_counts[2];
extern void (*camera_view_callbacks[2])(s32);

/* localdecomp:start func_00383038 */
#include "vu0.h"
extern void angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
/* The angle version of the damped spring step: the difference and the sum wrap around, and the
   new angle is the result of the closing `angle_add` call. */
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
/* localdecomp:end func_00383038 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00383120);

/* localdecomp:start func_00383128 */
s32 func_00381C88(void *, s32, s32, s32);           /* extern */
extern void moby_remove(s32 p);
extern u8 camera_view_hero_tracks[];

/* Keeps a per-view handle in step with the camera's halfword at +0x86: when it is zero and no
   handle exists one is requested, otherwise an existing handle is released. */
void func_00383128(s32 view_index, void *camera) {
    s32 handle;
    s32 view_offset;
    void *view;

    view_offset = view_index * 0x460;
    view = view_offset + camera_view_hero_tracks;
    if ((*(s16 *)((u8 *)(camera) + 0x86)) == 0) {
        if ((*(s32 *)((u8 *)(view) + 0xC4)) == 0) {
            (*(s32 *)((u8 *)(view) + 0xC4)) = func_00381C88(view_offset + (camera_view_hero_tracks - 0x60), view_index, view_offset, view_index);
        }
    } else {
        handle = (*(s32 *)((u8 *)(view) + 0xC4));
        if (handle != 0) {
            moby_remove(handle);
            (*(s32 *)((u8 *)(view) + 0xC4)) = 0;
        }
    }
}
/* localdecomp:end func_00383128 */
TEXT_PADDING(2);

/* localdecomp:start func_003831A8 */
typedef struct { s32 a, b, c, d, e; } CameraClassHandlers;
extern CameraClassHandlers camera_type_table[];
/* Calls the entry handler of the camera's type, if it has one. */
void front_camera_class_init(u8 *camera) {
    void (*handler)(u8 *) = (void (*)(u8 *))camera_type_table[*(s16 *)(camera + 0x8C)].c;
    if (handler != 0) {
        handler(camera);
    }
}
/* localdecomp:end func_003831A8 */
