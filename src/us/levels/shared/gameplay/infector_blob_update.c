#include "common.h"
#include "names/us/levels/data_01.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_003E01B8. The sweep uses the bounce factor directly.
 * Gravity and particle steps use the 60 Hz timestep. */
/* localdecomp:start func_L01_003DE4F0 */
typedef struct { u8 pad[0x6C]; f32 scale; u8 pad70[0x80]; } Row_003DE4F0;
extern u8 *func_0037E0B8(void *);
extern s32 level_current_us;
extern Row_003DE4F0 weapon_table_l01_us[];
extern s32 player_bolts_us[];
extern u8 *particle_type_textures_us[];
extern s32 hero_moby[];
typedef int u128_003DE4F0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z; } V3_003DE4F0;
typedef struct {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 vel;
    u8 *owner;
    V3_003DE4F0 *ext;
    s32 n;
    f32 radius;
    f32 bounce;
    f32 f74;
    s32 i78;
    s32 i7C;
    s32 i80;
    s32 result;
    s32 i88;
    f32 f8C;
} Sweep_003DE4F0;
typedef struct {
    vu0_v4 pos;
    u8 *owner;
    s32 flags;
    u8 b8;
    u8 b9;
    u16 type;
    f32 scale;
    s32 i10;
} Hit_003DE4F0;
extern V3_003DE4F0 D_L01_001DF5C0_003DE4F0;
extern f32 D_L01_001DF5A4;
__asm__(".extern D_L01_001DF5A4, 4");
extern f32 D_L01_001DF598_003DE4F0;
__asm__(".extern D_L01_001DF598_003DE4F0, 4");
extern f32 D_L01_001DF5A8_003DE4F0;
__asm__(".extern D_L01_001DF5A8_003DE4F0, 4");
extern u8 *ball_touched_mobys_us[];
extern s32 level_custom_gravity_us;
extern s32 gravity_cylinder_mode;
extern s32 D_L01_001DB034;
extern s32 challenge_current_index_us;
extern f32 challenge_mode_bolt_scale_alt_us;
extern f32 challenge_mode_bolt_scale_by_level_us[];
extern u8 kill_bolt_pct_table_us[] __attribute__((section(".sdata")));
extern u8 kill_bolt_pct_table_flagged_us[] __attribute__((section(".sdata")));
extern vu0_v4 coll_hit_point_us_l01;
typedef struct {
    u8 p0[0xDA4];
    u16 active;            /* 0xDA4 */
} Help_003DE4F0;
extern Help_003DE4F0 D_001A7E18_003DE4F0;
extern u8 item_weapon_rows_us[];
extern u8 story_flags_us[];
extern u8 item_xp_us[];
extern u8 moby_kill_counts_us[];

typedef struct {
    u8 p0[0x88];
    f32 f88;               /* 0x88 */
    u8 p8C[0x25C0 - 0x8C];
    u8 *camera;            /* 0x25C0 */
    u8 p25C4[0x28C8 - 0x25C4];
    u8 shift;              /* 0x28C8 */
} Game_003DE4F0;
extern Game_003DE4F0 D_001A4BE0_003DE4F0;

static __inline__ s32 scale_003DE4F0(s32 n) {
    return (f32)n * ((level_current_us == 7 && story_flags_us[0x7B]) ? challenge_mode_bolt_scale_alt_us : challenge_mode_bolt_scale_by_level_us[level_current_us]);
}

static __inline__ void timer_003DE4F0(u8 *q, s32 w, f32 t) {
    Row_003DE4F0 *row = &weapon_table_l01_us[item_weapon_rows_us[w]];
    *(s32 *)(q + 0x38) = (s32)(row->scale / *(f32 *)q * t);
}

static __inline__ void mark_003DE4F0(u8 *q, s32 w) {
    extern void help_show(s32, s32);

    q[0x2F] = 1;
    D_L01_001DB034++;
    if (D_001A7E18_003DE4F0.active == 0 && D_L01_001DB034 >= 6) {
        help_show(0x1518, 0x123);
    }
    timer_003DE4F0(q, w, 600.0f);
}

