#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0034D2F0 (src/levels/shared/L01_0034D2F0.c). */
#include "common.h"
typedef struct {
    u8 pad0[124];
    s32 f124;
    u8 pad128[8];
    s32 f136;
    u8 pad140[20];
} ShockArcTip;
typedef struct {
    u8 pad0[48];
    ShockArcTip sub;
} Entry_0034CC80;
/* localdecomp:start func_L01_0034C870 */
#include "vu0.h"
extern Entry_0034CC80 shock_arcs_us[];
void shock_arcs_update_us(u8 *owner) {
    extern u8 *func_0037E0B8(void *);
    extern void func_003BFC18(void *, f32 *, s32);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern void func_003886C0(void *, void *, void *, f32);
    extern s32 func_00388398(void *);
    extern void func_00388830(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void damage_queue(void *, void *);
    extern void shock_arc_sparks_us(void *, s32, s32);
    vu0_v4 delta;
    vu0_q damage[3];
    vu0_v4 first, second, temporary;
    s32 i;
    for (i = 0; i < 48; i++) {
        u8 *p = (u8 *)&shock_arcs_us[i];
        u8 *info;
        if (*(u8 **)(p + 0xAC) != owner) continue;
        *(vu0_q *)(p + 0x20) = *(vu0_q *)(p + 0x40);
        if (*(u8 **)(p + 0xB4)) {
            info = func_0037E0B8(*(u8 **)(p + 0xB4));
            if (info) {
                func_003BFC18(*(u8 **)(p + 0xB4) + 0x10, (f32 *)&delta, 1);
                func_003886E8((f32 *)&delta, (f32 *)&delta, *(f32 *)(info + 0x10));
                vec_copy(&temporary, &delta);
                __asm__(
                    "lqc2 $vf2, %3\n\t"
                    "lqc2 $vf1, %4\n\t"
                    "sqc2 $vf2, %1\n\t"
                    "lqc2 $vf2, %5\n\t"
                    "vadd.xyz $vf1, $vf2, $vf1\n\t"
                    "sqc2 $vf1, %0\n\t"
                    "lqc2 $vf1, %0\n\t"
                    "lqc2 $vf2, %1\n\t"
                    "vadd.xyz $vf1, $vf1, $vf2\n\t"
                    "sqc2 $vf1, %2"
                    : "=m"(delta), "=m"(first), "=m"(*(vu0_v4 *)(p + 0x20))
                    : "m"(*(vu0_v4 *)(p + 0x20)), "m"(*(vu0_v4 *)(*(u8 **)(p + 0xB4) + 0x10)), "m"(temporary)
                    : "vf1", "vf2");
            } else {
                *(vu0_q *)(p + 0x20) = *(vu0_q *)(*(u8 **)(p + 0xB4) + 0x10);
            }
        }
        if (*(s32 *)(p + 0xB8)) {
            *(f32 *)(p + 0x60) = func_00389380(*(f32 *)(p + 0x60), *(f32 *)(p + 0x6C) * 100.0f);
            *(f32 *)(p + 0x64) = func_00389380(*(f32 *)(p + 0x64), *(f32 *)(p + 0x70) * 100.0f);
            *(f32 *)(p + 0x68) = func_00389380(*(f32 *)(p + 0x68), *(f32 *)(p + 0x74) * 100.0f);
            *(f32 *)(p + 0x84) = func_00389380(*(f32 *)(p + 0x84), *(f32 *)(p + 0x90) * 100.0f);
            *(f32 *)(p + 0x88) = func_00389380(*(f32 *)(p + 0x88), *(f32 *)(p + 0x94) * 100.0f);
            *(f32 *)(p + 0x8C) = func_00389380(*(f32 *)(p + 0x8C), *(f32 *)(p + 0x98) * 100.0f);
        } else {
            *(f32 *)(p + 0x60) = func_00389380(*(f32 *)(p + 0x60), *(f32 *)(p + 0x6C));
            *(f32 *)(p + 0x64) = func_00389380(*(f32 *)(p + 0x64), *(f32 *)(p + 0x70));
            *(f32 *)(p + 0x68) = func_00389380(*(f32 *)(p + 0x68), *(f32 *)(p + 0x74));
            *(f32 *)(p + 0x84) = func_00389380(*(f32 *)(p + 0x84), *(f32 *)(p + 0x90));
            *(f32 *)(p + 0x88) = func_00389380(*(f32 *)(p + 0x88), *(f32 *)(p + 0x94));
            *(f32 *)(p + 0x8C) = func_00389380(*(f32 *)(p + 0x8C), *(f32 *)(p + 0x98));
        }
        *(f32 *)(p + 0) = func_00388960(*(f32 *)(p + 0x60)) * *(f32 *)(p + 0x78);
        *(f32 *)(p + 4) = func_00388978(*(f32 *)(p + 0x64)) * *(f32 *)(p + 0x7C);
        *(f32 *)(p + 8) = -func_00388978(*(f32 *)(p + 0x68)) * *(f32 *)(p + 0x80);
        *(f32 *)(p + 0x10) = func_00388960(*(f32 *)(p + 0x84)) * *(f32 *)(p + 0x9C);
        *(f32 *)(p + 0x14) = func_00388978(*(f32 *)(p + 0x88)) * *(f32 *)(p + 0xA0);
        *(f32 *)(p + 0x18) = -func_00388978(*(f32 *)(p + 0x8C)) * *(f32 *)(p + 0xA4);
        *(vu0_q *)(p + 0x30) = *(vu0_q *)(p + 0x50);
        if (*(u8 **)(p + 0xB0)) {
            info = func_0037E0B8(*(u8 **)(p + 0xB0));
            if (info) {
                func_003BFC18(*(u8 **)(p + 0xB0) + 0x10, (f32 *)&delta, 1);
                func_003886E8((f32 *)&delta, (f32 *)&delta, *(f32 *)(info + 0x10));
                vec_copy(&temporary, &delta);
                __asm__(
                    "lqc2 $vf2, %3\n\t"
                    "lqc2 $vf1, %4\n\t"
                    "sqc2 $vf2, %1\n\t"
                    "lqc2 $vf2, %5\n\t"
                    "vadd.xyz $vf1, $vf2, $vf1\n\t"
                    "sqc2 $vf1, %0\n\t"
                    "lqc2 $vf1, %0\n\t"
                    "lqc2 $vf2, %1\n\t"
                    "vadd.xyz $vf1, $vf1, $vf2\n\t"
                    "sqc2 $vf1, %2"
                    : "=m"(delta), "=m"(second), "=m"(*(vu0_v4 *)(p + 0x30))
                    : "m"(*(vu0_v4 *)(p + 0x30)), "m"(*(vu0_v4 *)(*(u8 **)(p + 0xB0) + 0x10)), "m"(temporary)
                    : "vf1", "vf2");
            } else {
                *(vu0_q *)(p + 0x30) = *(vu0_q *)(*(u8 **)(p + 0xB0) + 0x10);
            }
        }
        func_003886C0(p + 0x30, p + 0x20, p + 0x30, 1.0f - (f32)*(s32 *)(p + 0xB8) / (f32)*(s32 *)(p + 0xBC));
        if (func_00388398(p + 0xB8)) {
            if (*(s32 *)(*(u8 **)(p + 0xB0) + 0x98) && !*(s32 *)(p + 0xC0) && *(s32 *)(p + 0xC4)) {
                vec_sub_ab(&delta, p + 0x30, p + 0x20);
                func_00388830(&delta, &delta, 0.0333333351f);
                {
                    f32 dmg = *(f32 *)(p + 0xC8);
                    *(s32 *)(owner + 0xB8) = *(s32 *)(*(u8 **)(p + 0xCC) + 0x20);
                    damage_info_fill(damage, owner, 0x410000, dmg, &delta);
                }
                ((u8 *)damage)[0x18] = 5;
                ((u8 *)damage)[0x19] = 3;
                *(u16 *)((u8 *)damage + 0x1A) = *(u16 *)(owner + 0xAA);
                damage_queue(*(u8 **)(p + 0xB0), damage);
                *(s32 *)(p + 0xC0) = 1;
                shock_arc_sparks_us(p + 0x30, 10, 1);
            }
            if (func_00388398(p + 0xA8)) *(s32 *)(p + 0xAC) = 0;
        }
    }
}
/* localdecomp:end func_L01_0034C870 */
