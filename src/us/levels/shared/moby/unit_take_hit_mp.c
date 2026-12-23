#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L40_0053F850. */
/* localdecomp:start func_L40_0053CFA0 */
__asm__(".extern D_L40_002485DC, 4");
__asm__(".extern D_001D5A1C_sda, 4");
extern u8 *moby_array_base_us;
extern s32 D_001D5A1C_sda;
extern s32 frame_counter_l40_us;
__asm__(".extern D_L40_00248780, 32");
extern u8 *unit_damage_stat_mobys_us;
extern s32 unit_damage_stat_table_us[][0x9C];
extern void moby_colour_pulse_update_us(void *, void *);
extern void enemy_record_ground_material(void *, void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 func_003883C8(void *);
extern void *moby_class_interface(void *);
extern f32 moby_hit_damage_us(void *, void *);
extern s32 enemy_ground_material_is_lethal(void *, void *);
extern void moby_bangles_break_by_health_us(void *, void *, void *);
extern void func_003886E8(f32 *, void *, f32);
extern s32 func_003C0188(void *, void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_L39_0067CF88_0053CFA0(void);

s32 unit_take_hit_mp(u8 *obj, u8 *r, s32 flag) {
    s32 lvl = 0;
    u8 *a = *(u8 **)(obj + 0x90);
    u8 *s;
    u8 *h;
    u8 *t21;
    u8 *hit;
    f32 dmg;
    f32 base;
    f32 hp;
    s32 thr;
    s32 i;
    f32 dir[4];

    if (!(*(u16 *)(obj + 0x34) & 0x20)) {
        return 0;
    }
    s = *(u8 **)(obj + 0x68);
    h = *(u8 **)s;
    t21 = *(u8 **)(s + 0x20);
    if (r == 0) {
        return 0;
    }
    if (h == 0) {
        return 0;
    }
    moby_colour_pulse_update_us(obj, r);
    base = 0.0f;
    enemy_record_ground_material(obj, r);
    hit = damage_queue_get(obj, 0x10000, 0);
    if (func_003883C8(h + 6) == 0) {
        hit = 0;
    }
    if (hit != 0) {
        u8 *p = *(u8 **)(hit + 0x20);
        if (p != 0 && a != 0) {
            u8 *q = p;
            u8 *x;
            while (*(u8 **)(q + 0xB8) != 0) {
                q = *(u8 **)(q + 0xB8);
            }
            x = (*(u8 *(**)(void *))((u8 *)moby_class_interface(q) + 4))(q);
            if (x != 0 && (*(s32 (**)(void *, s32))(*(u8 **)(x + 0x14) + 0x1C))(x, *(s32 *)(a + 0x18)) != 0) {
                hit = 0;
                obj[0xA8] = 0xFF;
            }
        }
    }
    if (hit != 0) {
        base = *(f32 *)(hit + 0x2C);
        if (*(f32 *)(r + 0xA8) != 0.0f && *(u8 **)(hit + 0x20) != 0
            && *(s16 *)(obj + 0xAA) == *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA)) {
            *(f32 *)(hit + 0x2C) = base * *(f32 *)(r + 0xA8);
        }
        if (flag != 0) {
            *(f32 *)(hit + 0x2C) = *(f32 *)(hit + 0x2C) * *(f32 *)(r + 0xAC);
        }
    }
    if (*(s16 *)(h + 0x1C) == 8) {
        *(s16 *)(h + 0x1C) = 10;
    }
    dmg = moby_hit_damage_us(obj, hit);
    obj[0xA8] = 0xFF;
    if (enemy_ground_material_is_lethal(obj, r) != 0 || *(f32 *)(obj + 0x18) < *(f32 *)(r + 0x40)) {
        dmg = *(f32 *)h;
        hit = 0;
    }
    *(f32 *)h = *(f32 *)h - dmg;
    if (t21 != 0) {
        moby_bangles_break_by_health_us(obj, t21, h);
    }
    if (dmg == 0.0f) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if ((&unit_damage_stat_mobys_us)[i] == obj) {
            unit_damage_stat_table_us[i][h[0x17]] += (s32)(dmg * 32.0f);
        }
    }
    *(s16 *)(r + 0x70) = -1;
    if (hit != 0 && *(u8 **)(hit + 0x20) != 0) {
        *(s16 *)(r + 0x70) = (*(u8 **)(hit + 0x20) - moby_array_base_us) >> 8;
    }
    thr = 300;
    hp = (f32)*(s16 *)(h + 4) * *(f32 *)(r + 0x58);
    if (hp <= 0.0f) {
        thr = 90;
    }
    if (r[0x77] == 0 && thr < abs_asm(frame_counter_l40_us - *(s32 *)(r + 0x44)) && dmg < hp) {
        dmg = hp;
    }
    if (*(f32 *)h <= 0.0f) {
        lvl = 4;
    } else if ((f32)(s16)*(u16 *)(h + 4) * *(f32 *)(r + 0x5C) <= dmg) {
        lvl = 3;
    } else if ((f32)(s16)*(u16 *)(h + 4) * *(f32 *)(r + 0x58) <= dmg) {
        lvl = 2;
    } else if (dmg != 0.0f && r[0x77] == 0 && hit != 0 && *(u8 **)(hit + 0x20) != 0
               && *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x47) {
        lvl = 2;
    } else if (base != 0.0f) {
        lvl = 1;
    }
    if (flag != 0 && (u32)(lvl - 1) <= 2) {
        lvl = 6;
    }
    if (lvl == 0) {
        return 0;
    }
    if (*(u16 *)(r + 0x38) & 3) {
        return 0;
    }
    if (obj[0x95] == r[0x48] && lvl < 4) {
        if (r[0x75] != 0) {
            return 0;
        }
        if (r[0x1A] < 2) {
            return 0;
        }
    }
    if (hit != 0 && (*(s32 *)(hit + 0x30) & 1)) {
        *(vu0_q *)dir = *(vu0_q *)(hit + 0x10);
    } else {
        func_003886E8(dir, obj + 0xC0, -1.0f);
        dir[2] = 1.0f;
        dir[3] = 5627.925f;
    }
    if (func_003C0188(obj, r, dir, lvl, -1) != 0) {
        *(s32 *)(r + 0x44) = D_001D5A1C_sda;
        if (r[0x48] != 0xFF && r[0x48] != 0) {
            moby_set_state(obj, r[0x10], r[0x48]);
        } else if (r[0x10] != 0xFF && r[0x10] != 0) {
            moby_set_state(obj, r[0x10], -1);
        }
        r[0x1A] = 0;
    }
    func_L39_0067CF88_0053CFA0();
    return lvl;
}
/* localdecomp:end func_L40_0053CFA0 */