static __inline__ s32 scaleh_003DE4F0(s32 n) {
    return (f32)n * ((level_current_us == 7 && *(story_flags_us + 0x7B)) ? challenge_mode_bolt_scale_alt_us : challenge_mode_bolt_scale_by_level_us[level_current_us]);
}

static __inline__ void boltsh_003DE4F0(u8 *o, s32 w) {
    extern s32 moby_bolt_pct(u8 *, s32, s32);
    extern s32 challenge_mode_active(void);
    s32 bolts;
    s32 bonus = (player_bolts_us[14] + 49) / 50;
    s32 bits = moby_kill_counts_us[(*(s16 *)(o + 0xB2) >> 1) + (level_current_us << 10)];

    if (((*(u16 *)(o + 0xB2) & 1) ? bits >> 4 : bits) & 8) {
        bolts = moby_bolt_pct(kill_bolt_pct_table_flagged_us, *(u16 *)(o + 0xB6), *(s16 *)(o + 0xB2));
    } else {
        bolts = moby_bolt_pct(kill_bolt_pct_table_us, *(u16 *)(o + 0xB6), *(s16 *)(o + 0xB2));
    }
    bolts <<= D_001A4BE0_003DE4F0.shift;
    if (challenge_mode_active() != 0) {
        bolts = scaleh_003DE4F0(bolts);
    }
    ((s32 *)item_xp_us)[w] += bolts + bonus;
}

static __inline__ void bolts_003DE4F0(u8 *o, s32 w) {
    extern s32 moby_bolt_pct(u8 *, s32, s32);
    extern s32 challenge_mode_active(void);
    s32 bolts;
    s32 bonus = (player_bolts_us[14] + 49) / 50;
    u16 id = *(u16 *)(o + 0xB2);
    s32 bits = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)];

    if (((id & 1) ? bits >> 4 : bits) & 8) {
        bolts = moby_bolt_pct(kill_bolt_pct_table_flagged_us, *(u16 *)(o + 0xB6), *(s16 *)(o + 0xB2));
    } else {
        bolts = moby_bolt_pct(kill_bolt_pct_table_us, *(u16 *)(o + 0xB6), *(s16 *)(o + 0xB2));
    }
    bolts <<= D_001A4BE0_003DE4F0.shift;
    if (challenge_mode_active() != 0) {
        bolts = scale_003DE4F0(bolts);
    }
    ((s32 *)item_xp_us)[w] += bolts + bonus;
}

static __inline__ void reward_003DE4F0(u8 *q, u8 *o, s32 w) {
    extern s32 challenge_kill_bolts(void);
    s32 mode;

    if (q[0x35] != 0) {
        return;
    }
    if (*(s16 *)(o + 0xAA) == 0x19DF || *(s16 *)(o + 0xAA) == 0x19F1 || *(s16 *)(o + 0xAA) == 0x1BC5 ||
        *(s16 *)(o + 0xAA) == 0x1A18 || *(s16 *)(o + 0xAA) == 0x1A1C || *(s16 *)(o + 0xAA) == 0x1A1F ||
        *(s16 *)(o + 0xAA) == 0x1A13 || *(s16 *)(o + 0xAA) == 0x1666 || *(s16 *)(o + 0xAA) == 0x1AFD ||
        *(s16 *)(o + 0xAA) == 0x1A0A || *(s16 *)(o + 0xAA) == 0x16CB || *(s16 *)(o + 0xAA) == 0x1BD9) {
        return;
    }
    mode = challenge_current_index_us;
    if ((u32)mode < 41) {
        if (mode != 9) {
            ((s32 *)item_xp_us)[w] += challenge_kill_bolts();
        }
        return;
    }
    if (mode == 9) {
        return;
    }
    boltsh_003DE4F0(o, w);
}

