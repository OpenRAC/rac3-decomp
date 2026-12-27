#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"

/*
 * NTSC-U version of `fps_cam_init`. Constants changed from PAL to NTSC-U: 0.125664 -> 0.10472;
 * 0.0314159 -> 0.0261799; 0.00837758 -> 0.00581776; 0.00279253 -> 0.00193925; 0.0418879 ->
 * 0.0349066; 0.0020944 -> 0.00145444.
 */
#include "vu0.h"

/* localdecomp:start func_L01_00410840 */
extern f32 D_L01_001D6530_00410840;
__asm__(".extern D_L01_001D6530_00410840, 4");
extern void mat3_from_euler_vu0_us(void *, void *);

/* Initializes the first-person camera: its turn speeds, accelerations, target-assist factors and
   pitch limits (radians), the yaw and pitch given, and its eye position. a2 is the moby its
   collision tests skip. */
void fps_cam_init_us(struct FpsCamCamState2 *o, vu0_q *v, s32 a2, f32 x, f32 y) {
    vu0_v4 t;

    o->unk_48 = 0.104719765f;
    qzero(&o->unk_A0);
    o->unk_4C = 0.0261799414f;
    o->unk_50 = 0.00581776444f;
    o->unk_54 = 0.00193925481f;
    o->unk_5C = 0.5f;
    o->unk_68 = 0.0349065885f;
    o->unk_6C = 0.00145444111f;
    o->unk_70 = 0.6f;
    o->unk_74 = 0.666f;
    o->unk_78 = 0.85f;
    o->unk_7C = 0.2617994f;
    o->exclude_moby = a2;
    o->unk_120 = 30.0f;
    o->unk_B4 = 1.553343f;
    o->unk_B8 = -1.553343f;
    o->unk_44 = 0;
    o->unk_64 = 0;
    o->unk_86 = 0;
    o->unk_88 = 0;
    o->unk_84 = 0;
    o->unk_80 = 0;
    o->unk_12C = 0;
    o->unk_138 = 0;
    o->unk_8C = 0;
    o->unk_B0 = 0;
    *(vu0_q *)&t = 0;
    o->yaw = x;
    o->pitch = y;
    t.y = y;
    t.z = x;
    mat3_from_euler_vu0_us(o, &t);
    *(vu0_q *)&o->unk_30 = *v;
    *(vu0_q *)&o->unk_140 = *v;
    o->unk_134 = D_L01_001D6530_00410840;
}
/* localdecomp:end func_L01_00410840 */
