#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_state_swing_mp.h"

/* localdecomp:start func_L39_0064D4A8 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0064D4A8;

typedef struct {
    u8 p0[0xC];
    f32 fC;
    u8 p10[0x34 - 0x10];
    s32 w34;
} SwingTargetData;

typedef struct {
    u8 p0[0x10];
    V_0064D4A8 pos;
    u8 p20[0x68 - 0x20];
    SwingTargetData *w68;
    u8 p6C[0xF8 - 0x6C];
    f32 fF8;
} SwingTarget;

typedef struct {
    u8 p0[0x42];
    u8 b42;
    u8 b43;
} HeroBodyMoby;

typedef struct {
    u8 p0[0xA0];
    V_0064D4A8 pos;
    V_0064D4A8 rot;
    V_0064D4A8 rotv;
    u8 pD0[0x120 - 0xD0];
    V_0064D4A8 vel;
    V_0064D4A8 v130;
    V_0064D4A8 v140;
    u8 p150[0x2AC - 0x150];
    f32 f2AC;
    u8 p2B0[0x2DE - 0x2B0];
    s16 h2DE;
    u8 p2E0[0x2F0 - 0x2E0];
    s32 w2F0;
    u8 p2F4[0x610 - 0x2F4];
    f32 f610;
    u8 p614[4];
    s32 w618;
    u8 p61C[0xFD0 - 0x61C];
    f32 fFD0;
    u8 pFD4[0x15E4 - 0xFD4];
    SwingTarget *w15E4;
    u8 p15E8[4];
    s16 h15EC;
    u8 p15EE[2];
    f32 f15F0;
    f32 f15F4;
    f32 f15F8;
    f32 f15FC;
    f32 f1600;
    f32 f1604;
    f32 f1608;
    s16 h160C;
    s16 h160E;
    u8 p1610[4];
    f32 f1614;
    f32 f1618;
    f32 f161C;
    u8 p1620[0x2468 - 0x1620];
    f32 f2468;
    u8 p246C[0x2524 - 0x246C];
    HeroBodyMoby *w2524;
} S_0064D4A8;

extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_spring(f32 *, f32 *, f32, f32, f32, f32, s32);
extern void hero_turn_towards_mp(void *, s32, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void matrix_from_angles(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern f32 fast_atan2(f32, f32);
extern void hero_stick_move_mp(void *, s32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_distance_xy(void *, void *);
extern void hero_apply_gravity_mp(void *, void *, void *, f32);
extern f32 hero_up_component_mp(u8 *, f32 *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern f32 approach_float(f32 *, f32, f32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 vec_length_xy(void *);
extern f32 hero_forward_component_mp(void *, void *);
extern void hero_anim_speed_to_frame_mp(void *, f32, f32, f32, f32);

/* State handler for swinging from a target moby: turns and tilts the hero towards it, lets the
   stick pump the swing, keeps him on the rope length, which springs towards its set value, and
   picks the swing animation at each turn of the arc. */
