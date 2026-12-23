#include "common.h"

/* localdecomp:start func_L19_003AB7D0 */
typedef struct { f32 x; f32 y; f32 z; f32 w; } V4_3A9BF8;
typedef struct {
    u8 p0[0x10]; V4_3A9BF8 pos; u8 b20; u8 p21[0x47]; void *w68; u8 p6C[0x29]; u8 b95; u8 p96[0x14]; s16 hAA;
} M_3A9BF8;
typedef struct {
    u8 p0[0x5E]; u8 b5E; u8 p5F[0x1D1]; M_3A9BF8 *target; s16 target_found; u8 p236[0x22]; f32 f258; f32 f25C; s32 shape_group;
    u8 p264[0x1C]; f32 home_x; f32 home_y; f32 ground_z;
} V_3A9BF8;
extern void func_L19_003AB928(M_3A9BF8 *);
extern void func_L01_00456BD0(M_3A9BF8 *, s32);
extern s32 func_L01_00452F78(M_3A9BF8 *, s32, s32, s32);
extern void func_L02_003516A8(M_3A9BF8 *);
extern f32 func_003C3D30(V4_3A9BF8 *, s32, f32, s32);
extern s32 func_L01_00456500(V4_3A9BF8 *, s32);
extern void func_L01_00456C98(M_3A9BF8 *, s32, f32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Common per-frame step of the enemy: initializes it in state 0, registers it on the enemy
   roster, takes hits, records its position and the ground below, and keeps or finds a target.
   Returns 1 when it was killed and should be removed. */
s32 func_L19_003AB7D0(M_3A9BF8 *moby) {
    V_3A9BF8 *pvars = moby->w68;
    s32 keep_target;
    if (moby->b20 == 0) {
        func_L19_003AB928(moby);
    }
    func_L01_00456BD0(moby, 1);
    func_L01_00452F78(moby, 0, 0, 0);
    if (pvars->b5E != 0) {
        func_L02_003516A8(moby);
        return 1;
    }
    func_L01_00456BD0(moby, 3);
    pvars->home_x = moby->pos.x;
    pvars->home_y = moby->pos.y;
    pvars->ground_z = func_003C3D30(&moby->pos, 0, 0.5f, 0);
    /* A current target is kept only while it stays inside the shape group given by the pvars. */
    if (pvars->target != 0) {
        keep_target = func_L01_00456500(&pvars->target->pos, pvars->shape_group);
    } else {
        if (moby->b95 != 1) {
            return 0;
        }
        func_L01_00456C98(moby, -1, &pvars->home_x, 0, 0, 1, 1, 0, 0, 0, pvars->f25C * 0.5f, pvars->f258, 1.0f);
        if (pvars->target != 0 && pvars->target->hAA == 2404) {
            goto clear;
        }
        keep_target = pvars->target_found;
    }
    if (keep_target == 0) {
clear:
        pvars->target = 0;
        pvars->target_found = 0;
    }
    return 0;
}
/* localdecomp:end func_L19_003AB7D0 */
