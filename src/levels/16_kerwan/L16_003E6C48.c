#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L16_003E6C48 */
extern u8 *func_003C24B0(s32, s32);
extern void func_L16_003E7350(u8 *, void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 D_L16_001DF558;
extern vu0_v4 D_L16_001D66B0 __attribute__((section(".sdata")));

typedef struct {
    s32 unk0;
    u8 *owner;
    s32 unk8;
    u8 padC[4];
    s32 unk10;
    f32 unk14;
    f32 unk18;
    s32 unk1C;
    u128_t unk20;
} V_003E6C48;

/* Spawns the Kerwan boss's energy ball (class 0x1D01) at a point with a full size and damage,
   gives it the next of eight sets of lightning arcs and returns it, or 0 if no moby slot is
   free. */
u8 *func_L16_003E6C48(u8 *owner, u128_t *start, f32 size, f32 damage) {
    u8 *ball;
    V_003E6C48 *pvars;
    s32 arc_set;

    ball = func_003C24B0(0x1D01, 0x80);
    if (ball != 0) {
        ball[0x30] = 0xFF;
        pvars = *(V_003E6C48 **)(ball + 0x68);
        *(u16 *)(ball + 0x32) = *(u16 *)(owner + 0x32);
        *(u128_t *)(ball + 0x10) = *start;
        pvars->owner = owner;
        pvars->unk14 = damage;
        arc_set = D_L16_001DF558;
        pvars->unk18 = size;
        pvars->unk1C = arc_set << 5;
        pvars->unk0 = 0;
        pvars->unk8 = -1;
        pvars->unk10 = 0;
        D_L16_001DF558 = (arc_set + 1) % 8;
        qzero(&pvars->unk20);
        func_L16_003E7350(ball, &D_L16_001D66B0, 1);
        func_L01_004450F0(ball, 0, -1);
    }
    return ball;
}
/* localdecomp:end func_L16_003E6C48 */
