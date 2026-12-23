#include "common.h"

typedef struct { f32 x, y, z, w; } V_336A48 __attribute__((aligned(16)));

/* localdecomp:start func_L19_00336A48 */
__asm__(".extern D_L19_001DCDA0, 4");
__asm__(".extern D_L19_001DCD80, 8");
__asm__(".extern D_L19_001DCD78, 8");
__asm__(".extern D_L19_001DCD70, 8");
extern s32 D_L19_001DCDA0;
extern u8 D_L19_001DCD80[8];
extern u8 D_L19_001DCD78[8];
extern u8 D_L19_001DCD70[8];
extern f32 D_L19_001E1010;
extern f32 D_L19_001D7EC4;
extern u8 *func_L01_00447490(u8 *, s32, s32);
extern f32 func_0038CF00(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003A52A0(s32, s32, u8 *);
extern void func_L19_0044BFC8(u8 *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void func_L19_00336C58(u8 *);
extern void func_L01_00459C50(s32);
extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);

/* Update of a destructible moby: once unlocked and hit by a suitable damage, from an attacker
   that is far away, unknown or in clear sight, it bursts into pieces and particles, awards skill
   point 0x16, and after 400 ticks restores the global it changed and is deleted. */
void func_L19_00336A48(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    V_336A48 target_point;
    V_336A48 *target_ptr;
    V_336A48 attacker_point;
    s32 accept;
    s32 blocked;

    switch (moby[0x20]) {
    case 0:
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (*(s32 *)pvars == 0) {
            hit = func_L01_00447490(moby, 0x8010000, 0);
            if (hit != 0) {
                target_ptr = &target_point;
                target_point = *(V_336A48 *)(moby + 0x10);
                target_point.z = target_point.z + 0.5f;
                accept = 1;
                if (*(u8 **)(hit + 0x20) != 0) {
                    attacker_point = *(V_336A48 *)(*(u8 **)(hit + 0x20) + 0x10);
                    attacker_point.z = attacker_point.z + 0.5f;
                    if (func_0038CF00(&attacker_point, target_ptr) < 64.0f) {
                        blocked = func_003D3CB0(&attacker_point, target_ptr, 2, moby, 0);
                        accept = 0;
                        if (blocked == 0)
                            accept = 1;
                    }
                }
                if (accept != 0)
                    func_L01_004450F0(moby, 2, -1);
            }
        }
        moby[0xA8] = 0xFF;
        break;
    case 2:
        func_003A52A0(0, 0, moby);
        func_L19_0044BFC8(moby, D_L19_001DCD80, D_L19_001DCD78, D_L19_001DCD70, 0xFFF, -1, D_L19_001DCDA0, 0x10, 0xFFFF, 0xFF, 0);
        func_L19_00336C58(moby);
        *(s32 *)(pvars + 4) = 0x190;
        func_L01_00459C50(0x16);
        if (D_L19_001DCDA0 >= 0)
            *(u16 *)(moby + 0x7C) = (1 << D_L19_001DCDA0) | 0x8000;
        else
            *(u16 *)(moby + 0x34) |= 0x41;
        func_L01_004450F0(moby, 3, -1);
        break;
    case 3:
        if (func_0038CAD0(pvars + 4) != 0) {
            D_L19_001D7EC4 = D_L19_001E1010;
            func_003C2880(moby);
        }
        break;
    }
}
/* localdecomp:end func_L19_00336A48 */

/* localdecomp:start func_L19_00336C58 */
#include "vu0.h"
extern f32 D_L19_001D7EC4;
extern f32 D_L19_001E1010;
extern void func_L01_00443B88(f32 *, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L02_00428520(void *, f32 *, f32, f32, f32);
extern void func_L19_00465AD0(f32 *, f32 *, s32);

/* Saves D_L19_001D7EC4, sets it to 0.99, and spawns 200 particles at random points above and
   around the moby, each with a random upward velocity. */
void func_L19_00336C58(u8 *moby)
{
    f32 position[4];
    f32 velocity[4];
    s32 i;
    f32 f14;
    f32 y;
    f32 x;

    D_L19_001E1010 = D_L19_001D7EC4;
    D_L19_001D7EC4 = 0.99f;
    for (i = 0xC7; i >= 0; i--) {
        func_L01_00443B88(velocity, 0.020000001f, 0.28000003f);
        f14 = fabs_asm(velocity[2]);
        velocity[2] = f14 + 0.10000001f;
        x = func_003824E0(-5.0f, 5.0f);
        y = func_003824E0(-5.0f, 5.0f);
        f14 = func_003824E0(10.0f, 25.0f);
        func_L02_00428520(moby, position, x, y, f14);
        func_L19_00465AD0(position, velocity, 0x190);
    }
}
/* localdecomp:end func_L19_00336C58 */
