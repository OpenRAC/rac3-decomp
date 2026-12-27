#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"

/*
 * NTSC-U version of `camera_approach_distance` in src/levels/shared/camera/camera_aim2_spring.c.
 * Constants changed from PAL to NTSC-U: 100 -> 120.
 */
extern struct CameraTransform camera_transform_us[];
#include "vu0.h"
#include "structs/globals_camera.h"
extern f32 vec3_dot_us(f32 *, f32 *);

/* localdecomp:start func_L01_003E80A8 */
typedef struct {
    u8 pad0[0x60];
    u8 motion[0xF0];  /* 0x060: +0x80 the hero's move, +0xA4 his speed */
    u8 hero[0x310];   /* 0x150: the camera's copy of the hero */
} Camera;
extern f32 vec3_dot_us(f32 *, f32 *); /* the dot product */
extern void camera_set_distance(s32, s32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xA4];
    /* 0xA4 */ f32 unk_A4;
} CameraApproachDistanceMotion;

typedef struct {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ f32 distance;
} CameraApproachDistanceSprings;


/*
 * The hero moving against the camera's facing (dot < -0.3): distance target up to 6.0 by speed
 * (full at 0.07 u/frame), and a stiffer arm spring.
 */
void camera_approach_distance_us(struct CameraObj *update, f32 *gain, f32 *damping) {
    struct Follow *follow = update->follow;
    struct CameraApproachDistanceRecord *approach = (u8 *)follow + 0x260;
    CameraApproachDistanceSprings *springs = &follow->arm;
    s32 player = update->player;
    u8 *motion = ((Camera *)camera_transform_us)[player].motion;
    struct CameraApproachDistanceRatchet *hero = ((Camera *)camera_transform_us)[player].hero;
    f32 share;
    f32 far;
    f32 distance;

    if (approach->unk_06 == 0) {
        if ((approach->unk_04 != 0 && ((CameraApproachDistanceMotion *)motion)->unk_A4 == 0.0f &&
             vec3_dot_us((f32 *)(((u8 *)hero->unk_F0) + 0xC0), (f32 *)update) <= -0.3f) ||
            (fabs_asm(((CameraApproachDistanceMotion *)motion)->unk_A4) > 0.0001f &&
             vec3_dot_us((f32 *)(motion + 0x80), (f32 *)update) <= -0.3f)) {
            approach->unk_04 = 120;
            /* full at 0.07 u a frame */
            share = ((CameraApproachDistanceMotion *)motion)->unk_A4 * 14.2857f;
            if (share > 1.0f) {
                share = 1.0f;
            }
            far = 4.0f;
            if (hero->unk_12B != 1) {
                far = approach->far;
            }
            distance = springs->distance + (far - springs->distance) * share;
            if (distance > approach->distance) {
                approach->distance = distance;
            }
            camera_set_distance(update->player, 0, approach->distance, 0.003f);
            *gain = share * 0.02f + 0.02f;
            *damping = share * 0.100000009f + 0.2f;
            return;
        }
    }
    if (approach->unk_04 != 0) {
        approach->unk_04 = 0;
        approach->distance = springs->distance;
    }
    if (hero->unk_100 == 0x89) {
        *gain = 0.04f;
        *damping = 0.2f;
    } else {
        *gain = 0.02f;
        *damping = 0.2f;
    }
}
/* localdecomp:end func_L01_003E80A8 */
