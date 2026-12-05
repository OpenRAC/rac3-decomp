#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"

extern struct WeaponRow D_L01_002C5640_00344D68[];

/* NTSC-U counterpart of func_L01_00346CC8. Shot speed and lifetime use 60 Hz. */
/* localdecomp:start func_L01_003463A0 */
__asm__(".extern D_L01_001DD350_003463A0, 4");
__asm__(".extern D_L01_001DD354_003463A0, 4");
__asm__(".extern D_L01_001DD358_003463A0, 4");
__asm__(".extern D_L01_001DD360_003463A0, 4");
__asm__(".extern D_L01_001DD3E8, 4");
__asm__(".extern D_L01_001DD3EC, 4");
__asm__(".extern D_L01_001DD3F0, 4");
__asm__(".extern D_L01_001DD3F4, 4");
__asm__(".extern D_L01_001DD348_003463A0, 4");
__asm__(".extern D_L01_001DD34C_003463A0, 4");
__asm__(".extern D_L01_001DD36C, 4");
__asm__(".extern D_L01_001DD370, 4");
__asm__(".extern D_L01_001DD374_003463A0, 4");
__asm__(".extern D_L01_001DD378_003463A0, 4");
__asm__(".extern D_L01_001DD3A0, 4");
__asm__(".extern D_L01_001DD3A4, 4");
__asm__(".extern D_L01_001DD3A8, 4");
__asm__(".extern D_L01_001DD3B8_003463A0, 4");
__asm__(".extern D_L01_001DD3BC_003463A0, 4");
__asm__(".extern D_L01_001DD3C8, 4");
__asm__(".extern D_L01_001DD3CC, 4");
__asm__(".extern D_L01_001DD3FC, 4");
__asm__(".extern D_L01_001DD400_003463A0, 4");
extern f32 D_L01_001DD350_003463A0;
extern f32 D_L01_001DD354_003463A0;
extern f32 D_L01_001DD358_003463A0;
extern f32 D_L01_001DD360_003463A0;
extern f32 D_L01_001DD3E8;
extern f32 D_L01_001DD3EC;
extern f32 D_L01_001DD3F0;
extern f32 D_L01_001DD3F4;
extern s32 D_L01_001DD348_003463A0;
extern s32 D_L01_001DD34C_003463A0;
extern s32 D_L01_001DD36C;
extern s32 D_L01_001DD370;
extern s32 D_L01_001DD374_003463A0;
extern s32 D_L01_001DD378_003463A0;
extern s32 D_L01_001DD3A0;
extern s32 D_L01_001DD3A4;
extern s32 D_L01_001DD3A8;
extern s32 D_L01_001DD3B8_003463A0;
extern s32 D_L01_001DD3BC_003463A0;
extern s32 D_L01_001DD3C8;
extern s32 D_L01_001DD3CC;
extern s32 D_L01_001DD3FC;
extern s32 D_L01_001DD400_003463A0;
extern u8 D_001425C0[];
extern s32 D_L01_001E1A84;
extern u8 D_L01_001E2A40_003463A0[];
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_00346CC8;

