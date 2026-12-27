#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/switch_camera.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/frontbin_records.h"
#include "structs/globals_render.h"
#include "structs/collision_types.h"
#include "structs/globals_camera.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

void copy_qwords(void *, void *, s32);
extern struct CameraViews camera_views[];
s32 func_00381C88(void *, s32, s32, s32);
extern struct CameraTypeTable camera_type_table[];

/* localdecomp:start func_003831F0 */
extern struct CameraViews camera_views_003831F0[];
extern u8 *level_cameras;
extern u8 camera_pvar_buffers[];
extern void snapshot_camera(s32);
extern void front_camera_class_init(struct FrontCameraClassPrevious *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ u8 *unk_70;
} CameraSwitchViewPrevious54;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *settings;
} SwitchCameraLevelCameras;


/* Makes camera the active camera of its view. How it takes over depends on the outgoing camera's
   request and the new camera's blend setting: a cut, a timed blend, or starting from the old
   camera's orientation and position. A nonzero force_cut forces the cut. */
void camera_switch(struct CameraModeEligibleRecord *camera, s32 force_cut) {
    s32 view_index = camera->view_index;
    s32 view_slot = view_index;
    struct CameraSwitchView *view = (u8 *)camera_views_003831F0 + view_index * 0x460;
    struct FrontCameraClassPrevious *previous = view->previous_50;
    s32 transition = previous->transition;
    u8 *settings;
    s32 blend_mode;
    s32 pvar_offset;
    f32 blend_speed;
    if (force_cut != 0 || view->unk_458 > 0) transition = 4;
    settings = ((SwitchCameraLevelCameras *)((camera->unk_84 << 5) + (s32)level_cameras))->settings;
    blend_mode = 0;
    if (settings != 0) blend_mode = settings[0x1D];
    if (transition == 4) {
        view->unk_2A0 = 0;
        camera->unk_8E = 1;
    } else if (transition == 2 || blend_mode == 1 || blend_mode == 5) {
        if (blend_mode == 1) {
            blend_speed = camera->blend_speed;
            view->unk_2A3 = 0;
            if (0.0f < blend_speed) {
                ((struct CameraViews *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->unk_2C8 = blend_speed;
                ((struct CameraViews *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->unk_2B8 = blend_speed;
            } else {
                ((struct CameraViews *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->unk_2C8 = 0.018f;
                ((struct CameraViews *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->unk_2B8 = 0.018f;
            }
        } else if (blend_mode == 5) {
            blend_speed = camera->blend_speed;
            view->unk_2A3 = 2;
            if (0.0f < blend_speed) {
                ((struct CameraViews *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->unk_324 = blend_speed;
            } else {
                ((struct CameraViews *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->unk_324 = 0x28;
            }
        }
        if (view->unk_2A0 == 0) {
            view->unk_2A0 = 1;
        } else {
            view->unk_2A0 = 2;
        }
    } else if (previous->transition == 3 || previous->transition == 5 || blend_mode == 3 || blend_mode == 6) {
        camera->unk_30 = previous->unk_30;
        camera->camera = previous->camera;
        camera->unk_10 = previous->unk_10;
        camera->unk_20 = previous->unk_20;
        camera->unk_7D = 2;
        if (previous->transition == 5 || blend_mode == 6) {
            blend_speed = camera->blend_speed;
            view->unk_2A3 = 0;
            if (0.0f < blend_speed) {
                ((struct CameraViews *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->unk_2C8 = blend_speed;
                ((struct CameraViews *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->unk_2B8 = blend_speed;
            } else {
                ((struct CameraViews *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->unk_2C8 = 0.018f;
                ((struct CameraViews *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->unk_2B8 = 0.018f;
            }
        }
    } else {
        camera->unk_8E = 1;
    }
    pvar_offset = view_slot * 0x780;
    previous->transition = 0;
    previous->unk_7D = 0;
    previous->unk_8E = 0;
    view->previous_54 = previous;
    copy_qwords(camera_pvar_buffers + pvar_offset, camera_pvar_buffers - 0x280 + pvar_offset, 0x280);
    ((CameraSwitchViewPrevious54 *)view->previous_54)->unk_70 = camera_pvar_buffers + pvar_offset;
    view->previous_50 = camera;
    camera->unk_70 = camera_pvar_buffers - 0x280 + pvar_offset;
    /* From here on the variable refers to the new camera. */
    previous = camera;
    view->unk_454 = 0;
    front_camera_class_init(previous);
    snapshot_camera(view_index);
    view->unk_00 = previous->unk_30;
    {
        f32 *src = &previous->unk_30.x;
        f32 *dst = (f32 *)&previous->unk_40[36];
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
    }
}
/* localdecomp:end func_003831F0 */

/* localdecomp:start func_00383508 */
typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ s32 cuboid_index;
    /* 0x10 */ u8 unk_10[0x24 - 0x10];
    /* 0x24 */ s32 unk_24;
} CameraActivationVars;
extern u8 *level_cameras_00383508;
extern PointInCuboidView *D_001D9E50;
extern struct Hero hero;
extern struct CameraViews camera_views_00383508[];
extern u8 camera_view_hero_infos[];
extern s32 point_in_cuboid(void *, s32, s32);
/*
 * Decides whether a camera may take over a view from the current one, using its type's own check
 * and then its activation rule (priority, a trigger cuboid, or hero state). Returns 1 if it may.
 */
s32 camera_mode_eligible(s32 view_index, struct CameraModeEligibleRecord4 *camera, struct CameraModeEligibleRecord2 *current) {
    u8 *rule = camera->unk_74;
    s32 (*type_check)(u8 *, u8 *);
    s32 verdict;
    if (camera->unk_7C == 0) return 0;
    type_check = (s32 (*)(u8 *, u8 *))camera_type_table[camera->mode_row].type_check;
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
        if (current->ending != 0) return 1;
        if (rule[8] > current->priority) return 1;
        break;
    case 4: {
        CameraActivationVars *e = ((struct LevelCamerasMp *)(level_cameras_00383508 + camera->unk_84 * 32))->info;
        if (current != 0 && current->ending == 0 && !(rule[8] > current->priority)) break;
        { u8 *p = camera_view_hero_infos + view_index * 0x460; if (point_in_cuboid(p + 0x40, e->cuboid_index, 0) != 0) return 1; }
        break;
    }
    case 7: {
        s32 kind = camera->kind;
        CameraActivationVars *e;
        s32 a5, a7, k;
        if (kind != ((struct CameraViews *)(view_index * 0x460 + (s32)camera_views_00383508))->unk_150.unk_FC) break;

        if (current->ending == 0 && !(rule[8] > current->priority)) break;
        if (kind != 3) return 1;
        e = ((struct LevelCamerasMp *)(level_cameras_00383508 + (camera->unk_84 << 5)))->info;
        if (hero.state_type == 0x1A) {
            a5 = (s32)hero.zip_spline;
            a7 = hero.zipline_end_frames;
        } else {
            a5 = (s32)hero.rail_spline;
            a7 = hero.rail_off_frames;
        }
        k = e->unk_24;
        if (k < 0) return 1;
        if (a5 != D_001D9E50[k].unk_10) break;
        if (a7 == 0) return 1;
        break;
    }
    }
    return 0;
}
/* localdecomp:end func_00383508 */

/* localdecomp:start func_00383718 */
/* Calls the camera type's first per-frame handler, if it has one. */
void front_camera_class_pre_update(struct CameraModeEligibleRecord *camera) {
    void (*handler)(u8 *) = (void (*)(u8 *))camera_type_table[camera->camera_type_index].unk_10;
    if (handler != 0) {
        handler(camera);
    }
}
/* localdecomp:end func_00383718 */

/* localdecomp:start func_00383760 */
extern u8 D_00222A10_00383760[];
extern u8 D_001D9B10_00383760[8];
extern void front_camera_class_pre_update(struct CameraModeEligibleRecord *);
extern s32 camera_mode_eligible(s32, struct CameraModeEligibleRecord4 *, struct CameraModeEligibleRecord2 *);
extern void camera_switch(struct CameraModeEligibleRecord *, s32);
extern void camera_view_handle_sync(s32, void *);
extern void run_camera_callbacks(s32);
/* Runs one frame of camera view a0: pre-updates the current camera, switches to any of the 48
   camera slots that may take over, updates it, stores its position and runs the view's queued
   callbacks. Returns -1. */
s32 camera_select(s32 view_index) {
    s32 changed = 0;
    s32 i;
    struct CameraModeEligibleRecord *current = ((struct CameraViews *)(view_index * 0x460 + (s32)camera_views))->unk_50;
    u8 *candidate;
    u8 *slot_in_use;
    void (*handler)(u8 *);
    f32 *src;
    f32 *dst;
    front_camera_class_pre_update(current);
    candidate = (view_index * 0x2100 + D_00222A10_00383760);
    slot_in_use = (view_index * 0x30 + D_001D9B10_00383760);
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
    handler = (void (*)(u8 *))camera_type_table[current->camera_type_index].handler;
    camera_view_handle_sync(view_index, current);
    if (handler != 0) {
        handler(current);
    }
    src = (&current->unk_30);
    dst = (f32 *)&current->unk_40[36];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    run_camera_callbacks(view_index);
    return -1;
}
/* localdecomp:end func_00383760 */

/* localdecomp:start func_003838B0 */
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(s32 a, s32 b, f32 x);
/* Expresses the offset from b to a as angles: out[0] is the yaw from forward c around up n
   (signed using d4), out[1] the pitch above that heading, and out[2] the distance. */
void camera_blend_orbit_setup(f32 *out, vu0_v4 *target, vu0_v4 *origin, vu0_v4 *forward, vu0_v4 *side, vu0_v4 *up) {
    vu0_v4 offset, vertical, flat, unit, heading;
    f32 dot, length, angle, half_pi;
    {
        vu0_q x, y;
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*origin));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*target));
        __asm__("vsub.xyz %0, %0, %1" : "+j"(x) : "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(offset) : "j"(x));
    }
    dot = vec3_dot(&offset, up);
    vec_set_length((s32)&vertical, (s32)up, dot);
    {
        vu0_q x, y;
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(offset));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(vertical));
        __asm__("vsub.xyz %0, %0, %1" : "+j"(x) : "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(flat) : "j"(x));
    }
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
/* localdecomp:end func_003838B0 */
