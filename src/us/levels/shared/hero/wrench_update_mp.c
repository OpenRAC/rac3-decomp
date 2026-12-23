#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0055B4D8 (src/levels/shared/L39_0055B4D8.c) */
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);

/* localdecomp:start func_L39_0055AA60 */
#include "vu0.h"
typedef int Q_0055B4D8 __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; u8 *ptr[0x980]; Q_0055B4D8 q[0x260]; } MpWrenchHero;
typedef union { u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; u8 *ptr[0x40]; Q_0055B4D8 q[0x10]; } MpWrenchMoby;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0055B4D8;
typedef struct { u8 b[0x80]; } MpWrenchSoundSlot;
typedef struct { s32 w[11]; } MpWrenchAttackRow;
typedef union { u8 b[0x80]; s8 c[0x80]; f32 f[0x20]; } MpWrenchWeaponRow;

extern u8 hero_value_decode_table_us[];
extern MpWrenchAttackRow hero_attack_table_l39_us[];
extern MpWrenchMoby *coll_result_mp_us[];
extern MpWrenchMoby *coll_query_moby_list_us[];
extern MpWrenchWeaponRow mp_weapon_table_us[];
extern MpWrenchSoundSlot mp_sound_state_us[];
extern s32 D_001D4BC0_sda_0055AA60;