/* Spawns a shot of the current weapon level (tier tables set per level) at a0 heading a1. */
u8 *func_L01_003463A0(u8 *a0, u8 *a1, s32 a2, s32 a3) {
    extern s32 func_L01_00454168(s32, s32);
    extern char *func_L01_00454190(s32, s32);
    extern u8 *func_003BCFB0(s32, s32);
    extern void func_L01_004C6F70(void *, void *, void *);
    extern void func_003BFC18(void *, void *, s32);
    extern void func_003886E8(void *, void *, f32);
    extern void func_L01_00346CF8(u8 *, void *);
    extern void func_L01_00348120(u8 *);
    extern f32 func_00388770(void *);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_L01_00346D90(u8 *, void *);
    Vec_00346CC8 tmp, tmp2;
    Vec_00346CC8 *pos;
    u8 *o, *v;
    struct WeaponRow *row;
    s32 c, life, n;
    f32 f;

    if (a2 == -1) return 0;
    if (func_L01_00454168(0xC04, a2) == 0) return 0;
    o = func_003BCFB0(0xCF7, 0x80);
    if (o != 0) {
        v = *(u8 **)(o + 0x68);
        c = D_L01_002C5640_00344D68[D_001425C0[0x6F]].level;
        if (c == 0) {
            D_L01_001DD350_003463A0 = 0.10000000149011612f;
            D_L01_001DD354_003463A0 = 1.0f;
            D_L01_001DD358_003463A0 = 1.0f;
            D_L01_001DD360_003463A0 = 0.30000001192092896f;
            D_L01_001DD36C = 0x408000;
            D_L01_001DD370 = 0x10FF10;
            D_L01_001DD374_003463A0 = 0xFF00FF00;
            D_L01_001DD378_003463A0 = 0x80408000;
            D_L01_001DD3A0 = 0x404010;
            D_L01_001DD3A4 = 0x7FFF00;
            D_L01_001DD3A8 = 0x40;
            D_L01_001DD3B8_003463A0 = 0x7FFF00;
            D_L01_001DD3BC_003463A0 = 0xFF7F00;
            D_L01_001DD3C8 = 0x20FFFF;
            D_L01_001DD3CC = 0xFF00;
        } else if (c == 1) {
            D_L01_001DD350_003463A0 = 0.15000000596046448f;
            D_L01_001DD354_003463A0 = 3.0f;
            D_L01_001DD358_003463A0 = 3.0f;
            D_L01_001DD360_003463A0 = 0.44999998807907104f;
            D_L01_001DD36C = 0x804000;
            D_L01_001DD370 = 0xFF1010;
            D_L01_001DD374_003463A0 = -0x100;
            D_L01_001DD378_003463A0 = 0x80404000;
            D_L01_001DD3A0 = 0x804020;
            D_L01_001DD3A4 = 0x804020;
            D_L01_001DD3A8 = 0x40;
            D_L01_001DD3B8_003463A0 = 0x804020;
            D_L01_001DD3BC_003463A0 = 0x804020;
            D_L01_001DD3C8 = 0x7F7F7F;
            D_L01_001DD3CC = 0x804020;
        } else if (c == 2) {
            D_L01_001DD350_003463A0 = 0.20000000298023224f;
            D_L01_001DD354_003463A0 = 4.0f;
            D_L01_001DD358_003463A0 = 4.0f;
            D_L01_001DD360_003463A0 = 0.44999998807907104f;
            D_L01_001DD36C = 0xFF8040;
            D_L01_001DD370 = 0xFF8040;
            D_L01_001DD374_003463A0 = -0x100;
            D_L01_001DD378_003463A0 = 0x80404000;
            D_L01_001DD3A0 = 0xFF2080;
            D_L01_001DD3A4 = 0xFF2080;
            D_L01_001DD3A8 = 0x40;
            D_L01_001DD3B8_003463A0 = 0xFF2040;
            D_L01_001DD3BC_003463A0 = 0xFF2040;
            D_L01_001DD3C8 = 0xFF2040;
            D_L01_001DD3CC = 0xFF7F00;
            D_L01_001DD3FC = 0xFF8040;
            D_L01_001DD400_003463A0 = 0xFF4020;
            D_L01_001E1A84 = 0x36;
            D_L01_001DD3E8 = 0.30000001192092896f;
            D_L01_001DD3EC = 0.5f;
            D_L01_001DD3F0 = 0.75f;
            D_L01_001DD3F4 = 1.25f;
        } else if (c == 3) {
            D_L01_001DD350_003463A0 = 0.20000000298023224f;
            D_L01_001DD354_003463A0 = 5.0f;
            D_L01_001DD358_003463A0 = 5.0f;
            D_L01_001DD360_003463A0 = 0.44999998807907104f;
            D_L01_001DD36C = 0x4080;
            D_L01_001DD370 = 0x1010FF;
            D_L01_001DD374_003463A0 = 0xFF00FFFF;
            D_L01_001DD378_003463A0 = 0x80004040;
            D_L01_001DD3A0 = 0x104040;
            D_L01_001DD3A4 = 0xFF;
            D_L01_001DD3A8 = 0x40;
            D_L01_001DD3B8_003463A0 = 0x4040;
            D_L01_001DD3BC_003463A0 = 0xFF;
            D_L01_001DD3C8 = 0xFFFF;
            D_L01_001DD3CC = 0xFF;
            D_L01_001DD3FC = 0x307F7F;
            D_L01_001DD400_003463A0 = 0x30307F;
            D_L01_001E1A84 = 0x36;
            D_L01_001DD3E8 = 0.30000001192092896f;
            D_L01_001DD3EC = 0.5f;
            D_L01_001DD3F0 = 0.75f;
            D_L01_001DD3F4 = 1.25f;
        } else if (c >= 4) {
            D_L01_001DD350_003463A0 = 0.20000000298023224f;
            D_L01_001DD354_003463A0 = 5.0f;
            D_L01_001DD358_003463A0 = 5.0f;
            D_L01_001DD360_003463A0 = 0.44999998807907104f;
            D_L01_001DD36C = 0x4080;
            D_L01_001DD370 = 0x1010FF;
            D_L01_001DD374_003463A0 = 0xFF00FFFF;
            D_L01_001DD378_003463A0 = 0x80004040;
            D_L01_001DD3A0 = 0x104040;
            D_L01_001DD3A4 = 0xFF;
            D_L01_001DD3A8 = 0x40;
            D_L01_001DD3B8_003463A0 = 0x4040;
            D_L01_001DD3BC_003463A0 = 0xFF;
            D_L01_001DD3C8 = 0xFFFF;
            D_L01_001DD3CC = 0xFF;
            D_L01_001DD3FC = 0x307F7F;
            D_L01_001DD400_003463A0 = 0x30307F;
            D_L01_001E1A84 = 9;
            D_L01_001DD3E8 = 0.30000001192092896f;
            D_L01_001DD3EC = 0.5f;
            D_L01_001DD3F0 = 0.75f;
            D_L01_001DD3F4 = 1.25f;
        }
        *(s16 *)(o + 0x32) = o[0x30] = 0xFF;
        o[0x31] = 1;
        pos = (Vec_00346CC8 *)(o + 0x10);
        *pos = *(Vec_00346CC8 *)a0;
        o[0x20] = 0;
        func_L01_004C6F70(v, a1, a0);
        row = &D_L01_002C5640_00344D68[D_001425C0[0x6F]];
        f = row->shot_speed * 0.0166666675f;
        *(s16 *)(v + 0x1A) = a2;
        n = (s32)(128.0f / f);
        life = n;
        *(s32 *)(v + 0x10) = life;
        *(f32 *)(v + 0x14) = 1.0f / (f32)life;
        {
            char *p = func_L01_00454190(0xC04, a2);
            *(s16 *)(v + 0x22) = D_L01_001DD34C_003463A0;
            *(char **)(v + 0x1C) = p;
        }
        *(s16 *)(v + 0x20) = 0;
        *(s32 *)(v + 0x28) = a3;
        *(f32 *)(v + 0x24) = 1.0f / (f32)*(s16 *)(v + 0x22);
        func_003BFC18(pos, &tmp, 1);
        func_003886E8(&tmp, &tmp, -1.0f);
        func_L01_00346CF8(o, &tmp);
        if ((u32)D_L01_001DD348_003463A0 >= 4) D_L01_001DD348_003463A0 = 0;
        {
            s32 next = (D_L01_001DD348_003463A0 + 1) % 3;
            *(s16 *)(v + 0x18) = D_L01_001DD348_003463A0;
            D_L01_001DD348_003463A0 = next;
        }
        func_L01_00348120(o);
        if (a3 == 1) {
            *(Vec_00346CC8 *)(v + 0x40) = *(Vec_00346CC8 *)D_L01_001E2A40_003463A0;
            func_00388830(v + 0x30, D_L01_001E2A40_003463A0 + 0x20, func_00388770(a1));
        }
        if (a3 == 2) {
            *(Vec_00346CC8 *)&tmp2 = *(Vec_00346CC8 *)a0;
            vec_add_ab(pos, a0, a1);
            if (func_L01_00346D90(o, &tmp2)) o[0x20] = a3;
        }
    }
    return o;
}
/* localdecomp:end func_L01_003463A0 */
