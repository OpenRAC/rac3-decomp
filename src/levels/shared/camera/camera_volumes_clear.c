#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_volumes_clear.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_camera.h"
#include "structs/pad.h"
#include "structs/camera_types.h"


LINKER_REMNANT("asm/levels", func_L01_003F29F8);

/* localdecomp:start func_L01_003F2A00 */
extern u8 camera_volume_slots[];
extern s32 camera_active_volume[2]; /* the active volume of each player */

/* Frees all 32 volume slots of a player and sets the active volume to -1. */
void camera_volumes_clear(s32 player) {
    s32 i;

    for (i = 0; i < 32; i++) {
        ((CameraVolumeAddView (*)[32])camera_volume_slots)[player][i].b29 = 0;
    }
    camera_active_volume[player] = -1;
}
/* localdecomp:end func_L01_003F2A00 */

/* localdecomp:start func_L01_003F2A50 */

/* Claims the first free camera volume slot of a player, resets it to defaults (every override
   unset, no time limit) with the given priority, and returns it, or null if all 32 are in use. */
CameraVolumeAddView *camera_volume_add(s32 player, s32 priority) {
    CameraVolumeAddView *volume = (CameraVolumeAddView *)(camera_volume_slots + (player << 11));
    s32 i;

    for (i = 0; i < 32; i++) {
        if (volume->b29 == 0) {
            volume->unk_00 = -1.0f;
            volume->unk_04 = -1.0f;
            volume->unk_08 = -1.0f;
            volume->f12 = -1.0f;
            volume->f16 = -1.0f;
            volume->f20 = -1.0f;
            volume->priority = priority;
            volume->w52 = 6;
            volume->h50 = 100;
            volume->b29 = 1;
            volume->w56 = -1;
            volume->b24 = 0;
            volume->b25 = 0;
            volume->h26 = 0;
            volume->b30 = 0;
            volume->b31 = 0;
            volume->w60 = 0;
            volume->h48 = 0;
            return volume;
        }
        volume++;
    }
    return 0;
}
/* localdecomp:end func_L01_003F2A50 */

LINKER_REMNANT("asm/levels", func_L01_003F2AF0);

/* localdecomp:start func_L01_003F2AF8 */
extern void camera_fov_set(void *, s32, s32, f32, f32, f32, f32);

/* Frees a camera volume slot and, if it had set a field of view, springs the field of view back
   to the default 1.11. */
void camera_volume_remove(void *player, struct CameraZoneVolume *volume) {
    volume->unk_1D = 0;
    if (volume->unk_10 >= 0.0f) {
        camera_fov_set(player, 0, 3, DEG_TO_RAD(63.6f), 0.005f, 0.2f, 0.0f);
    }
}
/* localdecomp:end func_L01_003F2AF8 */

/* localdecomp:start func_L01_003F2B58 */
typedef struct {
    f32 distance;       /* each float is -1 while unset */
    f32 height;
    f32 look_height;
    f32 tilt;
    f32 fov;
    f32 drag;
    u8 stiff_look;
    u8 stiff_look2;
    s16 stick_lock;     /* 1 both axes, 2 the yaw, 3 the pitch */
    u8 priority;
    u8 in_use;
    u8 steer;
    u8 steer_when_idle;
    f32 direction[4];
    s16 idle_count;
    s16 idle_frames;
    s32 steer_speed;    /* degrees a frame */
    s32 lifetime;       /* frames, -1 for ever */
    s32 no_mode4;
} CameraVolume;


extern s32 camera_active_volume[2];
extern struct Pad *hero_pad_l01;
extern void camera_set_distance(s32 player, s32 both, f32 distance, f32 gain);
extern void camera_no_push_back(s32 player);
extern void camera_set_height(s32 player, f32 height, f32 gain);
extern void camera_set_tilt(s32 player, f32 tilt);
extern void camera_set_look_height(s32 player, s32 flag, f32 look_height, f32 gain);
extern void camera_arm_drag_blend_set(s32 player, f32 drag);
extern void camera_lock_stick(s32 player, s32 axes);
extern void camera_block_look(s32 player);
extern void camera_set_arm_drag(s32 player, s32 a);
extern void camera_look_blend_on(s32 player);
extern void camera_look_springs_v(s32 player, f32 spring, f32 damping);
extern void camera_look_springs_h(s32 player, f32 spring, f32 damping);
extern void camera_steer_at(s32 player, f32 *direction, f32 speed, f32 a);
extern s32 timer_tick_short(s16 *count);

/*
 * Picks the player's active camera volume (the in-use slot with the highest priority, counting
 * down lifetimes) and applies its overrides.
 */
