#include "common.h"

/* localdecomp:start func_L20_003F43D0 */
#include "vu0.h"

extern s32 D_L20_001E9C00[];
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

typedef struct {
    u8 pad0[0xC];
    f32 f0C;
    vu0_v4 pts[8];
    u8 pad90[8];
    f32 f98;
} St_003F43D0;

/* Prepares the eruption patch: the first time the ground is found below, it stores the ground
   normal and height, then picks eight random points around the moby at that height, three within
   half the radius and five between half and full radius. */
void func_L20_003F43D0(u8 *moby)
{
    St_003F43D0 *pvars;
    vu0_v4 offset;
    s32 i;
    f32 half_radius;
    f32 ground_z;
    f32 distance;
    f32 angle;

    pvars = *(St_003F43D0 **)(moby + 0x68);
    ground_z = func_003C3D30(moby + 0x10, 0, 0, 3.0f);
    if (pvars->f0C == 0.0f && ground_z != 0.0f) {
        func_0038CF68(pvars, D_L20_001E9C00, 1.0f);
        pvars->f0C = ground_z;
    }
    half_radius = pvars->f98 * 0.5f;
    for (i = 0; i < 8; i++) {
        qzero(&offset);
        if (i < 3)
            distance = func_003824E0(0.0f, half_radius);
        else
            distance = func_003824E0(half_radius, pvars->f98);
        angle = func_00382538();
        offset.x = func_0038D098(angle) * distance;
        offset.y = func_0038D0B0(angle) * distance;
        vec_add_ba(&pvars->pts[i], &offset, moby + 0x10);
        pvars->pts[i].w = distance;
        pvars->pts[i].z = ground_z;
    }
}
/* localdecomp:end func_L20_003F43D0 */
