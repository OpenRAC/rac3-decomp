#include "common.h"

/* localdecomp:start func_L14_0035D670 */
#include "vu0.h"
typedef struct {
    u8 pad[0x10];
    u8 *p10;
} S_0035D670;
__asm__(".extern D_L14_001DD6E0, 4");
__asm__(".extern D_L14_001DD6E8, 4");
__asm__(".extern D_L14_001DD6EC, 4");
__asm__(".extern D_L14_001DD6F0, 4");
__asm__(".extern D_L14_001DD6F4, 4");
__asm__(".extern D_L14_001DD6F8, 4");
__asm__(".extern D_L14_001DD6FC, 4");
__asm__(".extern D_L14_001DD700, 4");
__asm__(".extern D_L14_001DD704, 4");
__asm__(".extern D_L14_001DD708, 4");
__asm__(".extern D_L14_001DD70C, 4");
__asm__(".extern D_L14_001DD710, 4");
__asm__(".extern D_L14_001DD714, 4");
__asm__(".extern D_L14_001DD718, 4");
extern s32 D_L14_001DD6E0;
extern s32 D_L14_001DD6E8;
extern s32 D_L14_001DD6EC;
extern s32 D_L14_001DD6F0;
extern s32 D_L14_001DD6F4;
extern s32 D_L14_001DD6F8;
extern f32 D_L14_001DD6FC;
extern f32 D_L14_001DD700;
extern f32 D_L14_001DD704;
extern f32 D_L14_001DD708;
extern f32 D_L14_001DD70C;
extern f32 D_L14_001DD710;
extern f32 D_L14_001DD714;
extern f32 D_L14_001DD718;
extern S_0035D670 D_L14_0021F958;
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_00382580(void *, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L01_00470668(void *, void *, s32, f32);
/* Emits one frame of the jet venting from one of the moby's four sides: spinning sprites that
   fade as the vent timer (pvar +0x44) runs out, with an occasional glare. */
void func_L14_0035D670(u8 *moby, s32 side) {
    vu0_v4 nozzle;
    vu0_v4 velocity;
    vu0_v4 offset0 = { D_L14_001DD708, 0.0f, D_L14_001DD704 };
    vu0_v4 offset1 = { 0.0f, D_L14_001DD708, D_L14_001DD704 };
    vu0_v4 offset2 = { -D_L14_001DD708, 0.0f, D_L14_001DD704 };
    vu0_v4 offset3 = { 0.0f, -D_L14_001DD708, D_L14_001DD704 };
    vu0_v4 rise_point;
    vu0_v4 d;
    vu0_q qp1, qp2, qv, qw;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *particle;
    f32 scale;
    f32 x;
    s32 i;
    s32 spin;
    s32 frames_left;
    s32 alpha;
    s32 color;
    s32 life;
    switch (side) {
    case 0:
        nozzle = offset0;
        break;
    case 1:
        nozzle = offset1;
        break;
    case 2:
        nozzle = offset2;
        break;
    case 3:
        nozzle = offset3;
        break;
    }
    scale = *(f32 *)(moby + 0x2C) / D_L14_001DD70C;
    func_0038CE20(&nozzle, &nozzle, scale);
    func_0038D000(&nozzle, &nozzle, moby + 0xC0);
    __asm__("lqc2 %0, %1" : "=j"(qp1) : "m"(*(vu0_v4 *)(moby + 0x10)));
    __asm__("lqc2 %0, %1" : "=j"(qp2) : "m"(*(vu0_v4 *)(moby + 0x10)));
    __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(nozzle));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qv) : "j"(qv), "j"(qp1));
    __asm__("sqc2 %1, %0" : "=m"(nozzle) : "j"(qv));
    *(vu0_q *)&d = 0;
    d.z = D_L14_001DD704 * scale;
    rise_point = d;
    __asm__("lqc2 %0, %1" : "=j"(qw) : "m"(rise_point));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qw) : "j"(qw), "j"(qp2));
    __asm__("sqc2 %1, %0" : "=m"(rise_point) : "j"(qw));
    frames_left = *(s32 *)(pvars + 0x44);
    if (frames_left < 50) {
        alpha = (u8)(s32)((f32)frames_left * 127.0f / 50.0f);
    } else {
        alpha = 0x7F;
    }
    for (i = 0; i < D_L14_001DD6E0; i++) {
        vec_sub_ba(&d, &nozzle, &rise_point);
        x = D_L14_001DD710 * scale;
        func_00382580(&velocity, x * 0.5f, x);
        vec_add_ab(&velocity, &velocity, &d);
        func_0038CF68(&velocity, &velocity, func_003824E0(D_L14_001DD714 * 0.5f, D_L14_001DD714) * 0.020000001f);
        color = func_00382468(4) ? D_L14_001DD6F8 : D_L14_001DD6F0;
        life = (D_L14_001DD6E8 * 5 + 2) / 6;
        color |= alpha << 24;
        spin = func_00382498(-2, 2);
        particle = func_L01_00475C60(&nozzle, &velocity, life, spin, color, D_L14_001DD6F4, 0, D_L14_001DD6FC * 210000.0f, D_L14_001DD700 * 210000.0f,
                              func_003824E0(D_L14_001DD718 * 0.3f, D_L14_001DD718));
        if (particle != 0) {
            particle[2] = D_L14_0021F958.p10[0];
            particle[3] = func_00382468(2) ? 0x48 : 0x44;
        }
    }
    if (func_00382468(6) == 0) {
        func_L01_00470668(&nozzle, &velocity, (func_00382498(D_L14_001DD6EC - 5, D_L14_001DD6EC) * 5 + 2) / 6, func_003824E0(40.0f, 80.0f) * 0.00040000002f);
    }
}
/* localdecomp:end func_L14_0035D670 */
