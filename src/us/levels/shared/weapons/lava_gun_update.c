#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003041A0 (src/levels/shared/L01_003041A0.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00303F88 */
typedef struct {
    u8 p0[1];
    u8 b1;
    u8 p2[0x6A];
    f32 f6C;
    u8 p70[0x80];
} LavaGunWeaponRow;
typedef struct {
    vu0_v4 v;
    u8 p10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 p1C[4];
    s32 w20;
} LavaGunHit;
typedef struct {
    u8 p0[0x30];
    s32 w30;
    u8 p34[0xC];
} Ent40A_003041A0;
typedef struct {
    u8 p0[0x38];
    s32 w38;
    u8 p3C[4];
} LavaStreamPoint;
typedef struct {
    u8 p0[0x514];
    s32 w514;
    u8 p518[0x530 - 0x518];
} LavaPoolSlot;
typedef struct {
    u8 p0[0x80];
} LavaGunSoundSlot;
typedef struct {
    vu0_q q0;
    vu0_q q10;
    u8 p20[0x14];
    s32 w34;
    s32 w38;
    s32 w3C;
    s32 w40;
    s32 w44;
    s32 w48;
    u8 p4C[4];
    f32 f50;
    s32 w54;
    f32 f58;
    f32 f5C;
    s32 w60;
    s32 w64;
    s32 w68;
} LavaGunVars;
typedef struct {
    u8 p0[0xBD8];
    s32 wBD8;
    u8 pBDC[0x1210 - 0xBDC];
    s32 w1210;
    u8 p1214[0x1224 - 0x1214];
    s32 w1224;
    u8 p1228[0x1430 - 0x1228];
    u8 *w1430;
    u8 p1434[0x25C0 - 0x1434];
    u8 *w25C0;
    s32 w25C4;
    u8 p25C8[0x25ED - 0x25C8];
    u8 b25ED;
    u8 p25EE[0x28BC - 0x25EE];
    s32 w28BC;
} LavaGunHeroView;
typedef struct {
    u8 p0[0x1A0];
    s32 w1A0;
    s32 w1A4;
} LavaGunPadView;
extern u8 item_weapon_rows_us[];
extern u8 item_flags_us[];
extern LavaGunWeaponRow weapon_table_l01_us[];
extern LavaGunHeroView hero_us;
extern LavaGunSoundSlot sound_slots_base_us[];
extern LavaGunPadView *hero_pad_us;
extern s32 level_custom_gravity_us;
extern s32 game_mode_current_us;
extern u8 *ball_touched_mobys_us[];
extern Ent40A_003041A0 *D_L01_001DC600;
extern LavaStreamPoint *lava_stream_points_us;
extern LavaPoolSlot *lava_pools_us;
__asm__(".extern D_L01_001DC600, 4");
__asm__(".extern D_L01_001DC604, 4");
__asm__(".extern D_L01_001DC608, 4");
extern s32 func_00388398(void *);
extern void func_003886E8(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern void func_003888C8(void *, void *, void *);
extern void func_00389158(void *, void *, void *, f32);
extern void func_003BDA38(void *, s32, void *);
extern void func_0039FB08(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern u8 *entity_slot_data(s32, s32);
extern s32 lava_gun_align_16(s32);
extern void projectile_curve_release(s32);
extern void game_spring(void *, void *, f32, f32, f32, f32);
extern void ammo_use(s32, s32);
extern s32 ammo_get(s32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void func_L01_004FC518_00303F88(s32, s32);
extern void aim_at_target(void *, void *, void *, f32);
extern void lava_stream_add(void *, void *, void *, s32);
extern void lava_stream_update_us(void *);
extern void lava_stream_tail_effects(void *);
extern void lava_pools_update_us(void *);
extern void draw_callback_add(void *, void *);
extern void lava_stream_draw(void *);

void lava_gun_update_us(u8 *m) {
    vu0_v4 vec;
    vu0_v4 v;
    LavaGunHit info;
    s32 out;
    s32 j;
    s32 n;
    u8 *mc;
    LavaGunVars *p;
    LavaStreamPoint *x;
    u8 *row;
    s32 i;
    s32 ok;
    s32 idx;

    i = 0;
    p = *(LavaGunVars **)(m + 0x68);
    func_00388398(&p->w68);
    if ((weapon_table_l01_us + item_weapon_rows_us[0x11])->b1 >= 2) {
        item_flags_us[0x11] |= 0x20;
    }
    if (hero_us.w1224 == 3) {
        if (lava_stream_points_us != 0) {
            for (; i < 0x23; i++) {
                x = &lava_stream_points_us[i];
                if (x->w38 >= 0) {
                    projectile_curve_release(x->w38);
                    x->w38 = -1;
                }
            }
        }
    }
    if (m[0x20] == 0) {
        p->w34 = AcquireEntitySlot(m, 0, &out);
        lava_pools_us = (LavaPoolSlot *)entity_slot_data(*(s16 *)(m + 0xAA), p->w34);
        D_L01_001DC600 = (Ent40A_003041A0 *)lava_gun_align_16((s32)lava_pools_us + 0x33E0);
        lava_stream_points_us = (LavaStreamPoint *)lava_gun_align_16((s32)D_L01_001DC600 + 0x1F40);
        for (i = 0; i < 0x7D; i++) {
            D_L01_001DC600[i].w30 = 1;
        }
        for (i = 0; i < 10; i++) {
            lava_pools_us[i].w514 = 0;
        }
        for (i = 0; i < 0x23; i++) {
            lava_stream_points_us[i].w38 = -1;
        }
        p->w3C = 0;
        p->w48 = 0;
        p->w40 = 0;
        p->w44 = 0;
        p->w54 = 0;
        p->f50 = 0;
        p->f58 = 0;
        p->f5C = 0;
        p->w60 = 0;
        p->w64 = 0;
        m[0x20] = 1;
        p->w38 = -1;
    }
    if (hero_us.w1224 == 3) {
        idx = p->w38;
        if (idx != -1) {
            row = (u8 *)&sound_slots_base_us[idx];
            if (*(u8 **)(row + 0xDC) == m && row[0xD0] != 0) {
                func_0039FB08(idx);
            }
        }
        p->w38 = -1;
        return;
    }
    func_003BDA38(m, 0, p);
    ok = 1;
    if (hero_us.w25C4 == 0x1D) {
        if (func_00388398(&hero_us.w28BC) == 0) {
            ok = 0;
        }
    } else {
        hero_us.w28BC = 40;
    }
    if ((hero_pad_us->w1A0 & hero_us.w1210) != 0 && ok != 0 && ammo_get(-1) != 0 &&
        hero_us.b25ED == 0) {
        game_spring(&p->f50, &p->w54, 10.0f, 0.0075f, 0.002f, 10.0f);
        if (p->w60 % 10 == 0) {
            ammo_use(-1, 1);
        }
        p->w60 = p->w60 + 1;
        if (sound_slot_active_for_moby(m, p->w38) == 0) {
            p->w38 = func_0039FE80(0, 4, m);
        }
        n = func_003CF790(p, 0x10, m, 0, 0.5f);
        if (n != 0 && p->w68 == 0) {
            if ((weapon_table_l01_us + item_weapon_rows_us[0x11])->b1 >= 4) {
                p->w68 = 8;
                class_sound_play(1, 0, m, 0xC59);
            } else {
                p->w68 = 8;
                class_sound_play(1, 0, m, 0x5C9);
            }
        }
        mc = m + 0xC0;
        for (j = 0; j < n; j++) {
            if (ball_touched_mobys_us[j] != hero_us.w25C0) {
                vec_sub_ab(&v, ball_touched_mobys_us[j] + 0x10, m + 0x10);
                func_00388830(&v, &v, 1.0f);
                func_00388830(&info, &info, 1.0f);
                if ((weapon_table_l01_us + item_weapon_rows_us[0x11])->b1 >= 4) {
                    damage_info_fill(&info, m, 0x11010000, (weapon_table_l01_us + item_weapon_rows_us[0x11])->f6C, &v);
                } else {
                    damage_info_fill(&info, m, 0x01110000, (weapon_table_l01_us + item_weapon_rows_us[0x11])->f6C, &v);
                }
                info.v = *(vu0_v4 *)&v;
                info.v.w = 5627.925f;
                info.w20 = 1;
                info.b18 = 9;
                info.b19 = 1;
                info.h1A = *(u16 *)(ball_touched_mobys_us[j] + 0xAA);
                damage_queue(ball_touched_mobys_us[j], &info);
                if (p->w68 == 0) {
                    if ((weapon_table_l01_us + item_weapon_rows_us[0x11])->b1 >= 4) {
                        p->w68 = 8;
                        class_sound_play(1, 0, m, 0xC59);
                    } else {
                        p->w68 = 8;
                        class_sound_play(1, 0, m, 0x5C9);
                    }
                }
            }
        }
    } else {
        idx = p->w38;
        if (idx != -1) {
            row = (u8 *)&sound_slots_base_us[idx];
            if (*(u8 **)(row + 0xDC) == m && row[0xD0] != 0) {
                func_0039FB08(idx);
            }
        }
        p->w38 = -1;
        if ((hero_pad_us->w1A4 & hero_us.w1210) != 0 && ammo_get(-1) == 0 && hero_us.b25ED == 0) {
            func_0039FE80(2, 0, m);
        }
        mc = m + 0xC0;
        game_spring(&p->f50, &p->w54, 0.0f, 0.06f, 0.01f, 0.125f);
        p->w60 = 0;
    }
    if (hero_us.w25C4 == 1) {
        func_L01_004FC518_00303F88(0x1D, 1);
    }
    func_003BDA38(m, 0, p);
    qzero(&vec);
    vec.y = -1.0f;
    func_003888C8(&vec, &vec, mc);
    vec.z = vec.z + 0.02f;
    func_00388830(&vec, &vec, p->f50 * 0.05f);
    if (hero_us.w1430 != 0) {
        hero_us.wBD8 = (s32)hero_us.w1430;
        aim_at_target(hero_us.w1430, p, &vec, p->f50 * 0.05f);
        if (level_custom_gravity_us != 0) {
            func_003886E8(&v, m + 0xE0, 0.02f);
            vec_add_ab(&vec, &vec, &v);
        } else {
            vec.z = vec.z + 0.02f;
        }
    }
    p->q10 = p->q0;
    if (hero_us.w25C4 != 0) {
        func_00389158(&vec, &vec, hero_us.w25C0 + 0xD0, -0.09817477f);
    }
    if (p->f50 != 0.0f) {
        lava_stream_add(m, p, &vec, 40);
    }
    p->f58 = p->f58 - 0.1f;
    if (p->f58 <= -8.0f) {
        p->f58 = p->f58 + 8.0f;
    }
    p->f5C = p->f5C - 0.025f;
    if (p->f5C <= -8.0f) {
        p->f5C = p->f5C + 8.0f;
    }
    if (p->f50 != 0.0f) {
        lava_stream_update_us(m);
        lava_stream_tail_effects(m);
    } else {
        p->w44 = 0;
        p->w3C = 0;
        p->w48 = 0;
        p->w40 = 0;
    }
    lava_pools_update_us(m);
    if (game_mode_current_us != 2 && m[0x31] != 0) {
        draw_callback_add(lava_stream_draw, m);
    }
}
/* localdecomp:end func_L01_00303F88 */
