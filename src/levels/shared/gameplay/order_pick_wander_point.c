#include "common.h"
/* localdecomp:start func_L01_00335418 */
#include "vu0.h"
extern char *D_L01_001DFC4C;
extern s32 *D_L01_0021F6C0[];
extern void func_0038CE20(void *, void *, f32);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L01_00456500(void *, s32);
extern s32 func_00382498(s32, s32);
/* Picks a new wander point in data +0x4A0: a random spot 2 to 10 units from the average of the
   points of the area's first path (area orders +0x70), or that center if the spot is outside the
   area. Returns 1 without an area, else 0. */
s32 func_L01_00335418(u8 *controller, u8 *vars, u8 *actor, u8 *actor_data, s32 orders_moby, u8 *orders) {
    vu0_v4 center;
    s32 *path;
    s32 i;
    u8 *unused_v;
    f32 angle;
    f32 radius;
    if (*(s32 *)(orders + 0x70) == -1) {
        return 1;
    }
    {
        s32 off = *(s32 *)(orders + 0x70) * 0x30;
        path = D_L01_0021F6C0[**(s32 **)(D_L01_001DFC4C + off + 0x3C)];
    }
    qzero(&center);
    for (i = 0; i < *path; i++) {
        vec_add_ba(&center, &center, &((vu0_v4 *)path)[i + 1]);
    }
    func_0038CE20(&center, &center, 1.0f / (f32)*path);
    angle = func_00382538();
    radius = func_003824E0(2.0f, 10.0f);
    qzero(actor_data + 0x4A0);
    *(f32 *)(actor_data + 0x4A0) = func_0038D098(angle) * radius;
    *(f32 *)(actor_data + 0x4A4) = func_0038D0B0(angle) * radius;
    vec_add_ba(actor_data + 0x4A0, actor_data + 0x4A0, &center);
    if (func_L01_00456500(actor_data + 0x4A0, *(s32 *)(orders + 0x70)) == 0) {
        *(vu0_q *)(actor_data + 0x4A0) = *(vu0_q *)&center;
    }
    if (*(s32 *)(vars + 0x68) == 0) {
        *(s32 *)(vars + 0x68) = func_00382498(300, 0x212);
    }
    controller[0xBC] = 0;
    vars[0x5E] = 0;
    return 0;
}
/* localdecomp:end func_L01_00335418 */
