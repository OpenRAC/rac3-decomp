#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "vu0.h"

/* localdecomp:start func_L01_00412E70 */
extern f32 fps_cam_probe_radius;
__asm__(".extern D_L01_001D6530, 4");
extern void mat3_from_euler_vu0(void *, void *);

/* Initializes the first-person camera: its turn speeds, accelerations, target-assist factors and
   pitch limits (radians), the yaw and pitch given, and its eye position. a2 is the moby its
   collision tests skip. */
void fps_cam_init(struct FpsCamCamState2 *cam_state, vu0_q *eye, s32 exclude_moby, f32 yaw, f32 pitch) {
    vu0_v4 angles;

    cam_state->unk_48 = 0.12566371f;
    qzero(&cam_state->unk_A0);
    cam_state->unk_4C = 0.03141593f;
    cam_state->unk_50 = 0.008377581f;
    cam_state->unk_54 = 0.002792527f;
    cam_state->unk_5C = 0.5f;
    cam_state->unk_68 = 0.041887905f;
    cam_state->unk_6C = 0.0020943952f;
    cam_state->unk_70 = 0.6f;
    cam_state->unk_74 = 0.666f;
    cam_state->unk_78 = 0.85f;
    cam_state->unk_7C = 0.2617994f;
    cam_state->exclude_moby = exclude_moby;
    cam_state->unk_120 = 30.0f;
    cam_state->unk_B4 = 1.553343f;
    cam_state->unk_B8 = -1.553343f;
    cam_state->unk_44 = 0;
    cam_state->unk_64 = 0;
    cam_state->unk_86 = 0;
    cam_state->unk_88 = 0;
    cam_state->unk_84 = 0;
    cam_state->unk_80 = 0;
    cam_state->unk_12C = 0;
    cam_state->unk_138 = 0;
    cam_state->unk_8C = 0;
    cam_state->unk_B0 = 0;
    *(vu0_q *)&angles = 0;
    cam_state->yaw = yaw;
    cam_state->pitch = pitch;
    angles.y = pitch;
    angles.z = yaw;
    mat3_from_euler_vu0(cam_state, &angles);
    *(vu0_q *)&cam_state->unk_30 = *eye;
    *(vu0_q *)&cam_state->unk_140 = *eye;
    cam_state->unk_134 = fps_cam_probe_radius;
}
/* localdecomp:end func_L01_00412E70 */