void hero_state_swing_mp(S_0064D4A8 *ratchet)
{
    V_0064D4A8 to_anchor;
    V_0064D4A8 aim_angles;
    f32 rot[16] __attribute__((aligned(16)));
    f32 inv[16] __attribute__((aligned(16)));
    V_0064D4A8 e;
    V_0064D4A8 v;
    V_0064D4A8 d;
    V_0064D4A8 w;
    f32 length_change;
    f32 previous_length;
    f32 speed;
    f32 previous_vz;
    f32 a;
    f32 k;

    f32 s;
    f32 half_period;
    s32 below_anchor;
    s32 forward;

    if (ratchet->w618 & 2) {
        if (ratchet->w2524->b43 == 0x2C) {
            hero_anim_set_mp(ratchet, 0x2D, 10, 0, 10.0f);
            ratchet->f610 = 0.300000012f;
        }
    }
    previous_vz = ratchet->vel.z;
    if (ratchet->w15E4 == 0 || ratchet->w15E4->w68 == 0) {
        return;
    }
    if (ratchet->w15E4->w68->w34 != 0) {
        f32 h = ratchet->w15E4->fF8;
        if (90.0f < angle_between(h, ratchet->rot.z)) {
            h = angle_add(h, 3.14159274f);
        }
        angle_spring(&ratchet->f15FC, &ratchet->f1608, h, 0.0288000014f, 0.432000041f, 0.0f, 0);
    }
    ratchet->fFD0 = ratchet->f15FC;
    hero_turn_towards_mp(ratchet, 0, 0.0288000014f, 0.432000041f, 0.0942477882f);

    vec_sub_ba(&to_anchor, &ratchet->w15E4->pos, &ratchet->pos);
    vec_set_length(&to_anchor, &to_anchor, 1.0f);
    if (to_anchor.z < 0.230000004f) {
        to_anchor.z = 0.230000004f;
    }
    qzero(&e);
    e.z = ratchet->rot.z;
    matrix_from_angles(rot, &e);
    matrix_transpose_rotation(inv, rot);
    below_anchor = 1;
    vec4_transform(&to_anchor, &to_anchor, inv);
    aim_angles.x = -fast_atan2(sqrt_asm(to_anchor.x * to_anchor.x + to_anchor.z * to_anchor.z), to_anchor.y);
    aim_angles.y = fast_atan2(to_anchor.z, to_anchor.x);
    angle_spring(&ratchet->rot.y, &ratchet->rotv.y, aim_angles.y, 0.0576000027f, 0.288000017f, 0.191986233f, 0);
    angle_spring(&ratchet->rot.x, &ratchet->rotv.x, aim_angles.x, 0.0576000027f, 0.288000017f, 0.191986233f, 0);
    if (!(ratchet->pos.z < ratchet->w15E4->pos.z)) {
        below_anchor = 0;
    }
    if (ratchet->h15EC != 0) {
        if (below_anchor != 0 && ratchet->w2F0 >= 0x22) {
            if (0.25f < ratchet->f2468) {
                f32 k;
                hero_stick_move_mp(ratchet, 0, 1.0f);
                k = ratchet->f2468 * 0.00420000032f;
                if (0.100000009f < k) {
                    k = 0.100000009f;
                }
                v.x = fast_cos(ratchet->fFD0) * k;
                v.y = fast_sin(ratchet->fFD0) * k;
                v.z = 0.0f;
                vec_add_ab(&ratchet->vel, &ratchet->vel, &v);
            }
        }
        if (ratchet->h15EC != 0) {
            if (vec_distance_xy(&ratchet->pos, &ratchet->w15E4->pos) < ratchet->f15F0 * 1.57000005f || 1.5f < ratchet->f2AC) {
                hero_apply_gravity_mp(ratchet, &ratchet->vel, &ratchet->v140, 0.0160000008f);
                if (ratchet->h160E != 0) {
                    if (0.0f < hero_up_component_mp((u8 *)ratchet, (f32 *)&ratchet->vel)) {
                        vec_sub_ab(&v, &ratchet->pos, &ratchet->w15E4->pos);
                        hero_apply_gravity_mp(ratchet, &ratchet->vel, &ratchet->vel, 0.0228000004f);
                    }
                }
            }
            {
                f32 g = vec_length(&ratchet->vel) * 0.000300000014f;
                vec_scale(&v, &ratchet->vel, -1.0f);
                vec_set_length(&v, &v, g);
                vec_add_ab(&ratchet->vel, &ratchet->vel, &v);
            }
        }
    }
    if (ratchet->w15E4 != 0) {
        SwingTargetData *m = ratchet->w15E4->w68;
        if (m != 0) {
            speed = vec_length(&ratchet->vel);
            if (m->fC < speed) {
                approach_float(&speed, m->fC, 0.00600000005f);
                vec_set_length(&ratchet->vel, &ratchet->vel, speed);
            }
        }
    }
    k = 0.150000006f;
    a = angle_add(ratchet->rot.z, -1.57079637f);
    w.x = fast_cos(a) * k;
    w.y = fast_sin(a) * k;
    w.z = 0.0f;
    vec_add_ba(&w, &w, &ratchet->pos);
    vec_add_ab(&v, &w, &ratchet->vel);
    vec_sub_ab(&d, &v, &ratchet->w15E4->pos);
    vec_set_length(&d, &d, ratchet->f15F4);
    vec_add_ba(&v, &ratchet->w15E4->pos, &d);
    vec_sub_ab(&ratchet->vel, &v, &w);
    previous_length = ratchet->f15F4;
    game_spring(&ratchet->f15F4, &ratchet->f15F8, ratchet->f15F0, ratchet->f1614, ratchet->f1618, ratchet->f161C);
    length_change = ratchet->f15F4 - previous_length;
    if (ratchet->f15F4 < vec_length(&d)) {
        vec_set_length(&d, &d, length_change);
        vec_add_ab(&ratchet->pos, &ratchet->pos, &d);
    }
    if (ratchet->h160E != 0 && below_anchor != 0) {
        k = 0.280000031f;
        s = vec_length_xy(&ratchet->vel);
        if (s < k) {
            f32 z = 0.0f;
            game_spring(&s, &ratchet->f1604, k, 0.0676800013f, 0.432000041f, z);
            v.x = fast_cos(ratchet->f15FC) * ratchet->f1604;
            v.y = fast_sin(ratchet->f15FC) * ratchet->f1604;
            v.z = z;
            vec_add_ba(&ratchet->vel, &ratchet->vel, &v);
        }
    }
    if (ratchet->h15EC == 0 || ratchet->h2DE == 0) {
        return;
    }
    if (!(previous_vz < 0.0f && 0.0f < ratchet->vel.z) && ratchet->h160C == 0) {
        return;
    }
    half_period = sqrt_asm(ratchet->f15F0 / ratchet->f1600) * 3.14159274f;
    ratchet->h160E = 0;
    if (ratchet->h160C != 0) {
        forward = ratchet->h160C == 1;
    } else {
        v = ratchet->v140;
        forward = 0.0f < hero_forward_component_mp(ratchet, &v);
    }
    if (forward) {
        if (ratchet->w2524->b43 != 0x2D) {
            hero_anim_set_mp(ratchet, 0x2D, 6, 0, 14.0f);
            ratchet->h160C = 1;
        } else if (ratchet->w2524->b42 == ratchet->w2524->b43) {
            hero_anim_speed_to_frame_mp(ratchet, 42.0f, half_period, 0.5f, -1.0f);
            ratchet->h160C = 0;
        }
    } else {
        if (ratchet->w2524->b43 != 0x2D) {
            hero_anim_set_mp(ratchet, 0x2D, 0x15, 0, 7.0f);
            ratchet->h160C = 2;
        } else if (ratchet->w2524->b42 == ratchet->w2524->b43) {
            hero_anim_speed_to_frame_mp(ratchet, 12.0f, half_period, 0.5f, -1.0f);
            ratchet->h160C = 0;
        }
    }
}
/* localdecomp:end func_L39_0064D4A8 */

