#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void camera_angle_spring(f32 *, f32, f32, f32, f32, f32);
/* --- end of declarations from other files --- */

void copy_qwords(void *, void *, s32);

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

/*
 * Keeps a per-view handle in step with the camera's halfword: when it is zero and no handle exists
 * one is requested, otherwise an existing handle is released.
 */
void camera_view_handle_sync(s32 view_index, struct CameraModeEligibleRecord *camera) {
    s32 handle;
    s32 view_offset;
    struct CameraViewHandleSyncView *view;

    view_offset = view_index * 0x460;
    view = (struct CameraViewHandleSyncView *)(view_offset + camera_view_hero_tracks);
    if ((camera->unk_86) == 0) {
        if ((view->unk_C4) == 0) {
            (view->unk_C4) = func_00381C88(view_offset + (camera_view_hero_tracks - 0x60), view_index, view_offset, view_index);
        }
    } else {
        handle = (view->unk_C4);
        if (handle != 0) {
            moby_remove(handle);
            (view->unk_C4) = 0;
        }
    }
}
/* localdecomp:end func_00383128 */
TEXT_PADDING(2);

/* localdecomp:start func_003831A8 */
extern struct CameraTypeTable camera_type_table[];
/* Calls the entry handler of the camera's type, if it has one. */
void front_camera_class_init(struct FrontCameraClassPrevious *camera) {
    void (*handler)(u8 *) = (void (*)(u8 *))camera_type_table[camera->camera_type_index].unk_08;
    if (handler != 0) {
        handler(camera);
    }
}
/* localdecomp:end func_003831A8 */
