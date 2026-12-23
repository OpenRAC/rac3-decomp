#include "common.h"
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L03_0043BE98 */
extern u8 D_L03_001D66B0[] __attribute__((section(".sdata")));
extern struct Hero D_001A4BE0;
extern u8 D_001D5470;
extern s32 func_L03_003FB6C8(void *, void *, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CED8(void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038CEA8(void *);
extern s32 func_0038CAD0(void *);
extern f32 func_003824E0(f32, f32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);

/* Turns two joint layers so a moby looks somewhere: at the point in the look block when one is
   set, otherwise at the hero when he is close and in view, or in a random direction changed at
   random intervals. Yaw and pitch are clamped to the block's limits, and the point is cleared
   for the next frame. */
void func_L03_0043BE98(u8 *moby, u8 *look, s32 first_joint, s32 second_joint, s32 split_to_layers) {
    vu0_v4 delta, target, pos;
    f32 yaw, pitch;
    f32 gain = *(f32 *)(look + 0x120);
    f32 damping = *(f32 *)(look + 0x124);
    *(s32 *)(look + 0x12C) = split_to_layers;
    if (!func_L03_003FB6C8(D_L03_001D66B0, look, 16)) {
        __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(delta) : "m"(*(vu0_v4 *)look), "m"(*(vu0_v4 *)(moby + 0x10)) : "vf1", "vf2");
        yaw = func_0038DB00(func_0038D160(delta.x, delta.y), *(f32 *)(moby + 0xF8));
        pitch = -func_0038D160(func_0038CED8(&delta), delta.z);
    } else {
        if (((*(u8 *)(look + 0x14C) ^ 1) & 1) &&
            func_0038CF38(moby + 0x10, &D_001A4BE0.pos) < *(f32 *)(look + 0x144) &&
            func_0038DBA0(*(f32 *)(moby + 0xF8), func_0038D160(D_001A4BE0.pickup_point.x - *(f32 *)(moby + 0x10), D_001A4BE0.pickup_point.y - *(f32 *)(moby + 0x14))) < *(f32 *)(look + 0x140)) {
            if (func_0038CEA8(&D_001A4BE0.vel) > 0.01f)
                *(s32 *)(look + 0x15C) = *(s32 *)(look + 0x148);
            else
                func_0038CAD0(look + 0x15C);
        } else if (*(s32 *)(look + 0x15C)) {
            *(s32 *)(look + 0x15C) = 0;
            target = *(vu0_v4 *)&D_001A4BE0.pickup_point;
        }
        if (func_0038CAD0(look + 0x158)) {
            *(s32 *)(look + 0x158) = (s32)((func_003824E0((f32)*(s32 *)(look + 0x150), (f32)*(s32 *)(look + 0x154)) * 5.0f + 2.0f) / 6.0f);
            *(f32 *)(look + 0x164) = func_003824E0(*(f32 *)(look + 0x118), *(f32 *)(look + 0x11C));
            *(f32 *)(look + 0x160) = func_003824E0(*(f32 *)(look + 0x110), *(f32 *)(look + 0x114));
        }
        if (*(s32 *)(look + 0x15C) && ((*(u8 *)(look + 0x14C) ^ 1) & 1)) {
            target = *(vu0_v4 *)&D_001A4BE0.pickup_point;
            pos = *(vu0_v4 *)(moby + 0x10);
            target.z += D_001A4BE0.pickup_point.z - D_001A4BE0.pos.z;
            pos.z += *(f32 *)(look + 0x128);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(delta) : "m"(target), "m"(pos) : "vf1", "vf2");
            yaw = func_0038DB00(func_0038D160(delta.x, delta.y), *(f32 *)(moby + 0xF8));
            pitch = -func_0038D160(func_0038CED8(&delta), delta.z);
            *(f32 *)(look + 0x164) = yaw;
            *(f32 *)(look + 0x160) = pitch;
            gain *= 3.0f;
            damping *= 3.0f;
        } else {
            yaw = *(f32 *)(look + 0x164);
            pitch = *(f32 *)(look + 0x160);
            if ((*(s32 *)(look + 0x14C) & 2) == 0) yaw = pitch = 0.0f;
        }
    }
    if (yaw > *(f32 *)(look + 0x11C)) yaw = *(f32 *)(look + 0x11C);
    else if (yaw < *(f32 *)(look + 0x118)) yaw = *(f32 *)(look + 0x118);
    if (pitch > -*(f32 *)(look + 0x110)) pitch = -*(f32 *)(look + 0x110);
    else if (pitch < -*(f32 *)(look + 0x114)) pitch = -*(f32 *)(look + 0x114);
    if (*(s32 *)(look + 0x12C)) {
        f32 x1 = yaw * *(f32 *)(look + 0x138);
        f32 x2;
        if (*(u16 *)(moby + 0x34) & 0x8000) x1 = -x1;
        *(f32 *)(look + 0x78) = x1;
        x2 = yaw * *(f32 *)(look + 0x13C);
        if (*(u16 *)(moby + 0x34) & 0x8000) x2 = -x2;
        *(f32 *)(look + 0xF8) = x2;
        x1 = pitch * *(f32 *)(look + 0x13C);
        x2 = pitch * *(f32 *)(look + 0x138);
        *(f32 *)(look + 0xF4) = x1;
        *(f32 *)(look + 0x74) = x2;
    }
    if ((&D_001D5470)[1]) *(f32 *)(look + 0x80) = 2.75f;
    func_L01_0044E850(moby, look + 0x10, first_joint, gain * 1.44f, damping * 1.44f);
    func_L01_0044E850(moby, look + 0x90, second_joint, gain * 1.44f, damping * 1.44f);
    qzero(look);
}
/* localdecomp:end func_L03_0043BE98 */
