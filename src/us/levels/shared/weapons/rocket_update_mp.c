#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L39_0054B4B8 (src/levels/shared/L39_0054AC10.c): PAL's C with NTSC-U names and the 60 Hz limit 0x127 (PAL 0x128). */
#include "common.h"

/* declared by functions of L39_0054A250.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x28 - 0x22];
    f32 f28;
    u8 pad2C[0x80 - 0x2C];
} BombWeaponRow;
extern f32 *func_0037E0B8(void *);
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern u8 hero_value_decode_table_us[];
extern BombWeaponRow mp_weapon_table_us[];
extern s32 rocket_by_id_table_mp_us[][24];

#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0054AC10;

typedef struct {
    s32 team;
    s32 w4;
    u8 pad8[0xC30];
    s32 wC38;
} RocketPlayerInfo;

typedef struct {
    s32 w0;
    u8 pad4[0x9C];
    V4_0054AC10 pos;
    u8 padB0[0x3A0 - 0xB0];
    V4_0054AC10 v3A0;
    u8 pad3B0[0x1310 - 0x3B0];
    s32 w1310;
    u8 pad1314[0x19E4 - 0x1314];
    u8 chk;
    u8 pad19E5[0x1A08 - 0x19E5];
    u8 b1A08;
    u8 pad1A09[0x1A14 - 0x1A09];
    u8 b1A14;
    u8 pad1A15[0x2524 - 0x1A15];
    u8 *w2524;
    u8 pad2528[0x2544 - 0x2528];
    s32 w2544;
    s32 w2548;
    u8 pad254C[0x2558 - 0x254C];
    RocketPlayerInfo *info;
} RocketHero;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    struct RocketMoby *w0C;
    struct RocketMoby *target;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    s16 h24;
    u8 b26;
    u8 b27;
    f32 f28;
    s32 slot;
    V4_0054AC10 v30;
    V4_0054AC10 v40;
    s32 w50;
    s32 w54;
    u8 *owner;
    f32 f5C;
    f32 f60;
    s32 w64;
    s32 w68;
    u8 b6C;
    u8 b6D;
    u8 b6E;
    u8 b6F;
} RocketVars;

typedef struct RocketMoby {
    u8 pad0[0x10];
    V4_0054AC10 pos;
    u8 state;
    u8 pad21[0xB];
    f32 scale;
    u8 b30;
    u8 b31;
    s16 h32;
    u16 h34;
    u8 pad36[0x32];
    RocketVars *vars;
    u8 pad6C[0x24];
    s32 w90;
    u8 pad94[0x24];
    struct RocketMoby *parent;
    u8 bBC;
    u8 padBD[3];
    V4_0054AC10 mat[3];
} RocketMoby;

extern u8 *func_003BCFB0(s32, s32);
extern u8 *moby_get_guber(void *);
extern f32 func_003887C8(void *, void *);
extern void func_003886E8(u128_t *, u128_t *, f32);
extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern void direction_clamped_to_cone(u8 *, f32 *, void *, f32, f32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern f32 rand_angle_mp(void);
extern void gravity_up_at_mp(void *, void *, s32);
extern f32 func_00388730(void *, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void player_moby_lists_coll_off(void);
extern void annihilator_missile_tail_point(u8 *a0, u8 *a1);
extern void func_003C26C8(void *);
extern void func_L01_00448BD8(void *p, short *a, short n);
extern s32 gravity_slot_alloc(void *, void *, f32, f32, f32);
extern void func_0014AA48(u32 *, s32);

extern u32 hover_gunner_aim_scale_y_one_view_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B078, 4");
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[2];
    f32 f24;
    u8 pad28[0x58];
} MpRocketSpeedRow;
extern u8 hero_value_decode_table_us[];

static __inline__ MpRocketSpeedRow *Entry_0054AC10(s32 i) {
    return &((MpRocketSpeedRow *)mp_weapon_table_us)[i];
}
extern s32 non_flat_gravity_mp_us;
__asm__(".extern D_L39_00242B3C, 16");
extern RocketHero *D_L39_0024CE20_0054AC10[2] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20_0054AC10, 16");
extern V4_0054AC10 coll_hit_point_mp_us;
extern u8 rocket_trail_history_mp_us[];
extern short rocket_moby_list_mp_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024C140, 16");

static __inline__ s32 Check_0054AC10(RocketHero *g) {
    s16 flag = 0;

    if (g != 0) {
        u32 buf[2];
        u8 *b;
        u8 *p = &g->chk;
        s32 x = 0;
        s32 i;
        long t;

        t = *p;
        if (t != 0) {
            s32 n = *p;
            s32 m = n + 1;
            s32 k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
        if ((x ^ 0x92) != 0) {
            RocketPlayerInfo *q = g->info;
            if (q != 0) {
                if (q->w4 != 0) {
                    flag++;
                }
            }
        }
    }
    return (u8)flag;
}

static __inline__ s32 Dead_0054AC10(RocketHero *p) {
    return p->b1A14 != 0;
}

static __inline__ void vcopy_0054AC10(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

static __inline__ s32 Los_0054AC10(void *from, void *to, u8 *ignore, s32 team) {
    s32 hit;

    player_moby_lists_coll_on(team);
    hit = func_003CE740(from, to, 0, ignore, 0);
    player_moby_lists_coll_off();
    return hit;
}

/* localdecomp:start func_L39_0054ABA0 */
extern u8 hero_value_decode_table_us[];
extern s32 non_flat_gravity_mp_us;
extern RocketHero *D_L39_0024CE20_0054AC10[2] __attribute__((section(".sdata")));
extern V4_0054AC10 coll_hit_point_mp_us;
extern u8 rocket_trail_history_mp_us[];
extern short rocket_moby_list_mp_us[] __attribute__((section(".sdata")));

