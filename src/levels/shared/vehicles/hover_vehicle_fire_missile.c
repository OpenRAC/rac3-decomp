#include "common.h"

/* localdecomp:start func_L39_00545740 */
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

__asm__(".extern D_L39_0024AED8, 4");
extern f32 D_L39_0024AED8;
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038D5B0(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern u8 *func_L39_00528D28(s32 a0, void *a1, void *a2, s32 a3, s32 a4, f32 f0, f32 f1, f32 f2, f32 f3);
extern s32 func_L39_0066E010(void *, s32, void *, s32, void *);

/* Fires one of the driver's two alternating shots from a vehicle, aimed along its heading and
   velocity; does nothing without a driver. A local shot (shooter_id -1) also sends the network
   event and starts the cooldown. */
void func_L39_00545740(u8 *moby, u8 *target, u32 shooter_id) {
    vu0_v4 muzzle;
    vu0_v4 aim = {0.0f, 0.0f, 0.0f, 0.0f};
    vu0_v4 off;
    f32 m[16] __attribute__((aligned(16)));
    vu0_v4 o;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *shot;
    u8 *g;
    s32 *p;
    u8 *rot;
    f32 yaw;
    f32 pitch;

    if (*(s32 *)(*(u8 **)(pvars + 0x384) + 0x2D8) == 0) {
        return;
    }
    vec_sub_ba(&aim, target, moby + 0x10);
    rot = moby + 0xC0;
    yaw = func_0038D160(aim.x, aim.y);
    pitch = -func_0038D160(func_0038CED8(&aim), aim.z);
    *(u128_t *)&aim = *(u128_t *)(moby + 0xC0);
    func_0038CE20(&off, pvars + 0x290, 3.0f);
    vec_add_ab(&aim, &aim, &off);
    yaw = func_0038D160(aim.x, aim.y);
    pitch = -func_0038D160(func_0038CED8(&aim), aim.z);
    func_003C2F58(moby, pvars[0x380], &muzzle);
    func_0038D5B0(m, rot);
    func_0038D028(&o, pvars + 0x290, m);
    shot = func_L39_00528D28((s32)moby, &muzzle, target, shooter_id, 0, yaw, pitch, o.x, D_L39_0024AED8);
    if (shot == 0) {
        return;
    }
    *(s32 *)(shot + 0x90) = **(s32 **)(*(u8 **)(pvars + 0x384) + 0x2D8);
    if (shooter_id == 0xFFFFFFFF) {
        g = *(u8 **)(pvars + 0x384);
        p = *(s32 **)(g + 0x2D8);
        if (p == 0) {
            p = *(s32 **)(g + 0x2DC);
        }
        if (p != 0) {
            *(s32 *)(*(u8 **)(shot + 0x68) + 0x60) = func_L39_0066E010(p, 8, shot, 0, target);
        }
        *(s16 *)(pvars + 0x37E) = 0xC;
    }
    pvars[0x380] ^= 1;
}
/* localdecomp:end func_L39_00545740 */

/* localdecomp:start func_L39_00545918 */
#include "vu0.h"

extern void func_0038CE20(void *, void *, f32);
extern u8 *D_001D5A54_sda;
extern u8 *D_001D5F30_sda;
extern unsigned int D_L39_0024AEB8_00545918;
extern u8 D_L39_0024DE80_00545918[];
extern void func_L01_003F6F20_00545918(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern int func_L01_003F1F20_00545918(unsigned int, int);
extern s32 func_0038CB00(s16 *);
extern void func_L39_00545740_00545918(u8 *a0, u8 *a1, u32 a2);

/* Driver's weapon update of a vehicle: draws the crosshair far along the camera's view, fires
   while the button is held if there is ammunition (8 shots), and reloads one shot every 21
   frames. */
void func_L39_00545918(u8 *moby) {
    vu0_v4 aim_point;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *pad = D_001D5A54_sda;
    u8 *camera = D_L39_0024DE80_00545918;
    s32 local_index = 0;
    u8 *p;

    if (*(u8 **)(pvars + 0x384) != 0 && (p = *(u8 **)(*(u8 **)(pvars + 0x384) + 0x2D8)) != 0) {
        pad = *(u8 **)(p + 0x2534);
        camera = *(u8 **)(p + 0x2530);
        local_index = p[0x24C9];
    }
    *(s32 *)(moby + 0x98) = 0;
    func_0038CE20(&aim_point, camera + 0x380, 250.0f);
    vec_add_ab(&aim_point, &aim_point, moby + 0x10);
    func_L01_003F6F20_00545918(local_index, moby, 0xFF0FFF0F, &aim_point, 0x23, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    if (*(s32 *)(pvars + 0x3D4) > 0) {
        if (++*(s32 *)(pvars + 0x3E4) > 10) {
            *(s32 *)(pvars + 0x3E4) = 10;
        }
    } else {
        *(s32 *)(pvars + 0x3E4) = 0;
    }
    if ((*(s32 *)(pad + 0x1A0) & 0x28) && *(u8 **)(pvars + 0x384) != 0
        && *(u8 **)(*(u8 **)(pvars + 0x384) + 0x2D8) != 0 && *(s16 *)(*(u8 **)(*(u8 **)(pvars + 0x384) + 0x2D8) + 0x320) == 0
        && *(s16 *)(pvars + 0x37E) == 0 && *(s32 *)(pvars + 0x3D4) > 0 && *(s32 *)(pvars + 0x3E4) >= 3) {
        if (*(s8 *)(D_001D5F30_sda + 0x19B) == 0) {
            *(s32 *)(pvars + 0x3D4) -= 1;
        }
        *(s32 *)(pvars + 0x3D8) = 0x15;
        if (*(u8 **)(pvars + 0x384) != 0 && (p = *(u8 **)(*(u8 **)(pvars + 0x384) + 0x2D8)) != 0 && p[0x1A14] != 0) {
            func_L01_003F1F20_00545918(D_L39_0024AEB8_00545918, *(s32 *)(p + 0x2534));
        }
        func_L39_00545740_00545918(moby, (u8 *)&aim_point, 0xFFFFFFFF);
    }
    func_0038CB00((s16 *)(pvars + 0x37E));
    if (--*(s32 *)(pvars + 0x3D8) <= 0 && *(s32 *)(pvars + 0x3D4) < 8) {
        *(s32 *)(pvars + 0x3D8) = 0x15;
        *(s32 *)(pvars + 0x3D4) += 1;
    }
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
}
/* localdecomp:end func_L39_00545918 */
