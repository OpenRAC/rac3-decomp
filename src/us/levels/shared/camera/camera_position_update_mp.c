#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "vu0.h"

/* localdecomp:start func_L39_0056DEC8 */
typedef struct {
    u8 motion[0xF0];  /* +0x80: movement; +0xA4: speed. */
    u8 hero[0x370];   /* 0xF0: the camera's copy of the hero. */
} MpCameraBodyEntry;
extern MpCameraBodyEntry D_L39_0024DFE0[];
extern f32 vec3_dot_us(f32 *, f32 *); /* the dot product */
extern void camera_set_distance(s32, s32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xA4];
    /* 0xA4 */ f32 unk_A4;
} CameraPositionUpdateMpMotion;

typedef struct {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ f32 distance;
} CameraPositionUpdateMpSprings;



/* camera_approach_distance: the hero moving against the camera's facing (dot < -0.3):
   distance target up to 6.0 by speed (full at 0.07 u/frame), and a stiffer arm spring. */
void camera_position_spring_rates_mp_us(struct CameraPositionSpringRecord *update, f32 *gain, f32 *damping) {
    struct CameraPositionCam *follow = update->cam;
    struct CameraPositionSpringApproach *approach = (u8 *)follow + 0x260;
    CameraPositionUpdateMpSprings *springs = &follow->springs;
    s32 player = update->player;
    u8 *motion = D_L39_0024DFE0[player].motion;
    struct CameraPositionSpringRatesHero *hero = D_L39_0024DFE0[player].hero;
    f32 share;
    f32 far;
    f32 distance;

    if (approach->unk_06 == 0) {
        if ((approach->unk_04 != 0 && ((CameraPositionUpdateMpMotion *)motion)->unk_A4 == 0.0f &&
             vec3_dot_us((f32 *)(((u8 *)hero->unk_F0) + 0xC0), (f32 *)update) <= -0.3f) ||
            (fabs_asm(((CameraPositionUpdateMpMotion *)motion)->unk_A4) > 0.0001f &&
             vec3_dot_us((f32 *)(motion + 0x80), (f32 *)update) <= -0.3f)) {
            approach->unk_04 = 120;
            /* full at 0.07 u a frame */
            share = ((CameraPositionUpdateMpMotion *)motion)->unk_A4 * 14.2857f;
            if (share > 1.0f) {
                share = 1.0f;
            }
            far = approach->far;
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
    if (hero->unk_100 == 0x86) {
        *gain = 0.04f;
        *damping = 0.2f;
    } else {
        *gain = 0.02f;
        *damping = 0.2f;
    }
}
/* localdecomp:end func_L39_0056DEC8 */