/* ---- draft body ---- */
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x30 - 0x22];
    f32 f30;
    u8 pad34[0x80 - 0x34];
} MpRocketDamageRow;

typedef struct {
    u8 pad0[0x18];
    struct RocketMoby *hit;
    s32 w1C;
    V4_0054AC10 v20;
    V4_0054AC10 v30;
    V4_0054AC10 v40;
} RocketCollResult;

typedef struct {
    V4_0054AC10 dir;
    struct RocketMoby *m;
    s32 w14;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
} RocketDamageRecord;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 padC[0x170 - 0xC];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} RocketNetState;

static __inline__ MpRocketDamageRow *Entry_0054B4B8(s32 i) {
    return &((MpRocketDamageRow *)mp_weapon_table_us)[i];
}

extern RocketHero *mp_player_objects_us[] __attribute__((section(".sdata")));
static __inline__ s32 Los_0054B4B8(void *from, void *to, s32 kind, void *ignore, s32 info, s32 a) {
    RocketHero *b = mp_player_objects_us[a];
    s32 hit;

    a = -1;
    if (b != 0) {
        a = b->w2548;
    }
    player_moby_lists_coll_on(a);
    hit = func_003CE740(from, to, kind, ignore, info);
    player_moby_lists_coll_off();
    return hit;
}

extern RocketCollResult coll_result_mp_us;
extern RocketHero *mp_player_objects_us[];
extern RocketNetState mp_network_state_us;
extern s32 rocket_status_message_id_mp_us;
__asm__(".extern D_L39_002412AC, 4");
extern s32 frame_count_mp_us;

extern f32 func_00388770(void *);
extern void func_00389118(void *, void *, void *);
extern f32 func_00388990(f32);
extern f32 func_00388978(f32);
extern f32 func_00388960(f32);
extern f32 func_00388800(void *, void *);
extern s32 func_003883C8(void *);
extern void func_L19_003AFE00(s32, void *, s32);
extern void damage_queue(void *, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern void big_blast_spawn(void *, void *, void *, s32, f32);
extern void rocket_explode_mp(void *, void *, void *, s32);
extern void rocket_trail_fx_mp(void *, void *, s32);
extern void rocket_incoming_check_mp(void *, void *, void *, f32);
extern void annihilator_missile_draw_callback(void *);
extern s32 sphere_in_view_mp(void *, void *, f32);
extern void draw_callback_add(void *, void *);
extern void projectile_curve_release(s32);
extern void RemoveMobyFromIndexList(void *, void *);
extern void rocket_id_release_mp(void *);
extern void func_003BD360(void *);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);