extern u8 *guber_find(s32);
extern void func_003BD360(void *);
extern void reticle_marker_add(s32, void *, u32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void wrench_swing_trail_draw_mp(void);
extern void draw_callback_add(void *, void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_003BE418(void *, s32, s32);
extern void wrench_sync_anim_mp_us(u8 *);
extern void func_003BDA38(void *, s32, void *);
extern f32 func_00389380(f32, f32);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern s32 func_003CE740(void *, void *, s32, s32, s32);
extern s32 func_003D00C0(void);
extern s32 func_L01_00447C40(void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void wrench_sparks_mp(void *, void *);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern s32 hero_anim_passed_frame_mp(void *, f32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void func_00388880(void *, void *, f32);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern s32 wrench_sweep_test(void *, void *, void *, void *, void *, void *, s32);
extern s32 wrench_hit_blocked(void);
extern s32 wrench_hit_sound(void);
extern s32 func_003CF790(void *, f32, s32, void *, void *);
extern void update_moby_transform_history(void *, s32);
extern void moby_rotate_angles(void *, f32, f32, f32);
extern s32 func_00388398(void *);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void func_003886E8(void *, void *, f32);
/* level 39 calls func_L01_00348160's place; other levels call another copy of that empty function */
extern void func_L01_003477F0_0055AA60(void *);
extern void hero_anim_exit_loop_mp_us(void *, s32);
extern void sound_stop_mp(s32);
extern void hero_play_sound_mp(void *, s32, s32);
extern void clear_moby_transform_history(void *);
extern s32 moby_is_class_type_9_mp(void *);
extern MpWrenchMoby *func_0037E0B8(void *);
extern void func_003BEB58(void *, void *, void *, f32);
extern void wrench_spark_burst_mp(void *, s32);

/* the hero state's decoder (as `wrench_sync_anim_mp_us` writes it) */
static __inline__ u32 Dec_0055B4D8(u8 *p) {
    u32 buf[2];
    u8 *b;
    s32 x;
    long t;
    s32 i;

    t = *p;
    if (t == 0) {
        x = 0;
    } else {
        s32 m;
        s32 k;
        s32 n = *p;
        m = n + 1;
        k = ((s32)p - n) & 7;
        b = (u8 *)buf;
        for (i = 0; i < 40; i += 5) {
            *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        buf[0] ^= (u32)p;
        buf[1] ^= buf[0];
        x = buf[1];
    }
    return x;
}

/* the same decoder with the key read once (Dec_00663DA8's form) */
static __inline__ u32 DecB_0055B4D8(u8 *q) {
    u32 buf[2];
    u32 r;
    s32 n;
    s32 m;
    s32 k;
    s32 i;
    u8 *d;

    if (*q == 0) {
        r = 0;
    } else {
        n = *q;
        m = n + 1;
        k = ((s32)q - n) & 7;
        d = (u8 *)buf;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        buf[0] ^= (u32)q;
        buf[1] ^= buf[0];
        r = buf[1];
    }
    return r;
}

static __inline__ s32 Eq_0055B4D8(u32 a, u32 b) {
    return (a ^ b) == 0;
}

static __inline__ s32 IsB_0055B4D8(u8 *p, u32 v) {
    return Eq_0055B4D8(DecB_0055B4D8(p), v);
}

static __inline__ s32 Is_0055B4D8(u8 *p, u32 v) {
    return Eq_0055B4D8(Dec_0055B4D8(p), v);
}

/* the weapon table entry of gadget id (its upgraded row when `hero_weapon_upgraded_mp` says so) */
static __inline__ MpWrenchWeaponRow *Weap_0055B4D8(u8 *h, s32 id) {
    if (hero_weapon_upgraded_mp(h, id) != 0) {
        return &mp_weapon_table_us[mp_weapon_table_us[id].c[0x21]];
    }
    return &mp_weapon_table_us[id];
}

void wrench_update_mp(MpWrenchMoby *m) {
    MpWrenchHero *H;
    MpWrenchMoby *pv;
    s32 st;

    H = (MpWrenchHero *)guber_find(m->i[0x90 / 4]);
    if (H == 0) {
        func_003BD360(m);
        return;
    }
    pv = (MpWrenchMoby *)m->ptr[0x68 / 4];
    H->b[0x46C] = 0;
    if (H->i[0x474 / 4] == 3) {
        return;
    }
    st = m->b[0x20];
    switch (st) {
    case 0: {
        s32 ok;
        s32 hit;
        f32 yaw;
        f32 d;
        MpWrenchAttackRow *row;

        m->ptr[0xB8 / 4] = H->ptr[0x2524 / 4];
        st = Dec_0055B4D8(H->b + 0x19E4);
        if (Eq_0055B4D8(st, 1) || Is_0055B4D8(H->b + 0x19E4, 0x1D)) {
            if (((MpWrenchMoby *)H->ptr[0x2524 / 4])->uh[0x34 / 2] & 1) {
                if (H->b[0x1A14] != 0) {
                    reticle_marker_add(H->b[0x24C9], m, 0xFF917267, 0, 0x25, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                }
            }
        }
        if (pv != 0 && pv->f[0x70 / 4] != 0.0f) {
            draw_callback_add(wrench_swing_trail_draw_mp, m);
        }
        if (D_001D4BC0_sda_0055AA60 == 0) {
            m->uh[0x34 / 2] &= ~0x10;
        } else {
            m->u[0x78 / 4] = 0x80909090;
            m->uh[0x34 / 2] |= 0x10;
        }
        st = m->b[0x43];
        switch ((u8)st) {
        case 0:
            break;
        case 0xE:
            if (m->b[0x60] & 2) {
                func_003BE4F0(m, 1, 0, 5);
            }
            return;
        default:
            if (H->b[0x1A10] != 0) {
                if ((u8)(st - 0xF) >= 2) {
                    func_003BE4F0(m, 0xF, 0, 4);
                } else if ((m->b[0x60] & 2) && (u8)st == 0xF) {
                    func_003BE4F0(m, 0x10, 0, 5);
                }
                return;
            }
            if ((u8)(st - 0xF) < 2) {
                func_003BE4F0(m, 0xE, 0, 2);
                return;
            }
            break;
        }
        if ((m->b[0x60] & 2) && !Is_0055B4D8(H->b + 0x19E4, 0x37)
            && !Is_0055B4D8(H->b + 0x19E6, 0x22) && m->b[0x43] != 1) {
            func_003BE4F0(m, 1, 0, 5);
        }
        if (m->b[0x42] == 6) {
            func_003BE418(m, 1, 0);
        }
        wrench_sync_anim_mp_us((u8 *)m);
        if (!Is_0055B4D8(H->b + 0x19E4, 0x13) && !Is_0055B4D8(H->b + 0x19E4, 0x20)
            && !Is_0055B4D8(H->b + 0x19E4, 0x2A) && !Is_0055B4D8(H->b + 0x19E4, 0x6F)
            && !Is_0055B4D8(H->b + 0x19E4, 0x14)) {
            if (m->b[0x43] >= 3) {
                if (m->b[0x43] < 6) {
                    func_003BE4F0(m, 1, 0, 4);
                }
            }
        }
        {
            MpWrenchMoby *o = (MpWrenchMoby *)H->ptr[0x2524 / 4];
            if (o->b[0x43] != o->b[0x42] || o->b[0x41] - o->b[0x40] >= 3) {
                pv->uh[0x74 / 2]++;
            }
        }
        m->f[0x48 / 4] = H->f[0x610 / 4];
        row = &hero_attack_table_l39_us[H->h[0x107C / 2]];
        if (!IsB_0055B4D8(H->b + 0x19E6, 6) && !Is_0055B4D8(H->b + 0x19E4, 0x2A)) {
            return;
        }
        ok = 1;
        if (H->i[0x61C / 4] != 0 || H->f[0x628 / 4] < (f32)row->w[0x1C / 4]
            || (f32)row->w[0x20 / 4] < H->f[0x628 / 4]) {
            ok = 0;
        }
        hit = 0;
        if (pv->h[0x7C / 2] != pv->h[0x74 / 2]) {
            u8 a = ((MpWrenchMoby *)H->ptr[0x2524 / 4])->b[0x42];
            if (a == ((MpWrenchMoby *)H->ptr[0x2524 / 4])->b[0x43]) {
                if (a == 0x17) {
                    s32 x = 0.0f <= H->f[0x628 / 4];
                    hit = x;
                } else if (a == 0x18) {
                    s32 x = 0.0f <= H->f[0x628 / 4];
                    hit = x;
                } else if (a == 0x19) {
                    s32 x = 12.0f <= H->f[0x628 / 4];
                    hit = x;
                } else if (a == 0x27) {
                    s32 x = 23.0f <= H->f[0x628 / 4];
                    hit = x;
                }
            }
        }
        if (hit) {
            pv->f[0x70 / 4] = 1.0f;
            pv->h[0x7C / 2] = pv->h[0x74 / 2];
        }
        d = 0.0f;
        H->q[0x1010 / 16] = H->q[0xFF0 / 16];
        H->q[0x1000 / 16] = H->q[0xFE0 / 16];
        yaw = H->f[0xB8 / 4];
        func_003BDA38(m, 1, H->b + 0xFF0);
        func_003BDA38(H->ptr[0x2524 / 4], 0, H->b + 0xFE0);
        if (Is_0055B4D8(H->b + 0x19E4, 0x13) || Is_0055B4D8(H->b + 0x19E4, 0x6F)
            || Is_0055B4D8(H->b + 0x19E4, 0x2A)) {
            yaw = func_00388A28(H->f[0xFF0 / 4] - H->f[0xA0 / 4], H->f[0xFF4 / 4] - H->f[0xA4 / 4]);
            if (hero_attack_table_l39_us[H->h[0x107C / 2]].w[1] == 1) {
                yaw = func_00389380(yaw, -1.5707964f);
            } else {
                yaw = func_00389380(yaw, 1.5707964f);
            }
        }
        {
            V4_0055B4D8 s0;

            {
                vec_sub_ab(&s0, H->b + 0xFF0, H->b + 0xFE0);
                func_00388830(&s0, &s0, func_00388770(&s0) + 0.17f);
                if (!Is_0055B4D8(H->b + 0x19E6, 0xF) && !Is_0055B4D8(H->b + 0x19E4, 0x6F)
                    && !Is_0055B4D8(H->b + 0x19E4, 0x14)) {
                    d = func_00389468(H->f[0xB8 / 4], func_00388A28(H->f[0xFF0 / 4] - H->f[0xA0 / 4], H->f[0xFF4 / 4] - H->f[0xA4 / 4]));
                    if (d > 1.5707964f) {
                        ok = 0;
                    }
                    wrench_line_shorten_mp(H->b, (f32 *)&s0);
                }
                vec_add_ab(H->b + 0xFF0, H->b + 0xFE0, &s0);
            }
        }
        if (!Is_0055B4D8(H->b + 0x19E4, 0x2A) && !Is_0055B4D8(H->b + 0x19E4, 0x6F) && d < 1.2217305f
            && H->i[0x2F0 / 4] >= 11) {
            V4_0055B4D8 s0, s1, s2, s3;
            f32 ang;

            {
                *(Q_0055B4D8 *)&s0 = H->q[0xA0 / 16];
                hero_raise_along_up(H, &s0, &s0, 0.5f);
                ang = func_00388A28(H->f[0xFF0 / 4] - H->f[0xA0 / 4], H->f[0xFF4 / 4] - H->f[0xA4 / 4]);
                *(Q_0055B4D8 *)&s1 = H->q[0xA0 / 16];
                hero_raise_along_up(H, &s1, &s1, 0.5f);
                s2.x = func_00388960(ang) * 1.4f;
                s2.y = func_00388978(ang) * 1.4f;
                s2.z = 0.0f;
                wrench_line_shorten_mp(H->b, (f32 *)&s2);
                vec_add_ab(&s1, &s1, &s2);
                if (H->h[0x107E / 2] == 0 && func_003CE740(&s0, &s1, 2, 0, 0) != 0 && func_003D00C0() != 0
                    && (coll_result_mp_us[0x18 / 4] == 0 || func_L01_00447C40(coll_result_mp_us[0x18 / 4]) != 0)) {
                    H->h[0x107E / 2] = 1;
                    moby_play_sound_mp(2, 0, m);
                    wrench_sparks_mp(m, H);
                    if (coll_result_mp_us[0x18 / 4] != 0) {
                        if (H->b[0x1A06] == 0) {
                            s3.x = func_00388960(yaw);
                            s3.y = func_00388978(yaw);
                            s3.z = 0.0f;
                        } else {
                            *(Q_0055B4D8 *)&s3 = H->q[0x20 / 16];
                        }
                        damage_queue_add(coll_result_mp_us[0x18 / 4], m, 0x10001, &coll_result_mp_us[0x20 / 4], &s3, 1.0f);
                    }
                }
            }
        }
        if (Is_0055B4D8(H->b + 0x19E4, 0x14) && hero_anim_passed_frame_mp(H, 27.0f) != 0) {
            V4_0055B4D8 s0, s1;

            {
                moby_play_sound_mp(2, 0, m);
                *(Q_0055B4D8 *)&s1 = *(Q_0055B4D8 *)&s0 = H->q[0xFF0 / 16];
                hero_raise_along_up(H, &s0, &s0, 0.7f);
                hero_raise_along_up(H, &s1, &s1, -0.9f);
                if (func_003CE740(&s0, &s1, 2, 0, 0) != 0) {
                    wrench_sparks_mp(m, H);
                }
            }
        }
        if (!ok) {
            return;
        }
        {
            V4_0055B4D8 s0, s1, s2, s3;
            f32 rad;
            f32 k;
            f32 dmg;

            dmg = Weap_0055B4D8(H->b, 10)->f[0x30 / 4];
            k = 1.0f;
            if (IsB_0055B4D8(H->b + 0x19E4, 0x14)) {
                dmg = Weap_0055B4D8(H->b, 10)->f[0x34 / 4];
                k = 1.55f;
            }
            s3.x = func_00388960(yaw);
            s3.y = func_00388978(yaw);
            s3.z = 0.0f;
            damage_info_fill(&s0, m, 0x10001, dmg, &s3);
            func_00388880(&s0, &s0, k);
            s0.w = 5627.925f;
            ((u8 *)&s0)[0x19] = 1;
            ((u16 *)&s0)[0x1A / 2] = m->uh[0xAA / 2];
            s0.z = 1.0f;
            ((u8 *)&s0)[0x18] = 0;
            if (H->b[0x1A06] != 0) {
                qzero(&s3);
                moby_add_local_offset(H->ptr[0x2524 / 4], &s3, 1.0f, 0.0f, 1.0f);
            }
            if (wrench_sweep_test(H->b + 0xFE0, H->b + 0xFF0, H->b + 0x1000, H->b + 0x1010, H->ptr[0x2524 / 4], &s0, 5) != 0
                && coll_result_mp_us[0x18 / 4] != 0 && wrench_hit_blocked() == 0 && H->h[0x107E / 2] == 0) {
                if (coll_result_mp_us[0x18 / 4] == 0 || (MpWrenchMoby *)coll_result_mp_us[0x18 / 4]->ptr[0x24 / 4] == 0
                    || ((MpWrenchMoby *)coll_result_mp_us[0x18 / 4]->ptr[0x24 / 4])->b[0x46] != 0x14) {
                    H->h[0x107E / 2] = 1;
                    moby_play_sound_mp(wrench_hit_sound(), 0, m);
                    wrench_sparks_mp(m, H);
                }
            }
            {
                V4_0055B4D8 s4, s5;

                vec_sub_ab(&s5, H->b + 0xFF0, H->b + 0xFE0);
                func_00388830(&s5, &s5, func_00388770(&s5) - 0.085f);
                vec_add_ab(&s4, &s5, H->b + 0xFE0);
                rad = 0.35f;
                if (Is_0055B4D8(H->b + 0x19E6, 0xF)) {
                    rad = 0.7f;
                }
                if (Is_0055B4D8(H->b + 0x19E4, 0x14)) {
                    rad = 0.47f;
                }
                if (func_003CF790(&s4, rad, 0, H->ptr[0x2524 / 4], &s0) != 0) {
                    if ((coll_query_moby_list_us[0] == 0 || coll_query_moby_list_us[0]->ptr[0x24 / 4] == 0
                         || ((MpWrenchMoby *)coll_query_moby_list_us[0]->ptr[0x24 / 4])->b[0x46] != 0x12)
                        && wrench_hit_blocked() == 0 && H->h[0x107E / 2] == 0) {
                        H->h[0x107E / 2] = 1;
                        moby_play_sound_mp(wrench_hit_sound(), 0, m);
                        wrench_sparks_mp(m, H);
                    }
                }
            }
        }
        break;
    }
    case 10:
    case 11: {
        V4_0055B4D8 s0, s1;
        s32 reached;
        s32 close;
        s32 hit;
        f32 dist;
        f32 k;

        update_moby_transform_history(H->b + 0x1780, 0);
        m->ptr[0xB8 / 4] = H->ptr[0x2524 / 4];
        H->b[0x46C] = 2;
        if (m->b[0x20] == 10) {
            s32 id = H->i[0x2404 / 4];
            MpWrenchSoundSlot *e;
            if (id == -1 || (e = &mp_sound_state_us[id], *(u8 **)&e->b[0xDC] != H->ptr[0x2524 / 4]) || e->b[0xD0] == 0) {
                H->i[0x2404 / 4] = moby_play_sound_mp(0xB, 4, H->ptr[0x2524 / 4]);
            }
        }
        moby_rotate_angles(m, 0.0f, 0.0f, 0.40724349f);
        if (H->h[0x107E / 2] != 0 && func_00388398(&pv->b[0x6C]) != 0) {
            H->h[0x107E / 2] = 0;
        }
        if (H->b[0x1A06] == 0) {
            f32 g = func_003BE7F0(&m->q[1], 0, 0, 0.5f);
            f32 y = m->f[0x18 / 4];
            if (y - g < 0.8f) {
                g += 0.55f;
                if (y < g) {
                    func_003BEBF8(&m->f[0x18 / 4], g, 0.0666666701f);
                } else {
                    func_003BEBF8(&m->f[0x18 / 4], g, 0.0166666675f);
                }
            }
        }
        *(Q_0055B4D8 *)&s0 = m->q[1];
        if (m->b[0x20] == 10) {
            *(Q_0055B4D8 *)&s1 = H->q[0x180 / 16];
            func_003886E8(&s1, &s1, 0.98f);
            vec_add_ba(&m->q[1], &m->q[1], &s1);
            func_00388830(&s1, &pv->q[4], pv->f[0x60 / 4]);
            vec_add_ab(&m->q[1], &m->q[1], &s1);
            pv->f[0x64 / 4] += 0.000787037017f;
            func_003BEBF8(&pv->f[0x60 / 4], 0.0f, pv->f[0x64 / 4]);
            if (pv->f[0x60 / 4] == 0.0f) {
                m->b[0x20] = 11;
            }
            close = 0;
            if (Is_0055B4D8(H->b + 0x19E4, 0x31) || Is_0055B4D8(H->b + 0x19E4, 0x64)
                || Is_0055B4D8(H->b + 0x19E4, 0x66)) {
                close = 1;
            }
            if (close) {
                m->b[0x20] = 11;
            }
        } else {
            reached = 0;
            *(Q_0055B4D8 *)&s1 = H->q[0x180 / 16];
            func_003886E8(&s1, &s1, 0.98f);
            vec_add_ba(&m->q[1], &m->q[1], &s1);
            func_L01_003477F0_0055AA60(m);
            vec_sub_ab(&s1, H->b + 0x430, &m->q[1]);
            pv->f[0x64 / 4] += 0.000250000012f;
            pv->f[0x60 / 4] += pv->f[0x64 / 4];
            dist = func_00388770(&s1);
            if (dist / pv->f[0x60 / 4] < 5.0f && m->b[0x43] != 1) {
                func_003BE4F0(m, 1, 0, 5);
            }
            if (dist <= pv->f[0x60 / 4]) {
                pv->f[0x60 / 4] = dist;
                reached = 1;
            }
            func_00388830(&s1, &s1, pv->f[0x60 / 4]);
            vec_add_ab(&m->q[1], &m->q[1], &s1);
            if (dist / pv->f[0x60 / 4] < 4.0f && H->i[0x630 / 4] != -1) {
                s32 id;
                MpWrenchSoundSlot *e;
                hero_anim_exit_loop_mp_us(H, 2);
                H->i[0x634 / 4] = 0xD;
                id = H->i[0x2404 / 4];
                if (id != -1 && (e = &mp_sound_state_us[id], *(u8 **)&e->b[0xDC] == H->ptr[0x2524 / 4]) && e->b[0xD0] != 0) {
                    sound_stop_mp(id);
                }
                H->i[0x2404 / 4] = -1;
            }
            close = 0;
            if (Is_0055B4D8(H->b + 0x19E4, 0x31) || Is_0055B4D8(H->b + 0x19E4, 0x64)
                || Is_0055B4D8(H->b + 0x19E4, 0x66) || dist > 32.0f) {
                close = 1;
            }
            if (reached || close) {
                s32 id;
                MpWrenchSoundSlot *e;
                if (!close) {
                    hero_play_sound_mp(H, 5, 0);
                }
                id = H->i[0x2404 / 4];
                if (id != -1 && (e = &mp_sound_state_us[id], *(u8 **)&e->b[0xDC] == H->ptr[0x2524 / 4]) && e->b[0xD0] != 0) {
                    sound_stop_mp(id);
                }
                H->i[0x2404 / 4] = -1;
                clear_moby_transform_history(H->b + 0x1780);
                H->b[0x46A] = 0;
                m->b[0x20] = 0;
            }
        }
        hit = 0;
        if (func_003CE740(&s0, &m->q[1], 2, 0, 0) != 0 && func_003D00C0() != 0) {
            if (coll_result_mp_us[0x18 / 4] == 0 || moby_is_class_type_9_mp(coll_result_mp_us[0x18 / 4]) == 0) {
                hit = ((s32 *)coll_result_mp_us)[0x1C / 4] != 0;
            }
        }
        if (hit || pv->h[0x76 / 2] != 0) {
            pv->h[0x76 / 2] = 0;
            if (H->h[0x107E / 2] == 0) {
                pv->i[0x6C / 4] = 0x1E;
                H->h[0x107E / 2] = 1;
                moby_play_sound_mp(2, 0, m);
            }
            if (m->b[0x20] == 10) {
                wrench_sparks_mp(m, H);
                pv->f[0x60 / 4] *= 0.5f;
                m->b[0x20] = 11;
            }
        }
        k = 1.2f;
        if (m->b[0x20] == 11) {
            k = -0.37f;
        }
        {
            V4_0055B4D8 s2, s3, s4, s5, s6, s7;

            func_00388830(&s4, &pv->q[4], k);
            damage_info_fill(&s1, m, 0x10001, Weap_0055B4D8(H->b, 10)->f[0x30 / 4], &s4);
            s1.z = 1.0f;
            if (H->b[0x1A06] != 0) {
                qzero(&s1);
                moby_add_local_offset(H->ptr[0x2524 / 4], &s1, k, 0.0f, 1.0f);
            }
            ((u8 *)&s1)[0x19] = 1;
            s1.w = 5627.925f;
            ((u8 *)&s1)[0x18] = 0;
            ((u16 *)&s1)[0x1A / 2] = H->uh[0x108C / 2] + 1;
            func_003BDA38(m, 1, &s5);
            if (func_003CF790(&s5, 0.4f, 0, H->ptr[0x2524 / 4], &s1) != 0
                || (func_003BDA38(m, 0, &s5), func_003CF790(&s5, 0.4f, 0, H->ptr[0x2524 / 4], &s1) != 0)) {
                if (H->h[0x107E / 2] == 0 && coll_result_mp_us[0x18 / 4] != 0
                    && (coll_result_mp_us[0x18 / 4]->ptr[0x24 / 4] == 0 || ((MpWrenchMoby *)coll_result_mp_us[0x18 / 4]->ptr[0x24 / 4])->b[0x46] != 0x14)) {
                    MpWrenchMoby *q = func_0037E0B8(coll_result_mp_us[0x18 / 4]);
                    if (q == 0 || q->h[0x1C / 2] == 0 || (MpWrenchMoby *)q->ptr[0x18 / 4] != m) {
                        *(Q_0055B4D8 *)&s7 = coll_result_mp_us[0x18 / 4]->q[1];
                        func_003BEB58(&s6, &s5, &s7, 0.5f);
                        wrench_spark_burst_mp(&s6, 5);
                        pv->i[0x6C / 4] = 0x1E;
                        H->h[0x107E / 2] = 1;
                        moby_play_sound_mp(wrench_hit_sound(), 0, m);
                    }
                }
            }
        }
        break;
    }
    }
}
/* localdecomp:end func_L39_0055AA60 */
