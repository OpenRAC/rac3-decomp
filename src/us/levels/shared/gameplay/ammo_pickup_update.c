#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0030EAE8 (src/levels/shared/L01_0030E630.c). */
#include "common.h"
#include "vu0.h"
extern void func_00388830(void *, void *, f32);

/* localdecomp:start func_L01_0030E7F8 */
extern s32 game_mode_current_us;
extern s32 D_L01_001DFBC0_0030E7F8;
extern s32 D_L01_001E17A8_0030E7F8;
extern u8 item_weapon_rows_us[];
typedef struct {
    u8 pad0[0x34];
    s16 h34;
    s16 h36;
    s16 h38;
    s16 h3A;
    u8 pad3C[0xF0 - 0x3C];
} AmmoPickupItemRow;
extern AmmoPickupItemRow weapon_table_l01_us[];
extern s32 item_ammo_us[];
extern s32 hero_moby[];
extern u8 hero_position_us[];
extern s32 game_mode_in_cutscene(void);
extern void func_L01_003F5D40(void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 lensq_cc2e8(void *);
extern s32 ammo_pickup_collect_test(void *, s32);
extern void ammo_add(s32, s32);
extern void func_L01_0044ED38(s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern s32 spheres_intersect(void *, s32);
extern void func_003BD360(void *);
extern void func_003BEBF8(void *, f32, f32);
extern void func_003888C8(void *, void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 func_00388770(void *);
extern void func_003890D8(void *, void *);
extern void func_00388EB8(void *, void *, void *);
extern void func_003BF778(f32, void *, void *);

void ammo_pickup_update_us(u8 *self)
{
    u8 *p;
    vu0_v4 a;
    vu0_v4 b10;
    vu0_v4 c20;
    vu0_v4 d30;
    vu0_v4 e40;
    vu0_v4 f50;
    vu0_v4 g60;
    vu0_v4 h70;
    vu0_v4 i80;
    f32 s;
    f32 dist;
    s32 i;
    s32 idx;
    s32 old;
    s32 diff;
    s32 hit;
    s32 nb;
    u8 *hero;
    u8 *hv;
    s32 *up;
    s32 ia;
    s32 dd;
    u32 bb;
    AmmoPickupItemRow *re;
    f32 sq;
    f32 tgt;
    f32 len;
    s32 spare[8];

    p = *(u8 **)(self + 0x68);
    if (game_mode_current_us == 2) {
        self[0x31] = 0;
        *(u16 *)(self + 0x34) |= 1;
    } else if (game_mode_in_cutscene() == 0) {
        self[0x31] = 1;
        *(u16 *)(self + 0x34) &= 0xFFFE;
    }
    switch (self[0x20]) {
    case 0:
        self[0x20] = 1;
        for (i = 0; i < 0x9C; i++) {
            re = weapon_table_l01_us + item_weapon_rows_us[i];
            if (re->h3A == *(s16 *)(self + 0xAA)) {
                *(s32 *)(p + 0x68) = i;
            }
        }
        break;
    case 1:
        hit = 0;
        if (p[0x79] >= 10 && (D_L01_001DFBC0_0030E7F8 & 0xF) != (((s32)self >> 8) & 0xF)) {
            hit = 0;
        } else {
            if (p[0x5C] == 3 && (D_L01_001DFBC0_0030E7F8 & 0xF) == (((s32)self >> 8) & 0xF)) {
                qzero(p);
                __asm__("sqc2 vf0, %0" : "=m"(*(vu0_v4 *)(p + 0x10)));
                p[0x5C] = 0;
            }
            a = *(vu0_v4 *)p;
            func_L01_003F5D40(self);
            sq = *(f32 *)(p + 0x48);
            sq = sq + sq;
            dist = vec_distance_squared(&a, p);
            sq = sq * sq;
            if (sq < dist) {
                hit = 1;
            }
            if (lensq_cc2e8(p) < 2.77777826e-06f) {
                if (lensq_cc2e8(p + 0x10) < 9.00000032e-06f) {
                    p[0x79] = p[0x79] + 1;
                } else {
                    p[0x79] = 0;
                }
            } else {
                p[0x79] = 0;
            }
        }
        if (ammo_pickup_collect_test(self, hit) != 0) {
            idx = *(s32 *)(p + 0x68);
            up = &item_ammo_us[idx];
            old = *up;
            ammo_add(idx, *(s32 *)(p + 0x60));
            if (old < *up) {
                diff = *up - old;
                if (diff == 1) {
                    re = weapon_table_l01_us + item_weapon_rows_us[idx];
                    ia = re->h36;
                } else {
                    re = weapon_table_l01_us + item_weapon_rows_us[idx];
                    ia = re->h34;
                }
                func_L01_0044ED38(ia, diff, -1, 0);
            }
            moby_set_state(self, 2, -1);
            qzero(p);
            dd = D_L01_001DFBC0_0030E7F8 - D_L01_001E17A8_0030E7F8;
            *(f32 *)(p + 0x70) = 0.13333334f;
            if (abs_asm(dd) >= 11) {
                func_0039FE80(0, 0, self);
                D_L01_001E17A8_0030E7F8 = D_L01_001DFBC0_0030E7F8;
            }
        }
        break;
    case 2:
        hero = hero_position_us;
        vec_sub_ab(&a, self + 0x10, hero);
        func_003888C8(&a, &a, hero - 0x40);
        tgt = 8.0f;
        if (0.0f < a.z) {
            tgt = 0.0f;
        }
        func_003BEBF8(p + 0x70, tgt, 0.00666666683f);
        func_00388830(&b10, hero - 0x60, *(f32 *)(p + 0x70));
        {
            vu0_q qs;
            __asm__("lqc2 $vf1, %1\n"
                    "lqc2 %0, %2\n"
                    "vadd.xyz %0, %0, $vf1\n"
                    : "=j"(qs)
                    : "m"(b10), "m"(*(vu0_v4 *)(self + 0x10))
                    : "vf1");
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(self + 0x10)) : "j"(qs));
        }
        vec_add_ba(self + 0x10, self + 0x10, hero + 0xD0);
        len = func_00388770(p);
        func_003BEBF8(&len, 1.06666672f, 0.00666666683f);
        vec_sub_ab(&c20, hero + 0x60, self + 0x10);
        dist = func_00388770(&c20) / len;
        if (dist < 30.0f) {
            func_003BEBF8(self + 0x2C, 0.0f, *(f32 *)(*(u8 **)(self + 0x24) + 0x24) / 30.0f);
        }
        if (*(f32 *)(self + 0x2C) == 0.0f || dist <= 1.0f) {
            func_003BD360(self);
            return;
        }
        func_00388830(p, &c20, len);
        vec_add_ab(self + 0x10, self + 0x10, p);
        func_00388758(&d30, hero - 0x60, p);
        func_003BF778(0.0872664675f, &d30, &d30);
        h70 = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
        h70.z = 0.3f;
        func_003888C8(&e40, &h70, self + 0xC0);
        func_003890D8(&d30, &i80);
        func_00388EB8(self + 0xC0, &i80, self + 0xC0);
        func_003888C8(&f50, &h70, self + 0xC0);
        vec_sub_ba(&g60, &f50, &e40);
        vec_sub_ba(self + 0x10, self + 0x10, &g60);
        break;
    default:
        break;
    }
    if (self[0x20] == 1 && spheres_intersect(self, hero_moby[0]) != 0) {
        bb = self[0x23];
        self[0x23] = bb < 0x25 ? 0x24 : bb - 4;
    } else {
        bb = self[0x23];
        self[0x23] = bb < 0x7C ? bb + 4 : 0x80;
    }
    if ((s8)self[0x23] >= 0) {
        *(u16 *)(self + 0x34) |= 0x2000;
    } else {
        *(u16 *)(self + 0x34) &= 0xDFFF;
    }
}
/* localdecomp:end func_L01_0030E7F8 */
