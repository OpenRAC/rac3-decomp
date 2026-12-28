#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/update_camera_offset_effect_state.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L03_003DA010 */
extern void camera_look_up_apply(s32 a0);
extern struct GameCameraPosition game_camera_position[];

/* Resets the player's camera look-up data and stores `camera_look_up_apply` as its callback. */
void camera_look_up_reset(s32 player) {
    struct GameCameraPosition *camera = &game_camera_position[player];
    struct GameCameraPositionUnk3F0 *look = &camera->look;
    look->target = 0;
    camera->look.unk_00 = 0;
    look->distance = 10000.0f;
    look->unk_0C = 0;
    look->unk_10 = ((void (*)(void))camera_look_up_apply);
}
/* localdecomp:end func_L03_003DA010 */

/* localdecomp:start func_L03_003DA058 */
typedef struct {
    u8 pad0[1020];
    f32 weight;
    u8 pad1[96];
} Ent1120;
extern void camera_set_look_height(f32 a, f32 b, s32 a0, s32 a1);
extern void func_L03_003DA0E0(void);
/* While the player's look-up weight is non-zero, raises the follow camera's look height by 0.35
   times the weight and queues `camera_look_up_decay` to decay it. */
void camera_look_up_apply(s32 player) {
    f32 weight;
    weight = (((Ent1120 *)&game_camera_position) + player)->weight;
    if (weight != 0.0f) {
        camera_set_look_height(weight * 0.35f + 0.0f, 0.005f, player, 1);
        player_callback_add(player, func_L03_003DA0E0);
    }
}
/* localdecomp:end func_L03_003DA058 */

/* localdecomp:start func_L03_003DA0E0 */
__asm__(".extern D_L03_001DF0B4, 4");
extern f32 camera_look_up_weight_step;

void camera_look_up_decay(s32 i) __asm__("func_L03_003DA0E0");
/*
 * Clears the camera's look-up target for the next frame. If no target was set, reduces the look-up
 * weight toward zero. Ps2EeAs only uses $gp for this if it knows it is small before the use.
 */
void camera_look_up_decay(s32 player) {
    struct GameCameraPosition *camera = &game_camera_position[player];
    struct GameCameraPositionUnk3F0 *look = &camera->look;
    look->distance = 10000.0f;
    if (look->target == 0) {
        *(f32 *)&look->unk_0C -= camera_look_up_weight_step;
        if (*(f32 *)&look->unk_0C < 0.0f) {
            *(f32 *)&look->unk_0C = 0.0f;
        }
    } else {
        look->target = 0;
    }
    look->unk_00 = 0;
}
/* localdecomp:end func_L03_003DA0E0 */

/* localdecomp:start func_L03_003DA148 */
extern struct GameCameraPosition game_camera_position_003DA148[];
#include "vu0.h"

__asm__(".extern D_L03_001DF0B4_003DA148, 4");
extern f32 camera_look_up_weight_step_003DA148;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 pad40[0x86 - 0x40];
    /* 0x86 */ s16 unk_86;
} M_3DA148;
typedef struct {
    /* 0x000 */ u8 pad0[0x104];
    /* 0x104 */ f32 unk_104;
} Q_3DA148;
extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);

/* Offers a moby as something for the player's camera to look up at. If it is within 22 units,
   above the camera point, nearer than this frame's other targets and inside both view cones, it
   is recorded and the look-up weight ramps up towards 1. */
void camera_look_up_offer(s32 player, s32 target) {
    struct GameCameraPosition *camera = &game_camera_position_003DA148[player];
    M_3DA148 *m = camera->unk_50;
    struct GameCameraPositionUnk3F0 *look;
    vu0_v4 to_target;
    f32 distance;
    f32 angle;

    if (m->unk_86 != 0) {
        return;
    }
    if (0.05f < fabs_asm((*(Q_3DA148 **)&camera->unk_284)->unk_104)) {
        return;
    }
    vec_sub_ab(&to_target, (void *)(target + 0x10), camera->unk_190);
    look = &camera->look;
    distance = vec_length(&to_target);
    if (distance < 22.0f && 0.0f < distance && distance < look->distance && 0.0f < to_target.z) {
        angle = 1.5707964f - fast_asin(vec3_dot(m, &to_target) / distance);
        if (angle < DEG_TO_RAD(64.0f)) {
            vec_sub_ba(&to_target, (void *)(target + 0x10), &m->unk_30);
            distance = vec_length(&to_target);
            if (distance == 0.0f) {
                distance = 0.0001f;
            }
            angle = 1.5707964f - fast_asin(vec3_dot(m, &to_target) / distance);
            if (angle < DEG_TO_RAD(36.0f)) {
                look->distance = distance;
                look->target = target;
                camera->look.unk_00 = (s32)m;
                *(f32 *)&look->unk_0C += camera_look_up_weight_step_003DA148;
                if (1.0f < *(f32 *)&look->unk_0C) {
                    *(f32 *)&look->unk_0C = 1.0f;
                }
            }
        }
    }
}
/* localdecomp:end func_L03_003DA148 */
