#include "common.h"

/* localdecomp:start func_L24_0034EBF8 */
void func_L01_003EB5E0(s32, s32);
void func_L01_003F2AF8(s32, s32);

/* Releases the hover vehicle's chase camera volume if it has one, otherwise ends the current
   scripted camera. */
void func_L24_0034EBF8(void *moby) {
    s32 volume;
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    volume = *(s32 *)((u8 *)pvars + 0x158);
    if (volume != 0) {
        func_L01_003F2AF8(0, volume);
        *(s32 *)((u8 *)pvars + 0x158) = 0;
        return;
    }
    func_L01_003EB5E0(0, 3);
}
/* localdecomp:end func_L24_0034EBF8 */

/* localdecomp:start func_L24_0034EC40 */
#include "vu0.h"
typedef struct S_0034EC40 {
    u8 pad0[0x30];
    f32 health;
    s16 max_health;
    u8 pad36[0x3E - 0x36];
    u8 x3E;
    u8 pad3F[0x58 - 0x3F];
    u8 x58;
    u8 pad59;
    u8 x5A;
    u8 pad5B[0x80 - 0x5B];
    u8 x80[0x40];
    u8 xC0[0x40];
    vu0_q velocity;
    vu0_q x110;
    vu0_q x120;
    u8 pad130[0x10];
    s32 x140;
    s32 x144;
    s32 x148;
    s32 x14C;
    f32 last_z;
    u8 pad154[8];
    s32 target;
    s32 target_height;
    s16 x164;
    s16 x166;
    s16 x168;
    s16 x16A;
} S_0034EC40;
extern void func_L01_0043A430(void *, s32, void *);
extern void func_L01_004450F0(void *, s32, s32);
__asm__(".extern D_L24_001DD3D0, 4");
extern f32 D_L24_001DD3D0;

/* Initializes the hover vehicle: joint hooks, health 100, scale, zero velocity and timers, then
   sets its first state. */
void func_L24_0034EC40(u8 *moby) {
    S_0034EC40 *pvars = *(S_0034EC40 **)(moby + 0x68);
    func_L01_0043A430(moby, 0, pvars->x80);
    func_L01_0043A430(moby, 1, pvars->xC0);
    pvars->max_health = 100;
    pvars->health = 100.0f;
    pvars->x3E = 1;
    pvars->x58 = 0x1E;
    pvars->x5A = 0x20;
    qzero(&pvars->velocity);
    qzero(&pvars->x110);
    qzero(&pvars->x120);
    pvars->x144 = 0;
    pvars->x14C = 0;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.1f * D_L24_001DD3D0;
    pvars->x140 = 0;
    pvars->x148 = 0;
    pvars->last_z = *(f32 *)(moby + 0x18);
    pvars->x166 = 0;
    pvars->x168 = 0;
    pvars->x16A = 0;
    pvars->target = 0;
    pvars->target_height = 0;
    pvars->x164 = 0;
    func_L01_004450F0(moby, 0, 1);
}
/* localdecomp:end func_L24_0034EC40 */
