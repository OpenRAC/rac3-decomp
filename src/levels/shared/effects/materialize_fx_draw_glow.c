#include "common.h"

/* localdecomp:start func_L01_003E2DB8 */
#include "vu0.h"
typedef struct { f32 time, width, scale; s32 color; } Key_003E2DB8;
extern vu0_v4 D_L01_001E29C0;
extern Key_003E2DB8 D_L01_002BB640[];
extern f32 D_L01_001DF5D8;
__asm__(".extern D_L01_001DF5D8, 4");
extern f32 D_L01_001DF5DC;
__asm__(".extern D_L01_001DF5DC, 4");
extern f32 D_L01_001DF5E0;
__asm__(".extern D_L01_001DF5E0, 4");
extern f32 D_L01_001DF5E4;
__asm__(".extern D_L01_001DF5E4, 4");
extern f32 D_L01_001DF5E8;
__asm__(".extern D_L01_001DF5E8, 4");
extern s32 D_L01_001DF5EC;
__asm__(".extern D_L01_001DF5EC, 4");
extern f32 D_L01_001DF5F0;
__asm__(".extern D_L01_001DF5F0, 4");
typedef struct M_003E2DB8 {
    u8 p0[0x10];
    vu0_q pos;
    u8 state;
    u8 p21[0x68 - 0x21];
    u8 *vars;
    u8 p6C[0xB8 - 0x6C];
    struct M_003E2DB8 *parent;
    u8 pBC[0xE0 - 0xBC];
    vu0_q up;
} M_003E2DB8;
extern void func_0038CE90(vu0_v4 *, vu0_v4 *, vu0_v4 *);
extern void func_0038CF68(vu0_q *, vu0_q *, f32);
extern void func_0038CE20(vu0_v4 *, vu0_v4 *, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_00382538(void);
extern void func_L01_0040C3C0(vu0_v4 *, s32, f32, f32, s32, s32, s32, s32, s32);
/* Draw callback of the effect: draws a camera-facing glow around the target, sized from its
   measured height and radius. State 1 grows it with progress; state 2 follows the keyframe table
   D_L01_002BB640 of width, scale and color. */
void func_L01_003E2DB8(u8 *moby)
{
    M_003E2DB8 *effect = (M_003E2DB8 *)moby;
    vu0_v4 center_of_target, depth_axis, side_axis, up_axis, center;
    u8 *vars = effect->vars;
    M_003E2DB8 *target;
    f32 width, scale;
    s32 color, rim_color;
    s32 i;
    if (vars == 0) return;
    target = effect->parent;
    *(vu0_q *)&center_of_target = target->pos;
    center_of_target.z += *(f32 *)(vars + 0x10) * 0.5f;
    vec_sub_ba(&depth_axis, &center_of_target, &D_L01_001E29C0);
    *(vu0_q *)&up_axis = target->up;
    func_0038CE90(&side_axis, &depth_axis, &up_axis);
    func_0038CF68((vu0_q *)&depth_axis, (vu0_q *)&depth_axis, D_L01_001DF5D8);
    func_0038CF68((vu0_q *)&side_axis, (vu0_q *)&side_axis, (*(f32 *)(vars + 0x14) + D_L01_001DF5DC) * D_L01_001DF5E4);
    func_0038CF68((vu0_q *)&up_axis, (vu0_q *)&up_axis, (*(f32 *)(vars + 0x10) * 0.5f + D_L01_001DF5E0) * D_L01_001DF5E4);
    func_0038CF68((vu0_q *)&center, (vu0_q *)&depth_axis, D_L01_001DF5D8);
    vec_add_ab(&center, &center, &center_of_target);
    switch (effect->state) {
    case 1: {
        f32 t = *(f32 *)(vars + 8);
        width = t * D_L01_001DF5E8;
        scale = D_L01_001DF5F0 + t * (1.0f - D_L01_001DF5F0);
        color = func_0038DBD8(0x7F808080, D_L01_001DF5EC, t);
        break;
    }
    case 2: {
        f32 fraction;
        i = 1;
        while (D_L01_002BB640[i].time < *(f32 *)(vars + 8)) i++;
        if (D_L01_002BB640[i].time > 1.0f) return;
        fraction = (*(f32 *)(vars + 8) - D_L01_002BB640[i - 1].time) / (D_L01_002BB640[i].time - D_L01_002BB640[i - 1].time);
        width = D_L01_002BB640[i - 1].width + (D_L01_002BB640[i].width - D_L01_002BB640[i - 1].width) * fraction;
        scale = D_L01_002BB640[i - 1].scale + (D_L01_002BB640[i].scale - D_L01_002BB640[i - 1].scale) * fraction;
        color = func_0038DBD8(D_L01_002BB640[i - 1].color, D_L01_002BB640[i].color, fraction);
        break;
    }
    default:
        return;
    }
    func_0038CE20(&side_axis, &side_axis, scale);
    func_0038CE20(&up_axis, &up_axis, scale);
    rim_color = (color & 0xFF000000) | 0x808080;
    func_L01_0040C3C0(&depth_axis, 16, width, func_00382538(), rim_color, color, 0x80808080, 77, -1);
}
/* localdecomp:end func_L01_003E2DB8 */
