#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0033D398 (src/levels/shared/L01_0033D2B8.c) */
/* localdecomp:start func_L01_0033CCA8 */
#include "vu0.h"

typedef int u128_0033D398 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0xAA - 0x21];
    u16 xAA;
} ArcWeaponMoby;

typedef struct {
    u8 pad0[0x360];
    s32 w360;
    u8 pad364[0xAC0 - 0x364];
    u8 *pAC0;
    u8 padAC4[0xC00 - 0xAC4];
    f32 fC00;
    u8 padC04[0x1210 - 0xC04];
    s32 w1210;
    u8 pad1214[0x25C4 - 0x1214];
    s32 w25C4;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 b25ED;
} ArcWeaponHero;

typedef struct {
    u128_0033D398 x0;
    void *x10;
    s32 x14;
    u8 x18;
    u8 x19;
    u16 x1A;
    f32 x1C;
    s32 x20;
    u8 pad24[0xC];
} ArcWeaponDamage;

typedef struct {
    u8 pad0[0x8C];
    s32 w8C;
    u8 pad90[0x10];
} E_0033D398;

typedef struct {
    u8 pad0[0x6C];
    f32 f6C;
    u8 pad70[0xF0 - 0x70];
} ArcWeaponRow;

extern E_0033D398 D_L01_00278C40_0033CCA8[];
extern vu0_v4 D_L01_001E1920 __attribute__((section(".sdata")));
extern u8 arc_weapon_muzzle_position_us;
extern vu0_v4 D_L01_001E2A40_0033CCA8;
extern ArcWeaponHero hero_us;
extern u8 *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern s32 arc_weapon_timer_us;
__asm__(".extern D_L01_001DD01C, 4");
extern u8 D_001425D2[];
extern ArcWeaponRow weapon_table_l01_us[];
extern void func_003BDA38(void *, s32, void *);
extern void hero_change_state_us(s32, s32);
extern f32 func_003887C8(void *, void *);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void hero_fire_anim_us(s32);
extern s32 func_00388398(void *);
extern void func_00388880(void *, void *, f32);
extern void damage_queue(void *, void *);
extern void weapon_arc_start(void *, void *, s32);
extern void weapon_arcs_update(void *);
extern void func_L01_004026A0_0033CCA8(void *, void *);
extern void func_L01_0033D090(void *);

void arc_weapon_update_us(ArcWeaponMoby *o) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    ArcWeaponDamage s;
    s32 i;
    f32 d;

    *(u128_0033D398 *)&v0 = 0;
    if (o->b20 == 0) {
        for (i = 2; i >= 0; i--) {
            D_L01_00278C40_0033CCA8[i].w8C = 0;
        }
        o->b20 = 1;
    }
    func_003BDA38(o, 1, &D_L01_001E1920);
    func_003BDA38(o, 0, &arc_weapon_muzzle_position_us);
    if (hero_us.w25C4 == 1) {
        hero_change_state_us(0x1D, 1);
    }
    func_003BDA38(o, 0, &v10);
    switch (o->b20) {
    case 0:
        o->b20 = 1;
        /* fall through */
    case 1:
        if (hero_us.b25ED == 0) {
            if (hero_us.pAC0 != 0) {
                d = func_003887C8(&D_L01_001E2A40_0033CCA8, hero_us.pAC0 + 0x10) / 50.0f;
                *(u128_0033D398 *)&v20 = *(u128_0033D398 *)(hero_us.pAC0 + 0x10);
                reticle_marker_add(0, o, 0xFF0FFF0F, &v20, 0x26, -1, 4, fabs_asm(0.9f - d * 0.65f), 0.0f, 90.0f, 0.5f,
                                  0.5f, 40.0f, 40.0f);
                __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                        : "=m"(v0) : "m"(*(vu0_v4 *)(hero_us.pAC0 + 0x10)), "m"(v10) : "vf1", "vf2");
            }
            if ((*(s32 *)(hero_pad_us + 0x1A4) & hero_us.w1210) != 0 && hero_us.pAC0 != 0) {
                if (hero_us.w360 != 0) {
                    arc_weapon_timer_us = 12;
                } else {
                    arc_weapon_timer_us = 4;
                }
                o->b20 = 2;
                hero_fire_anim_us(-1);
            }
        }
        break;
    case 2:
        if (func_00388398(&arc_weapon_timer_us) != 0) {
            s.x14 = 0x10000;
            s.x20 = 1;
            *(u128_0033D398 *)&s = *(u128_0033D398 *)&v0;
            s.x1C = (weapon_table_l01_us + D_001425D2[0])->f6C;
            s.x10 = o;
            hero_us.fC00 = 0.0f;
            func_00388880(&s, &s, 1.0f);
            ((f32 *)&s)[2] = 1.0f;
            ((f32 *)&s)[3] = 5627.9248f;
            s.x19 = 2;
            s.x1A = o->xAA;
            s.x18 = 3;
            damage_queue(hero_us.pAC0, &s);
            o->b20 = 3;
            if (hero_us.w360 != 0) {
                arc_weapon_timer_us = 15;
                weapon_arc_start(o, hero_us.pAC0, 7);
                weapon_arc_start(o, hero_us.pAC0, 7);
                weapon_arc_start(o, hero_us.pAC0, 7);
            } else {
                arc_weapon_timer_us = 3;
                weapon_arc_start(o, hero_us.pAC0, 3);
                weapon_arc_start(o, hero_us.pAC0, 3);
                weapon_arc_start(o, hero_us.pAC0, 3);
            }
            hero_us.pAC0 = 0;
        }
        break;
    case 3:
        if (func_00388398(&arc_weapon_timer_us) != 0) {
            hero_us.fC00 = 1.0f;
            arc_weapon_timer_us = 7;
            o->b20 = 4;
        }
        break;
    case 4:
        if (func_00388398(&arc_weapon_timer_us) != 0) {
            o->b20 = 1;
        }
        break;
    }
    weapon_arcs_update(o);
    func_L01_004026A0_0033CCA8(func_L01_0033D090, o);
}
/* localdecomp:end func_L01_0033CCA8 */
