#include "common.h"

/* localdecomp:start func_L40_00432178 */
#include "vu0.h"
typedef struct {
    vu0_v4 p0;
    vu0_v4 p10;
    vu0_v4 p20;
    vu0_v4 p30;
    s32 target_moby;
    u8 pad44[8];
    f32 progress;
} S_00432178;
extern s32 D_L40_00247A60;
__asm__(".extern D_L40_00247A60, 4");
extern s32 D_L40_00247A80;
__asm__(".extern D_L40_00247A80, 4");
extern s32 D_L40_00247A84;
__asm__(".extern D_L40_00247A84, 4");
extern s32 D_L40_00247A88;
__asm__(".extern D_L40_00247A88, 4");
extern s32 D_L40_00247A8C;
__asm__(".extern D_L40_00247A8C, 4");
extern s32 D_L40_00247A90;
__asm__(".extern D_L40_00247A90, 4");
extern s32 D_L40_00247A64[];
extern s32 D_L40_00247A68[];
extern s32 D_L40_00247A6C[];
extern s32 D_L40_00247A70[];
extern s32 D_L40_00247A74[];
extern s32 D_L40_00247A78[];
extern s32 D_L40_00247A7C[];
extern f32 func_0038D0B0(f32);
extern void func_0038CDF8(f32 *, f32 *, f32 *, f32);
extern f32 func_L39_005B4410(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_L39_005B44C8(void);
extern void func_003D9508(void *, s32, s32, s32, f32, f32, f32);
extern void func_003C2F58(s32, s32, void *);
extern void func_L01_0040A8C0(void *, void *, s32, s32, f32, f32, f32, s32, s32, s32, s32);

/* lightning_arc_draw: draw callback of an electric arc: eases between two control points (pVar +0x00..+0x30, weight sin(pi * +0x4C)), draws four flickering sprites (textures 0x31 and 0xB, random colours and spins) and a beam from the first point to the joint of the moby at pVar +0x40.
 * @param moby the arc moby */
void func_L40_00432178(u8 *moby) {
    S_00432178 *arc = *(S_00432178 **)(moby + 0x68);
    vu0_v4 start_point;
    vu0_v4 end_point;
    vu0_v4 arc_point;
    vu0_v4 joint_position;
    f32 sway;
    s32 colour;

    sway = func_0038D0B0(arc->progress * 3.1415927f);
    vec_add_ba(&start_point, &arc->p0, &arc->p10);
    func_0038CDF8((f32 *)&start_point, (f32 *)&arc->p0, (f32 *)&start_point, sway);
    vec_add_ba(&end_point, &arc->p20, &arc->p30);
    func_0038CDF8((f32 *)&end_point, (f32 *)&arc->p20, (f32 *)&end_point, sway);
    func_0038CDF8((f32 *)&arc_point, (f32 *)&start_point, (f32 *)&end_point, arc->progress);
    colour = func_0038DBD8(D_L40_00247A60, D_L40_00247A64[0], func_L39_005B4410(0.0f, 1.0f));
    func_003D9508(&arc_point, 0x31, colour, 1, 1.0f, 0.0f, func_L39_005B44C8());
    colour = func_0038DBD8(D_L40_00247A68[0], D_L40_00247A6C[0], func_L39_005B4410(0.0f, 1.0f));
    func_003D9508(&arc_point, 0x31, colour, 1, 0.6f, 0.0f, func_L39_005B44C8());
    colour = func_0038DBD8(D_L40_00247A70[0], D_L40_00247A74[0], func_L39_005B4410(0.0f, 1.0f));
    func_003D9508(&arc_point, 0xB, colour, 1, 1.4f, 0.0f, func_L39_005B44C8());
    colour = func_0038DBD8(D_L40_00247A78[0], D_L40_00247A7C[0], func_L39_005B4410(0.0f, 1.0f));
    func_003D9508(&arc_point, 0xB, colour, 1, 0.9f, 0.0f, func_L39_005B44C8());
    func_003C2F58(arc->target_moby, 0, &joint_position);
    func_L01_0040A8C0(&joint_position, &arc_point, D_L40_00247A90, 1, 0.05f, 0.5f, 0.0f,
                      D_L40_00247A80, D_L40_00247A84, D_L40_00247A88, D_L40_00247A8C);
}
/* localdecomp:end func_L40_00432178 */
