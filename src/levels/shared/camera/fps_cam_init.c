#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_00412E70 */
extern f32 fps_cam_probe_radius;
__asm__(".extern D_L01_001D6530, 4");
extern void mat3_from_euler_vu0(void *, void *);

/* Initializes the first-person camera: its turn speeds, accelerations, target-assist factors and
   pitch limits (radians), the yaw and pitch given, and its eye position. a2 is the moby its
   collision tests skip. */
void fps_cam_init(u8 *cam_state, vu0_q *eye, s32 exclude_moby, f32 yaw, f32 pitch) {
    vu0_v4 angles;

    *(f32 *)(cam_state + 0x48) = 0.12566371f;
    qzero(cam_state + 0xA0);
    *(f32 *)(cam_state + 0x4C) = 0.03141593f;
    *(f32 *)(cam_state + 0x50) = 0.008377581f;
    *(f32 *)(cam_state + 0x54) = 0.002792527f;
    *(f32 *)(cam_state + 0x5C) = 0.5f;
    *(f32 *)(cam_state + 0x68) = 0.041887905f;
    *(f32 *)(cam_state + 0x6C) = 0.0020943952f;
    *(f32 *)(cam_state + 0x70) = 0.6f;
    *(f32 *)(cam_state + 0x74) = 0.666f;
    *(f32 *)(cam_state + 0x78) = 0.85f;
    *(f32 *)(cam_state + 0x7C) = 0.2617994f;
    *(s32 *)(cam_state + 0xBC) = exclude_moby;
    *(f32 *)(cam_state + 0x120) = 30.0f;
    *(f32 *)(cam_state + 0xB4) = 1.553343f;
    *(f32 *)(cam_state + 0xB8) = -1.553343f;
    *(s32 *)(cam_state + 0x44) = 0;
    *(s32 *)(cam_state + 0x64) = 0;
    *(s16 *)(cam_state + 0x86) = 0;
    *(s32 *)(cam_state + 0x88) = 0;
    *(s16 *)(cam_state + 0x84) = 0;
    *(s32 *)(cam_state + 0x80) = 0;
    *(s32 *)(cam_state + 0x12C) = 0;
    *(s32 *)(cam_state + 0x138) = 0;
    *(s32 *)(cam_state + 0x8C) = 0;
    *(s32 *)(cam_state + 0xB0) = 0;
    *(vu0_q *)&angles = 0;
    *(f32 *)(cam_state + 0x40) = yaw;
    *(f32 *)(cam_state + 0x60) = pitch;
    angles.y = pitch;
    angles.z = yaw;
    mat3_from_euler_vu0(cam_state, &angles);
    *(vu0_q *)(cam_state + 0x30) = *eye;
    *(vu0_q *)(cam_state + 0x140) = *eye;
    *(f32 *)(cam_state + 0x134) = fps_cam_probe_radius;
}
/* localdecomp:end func_L01_00412E70 */
