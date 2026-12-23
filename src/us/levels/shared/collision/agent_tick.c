#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003C1978 (src/levels/shared/L01_003BE598.c). */
#include "common.h"
#include "vu0.h"

typedef int s128_3C1EE0 __attribute__((mode(TI)));
typedef struct { u8 pad[0x20]; u8 b20; } M_3C1EE0;
typedef struct { u8 pad[0x68]; u8 *w68; } Moby_003BD218;
typedef struct {
    u8 pad0;
    u8 unk1;
    u8 pad2[106];
    f32 unk6C;
    u8 pad70[128];
} VendorPricedRow;
extern s32 agent_on_gravity_surface(Moby_003BD218 *);
extern s32 coll_sphere_push(void *, s32, s32, f32);
extern u8 *agent_comet_spawn(void *, s32, void *, void *, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void agent_jets_emit_us(M_3C1EE0 *);
extern s32 func_003CE740(void *, void *, s32, void *, s32);

/* localdecomp:start func_L01_003C0128 */
extern s32 D_L01_001DFBC0_003C0128;
extern s32 agents_out_count_us;
extern s32 agent_slots_us[2];
extern s32 agent_shared_ammo_us;

extern u8 *D_L01_001EAA98_003C0128[];
extern u8 item_weapon_rows_us[];
extern VendorPricedRow weapon_table_l01_us[];
extern u8 sound_slots_base_us[];
typedef struct { u8 pad[0x25C0]; u8 *moby; } HeroMobyRef;
extern HeroMobyRef D_001A4BE0_003C0128;
typedef struct { s32 w[5]; } Blob20_003C1978;
extern u8 ship_ramp_extend_from_angle[];
extern s32 level_custom_gravity_get(void);
extern void agent_lists_reset(void);
extern void blob_shadow_add(void *, f32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern void ReleaseDeadOrExpiredSlots(void *);
extern void agent_end(u8 *);
extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
extern u8 *target_search_level(void *, s32, f32, f32, f32, f32);
extern s32 target_claimed_free(void *, void *);
extern void target_claim(void *, void *, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_0039FB08(s32);
extern void draw_callback2_add(void *, void *);
extern void agent_glows_draw(M_3C1EE0 *);
extern s32 func_00388398(void *);
extern void func_003BDA38(M_3C1EE0 *, s32, s128_3C1EE0 *);
extern void target_mark_draw(void *, void *, s32);
extern f32 func_0037E250(f32, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_0039FE80(s32, s32, u8 *);
extern void *enemy_bullet_spawn(void *, void *, void *, s32, f32);
extern u8 *small_missile_spawn_us(void *, void *, u8, u8, u8, u8, u16, f32, f32, f32, f32, void *, s32, s32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_003887A0(void *);
extern s32 func_003894E8(void *, f32);
extern s32 sound_slot_active_for_moby(s32, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
s32 agent_tick_us(void *arg0) {
    u8 *m = arg0;
    u8 *v = *(u8 **)(m + 0x68);
    u8 *t;
    u8 *o2;
    u8 *ta;
    u8 *tb;
    u8 *p;
    u8 *o;
    s32 lvl, st, b, idx, h;
    u8 *gs;
    VendorPricedRow *tbl;
    vu0_v4 q, sc[2], dv, dv2, out70;
    f32 ang;
    if (v == 0) {
        return 1;
    }
    if (D_L01_001DFBC0_003C0128 < 6) {
        agent_lists_reset();
    }
    if (!agent_on_gravity_surface((Moby_003BD218 *)m) && !level_custom_gravity_get()) {
        blob_shadow_add(m, 0.3f);
    }
    if (hero_ground_carry_check()) {
        agents_out_count_us = 0;
        vec_copy_unless_flag(m + 0x10, m + 0x10);
    }
    ReleaseDeadOrExpiredSlots(D_001A4BE0_003C0128.moby);
    /* revalidate the stored target and, when it is the shared target, finish it */
    if (*(u8 **)(v + 0x140) != 0) {
        {
        u8 *tr = *(u8 **)(v + 0x140);
        if ((*(u16 *)(tr + 0x34) & 2) || tr[0x20] == 0xFE || tr[0x20] == 0xFD || tr[0x31] == 0 || *(u8 **)(tr + 0x24) == 0 || (*(u8 **)(tr + 0x24))[0x46] != 5 || *(s16 *)(tr + 0xAA) == 0x1A17 || *(s16 *)(tr + 0xAA) == 0x1B27 || *(s16 *)(tr + 0xAA) == 0x1AE6 || *(s16 *)(tr + 0xAA) == 0x107E || *(s16 *)(tr + 0xAA) == 0x1D87) {
            *(u8 **)(v + 0x140) = 0;
        }
        }
        if (*(u8 **)(v + 0x140) != 0) {
            u8 *pos = m + 0x10;
            q = *(vu0_v4 *)pos;
            q.z += 0.3f;
            if (coll_sphere_push(&q, 1, (s32)m, 1.0f) && D_L01_001EAA98_003C0128[0] == *(u8 **)(v + 0x140) &&
                *(s16 *)(D_L01_001EAA98_003C0128[0] + 0xAA) != 0x1A17) {
                h = *(s16 *)(v + 0x15C);
                if (h != -1) {
                    agent_slots_us[h] = 0;
                }
                if (weapon_table_l01_us[item_weapon_rows_us[0x57]].unk1 != 0) {
                    if (weapon_table_l01_us[item_weapon_rows_us[0x57]].unk1 < 4) {
                        o = agent_comet_spawn(m, *(s32 *)(v + 0x308), pos, D_001A4BE0_003C0128.moby + 0xC0, 1, 0);
                        if (o != 0) {
                            *(s32 *)(o + 0xB8) = *(s32 *)(m + 0xB8);
                        }
                    }
                }
                agent_end(m);
                return 1;
            }
        }
    }
    st = m[0x20];
    if (st == 5 || st == 0xF || st == 0xD) {
        goto blockD;
    }
    if (st == 0xB || *(s32 *)(v + 0x13C) != 0) {
        goto blockD;
    }
    /* look for a new target */
    if (level_custom_gravity_get() || agent_on_gravity_surface((Moby_003BD218 *)m)) {
        *(Blob20_003C1978 *)sc = *(Blob20_003C1978 *)ship_ramp_extend_from_angle;
        *(u8 **)(v + 0x140) = gun_aim_target(m + 0x10, m + 0xC0, 6.2831855f, 6.2831855f, 20.0f, &out70, 0, 0, 0, 0.0f, 0.0f, 0, sc, 1, -1, 0);
    } else {
        q = *(vu0_v4 *)(m + 0x10);
        *(u8 **)(v + 0x140) = target_search_level(&q, 1, 0.34906584f, 30.0f, -1.0f, 0.0872664601f);
    }
    t = *(u8 **)(v + 0x140);
    if (t == 0) {
        goto blockE;
    }
    p = *(u8 **)(t + 0x24);
    if (p == 0 || p[0x46] != 5) {
        goto blockD;
    }
    if (!target_claimed_free(D_001A4BE0_003C0128.moby, t)) {
        goto blockD;
    }
    t = *(u8 **)(v + 0x140);
    if (*(u16 *)(t + 0x34) & 2) {
        goto blockD;
    }
    if (t == 0) {
        goto blockE;
    }
    if (t[0x20] == 0xFE) {
        goto blockD;
    }
    if (t[0x20] == 0xFD || m[0x20] == 0xA || m[0x20] == 9 || m[0x20] == 0xB) {
        goto blockD;
    }
    if (*(s16 *)(t + 0xAA) == 0x18AD) {
        goto blockD;
    }
    target_claim(D_001A4BE0_003C0128.moby, t, 60);
    *(u8 **)(v + 0x1D0) = *(u8 **)(v + 0x140);
    if (level_custom_gravity_get()) {
        moby_set_state(m, 0xF, -1);
        *(s32 *)(v + 0x340) = 300;
    } else if (agent_on_gravity_surface((Moby_003BD218 *)m)) {
        moby_set_state(m, 0xD, -1);
        *(s32 *)(v + 0x340) = 300;
    } else {
        moby_set_state(m, 5, -1);
        *(s32 *)(v + 0x344) = 420;
    }
    func_003BE4F0(m, 3, 0, 10);
    *(f32 *)(m + 0x48) = 3.0f;
blockD:
    {
    u8 *tt = *(u8 **)(v + 0x140);
    if (tt != 0 && ((*(u16 *)(tt + 0x34) & 2) || tt[0x20] == 0xFE || tt[0x20] == 0xFD || tt[0x31] == 0 || *(u8 **)(tt + 0x24) == 0 || (*(u8 **)(tt + 0x24))[0x46] != 5 || *(s16 *)(tt + 0xAA) == 0x1A17 || *(s16 *)(tt + 0xAA) == 0x1B27 || *(s16 *)(tt + 0xAA) == 0x1AE6 || *(s16 *)(tt + 0xAA) == 0x107E || *(s16 *)(tt + 0xAA) == 0x1D87)) {
        *(u8 **)(v + 0x140) = 0;
    }
    }
blockE:
    if (*(s32 *)(v + 0x13C) == 0) {
        if (m[0x42] == 2 || m[0x20] == 0) {
            *(f32 *)(m + 0x48) = 1.0f;
        } else {
            *(f32 *)(m + 0x48) = 2.0f;
        }
        idx = *(s32 *)(v + 0x318);
        if (idx != -1) {
            u8 *e = sound_slots_base_us + idx * 128;
            if (*(u8 **)(e + 0xDC) == m && e[0xD0] != 0) {
                func_0039FB08(idx);
            }
        }
        *(s32 *)(v + 0x318) = -1;
    }
    draw_callback2_add(agent_glows_draw, m);
    gs = item_weapon_rows_us;
    tbl = weapon_table_l01_us;
    lvl = tbl[gs[0x57]].unk1;
    if ((u32)(lvl - 1) < 3 && (*(s16 *)(v + 0x15E) > 0 || agent_shared_ammo_us > 0)) {
        q = *(vu0_v4 *)(m + 0x10);
        *(u8 **)(v + 0x300) = target_search_level(&q, 1, 1.5707964f, 25.0f, -1.0f, -1.0f);
        ta = *(u8 **)(v + 0x300);
        if (ta == 0 || !func_00388398(v + 0x158)) {
            goto blockF;
        }
        ta = *(u8 **)(v + 0x300);
        if (ta == 0 || *(u8 **)(ta + 0x24) == 0 || (*(u8 **)(ta + 0x24))[0x46] != 5 || (*(u16 *)(ta + 0x34) & 2) || ta[0x20] == 0xFE || ta[0x20] == 0xFD || m[0x20] == 6 || *(s16 *)(ta + 0xAA) == 0x1A17 || *(s16 *)(ta + 0xAA) == 0x1AE6 || *(s16 *)(ta + 0xAA) == 0x107E || *(s16 *)(ta + 0xAA) == 0x1D87) {
            goto blockF;
        }
        func_003BDA38((M_3C1EE0 *)m, 8, (s128_3C1EE0 *)&q);
        sc[0] = *(vu0_v4 *)(*(u8 **)(v + 0x300) + 0x10);
        target_mark_draw(&sc[0], *(u8 **)(v + 0x300), 0);
        sc[0].x += func_0037E250(-0.05f, 0.05f);
        sc[0].y += func_0037E250(-0.05f, 0.05f);
        sc[0].z += func_0037E250(-0.05f, 0.05f);
        *(s32 *)(m + 0x98) = 0;
        if (func_003CE740(&q, &sc[0], 0, *(u8 **)(v + 0x300), 0) == 0) {
            vec_sub_ab(&dv, &sc[0], &q);
            func_00388830(&dv, &dv, 0.41666669f);
            func_0039FE80(7, 0, m);
            o = enemy_bullet_spawn(m, &q, &dv, 0x10000, tbl[gs[0x57]].unk6C * 0.0299999993f);
            if (o != 0) {
                *(s32 *)(o + 0xB8) = *(s32 *)(m + 0xB8);
            }
            if (lvl >= 3) {
                agent_shared_ammo_us = agent_shared_ammo_us - 1;
            } else {
                *(u16 *)(v + 0x15E) = *(u16 *)(v + 0x15E) - 1;
            }
            if (lvl == 1) {
                *(s32 *)(v + 0x158) = 30;
            } else if (lvl == 2) {
                *(s32 *)(v + 0x158) = 15;
            } else if (lvl == 3) {
                *(s32 *)(v + 0x158) = 15;
            }
        }
        *(s32 *)(m + 0x98) = *(s32 *)(*(u8 **)(m + 0x24) + 0x10);
    } else if (lvl >= 4 && agent_shared_ammo_us > 0 && m[0x20] == 7) {
        f32 r1, r2, r3;
        q = *(vu0_v4 *)(m + 0x10);
        *(u8 **)(v + 0x300) = target_search_level(&q, 1, 1.5707964f, 25.0f, -1.0f, -1.0f);
        tb = *(u8 **)(v + 0x300);
        if (tb == 0 || !func_00388398(v + 0x158)) {
            goto blockF;
        }
        tb = *(u8 **)(v + 0x300);
        if (tb == 0 || *(u8 **)(tb + 0x24) == 0 || (*(u8 **)(tb + 0x24))[0x46] != 5 || (*(u16 *)(tb + 0x34) & 2) || tb[0x20] == 0xFE || tb[0x20] == 0xFD || m[0x20] == 6 || *(s16 *)(tb + 0xAA) == 0x1A17 || *(s16 *)(tb + 0xAA) == 0x1AE6 || *(s16 *)(tb + 0xAA) == 0x107E || *(s16 *)(tb + 0xAA) == 0x1D87) {
            goto blockF;
        }
        func_003BDA38((M_3C1EE0 *)m, 6, (s128_3C1EE0 *)&q);
        func_003BDA38((M_3C1EE0 *)m, 7, (s128_3C1EE0 *)&sc[0]);
        sc[1] = *(vu0_v4 *)(*(u8 **)(v + 0x300) + 0x10);
        target_mark_draw(&sc[1], *(u8 **)(v + 0x300), 0);
        *(s32 *)(m + 0x98) = 0;
        if (func_003CE740(&q, &sc[1], 0, *(u8 **)(v + 0x300), 0) == 0) {
            vec_sub_ab(&dv2, &sc[1], &q);
            func_00388830(&dv2, &dv2, 0.41666669f);
            func_0039FE80(8, 0, m);
            if (func_0037E1D8(2)) {
                vu0_v4 *base = &q;
                r1 = func_0037E250(1.0f, 3.0f);
                r2 = func_0037E250(12.0f, 17.0f);
                r3 = func_0037E250(0.5f, 0.9f);
                o2 = small_missile_spawn_us(base, &dv2, 0x32, 0x64, 1, 0, 0xFA, r1, r2, r3, (weapon_table_l01_us + item_weapon_rows_us[0x57])->unk6C * 0.25f, *(u8 **)(v + 0x300), 0, 1);
                if (o2 != 0) {
                    *(u8 **)(o2 + 0xB8) = m;
                }
            } else {
                r1 = func_0037E250(1.0f, 3.0f);
                r2 = func_0037E250(12.0f, 17.0f);
                r3 = func_0037E250(0.5f, 0.9f);
                o2 = small_missile_spawn_us(&sc[0], &dv2, 0x32, 0x64, 1, 0, 0xFA, r1, r2, r3, (weapon_table_l01_us + item_weapon_rows_us[0x57])->unk6C * 0.25f, *(u8 **)(v + 0x300), 0, 1);
                if (o2 != 0) {
                    *(u8 **)(o2 + 0xB8) = m;
                }
            }
            agent_shared_ammo_us = agent_shared_ammo_us - 1;
            *(s32 *)(v + 0x158) = func_0037E208(0x50, 0x78);
        }
        *(s32 *)(m + 0x98) = *(s32 *)(*(u8 **)(m + 0x24) + 0x10);
    }
blockF:
    if (*(s32 *)(v + 0x13C) == 1) {
        f32 f;
        *(f32 *)(v + 0x154) = func_00389380(*(f32 *)(v + 0x154), *(f32 *)(v + 0x150));
        f = func_00388978(*(f32 *)(v + 0x154));
        f = f * func_0037E250(0.00249999994f, 0.00749999983f);
        *(f32 *)(m + 0x18) = *(f32 *)(m + 0x18) + f;
        q = *(vu0_v4 *)(m + 0x10);
        q.w = 1.0f;
        if (func_003894E8(&q, 100.0f) != -1) {
            agent_jets_emit_us((M_3C1EE0 *)m);
        }
        if (sound_slot_active_for_moby((s32)m, *(s32 *)(v + 0x318)) == 0) {
            *(s32 *)(v + 0x318) = func_0039FE80(9, 4, m);
        }
    }
    if (lvl >= 4) {
        b = m[0x43];
        if (b == 2) {
            q = *(vu0_v4 *)(m + 0xC0);
            *(s32 *)(v + 0x260) = 0;
            *(f32 *)(v + 0x264) = -func_00388A28(func_003887A0(&q), q.z) + -1.39626336f;
            *(s32 *)(v + 0x268) = 0;
            *(s32 *)(v + 0x26C) = 0;
            *(vu0_v4 *)(v + 0x2E0) = *(vu0_v4 *)(v + 0x260);
        } else if (b == 3) {
            q = *(vu0_v4 *)(m + 0xC0);
            *(s32 *)(v + 0x260) = 0;
            *(f32 *)(v + 0x264) = -func_00388A28(func_003887A0(&q), q.z) + -0.959931076f;
            *(s32 *)(v + 0x268) = 0;
            *(s32 *)(v + 0x26C) = 0;
            *(vu0_v4 *)(v + 0x2E0) = *(vu0_v4 *)(v + 0x260);
        }
        {
            f32 k1 = 0.01f, k2 = 0.02f;
            *(f32 *)(v + 0x270) = 0.45f;
            *(f32 *)(v + 0x2F0) = 0.45f;
            joint_layer_drive(m, v + 0x200, 4, k1, k2);
            joint_layer_drive(m, v + 0x280, 5, k1, k2);
        }
        return 0;
    }
    if ((u32)(lvl - 1) < 3) {
        b = m[0x43];
        if (b == 2) {
            q = *(vu0_v4 *)(m + 0xC0);
            *(s32 *)(v + 0x260) = 0;
            *(f32 *)(v + 0x264) = -func_00388A28(func_003887A0(&q), q.z) + -1.39626336f;
            *(s32 *)(v + 0x268) = 0;
            *(s32 *)(v + 0x26C) = 0;
        } else if (b == 3) {
            q = *(vu0_v4 *)(m + 0xC0);
            *(s32 *)(v + 0x260) = 0;
            *(f32 *)(v + 0x264) = -func_00388A28(func_003887A0(&q), q.z) + -0.959931076f;
            *(s32 *)(v + 0x268) = 0;
            *(s32 *)(v + 0x26C) = 0;
        }
        *(f32 *)(v + 0x270) = 1.0f;
        joint_layer_drive(m, v + 0x200, 9, 0.01f, 0.02f);
    }
    return 0;
}
/* localdecomp:end func_L01_003C0128 */
