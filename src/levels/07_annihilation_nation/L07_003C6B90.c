#include "common.h"

/* localdecomp:start func_L07_003C6B90 */
#include "vu0.h"
typedef struct { u8 p0[0x10]; vu0_v4 pos; u8 p20[0x48]; u8 *vars; u8 p6C[0x8C]; f32 angle; } Moby_003C6B90;
extern vu0_v4 D_L07_001E8C40;
/* Checks for a drop one unit ahead of the moby. Returns 0 if the ground there is fine, 1 if
   there is a flat enough landing 9 units ahead (its height is stored in the private data), or 2
   if there is not. */
s32 func_L07_003C6B90(Moby_003C6B90 *moby)
{
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_003C3D30(void *, s32, s32, f32);
    extern f32 func_0038CED8(void *);
    extern f32 func_0038D160(f32, f32);
    vu0_v4 probe, offset, ground_normal;
    u8 *vars = moby->vars;
    f32 height, lowest_allowed, slope;
    probe = moby->pos;
    offset.x = func_0038D098(moby->angle);
    offset.y = func_0038D0B0(moby->angle);
    offset.z = 0.0f;
    vec_add_ab(&probe, &probe, &offset);
    height = func_003C3D30(&probe, 0x22, 0, 0.5f);
    if (height < moby->pos.z && fabs_asm(height - moby->pos.z) > *(f32 *)(vars + 0x3C)) {
        offset.x = func_0038D098(moby->angle) * 9.0f;
        offset.y = func_0038D0B0(moby->angle) * 9.0f;
        offset.z = 0.0f;
        vec_add_ba(&probe, &moby->pos, &offset);
        *(vu0_v4 *)(vars + 0x160) = probe;
        height = func_003C3D30(&probe, 0x22, 0, 6.0f);
        ground_normal = D_L07_001E8C40;
        lowest_allowed = moby->pos.z - 2.0f;
        slope = func_0038CED8(&ground_normal);
        slope = func_0038D160(ground_normal.z, slope);
        if (lowest_allowed < height && slope < 0.1745329201221466f) {
            *(f32 *)(vars + 0x1CC) = height;
            return 1;
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L07_003C6B90 */
