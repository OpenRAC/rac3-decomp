#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_003D6240 */
typedef struct { u8 pad[0x28]; f32 x28; } H_3D6240;
extern H_3D6240 D_L19_001E8E40;
extern f32 D_L19_001DF250;
extern void func_L01_00450F00(u8 *self, void *out);
extern void func_L01_003F8550(u8 *);
extern void func_0038D000(void *, void *, void *);
extern s32 func_L01_003FB640(void *, s32, f32, void *);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern u8 *func_L01_0046ADE0(void *, void *, f32);
extern s32 func_0038CB00(void *);
extern s32 func_00382468(s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C2880(void *);

/* Update of a piece broken off the platform. It runs the shared debris flight, splashes where it
   touches the surface, and after a delay (or at random late on) fades out and is removed. */
void func_L19_003D6240(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 scratch;
    vu0_v4 points[2];
    vu0_v4 velocity[2];
    f32 angle;
    f32 speed;
    u8 *particle;
    s32 i;
    u8 *parent;
    u32 alpha;

    func_L01_00450F00(moby, &scratch);
    func_L01_003F8550(moby);
    func_0038D000(&points[0], pvars + 0x20, moby + 0xC0);
    vec_add_ab(&points[0], &points[0], moby + 0x10);
    if (func_L01_003FB640(&points[0], 2, *(f32 *)(pvars + 0x2C), *(void **)(pvars + 0x54)) != 0) {
        for (i = 0; i < 2; i++) {
            angle = func_00382538();
            points[1].x = func_0038D098(angle) * (*(f32 *)(pvars + 0x2C) * 0.5f);
            points[1].y = func_0038D0B0(angle) * (*(f32 *)(pvars + 0x2C) * 0.5f);
            points[1].z = 0.0f;
            vec_add_ab(&points[1], &points[1], moby + 0x10);
            points[1].z = D_L19_001E8E40.x28;
            angle = angle + func_003824E0(-0.17453292f, 0.17453292f);
            speed = -*(f32 *)(pvars + 8) * func_003824E0(0.1f, 0.25f);
            velocity[0].x = func_0038D098(angle) * speed;
            velocity[0].y = func_0038D0B0(angle) * speed;
            velocity[0].z = 0.0f;
            velocity[0].z = -*(f32 *)(pvars + 8) * func_003824E0(0.150000006f, 0.300000012f);
            func_0038CE20(&velocity[0], &velocity[0], 0.5f);
            velocity[0].w = 0.5f;
            func_0038CE20(&velocity[1], &velocity[0], 0.5f);
            velocity[1].z = 0.0f;
            velocity[1].w = 0.25f;
            particle = func_L01_0046ADE0(points, velocity, 0.25f);
            if (particle != 0)
                *(s32 *)(particle + 4) = 0x50908080;
        }
    }
    switch (moby[0x20]) {
    case 0:
        parent = *(u8 **)(moby + 0xB8);
        if (parent != 0)
            moby[0x23] = parent[0x23];
        if (func_0038CB00(pvars + 0x34) != 0
            || (0.95f < D_L19_001DF250 && func_00382468(10) == 0)) {
            func_L01_004450F0(moby, 1, -1);
            *(u16 *)(moby + 0x34) |= 0x2800;
        }
        break;
    case 1:
        alpha = moby[0x23];
        if (alpha < 2)
            func_003C2880(moby);
        else
            moby[0x23] = alpha - 2;
        break;
    }
}
/* localdecomp:end func_L19_003D6240 */
