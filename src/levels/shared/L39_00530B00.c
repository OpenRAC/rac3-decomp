#include "common.h"

/* localdecomp:start func_L39_00530B00 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00530B00;
typedef struct {
    u8 pad0[0x270];
    V_00530B00 f270;
    u8 pad280[0x2D8 - 0x280];
    u8 *f2D8;
    u8 pad2DC[0x2E8 - 0x2DC];
    s32 f2E8;
    u8 pad2EC[0x310 - 0x2EC];
    f32 f310;
} G_00530B00;
typedef struct {
    u8 pad0[0x2B0];
    u8 f2B0[0x100];
    u8 f3B0[0x6D0 - 0x3B0];
    G_00530B00 *f6D0;
    u8 pad6D4[0x6F0 - 0x6D4];
    f32 f6F0;
    f32 f6F4;
    u8 pad6F8[0x74C - 0x6F8];
    f32 f74C;
    f32 f750;
} P_00530B00;
typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x68 - 0x1C];
    P_00530B00 *f68;
    u8 pad6C[0xBC - 0x6C];
    u8 state;
    u8 padBD[3];
    V_00530B00 fC0;
    V_00530B00 fD0;
    V_00530B00 fE0;
    f32 fF0;
    f32 fF4;
} M_00530B00;
__asm__(".extern D_L39_0024AC1C, 4");
extern f32 D_L39_0024AC1C;
__asm__(".extern D_L39_0024AC20, 4");
extern f32 D_L39_0024AC20;
__asm__(".extern D_L39_0024AC24, 4");
extern f32 D_L39_0024AC24;
__asm__(".extern D_L39_0024AC2C, 4");
extern f32 D_L39_0024AC2C;
__asm__(".extern D_L39_0024AC30, 4");
extern f32 D_L39_0024AC30;
__asm__(".extern D_L39_0024AB10, 8");
extern u8 D_L39_0024AB10[] __attribute__((section(".sdata")));
extern s32 func_L39_005F33E0(s32, s32, void *);
extern f32 func_L39_005B4410(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_L09_003C7DF8(void *, void *, s32, s32, s32);
extern s32 func_0038CAD0(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_00448728(s32, f32, s32, f32, f32, f32, s32);
extern void func_003C3FC0(void *, void *);
extern void func_L09_003CA6A8(void *, s32);
extern void func_L09_003CA7E8(void *, s32);
extern void func_L39_0066AA50(int a, u8 *b, int c, void *d);
/* Per-frame visuals of the vehicle: while it is wrecked in state 11 it sinks, spins and
   splashes; it turns the two rear parts by the speed and the passenger's steering, poses the
   four hover pods and emits damage smoke. */
void func_L39_00530B00(M_00530B00 *moby) {
    V_00530B00 vec;
    V_00530B00 tmp_vec;
    P_00530B00 *pvars = moby->f68;
    G_00530B00 *vehicle = pvars->f6D0;

    if (moby->state == 11) {
        if (vehicle->f2E8 >= 0x94) {
            if (vehicle->f2E8 == 0x96) {
                func_L39_005F33E0(10, 0, moby);
            }
            func_0038CE20(&vec, &moby->fC0, func_L39_005B4410(-1.5f, 1.5f));
            func_0038CE20(&tmp_vec, &moby->fD0, func_L39_005B4410(-1.5f, 1.5f));
            vec_add_ba(&vec, &vec, &tmp_vec);
            func_0038CE20(&tmp_vec, &moby->fE0, func_L39_005B4410(-1.0f, 0.0f));
            vec_add_ab(&vec, &vec, &tmp_vec);
            func_L09_003C7DF8(moby, &vec, 5, func_L39_005B43C8(0x14, 0x23), 2);
        }
        moby->fF0 += 0.003f;
        moby->fF4 += 0.003f;
        moby->f18 -= 0.01f;
        vehicle->f310 = 0.0f;
        qzero(&vehicle->f270);
        func_0038CAD0(&vehicle->f2E8);
    }
    pvars->f6F4 = vehicle->f310 * D_L39_0024AC1C;
    pvars->f6F0 = func_0038DAB8(pvars->f6F0, pvars->f6F4);
    if (vehicle->f2D8 != 0) {
        func_L01_00448728((s32)&pvars->f74C, *(f32 *)(vehicle->f2D8 + 0x110) * D_L39_0024AC24, (s32)&pvars->f750,
                          D_L39_0024AC2C * 0.017453292f * 0.00040000002f, D_L39_0024AC30 * 0.017453292f * 0.00040000002f, 0.0f, 0);
        if (D_L39_0024AC20 < pvars->f74C) {
            pvars->f74C = D_L39_0024AC20;
        }
        if (pvars->f74C < -D_L39_0024AC20) {
            pvars->f74C = -D_L39_0024AC20;
        }
    }
    qzero(&vec);
    vec.x = pvars->f6F0;
    vec.y = pvars->f74C;
    func_003C3FC0(pvars->f2B0, &vec);
    qzero(&vec);
    vec.x = pvars->f6F0;
    vec.y = -pvars->f74C;
    func_003C3FC0(pvars->f3B0, &vec);
    func_L09_003CA6A8(pvars, 0);
    func_L09_003CA6A8(pvars, 1);
    func_L09_003CA7E8(pvars, 2);
    func_L09_003CA7E8(pvars, 3);
    func_L39_0066AA50((int)vehicle, (u8 *)moby, 5, D_L39_0024AB10);
}
/* localdecomp:end func_L39_00530B00 */