s32 camera_volumes_update(s32 player) {
    CameraVolume *v;
    s32 best_priority = -1;
    s32 best = -1;
    s32 i;
    s32 old;

    for (i = 0; i < 32; i++) {
        if (((CameraVolume *)(camera_volume_slots + (player << 11)))[i].in_use) {
            v = &((CameraVolume *)(camera_volume_slots + (player << 11)))[i];
            if (v->lifetime != 0 && --v->lifetime == 0) {
                camera_volume_remove((void *)player, v);
            } else if (best_priority < v->priority) {
                best_priority = v->priority;
                best = i;
            }
        }
    }
    if (best >= 0) {
        old = camera_active_volume[player];
        /* leaving a slot that set the field of view for one that doesn't: back to 1.11 */
        if (old >= 0 && best != old &&
            ((CameraVolume *)(camera_volume_slots + (player << 11)))[old].fov >= 0.0f &&
            ((CameraVolume *)(camera_volume_slots + (player << 11)))[best].fov < 0.0f) {
            camera_fov_set((void *)player, 0, 3, DEG_TO_RAD(63.6f), 0.005f, 0.2f, 0.0f);
        }
    }
    camera_active_volume[player] = best;
    if (best >= 0) {
        v = &((CameraVolume *)(camera_volume_slots + (player << 11)))[best];
        if (v->distance >= 0.0f) {
            camera_set_distance(player, 0, v->distance, 0.001f);
            /* outside 4.64-6 u the push-back is off */
            if (v->distance < 4.64f || v->distance > 6.0f) {
                camera_no_push_back(player);
            }
        }
        if (v->height >= 0.0f) {
            camera_set_height(player, v->height, 0.001f);
        }
        if (__builtin_fabsf(v->tilt + 1.0f) > 0.001f) { /* set: not -1 */
            camera_set_tilt(player, v->tilt);
        }
        if (v->look_height >= 0.0f) {
            camera_set_look_height(player, 0, v->look_height, 0.005f);
        }
        if (v->drag >= 0.0f) {
            camera_arm_drag_blend_set(player, v->drag);
        }
        if (v->stick_lock != 0) {
            if (v->stick_lock == 1) {
                camera_lock_stick(player, -1);
            } else if (v->stick_lock == 2) {
                camera_lock_stick(player, 1);
            } else if (v->stick_lock == 3) {
                camera_lock_stick(player, 2);
            }
        }
        if (v->no_mode4) {
            camera_block_look(player);
        }
        if (v->stiff_look) {
            camera_no_push_back(player);
            camera_set_arm_drag(player, 0);
            camera_look_blend_on(player);
            camera_look_springs_v(player, 0.01f, 0.2f);
            camera_look_springs_h(player, 0.03f, 0.2f);
        }
        if (v->stiff_look2) {
            camera_look_blend_on(player);
            camera_look_springs_h(player, 0.03f, 0.2f);
            camera_look_springs_v(player, 0.0075f, 0.2f);
        }
        if (v->fov >= 0.0f) {
            camera_fov_set((void *)player, 0, 3, v->fov, 0.005f, 0.2f, 0.0f);
        }
        if (v->steer > 0.0f) {
            camera_steer_at(player, v->direction, v->steer_speed * DEG_TO_RAD(1.0f) /* degrees to radians */, 0.0f);
        }
        if (v->steer_when_idle > 0.0f) {
            if (timer_tick_short(&v->idle_count)) {
                camera_steer_at(player, v->direction, v->steer_speed * DEG_TO_RAD(1.0f), 0.0f);
            }
            if (__builtin_fabsf(hero_pad_l01->rx) > 0.01f || __builtin_fabsf(hero_pad_l01->ry) > 0.01f) {
                /* the right stick moved: restart the rest count */
            v->idle_count = v->idle_frames;
            }
        }
    return best;
    }
    return -1;
}
/* localdecomp:end func_L01_003F2B58 */

/* localdecomp:start func_L01_003F3068 */
extern struct CameraTransform camera_transform[];
extern f32 camera_half_fov_tangent[];
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void view_projection_setup(void);
/* Resets a player's field of view to the default 1.11 radians and its spring settings, and
   updates the projection to match. */
void camera_fov_reset(s32 player) {
    struct CameraTransform *player_camera = &camera_transform[player];
    f32 sine;
    player_camera->unk_439 = 0;
    player_camera->fov = DEG_TO_RAD(63.6f);
    player_camera->unk_428 = DEG_TO_RAD(63.6f);
    sine = fast_sin(DEG_TO_RAD(31.8f));
    camera_half_fov_tangent[0] = sine / fast_cos(DEG_TO_RAD(31.8f));
    view_projection_setup();
    player_camera->unk_42C = 0.00499999989f;
    player_camera->unk_430 = 0.200000003f;
    player_camera->unk_420 = 0;
    player_camera->unk_434 = 0;
}
/* localdecomp:end func_L01_003F3068 */