/* localdecomp:start func_L39_0064DCF0 */
#include "vu0.h"

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} HeroValueDecodeBuffer;

typedef struct {
    u8 p0[0x18];
    s32 w18;
    u8 p1C[0x2C - 0x1C];
} HeroAttackTiming;

typedef struct {
    u8 p0[0x2C];
    s32 w2C;
    u8 p30[0x40 - 0x30];
    f32 f40;
    u8 p44[4];
    s32 w48;
} HeroRumble;

typedef struct {
    u8 p0[0xC];
    f32 fC;
    u8 p10[8];
    u8 b18;
    u8 b19;
    s16 h1A;
    u8 p1C[0x30 - 0x1C];
} DamageRecord;

typedef struct {
    u8 p0[0x20];
    u8 v20[0x80];
    u8 vA0[0x80];
    u8 v120[0x28];
    f32 f148;
    u8 p14C[0x2AC - 0x14C];
    f32 f2AC;
    u8 p2B0[0x2DE - 0x2B0];
    s16 h2DE;
    u8 p2E0[0x10];
    s32 w2F0;
    u8 p2F4[0x319 - 0x2F4];
    u8 b319;
    u8 p31A[0x32E - 0x31A];
    s16 h32E;
    u8 p330[0x370 - 0x330];
    unsigned long d370;
    u8 p378;
    u8 b379;
    u8 p37A[0x469 - 0x37A];
    u8 b469;
    u8 p46A[0x61C - 0x46A];
    s32 w61C;
    u8 p620[8];
    f32 f628;
    u8 p62C[0xFB0 - 0x62C];
    f32 fFB0;
    f32 fFB4;
    u8 pFB8[0xFC0 - 0xFB8];
    vu0_q qFC0;
    f32 fFD0;
    u8 pFD4[0x1040 - 0xFD4];
    vu0_q q1040;
    u8 p1050[0x1064 - 0x1050];
    u8 *w1064;
    s32 w1068;
    f32 f106C;
    u8 p1070[0x107C - 0x1070];
    s16 h107C;
    u8 p107E[0x1080 - 0x107E];
    f32 f1080;
    u8 p1084[0x1A40 - 0x1084];
    u8 b1A40;
    u8 p1A41[0x2524 - 0x1A41];
    void *w2524;
    u8 p2528[8];
    HeroRumble *w2530;
    s32 w2534;
} HeroMp;

