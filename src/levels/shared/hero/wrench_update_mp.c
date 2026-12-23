#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"

/* declared by functions of L39_0055B418.c, which this file was cut from */
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L39_0055B4D8 */
#include "vu0.h"
typedef int Q_0055B4D8 __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; u8 *ptr[0x980]; Q_0055B4D8 q[0x260]; } MpWrenchHero;
typedef union { u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; u8 *ptr[0x40]; Q_0055B4D8 q[0x10]; } MpWrenchMoby;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0055B4D8;
typedef struct { u8 b[0x80]; } MpWrenchSoundSlot;
typedef struct { s32 w[11]; } MpWrenchAttackRow;
typedef union { u8 b[0x80]; s8 c[0x80]; f32 f[0x20]; } MpWrenchWeaponRow;

extern u8 hero_value_decode_table[];
extern MpWrenchAttackRow hero_attack_table[];
extern MpWrenchMoby *coll_result[];
extern MpWrenchMoby *coll_query_moby_list[];
extern MpWrenchWeaponRow mp_weapon_table[];
extern MpWrenchSoundSlot mp_sound_block[];
extern s32 D_001D4BC0_sda;

extern u8 *guber_find(s32);
extern void moby_remove(void *);
extern void reticle_marker_add(s32, void *, u32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void wrench_swing_trail_draw_mp(void);
extern void draw_callback_add(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_anim_cut(void *, s32, s32);
extern void wrench_sync_anim_mp(u8 *);
extern void moby_point_position(void *, s32, void *);
extern f32 angle_add(f32, f32);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern s32 collision_hit_material(void);
extern s32 func_L01_0044AEB8(void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void wrench_sparks_mp(void *, void *);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern s32 hero_anim_passed_frame_mp(void *, f32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void set_vector_length_xy(void *, void *, f32);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern s32 wrench_sweep_test(void *, void *, void *, void *, void *, void *, s32);
extern s32 wrench_hit_blocked(void);
extern s32 wrench_hit_sound(void);
extern s32 ball_damage(void *, f32, s32, void *, void *);
extern void update_moby_transform_history(void *, s32);
extern void moby_rotate_angles(void *, f32, f32, f32);
extern s32 timer_tick(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 approach_float(f32 *, f32, f32);
extern void vec_scale(void *, void *, f32);
/* level 39 calls func_L01_00348160's place; other levels call another copy of that empty function */
extern void func_L01_00348160_0055B4D8(void *);
extern void hero_anim_exit_loop_mp(void *, s32);
extern void sound_stop_mp(s32);
extern void hero_play_sound_mp(void *, s32, s32);
extern void clear_moby_transform_history(void *);
extern s32 moby_is_class_type_9_mp(void *);
extern MpWrenchMoby *moby_damage_record(void *);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void wrench_spark_burst_mp(void *, s32);

/* the hero state's decoder (as `wrench_sync_anim_mp` writes it) */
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
            *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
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
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        buf[0] ^= (u32)q;
        buf[1] ^= buf[0];
        r = buf[1];
    }
    return r;
}

/* Returns 1 when the two words are equal. */
static __inline__ s32 Eq_0055B4D8(u32 a, u32 b) {
    return (a ^ b) == 0;
}

/* Returns 1 when the protected byte behind the handle decodes to v (key read once). */
static __inline__ s32 IsB_0055B4D8(u8 *p, u32 v) {
    return Eq_0055B4D8(DecB_0055B4D8(p), v);
}

/* Returns 1 when the protected byte behind the handle decodes to v. */
static __inline__ s32 Is_0055B4D8(u8 *p, u32 v) {
    return Eq_0055B4D8(Dec_0055B4D8(p), v);
}

/* the weapon table entry of gadget id (its upgraded row when `hero_weapon_upgraded_mp` says so) */
static __inline__ MpWrenchWeaponRow *Weap_0055B4D8(u8 *h, s32 id) {
    if (hero_weapon_upgraded_mp(h, id) != 0) {
        return &mp_weapon_table[mp_weapon_table[id].c[0x21]];
    }
    return &mp_weapon_table[id];
}

/* Per-frame update of the multiplayer wrench. In the hand it picks its animation, traces the
   swing and combo hits, sparks and damages what it meets; thrown (state 10) it flies out slowing
   down, then returns to the hero (state 11) until it is caught or recalled. */
void wrench_update_mp(MpWrenchMoby *wrench) {
    MpWrenchHero *ratchet;
    MpWrenchMoby *vars;
    s32 st;

    ratchet = (MpWrenchHero *)guber_find(wrench->i[0x90 / 4]);
    if (ratchet == 0) {
        moby_remove(wrench);
        return;
    }
    vars = (MpWrenchMoby *)wrench->ptr[0x68 / 4];
    ratchet->b[0x46C] = 0;
    if (ratchet->i[0x474 / 4] == 3) {
        return;
    }
    st = wrench->b[0x20];
    switch (st) {
    case 0: {
        s32 can_hit;
        s32 swing_start;
        f32 yaw;
        f32 aim_diff;
        MpWrenchAttackRow *weapon_row;

        wrench->ptr[0xB8 / 4] = ratchet->ptr[0x2524 / 4];
        st = Dec_0055B4D8(ratchet->b + 0x19E4);
        if (Eq_0055B4D8(st, 1) || Is_0055B4D8(ratchet->b + 0x19E4, 0x1D)) {
            if (((MpWrenchMoby *)ratchet->ptr[0x2524 / 4])->uh[0x34 / 2] & 1) {
                if (ratchet->b[0x1A14] != 0) {
                    reticle_marker_add(ratchet->b[0x24C9], wrench, 0xFF917267, 0, 0x25, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                }
            }
        }
        if (vars != 0 && vars->f[0x70 / 4] != 0.0f) {
            draw_callback_add(wrench_swing_trail_draw_mp, wrench);
        }
        if (D_001D4BC0_sda == 0) {
            wrench->uh[0x34 / 2] &= ~0x10;
        } else {
            wrench->u[0x78 / 4] = 0x80909090;
            wrench->uh[0x34 / 2] |= 0x10;
        }
        st = wrench->b[0x43];
        switch ((u8)st) {
        case 0:
            break;
        case 0xE:
            if (wrench->b[0x60] & 2) {
                moby_anim_blend(wrench, 1, 0, 4);
            }
            return;
        default:
            if (ratchet->b[0x1A10] != 0) {
                if ((u8)(st - 0xF) >= 2) {
                    moby_anim_blend(wrench, 0xF, 0, 3);
                } else if ((wrench->b[0x60] & 2) && (u8)st == 0xF) {
                    moby_anim_blend(wrench, 0x10, 0, 4);
                }
                return;
            }
            if ((u8)(st - 0xF) < 2) {
                moby_anim_blend(wrench, 0xE, 0, 2);
                return;
            }
            break;
        }
        if ((wrench->b[0x60] & 2) && !Is_0055B4D8(ratchet->b + 0x19E4, 0x37)
            && !Is_0055B4D8(ratchet->b + 0x19E6, 0x22) && wrench->b[0x43] != 1) {
            moby_anim_blend(wrench, 1, 0, 4);
        }
        if (wrench->b[0x42] == 6) {
            moby_anim_cut(wrench, 1, 0);
        }
        wrench_sync_anim_mp((u8 *)wrench);
        if (!Is_0055B4D8(ratchet->b + 0x19E4, 0x13) && !Is_0055B4D8(ratchet->b + 0x19E4, 0x20)
            && !Is_0055B4D8(ratchet->b + 0x19E4, 0x2A) && !Is_0055B4D8(ratchet->b + 0x19E4, 0x6F)
            && !Is_0055B4D8(ratchet->b + 0x19E4, 0x14)) {
            if (wrench->b[0x43] >= 3) {
                if (wrench->b[0x43] < 6) {
                    moby_anim_blend(wrench, 1, 0, 3);
                }
            }
        }
        {
            MpWrenchMoby *o = (MpWrenchMoby *)ratchet->ptr[0x2524 / 4];
            if (o->b[0x43] != o->b[0x42] || o->b[0x41] - o->b[0x40] >= 3) {
                vars->uh[0x74 / 2]++;
            }
        }
        wrench->f[0x48 / 4] = ratchet->f[0x610 / 4];
        weapon_row = &hero_attack_table[ratchet->h[0x107C / 2]];
        if (!IsB_0055B4D8(ratchet->b + 0x19E6, 6) && !Is_0055B4D8(ratchet->b + 0x19E4, 0x2A)) {
            return;
        }
        can_hit = 1;
        if (ratchet->i[0x61C / 4] != 0 || ratchet->f[0x628 / 4] < (f32)weapon_row->w[0x1C / 4]
            || (f32)weapon_row->w[0x20 / 4] < ratchet->f[0x628 / 4]) {
            can_hit = 0;
        }
        swing_start = 0;
        if (vars->h[0x7C / 2] != vars->h[0x74 / 2]) {
            u8 a = ((MpWrenchMoby *)ratchet->ptr[0x2524 / 4])->b[0x42];
            if (a == ((MpWrenchMoby *)ratchet->ptr[0x2524 / 4])->b[0x43]) {
                if (a == 0x17) {
                    s32 x = 0.0f <= ratchet->f[0x628 / 4];
                    swing_start = x;
                } else if (a == 0x18) {
                    s32 x = 0.0f <= ratchet->f[0x628 / 4];
                    swing_start = x;
                } else if (a == 0x19) {
                    s32 x = 12.0f <= ratchet->f[0x628 / 4];
                    swing_start = x;
                } else if (a == 0x27) {
                    s32 x = 23.0f <= ratchet->f[0x628 / 4];
                    swing_start = x;
                }
            }
        }
        if (swing_start) {
            vars->f[0x70 / 4] = 1.0f;
            vars->h[0x7C / 2] = vars->h[0x74 / 2];
        }
        aim_diff = 0.0f;
        ratchet->q[0x1010 / 16] = ratchet->q[0xFF0 / 16];
        ratchet->q[0x1000 / 16] = ratchet->q[0xFE0 / 16];
        yaw = ratchet->f[0xB8 / 4];
        moby_point_position(wrench, 1, ratchet->b + 0xFF0);
        moby_point_position(ratchet->ptr[0x2524 / 4], 0, ratchet->b + 0xFE0);
        if (Is_0055B4D8(ratchet->b + 0x19E4, 0x13) || Is_0055B4D8(ratchet->b + 0x19E4, 0x6F)
            || Is_0055B4D8(ratchet->b + 0x19E4, 0x2A)) {
            yaw = fast_atan2(ratchet->f[0xFF0 / 4] - ratchet->f[0xA0 / 4], ratchet->f[0xFF4 / 4] - ratchet->f[0xA4 / 4]);
            if (hero_attack_table[ratchet->h[0x107C / 2]].w[1] == 1) {
                yaw = angle_add(yaw, -1.5707964f);
            } else {
                yaw = angle_add(yaw, 1.5707964f);
            }
        }
        {
            V4_0055B4D8 s0;

            {
                vec_sub_ab(&s0, ratchet->b + 0xFF0, ratchet->b + 0xFE0);
                vec_set_length(&s0, &s0, vec_length(&s0) + 0.17f);
                if (!Is_0055B4D8(ratchet->b + 0x19E6, 0xF) && !Is_0055B4D8(ratchet->b + 0x19E4, 0x6F)
                    && !Is_0055B4D8(ratchet->b + 0x19E4, 0x14)) {
                    aim_diff = angle_between(ratchet->f[0xB8 / 4], fast_atan2(ratchet->f[0xFF0 / 4] - ratchet->f[0xA0 / 4], ratchet->f[0xFF4 / 4] - ratchet->f[0xA4 / 4]));
                    if (aim_diff > 1.5707964f) {
                        can_hit = 0;
                    }
                    wrench_line_shorten_mp(ratchet->b, (f32 *)&s0);
                }
                vec_add_ab(ratchet->b + 0xFF0, ratchet->b + 0xFE0, &s0);
            }
        }
        if (!Is_0055B4D8(ratchet->b + 0x19E4, 0x2A) && !Is_0055B4D8(ratchet->b + 0x19E4, 0x6F) && aim_diff < 1.2217305f
            && ratchet->i[0x2F0 / 4] >= 9) {
            V4_0055B4D8 s0, s1, s2, s3;
            f32 ang;

            {
                *(Q_0055B4D8 *)&s0 = ratchet->q[0xA0 / 16];
                hero_raise_along_up(ratchet, &s0, &s0, 0.5f);
                ang = fast_atan2(ratchet->f[0xFF0 / 4] - ratchet->f[0xA0 / 4], ratchet->f[0xFF4 / 4] - ratchet->f[0xA4 / 4]);
                *(Q_0055B4D8 *)&s1 = ratchet->q[0xA0 / 16];
                hero_raise_along_up(ratchet, &s1, &s1, 0.5f);
                s2.x = fast_cos(ang) * 1.4f;
                s2.y = fast_sin(ang) * 1.4f;
                s2.z = 0.0f;
                wrench_line_shorten_mp(ratchet->b, (f32 *)&s2);
                vec_add_ab(&s1, &s1, &s2);
                if (ratchet->h[0x107E / 2] == 0 && coll_line(&s0, &s1, 2, 0, 0) != 0 && collision_hit_material() != 0
                    && (coll_result[0x18 / 4] == 0 || func_L01_0044AEB8(coll_result[0x18 / 4]) != 0)) {
                    ratchet->h[0x107E / 2] = 1;
                    moby_play_sound_mp(2, 0, wrench);
                    wrench_sparks_mp(wrench, ratchet);
                    if (coll_result[0x18 / 4] != 0) {
                        if (ratchet->b[0x1A06] == 0) {
                            s3.x = fast_cos(yaw);
                            s3.y = fast_sin(yaw);
                            s3.z = 0.0f;
                        } else {
                            *(Q_0055B4D8 *)&s3 = ratchet->q[0x20 / 16];
                        }
                        damage_queue_add(coll_result[0x18 / 4], wrench, 0x10001, &coll_result[0x20 / 4], &s3, 1.0f);
                    }
                }
            }
        }
        if (Is_0055B4D8(ratchet->b + 0x19E4, 0x14) && hero_anim_passed_frame_mp(ratchet, 27.0f) != 0) {
            V4_0055B4D8 s0, s1;

            {
                moby_play_sound_mp(2, 0, wrench);
                *(Q_0055B4D8 *)&s1 = *(Q_0055B4D8 *)&s0 = ratchet->q[0xFF0 / 16];
                hero_raise_along_up(ratchet, &s0, &s0, 0.7f);
                hero_raise_along_up(ratchet, &s1, &s1, -0.9f);
                if (coll_line(&s0, &s1, 2, 0, 0) != 0) {
                    wrench_sparks_mp(wrench, ratchet);
                }
            }
        }
        if (!can_hit) {
            return;
        }
        {
            V4_0055B4D8 s0, s1, s2, s3;
            f32 radius;
            f32 push_scale;
            f32 damage;

            damage = Weap_0055B4D8(ratchet->b, 10)->f[0x30 / 4];
            push_scale = 1.0f;
            if (IsB_0055B4D8(ratchet->b + 0x19E4, 0x14)) {
                damage = Weap_0055B4D8(ratchet->b, 10)->f[0x34 / 4];
                push_scale = 1.55f;
            }
            s3.x = fast_cos(yaw);
            s3.y = fast_sin(yaw);
            s3.z = 0.0f;
            damage_info_fill(&s0, wrench, 0x10001, damage, &s3);
            set_vector_length_xy(&s0, &s0, push_scale);
            s0.w = 5627.925f;
            ((u8 *)&s0)[0x19] = 1;
            ((u16 *)&s0)[0x1A / 2] = wrench->uh[0xAA / 2];
            s0.z = 1.0f;
            ((u8 *)&s0)[0x18] = 0;
            if (ratchet->b[0x1A06] != 0) {
                qzero(&s3);
                moby_add_local_offset(ratchet->ptr[0x2524 / 4], &s3, 1.0f, 0.0f, 1.0f);
            }
            if (wrench_sweep_test(ratchet->b + 0xFE0, ratchet->b + 0xFF0, ratchet->b + 0x1000, ratchet->b + 0x1010, ratchet->ptr[0x2524 / 4], &s0, 5) != 0
                && coll_result[0x18 / 4] != 0 && wrench_hit_blocked() == 0 && ratchet->h[0x107E / 2] == 0) {
                if (coll_result[0x18 / 4] == 0 || (MpWrenchMoby *)coll_result[0x18 / 4]->ptr[0x24 / 4] == 0
                    || ((MpWrenchMoby *)coll_result[0x18 / 4]->ptr[0x24 / 4])->b[0x46] != 0x14) {
                    ratchet->h[0x107E / 2] = 1;
                    moby_play_sound_mp(wrench_hit_sound(), 0, wrench);
                    wrench_sparks_mp(wrench, ratchet);
                }
            }
            {
                V4_0055B4D8 s4, s5;

                vec_sub_ab(&s5, ratchet->b + 0xFF0, ratchet->b + 0xFE0);
                vec_set_length(&s5, &s5, vec_length(&s5) - 0.085f);
                vec_add_ab(&s4, &s5, ratchet->b + 0xFE0);
                radius = 0.35f;
                if (Is_0055B4D8(ratchet->b + 0x19E6, 0xF)) {
                    radius = 0.7f;
                }
                if (Is_0055B4D8(ratchet->b + 0x19E4, 0x14)) {
                    radius = 0.47f;
                }
                if (ball_damage(&s4, radius, 0, ratchet->ptr[0x2524 / 4], &s0) != 0) {
                    if ((coll_query_moby_list[0] == 0 || coll_query_moby_list[0]->ptr[0x24 / 4] == 0
                         || ((MpWrenchMoby *)coll_query_moby_list[0]->ptr[0x24 / 4])->b[0x46] != 0x12)
                        && wrench_hit_blocked() == 0 && ratchet->h[0x107E / 2] == 0) {
                        ratchet->h[0x107E / 2] = 1;
                        moby_play_sound_mp(wrench_hit_sound(), 0, wrench);
                        wrench_sparks_mp(wrench, ratchet);
                    }
                }
            }
        }
        break;
    }
    /* States 10 and 11 are the thrown wrench: flying out, then coming back. */
    case 10:
    case 11: {
        V4_0055B4D8 s0, s1;
        s32 caught;
        s32 recall;
        s32 swing_start;
        f32 dist;
        f32 push_scale;

        update_moby_transform_history(ratchet->b + 0x1780, 0);
        wrench->ptr[0xB8 / 4] = ratchet->ptr[0x2524 / 4];
        ratchet->b[0x46C] = 2;
        if (wrench->b[0x20] == 10) {
            s32 id = ratchet->i[0x2404 / 4];
            MpWrenchSoundSlot *e;
            if (id == -1 || (e = &mp_sound_block[id], *(u8 **)&e->b[0xDC] != ratchet->ptr[0x2524 / 4]) || e->b[0xD0] == 0) {
                ratchet->i[0x2404 / 4] = moby_play_sound_mp(0xB, 4, ratchet->ptr[0x2524 / 4]);
            }
        }
        moby_rotate_angles(wrench, 0.0f, 0.0f, 0.48869219f);
        if (ratchet->h[0x107E / 2] != 0 && timer_tick(&vars->b[0x6C]) != 0) {
            ratchet->h[0x107E / 2] = 0;
        }
        if (ratchet->b[0x1A06] == 0) {
            f32 g = raycast_down_height_front(&wrench->q[1], 0, 0, 0.5f);
            f32 y = wrench->f[0x18 / 4];
            if (y - g < 0.8f) {
                g += 0.55f;
                if (y < g) {
                    approach_float(&wrench->f[0x18 / 4], g, 0.080000006f);
                } else {
                    approach_float(&wrench->f[0x18 / 4], g, 0.020000001f);
                }
            }
        }
        *(Q_0055B4D8 *)&s0 = wrench->q[1];
        if (wrench->b[0x20] == 10) {
            *(Q_0055B4D8 *)&s1 = ratchet->q[0x180 / 16];
            vec_scale(&s1, &s1, 0.98f);
            vec_add_ba(&wrench->q[1], &wrench->q[1], &s1);
            vec_set_length(&s1, &vars->q[4], vars->f[0x60 / 4]);
            vec_add_ab(&wrench->q[1], &wrench->q[1], &s1);
            vars->f[0x64 / 4] += 0.00136f;
            approach_float(&vars->f[0x60 / 4], 0.0f, vars->f[0x64 / 4]);
            if (vars->f[0x60 / 4] == 0.0f) {
                wrench->b[0x20] = 11;
            }
            recall = 0;
            if (Is_0055B4D8(ratchet->b + 0x19E4, 0x31) || Is_0055B4D8(ratchet->b + 0x19E4, 0x64)
                || Is_0055B4D8(ratchet->b + 0x19E4, 0x66)) {
                recall = 1;
            }
            if (recall) {
                wrench->b[0x20] = 11;
            }
        } else {
            caught = 0;
            *(Q_0055B4D8 *)&s1 = ratchet->q[0x180 / 16];
            vec_scale(&s1, &s1, 0.98f);
            vec_add_ba(&wrench->q[1], &wrench->q[1], &s1);
            func_L01_00348160_0055B4D8(wrench);
            vec_sub_ab(&s1, ratchet->b + 0x430, &wrench->q[1]);
            vars->f[0x64 / 4] += 0.00036f;
            vars->f[0x60 / 4] += vars->f[0x64 / 4];
            dist = vec_length(&s1);
            if (dist / vars->f[0x60 / 4] < 4.0f && wrench->b[0x43] != 1) {
                moby_anim_blend(wrench, 1, 0, 4);
            }
            if (dist <= vars->f[0x60 / 4]) {
                vars->f[0x60 / 4] = dist;
                caught = 1;
            }
            vec_set_length(&s1, &s1, vars->f[0x60 / 4]);
            vec_add_ab(&wrench->q[1], &wrench->q[1], &s1);
            if (dist / vars->f[0x60 / 4] < 3.0f && ratchet->i[0x630 / 4] != -1) {
                s32 id;
                MpWrenchSoundSlot *e;
                hero_anim_exit_loop_mp(ratchet, 2);
                ratchet->i[0x634 / 4] = 0xD;
                id = ratchet->i[0x2404 / 4];
                if (id != -1 && (e = &mp_sound_block[id], *(u8 **)&e->b[0xDC] == ratchet->ptr[0x2524 / 4]) && e->b[0xD0] != 0) {
                    sound_stop_mp(id);
                }
                ratchet->i[0x2404 / 4] = -1;
            }
            recall = 0;
            if (Is_0055B4D8(ratchet->b + 0x19E4, 0x31) || Is_0055B4D8(ratchet->b + 0x19E4, 0x64)
                || Is_0055B4D8(ratchet->b + 0x19E4, 0x66) || dist > 32.0f) {
                recall = 1;
            }
            if (caught || recall) {
                s32 id;
                MpWrenchSoundSlot *e;
                if (!recall) {
                    hero_play_sound_mp(ratchet, 5, 0);
                }
                id = ratchet->i[0x2404 / 4];
                if (id != -1 && (e = &mp_sound_block[id], *(u8 **)&e->b[0xDC] == ratchet->ptr[0x2524 / 4]) && e->b[0xD0] != 0) {
                    sound_stop_mp(id);
                }
                ratchet->i[0x2404 / 4] = -1;
                clear_moby_transform_history(ratchet->b + 0x1780);
                ratchet->b[0x46A] = 0;
                wrench->b[0x20] = 0;
            }
        }
        swing_start = 0;
        if (coll_line(&s0, &wrench->q[1], 2, 0, 0) != 0 && collision_hit_material() != 0) {
            if (coll_result[0x18 / 4] == 0 || moby_is_class_type_9_mp(coll_result[0x18 / 4]) == 0) {
                swing_start = ((s32 *)coll_result)[0x1C / 4] != 0;
            }
        }
        if (swing_start || vars->h[0x76 / 2] != 0) {
            vars->h[0x76 / 2] = 0;
            if (ratchet->h[0x107E / 2] == 0) {
                vars->i[0x6C / 4] = 0x19;
                ratchet->h[0x107E / 2] = 1;
                moby_play_sound_mp(2, 0, wrench);
            }
            if (wrench->b[0x20] == 10) {
                wrench_sparks_mp(wrench, ratchet);
                vars->f[0x60 / 4] *= 0.5f;
                wrench->b[0x20] = 11;
            }
        }
        push_scale = 1.2f;
        if (wrench->b[0x20] == 11) {
            push_scale = -0.37f;
        }
        {
            V4_0055B4D8 s2, s3, s4, s5, s6, s7;

            vec_set_length(&s4, &vars->q[4], push_scale);
            damage_info_fill(&s1, wrench, 0x10001, Weap_0055B4D8(ratchet->b, 10)->f[0x30 / 4], &s4);
            s1.z = 1.0f;
            if (ratchet->b[0x1A06] != 0) {
                qzero(&s1);
                moby_add_local_offset(ratchet->ptr[0x2524 / 4], &s1, push_scale, 0.0f, 1.0f);
            }
            ((u8 *)&s1)[0x19] = 1;
            s1.w = 5627.925f;
            ((u8 *)&s1)[0x18] = 0;
            ((u16 *)&s1)[0x1A / 2] = ratchet->uh[0x108C / 2] + 1;
            moby_point_position(wrench, 1, &s5);
            if (ball_damage(&s5, 0.4f, 0, ratchet->ptr[0x2524 / 4], &s1) != 0
                || (moby_point_position(wrench, 0, &s5), ball_damage(&s5, 0.4f, 0, ratchet->ptr[0x2524 / 4], &s1) != 0)) {
                if (ratchet->h[0x107E / 2] == 0 && coll_result[0x18 / 4] != 0
                    && (coll_result[0x18 / 4]->ptr[0x24 / 4] == 0 || ((MpWrenchMoby *)coll_result[0x18 / 4]->ptr[0x24 / 4])->b[0x46] != 0x14)) {
                    MpWrenchMoby *q = moby_damage_record(coll_result[0x18 / 4]);
                    if (q == 0 || q->h[0x1C / 2] == 0 || (MpWrenchMoby *)q->ptr[0x18 / 4] != wrench) {
                        *(Q_0055B4D8 *)&s7 = coll_result[0x18 / 4]->q[1];
                        math_lerp_vec4(&s6, &s5, &s7, 0.5f);
                        wrench_spark_burst_mp(&s6, 5);
                        vars->i[0x6C / 4] = 0x19;
                        ratchet->h[0x107E / 2] = 1;
                        moby_play_sound_mp(wrench_hit_sound(), 0, wrench);
                    }
                }
            }
        }
        break;
    }
    }
}
/* localdecomp:end func_L39_0055B4D8 */