static __inline__ void rewardk_003DE4F0(u8 *q, u8 *o, s32 i, s32 w) {
    extern s32 challenge_kill_bolts(void);
    s32 mode;

    if (q[0x35] != 0) {
        return;
    }
    if (*(s16 *)(o + 0xAA) == 0x19DF || *(s16 *)(o + 0xAA) == 0x19F1 || *(s16 *)(o + 0xAA) == 0x1BC5 ||
        *(s16 *)(o + 0xAA) == 0x1A18 || *(s16 *)(o + 0xAA) == 0x1A1C || *(s16 *)(o + 0xAA) == 0x1A1F ||
        *(s16 *)(o + 0xAA) == 0x1A13 || *(s16 *)(o + 0xAA) == 0x1666 || *(s16 *)(o + 0xAA) == 0x1AFD ||
        *(s16 *)(o + 0xAA) == 0x1A0A || *(s16 *)(o + 0xAA) == 0x16CB || *(s16 *)(o + 0xAA) == 0x1BD9) {
        return;
    }
    mode = challenge_current_index_us;
    if ((u32)mode < 41) {
        if (mode != 9) {
            ((s32 *)item_xp_us)[w] += challenge_kill_bolts();
        }
        return;
    }
    if (mode == 9) {
        return;
    }
    bolts_003DE4F0(ball_touched_mobys_us[i], w);
}