extern HeroAttackTiming hero_attack_table[];
extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u32 mp_menu_frame_count;

extern f32 hero_flat_length_mp(void *, void *);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void hero_set_flat_length_mp(void *, void *, void *, f32);
extern void hero_turn_towards_mp(void *, s32, f32, f32, f32);
extern void hero_auto_aim_mp(void *, f32, f32, f32);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern s32 hero_anim_passed_frame_mp(void *, f32);
extern s32 rumble_start_id(s32, s32);
extern f32 hero_up_component_mp(u8 *, f32 *);
extern void hero_set_up_component_mp(void *, void *, void *, f32);
extern void hero_apply_gravity_mp(void *, void *, void *, f32);

/* State handler for hero state 0x14, a leaping melee attack: lunges towards the target or along
   the facing, damages what is in front, shakes the pad and, with the upgraded weapon, starts an
   extra effect at frame 25.7. Then drives the rise and the fall by the state timer. */
void hero_state_jump_attack_mp(HeroMp *ratchet)
{
    s32 full_speed;
    f32 target_distance;
    f32 rise_speed;
    s32 state_time;
    f32 max_fall;
    s32 rise_frames;
    s32 fall_start;

    if (ratchet->w61C != 0 || ratchet->f628 < (f32)hero_attack_table[ratchet->h107C].w18) {
        ratchet->b469 = 2;
    }
    ratchet->fFB0 = 0.0f;
    full_speed = 0;
    if ((ratchet->d370 & 0xFFFF0000000000) != 0 || ratchet->b379 != 0 || 4.0f < ratchet->f2AC) {
        full_speed = 1;
    }
    if (ratchet->w1064 != 0) {
        {
            u8 tmp[16] __attribute__((aligned(16)));
            u8 v[16] __attribute__((aligned(16)));

            vec_sub_ab(tmp, ratchet->w1064 + 0x10, ratchet->vA0);
            target_distance = hero_flat_length_mp(ratchet, tmp);
            if ((2.0f < target_distance && target_distance < 5.0f) || full_speed) {
                ratchet->fFB0 = 0.09f;
            }
            hero_approach_speed_mp(ratchet, 0.0100000007f, 0.0100000007f);
            vec_set_length(v, ratchet->v20, ratchet->fFB4);
            hero_set_flat_length_mp(ratchet, ratchet->v120, ratchet->v120, 0.0f);
            vec_add_ab(ratchet->v120, ratchet->v120, v);
        }
    } else {
        if (full_speed && ratchet->w2F0 < 0x3A) {
            ratchet->fFB0 = 0.09f;
        }
        hero_approach_speed_mp(ratchet, 0.006f, 0.006f);
        hero_set_flat_length_mp(ratchet, ratchet->v120, ratchet->v120, ratchet->fFB4);
    }
    if (ratchet->w1068 != 0 || ratchet->w1064 != 0) {
        ratchet->fFD0 = ratchet->f106C;
        ratchet->qFC0 = ratchet->q1040;
        hero_turn_towards_mp(ratchet, 0, 0.0720000044f, 0.288000017f, 0.3385939f);
    } else if (ratchet->f628 < 25.0f) {
        hero_auto_aim_mp(ratchet, 8.0f, 1.04719758f, 1.04719758f);
    }
    rise_speed = 0.15400001406669617f;
    if (2.25f < ratchet->f2AC) {
        rise_speed = 0.07700000703334808f;
    } else if (1.8f < ratchet->f2AC) {
        rise_speed = 0.10780000686645508f;
    }
    if (ratchet->w61C == 0 && 23.5f < ratchet->f628 && ratchet->f148 < 0.0f && ratchet->h2DE != 0) {
        {
            u8 pos[16] __attribute__((aligned(16)));
            u8 v[16] __attribute__((aligned(16)));
            DamageRecord hit;

            *(vu0_q *)pos = *(vu0_q *)ratchet->vA0;
            hero_raise_along_up(ratchet, pos, pos, -0.5f);
            vec_set_length(v, ratchet->v20, 2.0f);
            damage_info_fill(&hit, ratchet->w2524, 0x10000, 2.0f, v);
            hit.fC = 5627.9248f;
            hit.b19 = 1;
            hit.h1A = 0x47;
            hit.b18 = 0;
            ball_damage(pos, 0x10, ratchet->w2524, &hit, 0.4f);
        }
    }
    if (hero_anim_passed_frame_mp(ratchet, 25.7f) != 0) {
        u16 bits;

        rumble_start_id(0x19, ratchet->w2534);
        ratchet->h32E = 0x2A;
        {
            u8 *q = &ratchet->b1A40;

            if (*q == 0) {
                bits = 0;
            } else {
                HeroValueDecodeBuffer buf;
                u32 a;
                u32 b;
                s32 n;
                s32 kk;
                s32 m;
                s32 i;
                u8 *dd;

                n = *q;
                kk = ((u32)q - n) & 7;
                m = n + 1;
                dd = buf.b;
                for (i = 0; i < 24; i += 3) {
                    *dd++ = hero_weapon_bits_decode_table[((kk + i) & 7) * 209 + m];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
                bits = buf.h[2];
            }
        }
        if ((s16)bits < 0) {
            ratchet->w2530->f40 = 0.1f;
            ratchet->w2530->w48 = 0x19;
            ratchet->w2530->w2C = 0;
            {
                u8 *q = &ratchet->b319;
                s16 v = 0x1D;
                u8 *hk = q;
                HeroValueDecodeBuffer buf;
                u32 key;
                s32 kk;
                s32 m;
                s32 i;
                s32 t;
                u8 *dd;

                if (*q == 0) {
                    *q = ++hero_value_decode_table[0];
                } else {
                    t = *q;
                    *q = hero_value_spare_handle[0];
                    hero_value_spare_handle[0] = t;
                }
                key = ((u32 *)hero_value_decode_table)[((u32)hk * mp_menu_frame_count) % 510];
                kk = ((u32)q - *q) & 7;
                buf.h[2] = v;
                buf.w[0] = (u32)q ^ key;
                buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
                m = *q + 1;
                dd = buf.b;
                for (i = 0; i < 24; i += 3) {
                    hero_value_decode_table[m + ((kk + i) & 7) * 255] = *dd++;
                }
            }
        }
    }
    state_time = ratchet->w2F0;
    rise_frames = 7;
    fall_start = 12;
    if (state_time < rise_frames) {
        f32 f;

        f = hero_up_component_mp((u8 *)ratchet, (f32 *)ratchet->v120);
        approach_float(&f, rise_speed, 0.0600000024f);
        hero_set_up_component_mp(ratchet, ratchet->v120, ratchet->v120, f);
    } else if (state_time > fall_start) {
        hero_apply_gravity_mp(ratchet, ratchet->v120, ratchet->v120, 0.052f);
        if (hero_up_component_mp((u8 *)ratchet, (f32 *)ratchet->v120) < 0.0f) {
            ratchet->f1080 = 1.0f;
        }
        max_fall = -0.740000069f;
        if (hero_up_component_mp((u8 *)ratchet, (f32 *)ratchet->v120) < max_fall) {
            hero_set_up_component_mp(ratchet, ratchet->v120, ratchet->v120, max_fall);
        }
    }
}
/* localdecomp:end func_L39_0064DCF0 */
