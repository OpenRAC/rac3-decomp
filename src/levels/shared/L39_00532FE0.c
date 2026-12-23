#include "common.h"

/* localdecomp:start func_L39_00532FE0 */
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

__asm__(".extern D_L39_0024ACF0, 4");
extern f32 D_L39_0024ACF0;
__asm__(".extern D_L39_0024ACF4, 4");
extern f32 D_L39_0024ACF4;
__asm__(".extern D_L39_0024ACF8, 4");
extern f32 D_L39_0024ACF8;
__asm__(".extern D_L39_0024ACFC, 4");
extern f32 D_L39_0024ACFC;
__asm__(".extern D_L39_0024AD00, 4");
extern f32 D_L39_0024AD00;
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D750(void *, s32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_0038CAD0(void *);
extern void func_003C2EC0(void *, s32, void *);
extern s32 func_L39_005FED60(f32, void *, void *, void *, void *, void *, void *, s32, s32, s32, s32);
extern u8 *func_L39_0054D4B0(s32, void *, void *, s32, s32, s32);
extern s32 func_L39_0066E010(void *, s32, void *, s32, void *);

/* Aims and fires the type 3 vehicle's gun: the pad stick turns yaw and pitch within their
   limits, the gun picks an auto-aim target from joint 2, and a fire button shoots and sends the
   shot event with a 50-frame cooldown. */
void func_L39_00532FE0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *driver = *(u8 **)(*(u8 **)(pvars + 0x160) + 0x2D8);
    u128_t muzzle_mtx[4];
    u128_t muzzle_pos[1];
    u128_t aim_dir;
    f32 stick;
    f32 angle;
    f32 limit;
    u8 *target_marker;

    stick = *(f32 *)(*(u8 **)(driver + 0x2534) + 0x100);
    stick = stick * fabs_asm(stick);
    angle = func_0038DAB8(*(f32 *)(pvars + 0x150), stick * D_L39_0024ACF0);
    limit = D_L39_0024ACF4;
    *(f32 *)(pvars + 0x150) = angle;
    if (angle > limit) {
        *(f32 *)(pvars + 0x150) = limit;
    }
    if (*(f32 *)(pvars + 0x150) < -D_L39_0024ACF4) {
        *(f32 *)(pvars + 0x150) = -D_L39_0024ACF4;
    }
    func_0038D750(pvars + 0x80, 2, *(f32 *)(pvars + 0x150));

    stick = *(f32 *)(*(u8 **)(driver + 0x2534) + 0x104);
    if (fabs_asm(stick) < 0.07f) {
        stick = 0.0f;
    } else {
        stick = (stick - 0.07f) / 0.93f;
    }
    stick = stick * fabs_asm(stick);
    angle = func_0038DAB8(*(f32 *)(pvars + 0x154), stick * D_L39_0024AD00);
    limit = D_L39_0024ACF8;
    *(f32 *)(pvars + 0x154) = angle;
    if (angle > limit) {
        *(f32 *)(pvars + 0x154) = limit;
    }
    if (*(f32 *)(pvars + 0x154) < D_L39_0024ACFC) {
        *(f32 *)(pvars + 0x154) = D_L39_0024ACFC;
    }
    target_marker = pvars + 0x120;
    func_0038D750(pvars + 0xC0, 1, *(f32 *)(pvars + 0x154));

    func_003C2EC0(moby, 2, muzzle_mtx);
    muzzle_pos[0] = muzzle_mtx[3];
    func_0038CE20(&aim_dir, muzzle_mtx, 0.94000006f);
    *(s32 *)(pvars + 0x164) = func_L39_005FED60(0.008f, driver, muzzle_pos, &aim_dir, target_marker, pvars + 0x130, moby, 0, 0, 0, 0);
    func_0038CAD0(pvars + 0x168);
    if (*(s32 *)(pvars + 0x168) <= 0) {
        if ((*(s32 *)(*(u8 **)(driver + 0x2534) + 0x1A4) & 0x28) != 0) {
            func_L39_0066E010(driver, 5, func_L39_0054D4B0((s32)moby, muzzle_pos, &aim_dir, 0, (s32)moby, (s32)driver), 0, target_marker);
            *(s32 *)(pvars + 0x168) = 0x32;
        }
    }
}
/* localdecomp:end func_L39_00532FE0 */