static __inline__ vu0_q vq_load(void *s) {
    vu0_q q;
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)s));
    return q;
}
static __inline__ void vq_add_qb(void *d, vu0_q qa, void *b) {
    vu0_q qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
static __inline__ void vq_sub_aq(void *d, void *a, vu0_q qb) {
    vu0_q qa, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
void rocket_update_mp(RocketMoby *m) {
    V4_0054AC10 q0;
    V4_0054AC10 v10;
    V4_0054AC10 v20;
    V4_0054AC10 v30;
    V4_0054AC10 v40;
    V4_0054AC10 v50;
    V4_0054AC10 v60;
    V4_0054AC10 v70;
    union {
        V4_0054AC10 v;
        u8 b[16];
    } u80;
    RocketDamageRecord desc;
    union {
        V4_0054AC10 v;
        u8 b[16];
    } uC0;
    f32 dist;
    s32 track;
    s32 locked;
    s32 forced;
    RocketVars *vars;
    RocketMoby *tgt;
    RocketMoby *hitobj;
    MpRocketDamageRow *cfg;
    V4_0054AC10 *dirv;
    f32 gain;
    f32 step;
    f32 maxturn;
    f32 len;
    f32 dot;
    f32 len2;
    f32 range;
    s32 lod;
    s32 hitflag;
    s32 kind;
    s32 i;
    /* hitpos: the 1 that m->bBC gets when the shot ends at a point (2: it hit an object). A local, not
     * the literal, for reload: it lives across calls (39) and is only ever set to 1, so local-alloc.c's
     * update_equiv_regs makes it REG_EQUIV to 1 and global.c leaves it without a register; reload1.c
     * then loads the 1 at each store. At the store in the b6E block v0 (&`coll_result_mp_us`.v20) and v1
     * (the v20 copy) are live, so find_reload_regs takes a0 (order_regs_for_reload, REG_ALLOC_ORDER):
     * a0 joins the spill registers, finish_spills offers it at every insn where it is free, and the
     * round robin of allocate_reload_reg over {v0, v1, a0, vf1, vf2} gives the other reloads retail's
     * registers (with the literal a0 is never a spill register: 13 rows). Precedent for a local
     * holding a stored constant: `hero_hold_layers_update_us`
     * (src/levels/shared/L01_004E8EE0.c, `u8 v = 1; p->active = v; ... v = 0;`, for loop.c). */
    s32 hitpos = 1; /* FAKEMATCH: extra temporary holding the stored 1, so reload picks retail's spill registers */

    vars = m->vars;
    tgt = vars->target;
    q0 = m->pos;
    gravity_up_at_mp(&m->pos, &v10, 1);
    track = 1;
    if (tgt != 0) {
        f32 *hp = func_0037E0B8(tgt);

        if (tgt->state == 0xFE || (tgt->state == 0xFD || (hp != 0 && hp[0] <= 0.0f))) {
            vars->target = 0;
            tgt = 0;
        } else {
            v20 = tgt->pos;
            if (hp != 0) {
                func_003886E8((u128_t *)&v30, (u128_t *)&tgt->mat[2], hp[4]);
                vec_add_ab(&v20, &v20, &v30);
            }
        }
    }
    locked = 0;
    forced = 0;
    if (vars->w64 != -1 && vars->b6D == 0 && vars->b6F == 0 && vars->b6C != 2) {
        if (vars->b6C != 4) track = 0;
    }
    if (tgt != 0 && ((frame_count_mp_us & 3) != 0 || (vars->b6C == 2 && vars->b6D == 0)) && vars->h24 < 0x127
        && (s8)tgt->state >= 0 && vars->b26 != 0) {
        vu0_q vE0;
        vu0_q vF0;

        v30.x = vars->x;
        v30.y = vars->y;
        v30.z = vars->z;
        v30.w = 0.0f;
        gain = 2.0f;
        step = 0.0187199991f;
        maxturn = 15.0f;
        vec_sub_ba(&v40, &v20, &v30);
        vec_add_ab(&v50, &v20, &v40);
        len = func_00388770(&v40);
        vF0 = vq_load(&v50);
        vE0 = vq_load(&m->pos);
        vq_add_qb(&v60, vF0, &vars->v40);
        vq_sub_aq(&v70, &v60, vE0);
        if (vars->w64 != -1 && vars->b6D == 0) {
            switch (vars->b6C) {
            case 2:
                gain = -7.0f;
                step = 6.28318548f;
                maxturn = 360.0f;
                track = 1;
                break;
            case 3:
                gain = 7.0f;
                break;
            case 4:
                track = 1;
                gain = 7.0f;
                break;
            }
        }
        dot = func_00388730(&vars->v30, &v70);
        len2 = func_00388770(&v70);
        range = func_003887C8(&v20, &m->pos);
        if (gain < dot && len2 != 0.0f && len != 0.0f) {
            f32 z = m->mat[0].z;
            f32 d;

            func_00388758(&u80.v, &v70, &vars->v30);
            func_00388830(&u80.v, &u80.v, 1.0f);
            d = func_00388770(&vars->v30) * func_00388770(&v70);
            if (d == 0.0f) {
                m->mat[0] = vars->v30;
            } else {
                f32 a = 1.57079637f - func_00388990(dot / d);
                f32 lim = maxturn * 0.0174532924f;
                f32 h;

                if (lim < a) {
                    a = lim;
                } else if (a < -lim) {
                    a = -lim;
                }
                h = a * 0.5f * vars->f60;
                func_003886E8((u128_t *)&u80.v, (u128_t *)&u80.v, func_00388978(h));
                u80.v.w = func_00388960(h);
                func_00389118(&m->mat[0], &vars->v30, &u80.v);
            }
            {
                f32 dz = m->mat[0].z - z;

                if (step < fabs_asm(dz)) {
                    m->mat[0].z = (0.0f < dz) ? z + step : z - step;
                }
            }
            func_00388758(&m->mat[1], &m->mat[0], &v10);
            func_00388830(&m->mat[1], &m->mat[1], 1.0f);
            func_00388758(&m->mat[2], &m->mat[1], &m->mat[0]);
            vars->v30 = m->mat[0];
            if (range <= vars->f18 && track != 0) {
                if (func_003CE740(&m->pos, &v20, 0x12, ((RocketHero *)vars->owner)->w2524, 0) == 0) {
                    *(u128_t *)&coll_result_mp_us.v20 = *(u128_t *)&v20;
                    coll_result_mp_us.w1C = -1;
                    locked = 1;
                    coll_result_mp_us.hit = tgt;
                }
            }
        } else if (dot < 0.0f) {
            vars->b6E = 1;
            if (vars->w64 != 0 && vars->b6D != 0 && vars->b6C == 0) {
                u80.b[2] = vars->w68;
                u80.b[0] = vars->w64;
                u80.b[1] = 3;
                if (mp_network_state_us.w170 == 0) {
                    func_0014AD08(mp_network_state_us.b7D4 | 0x80, mp_network_state_us.w4, -1, rocket_status_message_id_mp_us, 3, u80.b);
                }
                vars->b6C = 3;
            }
        }
        rocket_incoming_check_mp(m, &v20, &v40, range);
    } else {
        func_L19_003AFE00(vars->w50, &vars->v30, 0);
        m->mat[0] = vars->v30;
        func_00388758(&m->mat[1], &m->mat[0], &v10);
        func_00388830(&m->mat[1], &m->mat[1], 1.0f);
        func_00388758(&m->mat[2], &m->mat[1], &m->mat[0]);
    }
    if (tgt != 0) {
        vars->x = v20.x;
        vars->y = v20.y;
        vars->z = v20.z;
    }
    m->mat[0].w = m->mat[1].w = m->mat[2].w = 0.0f;
    func_003886E8((u128_t *)&v30, (u128_t *)&m->mat[0], vars->f18);
    vec_add_ab(&m->pos, &m->pos, &v30);
    if (m->pos.x < 2.0f || 1021.0f < m->pos.x || m->pos.y < 2.0f || 1021.0f < m->pos.y
        || m->pos.z < 2.0f || 1021.0f < m->pos.z) {
        RemoveMobyFromIndexList(m, rocket_moby_list_mp_us);
        projectile_curve_release(vars->w50);
        rocket_id_release_mp(m);
        func_003BD360(m);
        return;
    }
    annihilator_missile_tail_point((u8 *)m, (u8 *)&v40);
    {
        V4_0054AC10 *trail = (V4_0054AC10 *)(rocket_trail_history_mp_us + (vars->slot << 6));

        for (i = 3; i > 0; i--) {
            trail[i] = trail[i - 1];
        }
        trail[0] = v40;
    }
    lod = 4;
    v50 = m->pos;
    v50.w = 1.0f;
    if (sphere_in_view_mp(&v50, &dist, 96.0f) != -1) {
        if (dist < 1024.0f) {
            lod = 1;
        } else if (dist < 4096.0f) {
            lod = 2;
        } else {
            lod = 3;
        }
    }
    vars->b27++;
    if (lod < 4) {
        if (vars->b27 >= 4) {
            draw_callback_add(annihilator_missile_draw_callback, m);
        }
        rocket_trail_fx_mp(m, &q0, lod);
    }
    v60 = m->pos;
    func_003886E8((u128_t *)&v70, (u128_t *)&v10, -0.25f);
    vec_add_ba(&v70, &m->pos, &v70);
    if (func_003CE740(&v60, &v70, 2, 0, 0) != 0) {
        func_003886E8((u128_t *)&v60, (u128_t *)&v10, 0.25f);
        vec_add_ba(&m->pos, &coll_result_mp_us.v20, &v60);
    }
    desc.m = m;
    hitflag = 0;
    desc.w14 = 0x1030001;
    if (hero_weapon_upgraded_mp(vars->owner, 4) != 0) {
        cfg = Entry_0054B4B8(Entry_0054B4B8(4)->b21);
    } else {
        cfg = Entry_0054B4B8(4);
    }
    desc.f1C = cfg->f30;
    desc.w20 = 1;
    kind = 0;
    desc.dir = v30;
    func_00388830(&desc.dir, &desc.dir, 1.5f);
    desc.dir.w = 5627.9248f;
    desc.b18 = 3;
    desc.b19 = 3;
    desc.h1A = *(u16 *)((u8 *)m + 0xAA);
    desc.w28 = vars->w54;
    hitobj = (RocketMoby *)((RocketHero *)vars->owner)->w2524;
    if (track == 0) {
        kind = 2;
    } else if (vars->b6C == 3) {
        hitobj = tgt;
    }
    if (locked == 0) {
        s32 r;

        r = Los_0054B4B8(&q0, &m->pos, kind, hitobj, (s32)&desc, ((RocketHero *)vars->owner)->w2544);
        if (r == 0) {
            goto checked;
        }
    }
    hitobj = 0;
    if (locked != 0 && tgt != 0) {
        hitflag = 1;
        damage_queue(tgt, &desc);
    }
    if (coll_result_mp_us.hit != 0) {
        if ((u8 *)coll_result_mp_us.hit != ((RocketHero *)vars->owner)->w2524 && coll_result_mp_us.hit != vars->w0C) {
            m->bBC = 2;
            hitobj = m;
            m->pos = coll_result_mp_us.v20;
            if (coll_result_mp_us.hit == tgt) {
                hitflag = 1;
            }
        }
    } else if (coll_result_mp_us.w1C > 0) {
        m->bBC = hitpos;
        m->pos = coll_result_mp_us.v20;
    }
checked:
    if (m->bBC == 0 && vars->b6C == 1) {
        forced = 1;
        m->bBC = 1;
        *(u128_t *)&coll_result_mp_us.v20 = *(u128_t *)&m->pos;
        coll_result_mp_us.hit = m;
        coll_result_mp_us.w1C = -1;
    }
    if (vars->b6E != 0 && vars->b6C == 2) {
        /* Dead store (hitpos is 1 already), for sched1: with a set of hitpos in this block sched1 keeps
         * retail's order here (the v20 copy loaded after the lo_sum of &`coll_result_mp_us`.v20), so
         * local-alloc gives v0/v1/a1/a0 as retail; reload deletes the set (reload1.c deletes the insns
         * that made the equivalence of a pseudo without a register). Without it: 23 rows (21 for the
         * best order of the four statements). Precedents: `shock_blaster_update_us`, `shuttle_fly_path`. */
        m->bBC = hitpos = 1; /* FAKEMATCH: dead store to hitpos (already 1), keeps sched1's order in this block */
        *(u128_t *)&coll_result_mp_us.v20 = *(u128_t *)&v20;
        coll_result_mp_us.hit = tgt;
        coll_result_mp_us.w1C = -1;
    }
    if (m->bBC != 0) {
        s32 aim;

        if (vars->w64 != -1) {
            if (vars->b6D != 0) {
                u80.b[0] = vars->w64;
                u80.b[2] = vars->w68;
                u80.b[1] = hitflag ? 2 : 4;
                if (mp_network_state_us.w170 == 0) {
                    func_0014AD08(mp_network_state_us.b7D4 | 0xC0, mp_network_state_us.w4, -1, rocket_status_message_id_mp_us, 3, u80.b);
                }
            } else if (vars->w68 == mp_network_state_us.w8) {
                u80.b[0] = vars->w64;
                u80.b[2] = vars->w68;
                u80.b[1] = 1;
                if (mp_network_state_us.w170 == 0) {
                    func_0014AD08(mp_network_state_us.b7D4 | 0x80, mp_network_state_us.w4, -1, rocket_status_message_id_mp_us, 3, u80.b);
                }
            }
        }
        moby_play_sound_mp(0, 0, m);
        gravity_up_at_mp(&m->pos, &u80.v, 1);
        aim = 1;
        if (coll_result_mp_us.hit != 0 && coll_result_mp_us.w1C <= 0) {
            vec_sub_ba(&uC0.v, (u8 *)vars->owner + 0x23A0, &m->pos);
            func_00388830(&uC0.v, &uC0.v, 1.0f);
        } else {
            func_00388830(&uC0.v, &coll_result_mp_us.v40, 1.0f);
            if (0.1f <= fabs_asm(func_00388730(&uC0.v, &u80.v))) {
                aim = 0;
            }
        }
        {
            f32 h = 0.0f;

            if (aim != 0) {
                h = func_003BE7F0(&m->pos, 0, 0, 0.5f);
            }
            big_blast_spawn(m, &m->pos, &uC0.v, lod, h);
        }
        rocket_explode_mp(m, &u80.v, hitobj, forced);
        RemoveMobyFromIndexList(m, rocket_moby_list_mp_us);
        projectile_curve_release(vars->w50);
        rocket_id_release_mp(m);
        func_003BD360(m);
        return;
    }
    if (func_003883C8(&vars->h24) == 0 && !(90.0f < func_00388800(&m->pos, &((RocketHero *)vars->owner)->pos))) {
        return;
    }
    if (vars->w64 != -1 && vars->b6D != 0) {
        uC0.b[0] = vars->w64;
        uC0.b[2] = vars->w68;
        uC0.b[1] = 4;
        if (mp_network_state_us.w170 == 0) {
            func_0014AD08(mp_network_state_us.b7D4 | 0x80, mp_network_state_us.w4, -1, rocket_status_message_id_mp_us, 3, uC0.b);
        }
    }
    RemoveMobyFromIndexList(m, rocket_moby_list_mp_us);
    projectile_curve_release(vars->w50);
    rocket_id_release_mp(m);
    func_003BD360(m);
}
/* localdecomp:end func_L39_0054ABA0 */
