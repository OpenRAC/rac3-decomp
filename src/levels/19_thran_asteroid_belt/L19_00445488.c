#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_00445488 */
extern s32 D_L19_001DF600;
extern f32 D_L19_001DF5F8;
extern f32 D_L19_001E2080[];
extern vu0_v4 D_L19_001E8E60;
extern f32 D_L19_001D7B80;
__asm__(".extern D_L19_001D7B80, 4");
extern s32 D_L19_001D7B24;
__asm__(".extern D_L19_001D7B24, 4");
extern f32 func_L01_00451768(vu0_v4 *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D5630(void);
extern f32 func_003824E0(f32, f32);
extern void *func_L01_0046A938(vu0_v4 *, s32, s32, f32, f32);
extern f32 func_0038CED8(void *);
extern void func_L01_00463218(void *, s32, s32);
/* Lands one drop, probably of rain, near pos: casts a ray down from the height map (or from pos)
   and spawns a ripple if it hits material 0, 3 or 4, otherwise a small splash whose alpha grows
   with the distance from the camera. */
void func_L19_00445488(vu0_v4 *pos) {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 to_hit_copy;
    vu0_v4 to_hit;
    vu0_v4 *point = &start;
    f32 have_ray = 0.0f;
    s32 material;
    *(vu0_q *)&start = *(vu0_q *)pos;
    if (D_L19_001DF600 != 0) {
        start.z = func_L01_00451768(&start) + D_L19_001DF5F8;
        if (start.z < D_L19_001E2080[2] + 5.0f) {
            *(vu0_q *)&end = *(vu0_q *)&start;
            have_ray = 1.0f;
            end.z = end.z - (D_L19_001DF5F8 + D_L19_001DF5F8) - 2.0f;
        }
    } else if (0.0f < start.x && 0.0f < start.y && start.x < 1024.0f && start.y < 1024.0f) {
        *(vu0_q *)&end = *(vu0_q *)pos;
        end.z = D_L19_001E2080[2] - 20.0f;
        have_ray = 1.0f;
    }
    if (have_ray == 0.0f) return;
    if (func_003D3CB0(point, &end, 0x12, 0, 0) == 0) return;
    material = func_003D5630();
    if (material == 0 || material == 4 || material == 3) {
        *(vu0_q *)point = *(vu0_q *)&D_L19_001E8E60;
        point->z += D_L19_001D7B80;
        func_L01_0046A938(point, D_L19_001D7B24, -1, func_003824E0(0.4f, 0.6f), 5250.0f);
    } else {
        vec_sub_ab(&to_hit, &D_L19_001E8E60, D_L19_001E2080);
        *(vu0_q *)&to_hit_copy = *(vu0_q *)&to_hit;
        func_L01_00463218(&D_L19_001E8E60, (u8)(s32)(func_0038CED8(&to_hit_copy) / 60.0f * 191.0f + 64.0f), 0);
    }
}
/* localdecomp:end func_L19_00445488 */
