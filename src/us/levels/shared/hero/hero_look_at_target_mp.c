#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `hero_look_at_target_mp` in
 * src/levels/shared/hero/hero_strafe_buttons_update_mp.c. Constants changed from PAL to NTSC-U:
 * 0.05328 -> 0.037; 0.432 -> 0.3; 0.03024 -> 0.021; 0.3888 -> 0.27; 0.02016 -> 0.014.
 */
extern u8 hero_value_decode_table_us[];
#include "vu0.h"
#include "structs/moby.h"
#include "structs/hero_types.h"
extern f32 angle_between_us(f32, f32);
extern void hero_neck_spring_set_gains_mp(struct HeroLookAtRecord *, f32, f32);
extern void hero_waist_spring_set_gains_mp(struct HeroLookAtRecord *, f32, f32);

/* localdecomp:start func_L39_00639FF8 */


extern u8 *mp_target_mobys_us[];
__asm__(".extern D_L39_002412AC, 16");
extern s32 frame_count_mp_us;
extern struct DamageRecord *moby_damage_record_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern void hero_point_local_mp(void *, void *, s32, f32, f32, f32);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void hero_chest_spring_set_gains_mp(struct HeroLookAtRecord *, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
} HeroLookAtRecordBest;


/* reads an obfuscated 32-bit state stored as an index byte at q */
static __inline__ u32 DecU_0063C840(u8 *q) {
    MpProtectedValueBuf buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.w[1];
}

/* reads an obfuscated 16-bit value stored as an index byte at q */
static __inline__ s16 Dec16_0063C840(u8 *q) {
    MpProtectedValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* tests the obfuscated 16-bit value at q against v */
static __inline__ s32 Gt16_0063C840(u8 *q, s16 v) {
    return Dec16_0063C840(q) > v;
}

/*
 * Head and aim tracking: every eighth frame picks a nearby moby of interest (by priority, then
 * distance and angle, not on the hero's own team, in sight) and turns the hero's head and waist
 * towards it, or towards the locked target, within limits.
 */
void hero_look_at_target_mp_us(struct HeroLookAtRecord *o) {
    s32 v;
    struct Moby *m;
    struct DamageRecord *r;
    u8 *best;
    s32 i;
    struct Moby *p;
    struct DamageRecord *q;
    f32 bestPri;
    f32 bestScore;
    f32 d;
    f32 a;
    f32 ang;
    f32 score;
    f32 pri;
    f32 b;

    v = 0;
    if (o->hand_gun_target != 0) {
        v = o->lockon_target == 0;
    }
    if ((DecU_0063C840(o->state_type) ^ 1) != 0 && (DecU_0063C840(o->state_type) ^ 4) != 0 &&
        (DecU_0063C840(o->state_type) ^ 2) != 0 && (DecU_0063C840(o->state_type) ^ 7) != 0 &&
        DecU_0063C840(o->state_type) != 0) {
        o->best = 0;
    } else {
        vu0_v4 pos;
        vu0_v4 tmp;

    if (!v) {
        if (((frame_count_mp_us + 4) & 7) == o->player_index) {
            bestScore = 100000000.0f;
            bestPri = 0.0f;
            best = 0;
            for (i = 0; (m = mp_target_mobys_us[i]) != 0; i++) {
                r = moby_damage_record_us(m);
                if (r == 0) {
                    continue;
                }
                if (r->team == o->team) {
                    continue;
                }
                d = vec_distance_xy_us(&o->unk_A0, &m->position.x);
                if ((f32)r->look_distance < d) {
                    continue;
                }
                ang = angle_between_us(fast_atan2_us(m->position.x - o->unk_A0,
                                                m->position.y - o->unk_A4),
                                  o->angle);
                if (1.919862151145935f < ang) {
                    continue;
                }
                if (1.0471975803375244f < fabs_asm(fast_atan2_us(vec_distance_xy_us(&m->position.x, &o->unk_A0),
                                                                 o->unk_A8 - m->position.z))) {
                    continue;
                }
                score = ang * d + d;
                if (m == o->best) {
                    score -= 1.5f;
                    if (score < 0.0f) {
                        score = 0.0f;
                    }
                }
                pri = (f32)r->look_priority;
                if (pri > bestPri || score < bestScore) {
                    if (bestPri < pri) {
                        bestPri = pri;
                    }
                    bestScore = score;
                    best = m;
                }
            }
            o->best = best;
        }
        if (o->best != 0) {
            hero_point_local_mp(o, &pos, 1, 0.0f, 0.0f, 1.2000000476837158f);
            tmp = ((HeroLookAtRecordBest *)o->best)->unk_10;
            hero_raise_along_up(o, &tmp, &tmp, 0.5f);
            if (coll_line_us(&pos, &tmp, 2, 0, 0)) {
                o->best = 0;
            }
        }
    }
    if (o->best != 0 || v) {
    p = v ? o->hand_gun_target : o->best;
    pos = p->position;
    q = moby_damage_record_us(p);
    if (q != 0) {
        if (v) {
            pos.z += q->aim_height;
        } else {
            pos.z += (f32)q->look_height * 0.125f;
        }
    }
    if (v) {
        hero_point_local_mp(o, &tmp, 1, 0.5f, 0.0f, 0.550000011920929f);
    } else {
        hero_point_local_mp(o, &tmp, 1, 0.30000001192092896f, 0.0f, 0.8500000238418579f);
    }
    a = angle_sub_us(fast_atan2_us(pos.x - tmp.x, pos.y - tmp.y), o->angle);
    b = fast_atan2_us(vec_distance_xy_us(&pos, &tmp), tmp.z - pos.z);
    if (1.029744267463684f < a) {
        a = 1.029744267463684f;
    } else if (a < -1.029744267463684f) {
        a = -1.029744267463684f;
    }
    if (0.6108652353286743f < b) {
        b = 0.6108652353286743f;
    }
    if (b < -0.4363323152065277f) {
        b = -0.4363323152065277f;
    }
    if (Gt16_0063C840(o->unk_311, -3)) {
        if (0.296705961227417f < a) {
            a = 0.296705961227417f;
        } else if (a < -0.296705961227417f) {
            a = -0.296705961227417f;
        }
        b = 0.0f;
    }
    if (v) {
        hero_chest_spring_set_gains_mp(o, 0.0370000005f, 0.300000012f);
        o->yaw = a;
        hero_waist_spring_set_gains_mp(o, 0.0370000005f, 0.300000012f);
        o->unk_874 = b;
    } else {
        hero_neck_spring_set_gains_mp(o, 0.0209999997f, 0.270000011f);
        o->unk_9D4 = b;
        o->unk_9D8 = a * 0.699999988079071f;
        hero_chest_spring_set_gains_mp(o, 0.0140000004f, 0.300000012f);
        o->yaw = o->unk_9D8 * 0.550000011920929f;
    }
    }
    }
    o->hand_gun_target = 0;
}
/* localdecomp:end func_L39_00639FF8 */
