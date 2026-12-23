#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00377C38 (src/levels/shared/L01_00377C38.c). */
#include "common.h"

/* localdecomp:start func_L01_00376B88 */
typedef int q128_77C38 __attribute__((mode(TI)));
#include "vu0.h"
typedef struct { f32 x, y, z, w; } HoloShieldVec4;
#include "structs/weapon.h"
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern u8 D_L01_001E2A40_00376B88[];
extern u8 sound_slots_base_us[];
extern u8 hero_us[];
typedef struct {
    u8 pad0[0x18];
    u8 *f18;
    u8 pad1[4];
    u8 f20[1];
} CollisionResult;
extern CollisionResult coll_result_us;
extern u8 light_slots_us[];
extern u8 game_camera_us[];
extern u8 hero_position_us[];
extern u8 item_xp_us[];
extern u8 *particle_type_textures_us[];
extern s32 level_custom_gravity_us;
extern s32 hero_max_health_us[4];
extern s32 ball_touched_mobys_us[];
void holo_shield_update_us(u8 *obj) {
    extern void blob_shadow_add(f32);
    extern void func_00388830(f32, void *, void *);
    extern f32 vec_distance_squared(void *, void *);
    extern s32 hero_ground_carry_check(void);
    extern void carry_pose_unless_flag(void *, void *, void *, void *);
    extern void func_00388BD0(void *, void *);
    extern void projectile_curve_update(void *, void *, s32);
    extern void projectile_gravity(void *, void *, f32);
    extern void light_remove(s32);
    extern void func_0039FB08(s32);
    extern s32 func_L01_0037B650_00376B88(s32);
    extern s32 func_003CE740(void *, void *, s32, void *, s32);
    extern s32 func_003CF790(void *, s32, void *, void *, f32);
    extern void moby_set_state(void *, s32, s32);
    extern void gravity_up(void *, void *);
    extern void func_003886E8(void *, void *, f32);
    extern void func_00388758(void *, void *, void *);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
    extern s32 func_003894E8(void *, f32);
    extern void draw_callback_add(void *, void *);
    extern void holo_unfold_sparks_us(void *, void *, void *);
    extern s32 func_L01_0037B618_00376B88(void);
    extern void func_L01_0037B5E0_00376B88(s32);
    extern s32 func_0039FE80(s32, s32, void *);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern f32 func_00388A28(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern s32 func_0037E208(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern s32 func_0037E1D8(s32);
    extern f32 func_0037E250(f32, f32);
    extern void func_003886C0(void *, void *, void *, f32);
    extern void func_003BDA38(void *, s32, void *);
    extern void lightning_bolt_spawn_us(void *, s32, void *, void *, s32);
    extern void holo_pulse_spawn(void *, void *, void *, f32);
    extern void target_claim(void *, void *, s32);
    extern s32 target_claimed_free(void *, void *);
    extern f32 *func_0037E0B8(void *);
    extern s32 func_00388398(void *);
    extern void target_claims_release(void *);
    extern void projectile_curve_release(void *);
    extern void func_003BD360(void *);
    extern void ReleaseDeadOrExpiredSlots(void *);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern u32 func_003894A0(u32, u32, f32);
    extern void func_003C26C8(void *);
    extern void holo_shield_flight_draw(void);
    extern void holo_wall_draw_v3(void);
    extern void holo_wall_draw_v1(void);
    extern void func_L01_00379780(void);
    extern void holo_hit_draw_v3(void);
    extern void holo_fold_draw_v3(void);
    extern void holo_fold_draw_v1(void);
    extern void holo_links_update_us(void *);
    extern void holo_drain_update_us(void);
    s32 wt;
    HoloShieldVec4 old_pos, p10, p20, p30, p40, hit[3];
    u8 *o;
    f32 *hp;
    u8 *v;
    u8 *hero;
    u8 *ht1;
    u8 *ht2;
    u8 *h0;
    u8 *h2;
    u8 *e2;
    u8 *h3;
    u8 *e3;
    u8 *pd;
    u8 *tgt;
    u8 *cls;
    u8 *prt;
    f32 x, y, z, a, rr, rr2;
    s32 n, i, j, k, idx, life, rint, r1, r2, count, skip_8598;
    s32 col;
    u8 *hl;
    u8 *hx;
    u8 *pp, *pq;
    s32 idx_c4, idx_d;
    u32 col_c3;
    u32 col_c4;
    u8 *o_b11;
    s32 i_b1;
    f32 *hp_b29;
    s32 count_b18;
    s32 r1_b15;
    s32 n_b9;
    s32 i_b2;
    s32 r2_c3;
    s32 life_c3;
    s32 rint_c3;
    s32 life_c3a;
    s32 life_c2;
    s32 j_c3;
    s32 i_c3;
    s32 n_c3a, n_c4a;
    s32 r1_c3, k_c3;
    f32 rr_c3, rr2_c3;
    s32 i_c2;
    s32 n_c5;
    u8 *prt_c2;

    v = *(u8 **)(obj + 0x68);
    idx = item_weapon_rows_us[0x67];
    wt = weapon_table_l01_us[idx].level;
    blob_shadow_add(0.7f);
    if (hero_ground_carry_check() != 0) {
        carry_pose_unless_flag(obj + 0x10, obj + 0x10, obj + 0xF0, obj + 0xF0);
        func_00388BD0(obj + 0xC0, obj + 0xF0);
        func_00388830(*(f32 *)(v + 0x18), obj + 0xD0, obj + 0xD0);
        func_00388830(*(f32 *)(v + 0x1C), obj + 0xE0, obj + 0xE0);
    }
    switch (obj[0x20]) {
    case 0:
        *(q128_77C38 *)&old_pos = *(q128_77C38 *)(obj + 0x10);
        projectile_curve_update(*(void **)(v + 0x60), v, 0);
        projectile_gravity(obj + 0x10, v, 0.00305555575f);
        vec_add_ab(obj + 0x10, v, obj + 0x10);
        if (*(f32 *)(obj + 0x10) < 2.0f || *(f32 *)(obj + 0x10) > 1021.0f || *(f32 *)(obj + 0x14) < 2.0f || *(f32 *)(obj + 0x14) > 1021.0f || *(f32 *)(obj + 0x18) < 2.0f || *(f32 *)(obj + 0x18) > 1021.0f) {
            s32 ci;
            u8 *co;
            if (*(s32 *)(v + 0x28) != -1) light_remove(*(s32 *)(v + 0x28));
            ci = *(s32 *)(v + 0x5C);
            *(s32 *)(v + 0x28) = -1;
            if (ci != -1) {
                co = sound_slots_base_us + ci * 0x80;
                if (*(u8 **)(co + 0xDC) == obj && co[0xD0] != 0) func_0039FB08(ci);
            }
            *(s32 *)(v + 0x5C) = -1;
            func_L01_0037B650_00376B88((s32)obj);
            if (wt >= 4) target_claims_release(obj);
            projectile_curve_release(*(void **)(v + 0x60));
            func_003BD360(obj);
            return;
        }
        *(s32 *)(v + 0x14) = *(s32 *)(v + 0x14) + 1;
        h0 = (u8 *)&hero_us;
        ht1 = *(u8 **)(h0 + 0x25C0);
        *(s32 *)(ht1 + 0x98) = 0;
        i = func_003CE740(&old_pos, obj + 0x10, 0x10, *(void **)(v + 0x58), 0);
        ht2 = *(u8 **)(h0 + 0x25C0);
        *(s32 *)(ht2 + 0x98) = *(s32 *)(*(u8 **)(ht2 + 0x24) + 0x10);
        if (i != 0) {
            tgt = coll_result_us.f18;
            if (tgt != 0) {
                cls = *(u8 **)(tgt + 0x24);
                if (cls == 0 || cls[0x46] != 5) {
                    *(q128_77C38 *)(v + 0x80) = *(q128_77C38 *)(tgt + 0x10);
                    *(u8 **)(v + 0x6C) = coll_result_us.f18;
                }
            }
            *(q128_77C38 *)(obj + 0x10) = *(q128_77C38 *)&old_pos;
            *(q128_77C38 *)(v + 0x70) = *(q128_77C38 *)&old_pos;
            gravity_up(obj + 0x10, &p10);
            func_003886E8(&p10, &p10, -0.25f);
            vec_add_ab(v + 0x70, v + 0x70, &p10);
            *(s32 *)(v + 0x14) = 0;
            moby_set_state(obj, 1, -1);
            if (level_custom_gravity_us != 0) {
                gravity_up(obj + 0x10, &p20);
                vec_sub_ab(&p30, D_L01_001E2A40_00376B88, obj + 0x10);
                func_00388830(1.0f, &p30, &p30);
                func_00388758(&p30, &p30, &p20);
                func_00388758(&p40, &p30, &p20);
                *(q128_77C38 *)(obj + 0xC0) = *(q128_77C38 *)&p40;
                *(q128_77C38 *)(obj + 0xD0) = *(q128_77C38 *)&p30;
                *(q128_77C38 *)(obj + 0xE0) = *(q128_77C38 *)&p20;
            }
            func_00388830(*(f32 *)(v + 0x18), obj + 0xD0, obj + 0xD0);
            func_00388830(*(f32 *)(v + 0x1C), obj + 0xE0, obj + 0xE0);
            *(q128_77C38 *)&p20 = *(q128_77C38 *)v;
            func_003886E8(&p20, &p20, 3.0f);
            p20.w = 5627.9248f;
            damage_info_fill(&hit[0], obj, 0x10000, 5.0f, &p20);
            ((u8 *)&hit[0])[0x18] = 0;
            ((u8 *)&hit[0])[0x19] = 1;
            *(u16 *)((u8 *)&hit[0] + 0x1A) = *(u16 *)(obj + 0xAA);
            func_003CF790(coll_result_us.f20, 0, obj, &hit[0], 1.0f);
        }
        if (*(s32 *)(v + 0x28) == -1) {
            *(s32 *)(v + 0x28) = light_add_floats(obj + 0x10, 5.0f, 0.0f, 0.125f, 0.25f, 0.5f);
        } else {
            u8 *lo = light_slots_us + *(s32 *)(v + 0x28) * 32;
            *(q128_77C38 *)(lo + 0x10) = *(q128_77C38 *)(obj + 0x10);
            *(f32 *)(lo + 0x1C) = 5.0f;
            *(f32 *)(lo + 0x0) = 0.125f;
            *(f32 *)(lo + 0x4) = 0.25f;
            *(f32 *)(lo + 0x8) = 0.5f;
            *(s32 *)(lo + 0xC) = 0;
        }
        *(q128_77C38 *)&p10 = *(q128_77C38 *)(obj + 0x10);
        p10.w = 4.0f;
        if (func_003894E8(&p10, 80.0f) < 0) goto tail;
        draw_callback_add(holo_shield_flight_draw, obj);
        *(q128_77C38 *)&p20 = *(q128_77C38 *)(obj + 0x10);
        holo_unfold_sparks_us(obj, &p20, &old_pos);
        goto tail;
    case 1:
        if (func_L01_0037B618_00376B88() == 0) func_L01_0037B5E0_00376B88((s32)obj);
        *(s32 *)(v + 0x44) = 0;
        *(s32 *)(v + 0x48) = 0;
        *(s32 *)(v + 0x4C) = 0;
        *(s32 *)(v + 0x34) = 0;
        *(s32 *)(v + 0x38) = 0;
        *(s32 *)(v + 0x3C) = 0;
        *(s32 *)(v + 0x40) = 0;
        func_0039FE80(2, 0, obj);
        moby_set_state(obj, 2, -1);
        goto tail;
    case 2:
        h2 = (u8 *)&hero_us;
        e2 = game_camera_us;
        for (i_c2 = 0; i_c2 < 4; i_c2++) {
            a = func_00388A28(*(f32 *)(h2 + 0x80) - *(f32 *)(e2 + 0x140),
                              *(f32 *)(h2 + 0x84) - *(f32 *)(e2 + 0x144));
            rand_range_signed(1.0f, 2.0f);
            p10.x = *(f32 *)(obj + 0x10) + rand_range_signed(0.0f, 0.15f);
            p10.y = *(f32 *)(obj + 0x14) + rand_range_signed(0.0f, 0.15f);
            p10.z = *(f32 *)(obj + 0x18);
            a = func_00389380(a, rand_range_signed(0.0f, -6.2831855f));
            p20.x = func_00388960(a) * 0.0500000045f;
            p20.y = func_00388978(a) * 0.0500000045f;
            p20.z = 0.0f;
            life_c2 = func_0037E208(10, 30);
            rint = func_0037E208(-2, -4);
            prt_c2 = particle_spawn_sprite(&p10, &p20, life_c2, 0x804020, rint, 0x7F, 0, 210000.0f, 84000.0f, 0.00166666671f, 0);
            if (prt_c2 != 0) {
                prt_c2[2] = *particle_type_textures_us[23];
                prt_c2[3] = func_0037E1D8(8) != 0 ? 0x48 : 0x44;
            }
        }
        if (*(f32 *)(obj + 0x10) < 2.0f || *(f32 *)(obj + 0x10) > 1021.0f || *(f32 *)(obj + 0x14) < 2.0f || *(f32 *)(obj + 0x14) > 1021.0f || *(f32 *)(obj + 0x18) < 2.0f || *(f32 *)(obj + 0x18) > 1021.0f) {
            s32 ci;
            u8 *co;
            if (*(s32 *)(v + 0x28) != -1) light_remove(*(s32 *)(v + 0x28));
            ci = *(s32 *)(v + 0x5C);
            *(s32 *)(v + 0x28) = -1;
            if (ci != -1) {
                co = sound_slots_base_us + ci * 0x80;
                if (*(u8 **)(co + 0xDC) == obj && co[0xD0] != 0) func_0039FB08(ci);
            }
            *(s32 *)(v + 0x5C) = -1;
            func_L01_0037B650_00376B88((s32)obj);
            projectile_curve_release(*(void **)(v + 0x60));
            func_003BD360(obj);
            return;
        }
        if (*(s32 *)(v + 0x28) == -1) {
            *(s32 *)(v + 0x28) = light_add_floats(obj + 0x10, 5.0f, 0.0f, 0.125f, 0.25f, 0.5f);
        } else {
            u8 *lo = light_slots_us + *(s32 *)(v + 0x28) * 32;
            *(q128_77C38 *)(lo + 0x10) = *(q128_77C38 *)(obj + 0x10);
            *(f32 *)(lo + 0x1C) = 5.0f;
            *(f32 *)(lo + 0x0) = 0.125f;
            *(f32 *)(lo + 0x4) = 0.25f;
            *(f32 *)(lo + 0x8) = 0.5f;
            *(s32 *)(lo + 0xC) = 0;
        }
        if (*(f32 *)(v + 0x18) >= 2.0f && *(f32 *)(v + 0x1C) >= 1.2f) {
            moby_set_state(obj, 3, -1);
        } else {
            if (*(f32 *)(v + 0x1C) < 1.2f) {
                *(f32 *)(v + 0x18) = *(f32 *)(v + 0x18) + 0.06f;
                *(f32 *)(v + 0x1C) = *(f32 *)(v + 0x1C) + 0.04f;
            } else {
                *(f32 *)(v + 0x18) = *(f32 *)(v + 0x18) + 0.06f;
            }
            func_00388830(*(f32 *)(v + 0x18), obj + 0xD0, obj + 0xD0);
            func_00388830(*(f32 *)(v + 0x1C), obj + 0xE0, obj + 0xE0);
            gravity_up(obj + 0x10, &p10);
            func_003886E8(&p10, &p10, 0.032f);
            vec_add_ab(obj + 0x10, obj + 0x10, &p10);
        }
        *(q128_77C38 *)&p10 = *(q128_77C38 *)(obj + 0x10);
        p10.w = 4.0f;
        if (func_003894E8(&p10, 80.0f) < 0) goto tail;
        if (wt >= 2) draw_callback_add(holo_wall_draw_v3, obj);
        else draw_callback_add(holo_wall_draw_v1, obj);
        *(q128_77C38 *)&p20 = *(q128_77C38 *)(obj + 0x10);
        holo_unfold_sparks_us(obj, &p20, &old_pos);
        goto tail;
    case 3:
        n_c3a = *(s32 *)(v + 0x14) + 1;
        *(s32 *)(v + 0x14) = n_c3a;
        if (n_c3a >= 901 || *(s16 *)(v + 0x26) == 0 || vec_distance_squared(obj + 0x10, hero_position_us) > 1225.0f) {
            *(s32 *)(v + 0x14) = 0;
            moby_set_state(obj, 5, -1);
        }
        if (sound_slot_active_for_moby(obj, *(s32 *)(v + 0x5C)) == 0) *(s32 *)(v + 0x5C) = func_0039FE80(0, 4, obj);
        *(q128_77C38 *)&p10 = *(q128_77C38 *)(obj + 0x10);
        p10.w = 4.0f;
        if (func_003894E8(&p10, 80.0f) < 0) goto tail;
        h3 = (u8 *)&hero_us;
        e3 = game_camera_us;
        for (i_c3 = 0; i_c3 < 2; i_c3++) {
            a = func_00388A28(*(f32 *)(h3 + 0x80) - *(f32 *)(e3 + 0x140),
                              *(f32 *)(h3 + 0x84) - *(f32 *)(e3 + 0x144));
            rand_range_signed(1.0f, 2.0f);
            p20.x = *(f32 *)(v + 0x70) + rand_range_signed(0.0f, 0.15f);
            p20.y = *(f32 *)(v + 0x74) + rand_range_signed(0.0f, 0.15f);
            p20.z = *(f32 *)(v + 0x78);
            a = func_00389380(a, rand_range_signed(0.0f, -6.2831855f));
            p30.x = func_00388960(a) * 0.0833333358f;
            p30.y = func_00388978(a) * 0.0833333358f;
            p30.z = 0.0f;
            life_c3a = func_0037E208(10, 30);
            rint_c3 = func_0037E208(-2, -4);
            prt = particle_spawn_sprite(&p20, &p30, life_c3a, 0x804020, rint_c3, 0x5F, 0, 210000.0f, 84000.0f, 0.0f, 0);
            if (prt != 0) prt[2] = *particle_type_textures_us[23];
        }
        if (wt > 0) {
            n = *(s16 *)(v + 0x24);
            if (n >= 5) n = 4;
            col_c3 = 0x204080;
            if (wt == 1) {
                col_c3 = 0x804020;
                n = 1;
            }
            for (j_c3 = 0; j_c3 < n; j_c3++) {
                r1_c3 = (s32)rand_range_signed(2.0f, 5.0f);
                r2_c3 = func_0037E208(1, 12);
                k_c3 = r2_c3 + 1;
                if (r2_c3 == 12) k_c3 = 1;
                func_003BDA38(obj, r2_c3, &p40);
                func_003BDA38(obj, k_c3, &hit[0]);
                rr_c3 = func_0037E250(0.0f, 1.0f);
                func_003886C0(&p20, &p40, &hit[0], rr_c3);
                vec_sub_ab(&p30, obj + 0x10, &p20);
                rr_c3 = func_0037E250(1.5f, 2.0f);
                func_00388830(rr_c3 * 0.0166666675f, &p30, &p30);
                life_c3 = func_0037E208(20, 25);
                rr2_c3 = func_0037E250(0.04f, 0.06f);
                particle_spawn_sprite(&p20, &p30, life_c3, col_c3, r1_c3, 0, 0x7F, 23100.0f, rr2_c3 * 210000.0f, 0.0f, 6);
            }
        }
        if (wt >= 2) draw_callback_add(holo_wall_draw_v3, obj);
        else draw_callback_add(holo_wall_draw_v1, obj);
        if (wt >= 4) ReleaseDeadOrExpiredSlots(obj);
        goto tail;
    case 4:
        n_c4a = *(s32 *)(v + 0x14) + 1;
        *(s32 *)(v + 0x14) = n_c4a;
        if (n_c4a >= 901) {
            *(s32 *)(v + 0x14) = 0;
            moby_set_state(obj, 5, -1);
        }
        if (*(s32 *)(v + 0x30) == 30) {
            idx_c4 = item_weapon_rows_us[0x67];
            pp = (u8 *)weapon_table_l01_us;
            r1_b15 = pp[idx_c4 * 0xF0 + 1] + 0x67;
            pd = item_xp_us;
            *(s32 *)(pd + 0x19C) = *(s32 *)(pd + 0x19C) +
                (*(s32 *)(pp + r1_b15 * 0xF0 + 0x68) << 5) / 150;
            *(u16 *)(v + 0x24) = *(u16 *)(v + 0x24) + 1;
            n_b9 = *(u16 *)(v + 0x26) - *(u16 *)(v + 0x54);
            *(s16 *)(v + 0x26) = n_b9;
            if ((s32)(n_b9 << 16) < 0) *(s16 *)(v + 0x26) = 0;
            func_0039FE80(1, 0, obj);
        }
        if (wt >= 4 && *(s32 *)(v + 0x30) % 10 == 0) {
            o_b11 = (u8 *)&hero_us;
            count_b18 = func_003CF790(obj + 0x10, 1, *(void **)(o_b11 + 0x25C0), 0, 16.0f);
            hl = (u8 *)&hero_us;
            for (i_b1 = 0; i_b1 < count_b18; i_b1++) {
                o_b11 = (u8 *)ball_touched_mobys_us[i_b1];
                hp_b29 = func_0037E0B8(o_b11);
                if (o_b11 == *(u8 **)(hl + 0x25C0)) continue;
                if (o_b11 == 0) continue;
                if (o_b11[0x20] == 0xFE) continue;
                if (o_b11[0x20] == 0xFD) continue;
                cls = *(u8 **)(o_b11 + 0x24);
                if (cls == 0) continue;
                if (cls[0x46] != 5) continue;
                if (!(*(u16 *)(o_b11 + 0x34) & 0x1000)) continue;
                if (target_claimed_free(obj, o_b11) == 0) continue;
                if (hp_b29 == 0) continue;
                if (!(0.0f < *hp_b29)) continue;
                if (*(u16 *)(o_b11 + 0x34) & 2) continue;
                gravity_up(obj + 0x10, &p10);
                func_00388830(hp_b29[4], &p10, &p10);
                vec_add_ab(&p10, o_b11 + 0x10, &p10);
                vec_sub_ab(&p20, &p10, obj + 0x10);
                func_00388830(1.25f, &p20, &p20);
                target_claim(obj, o_b11, 0x23);
                pq = (u8 *)weapon_table_l01_us;
                idx_d = item_weapon_rows_us[0x67];
                *(q128_77C38 *)&p30 = *(q128_77C38 *)(obj + 0x10);
                holo_pulse_spawn(obj, &p30, &p20,
                    0.25f * *(f32 *)(pq + idx_d * 0xF0 + 0x6C));
                break;
            }
        } else if ((u32)(wt - 2) < 2 && *(s32 *)(v + 0x30) == 15) {
            hx = (u8 *)&hero_us;
            count = func_003CF790(obj + 0x10, 1, *(void **)(hx + 0x25C0), 0, 7.5f);
            for (i_b2 = 0; i_b2 < count; i_b2++) {
                o = (u8 *)ball_touched_mobys_us[i_b2];
                hp = func_0037E0B8(o);
                hl = (u8 *)&hero_us;
                if (o == *(u8 **)(hl + 0x25C0)) continue;
                if (o == 0) continue;
                if (o[0x20] == 0xFE) continue;
                if (o[0x20] == 0xFD) continue;
                cls = *(u8 **)(o + 0x24);
                if (cls == 0) continue;
                if (cls[0x46] != 5) continue;
                if (!(*(u16 *)(o + 0x34) & 0x1000)) continue;
                if (hp == 0) continue;
                if (!(0.0f < *hp)) continue;
                if (*(u16 *)(o + 0x34) & 2) continue;
                gravity_up(obj + 0x10, &p10);
                func_00388830(hp[4], &p10, &p10);
                vec_add_ab(&p10, o + 0x10, &p10);
                vec_sub_ab(&p20, &p10, obj + 0x10);
                func_00388830(1.0f, &p20, &p20);
                lightning_bolt_spawn_us(o, 0x804020, &p10, obj, 0);
                *(u16 *)(v + 0x24) = 0;
                break;
            }
        }
        if (func_00388398(v + 0x30) != 0) {
            func_0039FE80(2, 0, obj);
            moby_set_state(obj, 2, -1);
            *(s32 *)(v + 0x40) = 0;
            *(s32 *)(v + 0x30) = 30;
        }
        *(q128_77C38 *)&p10 = *(q128_77C38 *)(obj + 0x10);
        p10.w = 4.0f;
        if (func_003894E8(&p10, 80.0f) < 0) goto tail;
        if (wt > 0) {
            n = *(s16 *)(v + 0x24);
            if (n >= 5) n = 4;
            col_c4 = 0x204080;
            if (wt == 1) {
                col_c4 = 0x804020;
                n = 1;
            }
            for (j = 0; j < n; j++) {
                r1 = (s32)rand_range_signed(2.0f, 5.0f);
                r2 = func_0037E208(1, 12);
                k = r2 + 1;
                if (r2 == 12) k = 1;
                func_003BDA38(obj, r2, &p40);
                func_003BDA38(obj, k, &hit[0]);
                rr = func_0037E250(0.0f, 1.0f);
                func_003886C0(&p20, &p40, &hit[0], rr);
                vec_sub_ab(&p30, obj + 0x10, &p20);
                rr = func_0037E250(1.5f, 2.0f);
                func_00388830(rr * 0.0166666675f, &p30, &p30);
                life = func_0037E208(20, 25);
                rr2 = func_0037E250(0.04f, 0.06f);
                particle_spawn_sprite(&p20, &p30, life, col_c4, r1, 0, 0x7F, 23100.0f, rr2 * 210000.0f, 0.0f, 6);
            }
        }
        if (wt >= 2) draw_callback_add(holo_hit_draw_v3, obj);
        else draw_callback_add(func_L01_00379780, obj);
        goto tail;
    case 5:
        n_c5 = *(s32 *)(v + 0x14) + 1;
        *(s32 *)(v + 0x14) = n_c5;
        if (n_c5 >= 21) {
            s32 ci;
            u8 *co;
            if (*(s32 *)(v + 0x28) != -1) light_remove(*(s32 *)(v + 0x28));
            ci = *(s32 *)(v + 0x5C);
            *(s32 *)(v + 0x28) = -1;
            if (ci != -1) {
                co = sound_slots_base_us + ci * 0x80;
                if (*(u8 **)(co + 0xDC) == obj && co[0xD0] != 0) func_0039FB08(ci);
            }
            *(s32 *)(v + 0x5C) = -1;
            func_L01_0037B650_00376B88((s32)obj);
            if (wt >= 4) target_claims_release(obj);
            projectile_curve_release(*(void **)(v + 0x60));
            func_003BD360(obj);
            return;
        }
        if (wt >= 2) draw_callback_add(holo_fold_draw_v3, obj);
        else draw_callback_add(holo_fold_draw_v1, obj);
        goto tail;
    default:
        goto tail;
    }
tail:
    if (obj[0x20] == 3 && *(s32 *)(v + 0x14) >= 0x295) {
        *(f32 *)(v + 0x68) = func_00389380(*(f32 *)(v + 0x68), 0.069813177f);
        rr = func_00388978(*(f32 *)(v + 0x68)) * 0.5f + 0.5f;
        col = func_003894A0(0x7F808080, 0x7F103080, rr);
        { s32 cb = (col >> 16) & 0xFF; s32 cg = (col >> 8) & 0xFF; moby_set_colour(obj, col & 0xFF, cg, cb); }
    }
    if (*(u8 **)(v + 0x6C) != 0 && hero_ground_carry_check() == 0) {
        vec_sub_ab(&p10, *(u8 **)(v + 0x6C) + 0x10, v + 0x80);
        *(q128_77C38 *)(v + 0x80) = *(q128_77C38 *)(*(u8 **)(v + 0x6C) + 0x10);
        vec_add_ab(obj + 0x10, obj + 0x10, &p10);
    }
    if (wt > 0 && *(s16 *)(v + 0x26) > 0 && *(s32 *)(hero_us + 0x2850) < hero_max_health_us[0]) {
        holo_links_update_us(obj);
        draw_callback_add(holo_drain_update_us, obj);
    }
    rr = *(f32 *)(v + 0x18);
    a = *(f32 *)(obj + 0x2C);
    obj[0xA8] = 0xFF;
    *(f32 *)(obj + 0x2C) = rr * a;
    *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
    func_003C26C8(obj);
    *(f32 *)(obj + 0x2C) = a;
    *(s32 *)(obj + 0x98) = 0;
    return;
}
/* localdecomp:end func_L01_00376B88 */
