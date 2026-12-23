#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00412E70 */
extern f32 D_L01_001D6530;
__asm__(".extern D_L01_001D6530, 4");
extern void func_0038D308(void *, void *);

/* Initializes the first-person camera: its turn speeds, accelerations, target-assist factors and
   pitch limits (radians), the yaw and pitch given, and its eye position. a2 is the moby its
   collision tests skip. */
void func_L01_00412E70(u8 *fps_cam, vu0_q *eye, s32 exclude_moby, f32 yaw, f32 pitch) {
    vu0_v4 angles;

    *(f32 *)(fps_cam + 0x48) = 0.12566371f;
    qzero(fps_cam + 0xA0);
    *(f32 *)(fps_cam + 0x4C) = 0.03141593f;
    *(f32 *)(fps_cam + 0x50) = 0.008377581f;
    *(f32 *)(fps_cam + 0x54) = 0.002792527f;
    *(f32 *)(fps_cam + 0x5C) = 0.5f;
    *(f32 *)(fps_cam + 0x68) = 0.041887905f;
    *(f32 *)(fps_cam + 0x6C) = 0.0020943952f;
    *(f32 *)(fps_cam + 0x70) = 0.6f;
    *(f32 *)(fps_cam + 0x74) = 0.666f;
    *(f32 *)(fps_cam + 0x78) = 0.85f;
    *(f32 *)(fps_cam + 0x7C) = 0.2617994f;
    *(s32 *)(fps_cam + 0xBC) = exclude_moby;
    *(f32 *)(fps_cam + 0x120) = 30.0f;
    *(f32 *)(fps_cam + 0xB4) = 1.553343f;
    *(f32 *)(fps_cam + 0xB8) = -1.553343f;
    *(s32 *)(fps_cam + 0x44) = 0;
    *(s32 *)(fps_cam + 0x64) = 0;
    *(s16 *)(fps_cam + 0x86) = 0;
    *(s32 *)(fps_cam + 0x88) = 0;
    *(s16 *)(fps_cam + 0x84) = 0;
    *(s32 *)(fps_cam + 0x80) = 0;
    *(s32 *)(fps_cam + 0x12C) = 0;
    *(s32 *)(fps_cam + 0x138) = 0;
    *(s32 *)(fps_cam + 0x8C) = 0;
    *(s32 *)(fps_cam + 0xB0) = 0;
    *(vu0_q *)&angles = 0;
    *(f32 *)(fps_cam + 0x40) = yaw;
    *(f32 *)(fps_cam + 0x60) = pitch;
    angles.y = pitch;
    angles.z = yaw;
    func_0038D308(fps_cam, &angles);
    *(vu0_q *)(fps_cam + 0x30) = *eye;
    *(vu0_q *)(fps_cam + 0x140) = *eye;
    *(f32 *)(fps_cam + 0x134) = D_L01_001D6530;
}
/* localdecomp:end func_L01_00412E70 */