void func_L01_003DE4F0(u8 *m) {
    extern void func_003BFC18(void *, void *, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 func_00388398(void *);
    extern s32 func_003883C8(void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_curve_release(s32);
    extern f32 func_00388770(void *);
    extern void func_00388830(void *, void *, f32);
    extern void func_003886E8(void *, void *, f32);
    extern f32 func_00388730(void *, void *);
    extern void func_00388758(void *, void *, void *);
    extern f32 func_003887C8(void *, void *);
    extern void func_00389118(void *, void *, void *);
    extern void projectile_gravity(void *, void *, f32);
    extern void gravity_up(void *, void *);
    extern s32 shot_bounce_resolve(void *, s32);
    extern s32 material_class(s32);
    extern s32 func_003CF790(void *, s32, f32, void *, s32);
    extern s32 func_003BF5E0(void *);
    extern f32 rand_range_signed(f32, f32);
    extern void func_003BF2F8(f32, void *, void *);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern s32 func_0037E208(s32, s32);
    extern s32 func_0037E1D8(s32);
    extern void func_0037E2F0(void *, f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern s32 func_0039FE80(s32, s32, void *);
    extern s32 ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
    extern u8 *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);
    extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern u8 *particle_spawn_bubble_us(void *, void *, s32, f32, f32);
    extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
    extern void func_003BD360(void *);
    extern void blob_shadow_add(void *, f32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern s32 func_003894E8(void *, f32);
    extern void infector_blob_particles_us(void *);
    extern s32 func_003CE740(void *, void *, s32, void *, s32);
    extern void infector_blob_gas(void *);
    vu0_v4 up;
    vu0_v4 old;
    V3_003DE4F0 ext;
    Sweep_003DE4F0 sweep;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    u8 *v = *(u8 **)(m + 0x68);
    s32 hits, kind, i, kill;
    f32 radius, factor;
    u8 *p;

    func_003BFC18(m + 0x10, &up, 1);
    if (hero_ground_carry_check() != 0) {
        vec_copy_unless_flag(m + 0x10, m + 0x10);
    }
    func_00388398(v + 0x2C);
    if (m[0x20] == 0) {
        *(u128_003DE4F0 *)&old = *(u128_003DE4F0 *)(m + 0x10);
        vec_add_ab(m + 0x10, m + 0x10, v);
        projectile_curve_update(*(s32 *)(v + 0x28), v, 0);
        func_00388830(v, v, func_00388770(v) * 0.995f);
        projectile_gravity(m + 0x10, v, 0.004055556f);
        ext = D_L01_001DF5C0_003DE4F0;
        factor = 1.5f;
        radius = D_L01_001DF5A4;
        if (level_current_us == 19) {
            radius *= 3.5f;
        }
        sweep.from = old;
        sweep.to = *(vu0_v4 *)(m + 0x10);
        sweep.vel = *(vu0_v4 *)v;
        sweep.ext = &ext;
        sweep.n = 3;
        sweep.radius = radius;
        sweep.bounce = D_L01_001DF598_003DE4F0;
        sweep.f74 = factor;
        sweep.f8C = 0.09f;
        sweep.owner = m;
        sweep.i78 = 0;
        sweep.i7C = 0;
        sweep.i88 = 1;
        sweep.i80 = 1;
        hits = shot_bounce_resolve(&sweep, -1);
        kind = material_class(sweep.result);
        *(vu0_v4 *)(m + 0x10) = sweep.to;
        *(vu0_v4 *)v = sweep.vel;
        func_00389118(m + 0xC0, m + 0xC0, v + 0x10);
        func_00389118(m + 0xD0, m + 0xD0, v + 0x10);
        func_00389118(m + 0xE0, m + 0xE0, v + 0x10);
        if (hits > 0) {
            s32 n, i, best;
            f32 d, dist, bestd, len;
            u8 *o, *q;
            n = func_003CF790(m + 0x10, 1, 5.0f, D_001A4BE0_003DE4F0.camera, 0);
            if (n != 0) {
                best = -1;
                bestd = 10000.0f;
                for (i = 0; i < n; i++) {
                    o = ball_touched_mobys_us[i];
                    if (o[0x31] == 0) continue;
                    if (func_003BF5E0(o) != 0) continue;
                    q = func_0037E0B8(o);
                    if (q == 0) continue;
                    if (*(f32 *)q <= 0.0f) continue;
                    if (o == 0) continue;
                    if (*(u8 **)(o + 0x24) == 0) continue;
                    if ((*(u8 **)(o + 0x24))[0x46] != 5) continue;
                    if (q[0x2F] == 1) continue;
                    dist = func_003887C8(o + 0x10, m + 0x10);
                    if (dist < bestd) {
                        bestd = dist;
                        best = i;
                    }
                }
                if (best >= 0) {
                    u8 *target = ball_touched_mobys_us[best];
                    u8 *state = func_0037E0B8(target);
                    v90 = *(vu0_v4 *)(target + 0x10);
                    if (level_custom_gravity_us != 0) {
                        func_003886E8(&vA0, target + 0xE0, *(f32 *)(state + 0x10));
                        vec_add_ab(&v90, &v90, &vA0);
                    } else {
                        v90.z += *(f32 *)(state + 0x10);
                    }
                    func_003886E8(&vA0, &up, func_00388730(&up, v));
                    vec_sub_ab(&vB0, v, &vA0);
                    len = func_00388770(&vB0);
                    if (len != 0.0f) {
                        f32 dot;
                        vec_sub_ba(&vC0, &v90, m + 0x10);
                        dot = func_00388730(&vC0, &up);
                        func_003886E8(&vD0, &up, dot);
                        vec_sub_ab(&vE0, &vC0, &vD0);
                        if (len < 0.06666667f) {
                            len = 0.06666667f;
                        }
                        func_00388830(&vE0, &vE0, len);
                        vec_add_ab(v, &vE0, &vA0);
                    }
                }
            }
            v90 = *(vu0_v4 *)v;
            v90.z = 0.0f;
            func_00388758(&v90, &v90, &up);
            func_00388830(&v90, &v90, 1.0f);
            d = rand_range_signed(0.0f, 0.5235988f);
            if (fabs_asm(d) < 1e-05f) {
                func_003BF2F8(d, &vA0, &up);
                func_00389118(&v90, &v90, &vA0);
            }
            {
                f32 spin = ((f32)*(s16 *)(v + 0x20) + 1.0f) * 0.017453292f * 0.016666668f;
                func_003BF2F8(func_0037E250(spin, spin), v + 0x10, &v90);
            }
            if (*(s32 *)(v + 0x2C) <= 0) {
                func_0039FE80(0, 0, m);
                *(s32 *)(v + 0x2C) = 7;
            }
            if (func_00388770(v) <= 0.008333334f) {
                *(s16 *)(v + 0x20) = 0;
            }
        }
        {
            s32 n, i;
            u8 *o, *q;
            ((Hit_003DE4F0 *)&v90)->owner = m;
            ((Hit_003DE4F0 *)&v90)->flags = 0x1030000;
            ((Hit_003DE4F0 *)&v90)->scale = 1.0f;
            ((Hit_003DE4F0 *)&v90)->i10 = 1;
            ((Hit_003DE4F0 *)&v90)->pos = *(vu0_v4 *)v;
            kill = 0;
            func_00388830(&((Hit_003DE4F0 *)&v90)->pos, &((Hit_003DE4F0 *)&v90)->pos, 1.0f);
            ((Hit_003DE4F0 *)&v90)->pos.w = 5627.925f;
            ((Hit_003DE4F0 *)&v90)->b8 = 3;
            ((Hit_003DE4F0 *)&v90)->b9 = 1;
            ((Hit_003DE4F0 *)&v90)->type = *(u16 *)(m + 0xAA);
            n = func_003CF790(m + 0x10, 1, 1.0f, D_001A4BE0_003DE4F0.camera, 0);
            for (i = 0; i < n; i++) {
                o = ball_touched_mobys_us[i];
                q = func_0037E0B8(o);
                if (func_003BF5E0(o) == 0) {
                    if (q == 0) continue;
                    if (!(0.0f < *(f32 *)q)) continue;
                    if (*(s16 *)(q + 6) != 0) continue;
                }
                if (*(s16 *)(o + 0xAA) == 0x189B || *(s16 *)(o + 0xAA) == 0x1BC3) continue;
                if (*(s16 *)(o + 0xAA) == 0x1D86) continue;
                if (*(f32 *)q <= 2.0f && q[0x2F] == 0 && ball_touched_mobys_us[i] != 0 &&
                    *(u8 **)(ball_touched_mobys_us[i] + 0x24) != 0 && (*(u8 **)(ball_touched_mobys_us[i] + 0x24))[0x46] == 5 &&
                    func_003BF5E0(ball_touched_mobys_us[i]) == 0) {
                    mark_003DE4F0(q, 0x37);
                    kill = 0;
                    reward_003DE4F0(q, o, 0x37);
                } else {
                    kill = 1;
                }
                break;
            }
        }
        if (func_003883C8(v + 0x20) != 0 || (hits > 0 && (kind == 1 || kind == 2))) {
            kill = 1;
        }
        if (kill != 0) {
            s32 n, i, j, k;
            u8 *o, *q, *p;
            func_0039FE80(1, 0, m);
            n = func_003CF790(m + 0x10, 0, 1.0f, m, 0);
            for (i = 0; i < n; i++) {
                q = func_0037E0B8(ball_touched_mobys_us[i]);
                if (q == 0) continue;
                if (q[0x2F] != 0) continue;
                if (ball_touched_mobys_us[i] == 0) continue;
                if (*(u8 **)(ball_touched_mobys_us[i] + 0x24) == 0) continue;
                if ((*(u8 **)(ball_touched_mobys_us[i] + 0x24))[0x46] != 5) continue;
                if (ball_touched_mobys_us[i] == D_001A4BE0_003DE4F0.camera) continue;
                if (*(s16 *)(ball_touched_mobys_us[i] + 0xAA) == 0x188A) continue;
                if (*(s16 *)(ball_touched_mobys_us[i] + 0xAA) == 0x1886) continue;
                if (func_003BF5E0(ball_touched_mobys_us[i]) != 0) continue;
                o = ball_touched_mobys_us[i];
                mark_003DE4F0(q, 0x37);
                rewardk_003DE4F0(q, o, i, 0x37);
            }
            ball_damage_pushed(m, m + 0x10, 0x8000000, 1.5f, 1.0f, 1.0f, 0, 1, 0);
            if (level_custom_gravity_us == 0 && hero_ground_carry_check() == 0) {
                for (j = 0; j < 2; j++) {
                    f32 a = func_0037E2A8();
                    f32 r = func_0037E250(0.0f, 0.6f);
                    f32 b = func_0037E250(0.0f, 1.5f);
                    f32 c = func_0037E250(1.5f, 5.5f);
                    s32 life = func_0037E208(100, 160);
                    vC0.x = func_00388960(a) * r;
                    vC0.y = func_00388978(a) * r;
                    vC0.z = 0.0f;
                    vec_add_ba(&vC0, &vC0, m + 0x10);
                    particle_spawn_gas_cloud(&vC0, 0x30305020, 0x182810, b, c, life);
                }
            }
            p = fx_ring_spawn_level(m + 0x10, 5, func_0037E250(2.0f, 2.5f), 1.04f);
            if (p != 0) {
                moby_set_colour(p, 0x52, 0xD1, 5);
            }
            for (k = 0; k < 1; k++) {
                u8 *p;
                gravity_up(m + 0x10, &vC0);
                func_00388830(&vC0, &vC0, -1.0f);
                vec_add_ba(&vC0, m + 0x10, &vC0);
                *(u128_003DE4F0 *)&vE0 = 0;
                vE0.x = func_0037E250(-1.0f, 1.0f);
                vE0.y = func_0037E250(-1.0f, 1.0f);
                vE0.z = func_0037E250(0.5f, 1.0f);
                vD0 = vE0;
                func_00388830(&vD0, &vD0, func_0037E250(0.0033333336f, 0.010000001f));
                p = particle_spawn_bubble_us(&vC0, &vD0, 0x8810D162, func_0037E250(0.05f, 0.15f) * 210000.0f,
                                      D_001A4BE0_003DE4F0.f88 + 1.0f);
                if (p != 0) {
                    p[3] = 0x44;
                }
            }
            if (func_0037E1D8(3) == 0) {
                func_0037E2F0(&vC0, 0.01f, 0.03f);
                func_003886E8(&vC0, &vC0, 4.0f);
                particle_spawn_spark_us(m + 0x10, &vC0, 0x4005A182, -1.0f, -0.008333334f);
            }
            if (level_custom_gravity_us == 0 && hero_ground_carry_check() == 0) {
                for (j = 0; j < 1; j++) {
                    u8 *p;
                    f32 a = func_0037E2A8();
                    f32 r = func_0037E250(0.0f, 2.5f);
                    f32 b = func_0037E250(0.0f, 1.5f);
                    f32 c = func_0037E250(3.0f, 5.0f);
                    s32 life = func_0037E208(100, 160);
                    vC0.x = func_00388960(a) * r;
                    vC0.y = func_00388978(a) * r;
                    vC0.z = 0.0f;
                    vec_add_ba(&vC0, &vC0, m + 0x10);
                    p = particle_spawn_gas_cloud(&vC0, 0x5005D152, 0x5D152, b, c, life);
                    if (p != 0) {
                        p[3] = func_0037E1D8(3) != 0 ? 0x48 : 0x44;
                    }
                }
            }
            projectile_curve_release(*(s32 *)(v + 0x28));
            func_003BD360(m);
            return;
        }
    }
    {
        f32 scale = D_L01_001DF5A8_003DE4F0;
        if (level_custom_gravity_us == 0 && gravity_cylinder_mode == 0) {
            blob_shadow_add(m, scale);
        }
    }
    for (i = 0; i < 1; i++) {
        *(u128_003DE4F0 *)&old = *(u128_003DE4F0 *)(m + 0x10);
        old.x += func_0037E250(-0.1f, 0.1f);
        old.y += func_0037E250(-0.1f, 0.1f);
        old.z += func_0037E250(-0.1f, 0.1f);
        gravity_up(m + 0x10, &ext);
        func_003886E8(&ext, &ext, func_0037E250(0.4f, 1.0f) * 0.016666668f);
        p = particle_spawn_sprite(&old, &ext, func_0037E208(10, 15), 0x5A182, 1, 0x4F, 0, 0,
                              58800.0f, 27299.998f, 0.0f);
        if (p != 0) {
            p[3] = func_0037E1D8(2) != 0 ? 0x44 : 0x48;
            p[2] = *particle_type_textures_us[0x1A4 / 4];
        }
    }
    *(u128_003DE4F0 *)&old = *(u128_003DE4F0 *)(m + 0x10);
    old.w = 0.5f;
    if (func_003894E8(&old, 96.0f) > 0) {
        infector_blob_particles_us(m);
        if (level_custom_gravity_us == 0 && hero_ground_carry_check() == 0 && func_0037E1D8(3) == 0) {
            gravity_up(m + 0x10, &ext);
            func_00388830(&ext, &ext, -5.0f);
            vec_add_ab(&ext, m + 0x10, &ext);
            if (func_003CE740(m + 0x10, &ext, 6, (u8 *)hero_moby[0], 0) != 0) {
                infector_blob_gas(&coll_hit_point_us_l01);
            }
        }
    }
}
/* localdecomp:end func_L01_003DE4F0 */
