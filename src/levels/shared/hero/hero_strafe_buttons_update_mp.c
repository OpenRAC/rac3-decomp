#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/levels_records.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_vehicles.h"
#include "structs/globals_weapons.h"
#include "structs/hero_types.h"
#include "structs/enemy.h"

/* declared by functions of L39_00639350.c, which this file was cut from */
extern s32 timer_tick_short(s16 *timer);
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_0063BDE0 */
/* Returns 1 if the moby is of class 0x18AB (probably the wrench). */
s32 hero_moby_is_wrench_mp(s32 unused, struct Moby *moby) {
    if (moby == 0) return 0;
    return moby->oclass == 0x18AB;
}
/* localdecomp:end func_L39_0063BDE0 */

/* localdecomp:start func_L39_0063BE00 */
#include "vu0.h"
typedef union Buf_0063BE00 {
    u8 b[8];
    u32 w[2];
} Buf_0063BE00;

extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);
extern f32 hero_local_heading_mp(void *, void *, s32);
extern f32 angle_between(f32, f32);

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ s32 get_state_0063BE00(u8 *handle) {
    Buf_0063BE00 buf;
    u8 *dst;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    long t;

    t = *handle;
    if (t == 0) {
        return 0;
    }
    n = *handle;
    m = n + 1;
    k = ((s32)handle - n) & 7;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Returns 1 if the hero is strafing, is not in state 0x10 and faces at least min_angle away from
   the camera's yaw. */
s32 hero_strafe_facing_away_mp(struct MpHero *ratchet, f32 min_angle) {
    f32 angle;

    if (ratchet->lockon_strafing != 0 ||
        (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, (s32)ratchet->pad) != 0 &&
        hero_held_item_mp(ratchet) != 0xA)) {
        if ((get_state_0063BE00(&ratchet->state) ^ 0x10) != 0) {
            if (ratchet->gravity_mode != 0) {
                angle = fabs_asm(hero_local_heading_mp(ratchet, &ratchet->forward_23C0, 0));
            } else {
                angle = angle_between(ratchet->rotation.z, ratchet->look_angles.z);
            }
            if (angle < min_angle) {
                return 0;
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0063BE00 */

/* localdecomp:start func_L39_0063BF40 */
typedef struct {
    char pad0[452];
    int a;
    int b;
} MpStrafeButtons;

typedef struct {
    char pad0[996];
    unsigned short strafe_count;
    char pad3E6[9524 - 998];
    MpStrafeButtons *pad;
} MpHeroStrafeCounter;

extern int hero_camera_option_active_mp(MpHeroStrafeCounter *);

/*
 * Keeps the count of held strafe buttons: L2 and R2 presses raise it and releases lower it. With
 * the strafe control option active it only counts down.
 */
void hero_strafe_buttons_update_mp(MpHeroStrafeCounter *ratchet)
{
    if (hero_camera_option_active_mp(ratchet)) {
        ((void (*)(unsigned short *))timer_tick_short)(&ratchet->strafe_count);
        return;
    }
    if (ratchet->pad->a & 3) {
        if (ratchet->pad->a & 2)
            ratchet->strafe_count++;
        if (ratchet->pad->a & 1)
            ratchet->strafe_count++;
    }
    if (ratchet->pad->b & 3) {
        if (ratchet->pad->b & 2)
            ((void (*)(unsigned short *))timer_tick_short)(&ratchet->strafe_count);
        if (ratchet->pad->b & 1)
            ((void (*)(unsigned short *))timer_tick_short)(&ratchet->strafe_count);
    }
}
/* localdecomp:end func_L39_0063BF40 */

/* localdecomp:start func_L39_0063C000 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ f32 f[4];
} __attribute__((aligned(16))) Vec4_0063C000;
extern f32 coll_hit_point_mp[];

/* The multiplayer copy of hero_ticks_to_land (`hero_ticks_to_land`): returns the frames until the
   hero lands from his position, vertical speed and gravity, or max_ticks if none is found. A
   negative ground_z means the ground is found first with a line cast; this copy takes the hero
   as an argument, returns 0 within 0.01 of the ground and lifts the start of the first cast. */
f32 hero_ticks_to_land_mp(struct MpHero *ratchet, f32 max_ticks, f32 gravity, f32 ground_z)
{
    extern void vec_scale(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void coll_segment_clip_positive(void *, void *);
    extern s32 coll_line(void *, void *, s32, s32, s32);
    extern f32 hero_up_component_mp(struct MpHero *, void *);
    extern s32 quadratic_solve(f32, f32, f32, f32 *, f32 *);
    Vec4_0063C000 end, direction, curve, start;
    f32 root0, root1, root2, root3, root4, root5;

    switch (ratchet->gravity_mode) {
    case 0:
        if (ground_z < 0.0f) {
            vec_scale(&end, &ratchet->velocity, max_ticks);
            end.f[2] -= (max_ticks * max_ticks + max_ticks) * 0.5f * gravity;
            vec_add_ba(&end, &end, &ratchet->position);
            direction = *(Vec4_0063C000 *)&ratchet->position;
            coll_segment_clip_positive(&direction, &end);
            direction = *(Vec4_0063C000 *)&ratchet->position;
            direction.f[2] += ratchet->radius * 2.9f;
            if (coll_line(&direction, &end, 0x22, 0, 0)) {
                ground_z = coll_hit_point_mp[2];
            }
        }
        if (ground_z > 0.0f) {
            f32 half;
            f32 c = ratchet->position.z - ground_z;
            if (c < 0.01f) {
                return 0.0f;
            }
            half = gravity * -0.5f;
            if (quadratic_solve(half, ratchet->velocity.z - half, c, &root0, &root1) > 0 && root0 > 0.0f) {
                return root0;
            }
        }
        break;
    case 1:
        direction = *(Vec4_0063C000 *)&ratchet->ground_normal;
        vec_set_length(&direction, &direction, gravity);
        vec_scale(&direction, &direction, -1.0f);
        vec_scale(&end, &ratchet->velocity, max_ticks);
        vec_scale(&curve, &direction, (max_ticks * max_ticks + max_ticks) * 0.5f * gravity);
        vec_add_ba(&end, &curve, &end);
        vec_add_ab(&end, &ratchet->position, &end);
        start = *(Vec4_0063C000 *)&ratchet->position;
        coll_segment_clip_positive(&start, &end);
        if (coll_line(&ratchet->position, &end, 0x22, 0, 0)) {
            f32 half, b, c;
            half = gravity * -0.5f;
            b = hero_up_component_mp(ratchet, &ratchet->velocity) - half;
            c = hero_up_component_mp(ratchet, &ratchet->position);
            c -= hero_up_component_mp(ratchet, coll_hit_point_mp);
            if (quadratic_solve(half, b, c, &root2, &root3) > 0 && root2 > 0.0f) {
                return root2;
            }
        }
        break;
    case 2:
        curve.f[2] = 100.0f;
        curve.f[1] = 100.0f;
        curve.f[0] = 100.0f;
        vec_sub_ab(&direction, &ratchet->position, &curve);
        vec_set_length(&direction, &direction, gravity);
        vec_scale(&direction, &direction, -1.0f);
        vec_scale(&end, &ratchet->velocity, max_ticks);
        vec_scale(&curve, &direction, (max_ticks * max_ticks + max_ticks) * 0.5f * gravity);
        vec_add_ba(&end, &curve, &end);
        vec_add_ab(&end, &ratchet->position, &end);
        start = *(Vec4_0063C000 *)&ratchet->position;
        coll_segment_clip_positive(&start, &end);
        if (coll_line(&ratchet->position, &end, 0x22, 0, 0)) {
            f32 half, b, c;
            half = gravity * -0.5f;
            b = hero_up_component_mp(ratchet, &ratchet->velocity) - half;
            c = hero_up_component_mp(ratchet, &ratchet->position);
            c -= hero_up_component_mp(ratchet, coll_hit_point_mp);
            if (quadratic_solve(half, b, c, &root4, &root5) > 0 && root4 > 0.0f) {
                return root4;
            }
        }
        break;
    }
    return max_ticks;
}
/* localdecomp:end func_L39_0063C000 */

/* localdecomp:start func_L39_0063C468 */

extern void hero_fire_anim_pairs_clear_mp(struct MpHero *);
extern void hero_neck_spring_set_gains_mp(struct MpHero *, f32, f32);
extern void hero_waist_spring_set_gains_mp(struct MpHero *, f32, f32);
extern s32 rand_int_mp(s32, s32);
extern s32 timer_tick(void *);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern f32 lerp(f32, f32, f32);

/* Reads the protected word of the handle (0 for an empty handle). */
static __inline__ u32 Dec_0063C468(u8 *handle) {
    Buf_0063BE00 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Idle look-around: once the hero has idled a while in state 0, turns his head and chest at
   random intervals to a random direction, with narrower limits in animations 1 and 2. */
void hero_idle_look_mp(struct MpHero *ratchet) {
    s32 flag;
    s32 t;
    struct CameraVehicleRecord *p;
    u8 sequence;
    f32 blend;

    if (ratchet->unk_324 < 0x11) {
        return;
    }
    if (ratchet->firing != 0 || ratchet->hand_gun_target != 0) {
        hero_fire_anim_pairs_clear_mp(ratchet);
        hero_neck_spring_set_gains_mp(ratchet, 0.0432f, 0.2880000174045563f);
        hero_waist_spring_set_gains_mp(ratchet, 0.0432f, 0.2880000174045563f);
        ratchet->idle_look_timer = rand_int_mp(0x4B, 0x64);
        ratchet->timer_334 = rand_int_mp(0x4B, 0x64);
        return;
    }
    flag = 1;
    t = -1;
    if (ratchet->unk_474 == 2) {
        t = ratchet->item_in_hand;
    }
    if (t == 1) {
        flag = 0;
    }
    if (Dec_0063C468(&ratchet->state) != 0) {
        return;
    }
    p = (struct CameraVehicleRecord *)ratchet->body_moby;
    sequence = p->sequence;
    if (sequence >= 3) {
        return;
    }
    if (ratchet->unk_2454 != 0) {
        return;
    }
    if ((u32)(sequence - 1) < 2) {
        ratchet->idle_look_timer = rand_int_mp(0x21, 0x3A);
    }
    if (timer_tick(&ratchet->idle_look_timer)) {
        ratchet->idle_look_pitch = -rand_range_mp(-0.15707964f, 0.43633232f);
        if (ratchet->wall_probe_distance < 1.5f) {
            ratchet->idle_look_yaw = rand_range_signed_mp(0.87266463f, 1.2217305f);
        } else {
            ratchet->idle_look_yaw = rand_range_signed_mp(0.34906584f, 0.99483764f);
        }
        blend = rand_range_mp(0.0f, 1.0f);
        ratchet->idle_look_rate = lerp(0.015f, 0.007f, blend);
        ratchet->idle_look_damping = lerp(0.29f, 0.3f, blend);
        ratchet->idle_look_timer = rand_int_mp(0x4B, 0xA7) + (s32)(blend * 67.0f);
    }
    if ((u32)(ratchet->body_moby->cur_seq - 1) < 2) {
        if (0.34906584f < ratchet->idle_look_yaw) {
            ratchet->idle_look_yaw = 0.34906584f;
        } else if (ratchet->idle_look_yaw < -0.34906584f) {
            ratchet->idle_look_yaw = -0.34906584f;
        }
        if (0.2617994f < ratchet->idle_look_pitch) {
            ratchet->idle_look_pitch = 0.2617994f;
        }
        if (ratchet->idle_look_pitch < 0.0f) {
            ratchet->idle_look_pitch = 0.0f;
        }
    }
    hero_neck_spring_set_gains_mp(ratchet, ratchet->idle_look_rate, ratchet->idle_look_damping);
    ratchet->unk_9D8 = ratchet->idle_look_yaw;
    ratchet->unk_9D4 = ratchet->idle_look_pitch;
    if (flag) {
        hero_waist_spring_set_gains_mp(ratchet, 0.011520001105964184f, 0.4320000410079956f);
        ratchet->unk_878 = ratchet->unk_9D8 * 0.52f;
        ratchet->unk_874 = ratchet->unk_9D4 * 0.55f;
    }
}
/* localdecomp:end func_L39_0063C468 */

/* localdecomp:start func_L39_0063C840 */


extern u8 *mp_target_mobys[];
__asm__(".extern D_L39_0024112C, 16");
extern s32 frame_count_mp;
extern struct DamageRecord *moby_damage_record(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern void hero_point_local_mp(void *, void *, s32, f32, f32, f32);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void hero_chest_spring_set_gains_mp(struct MpHero *, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 eye;
} MpHeroUnk2454;


/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ u32 DecU_0063C840(u8 *handle) {
    MpProtectedValueBuf buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.w[1];
}

/* Reads the protected 16-bit value whose one-byte handle is given (0 for an empty handle). */
static __inline__ s16 Dec16_0063C840(u8 *handle) {
    MpProtectedValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Returns whether the protected 16-bit value of the handle is greater than limit. */
static __inline__ s32 Gt16_0063C840(u8 *handle, s16 limit) {
    return Dec16_0063C840(handle) > limit;
}

/*
 * Head and aim tracking: every eighth frame picks a nearby moby of interest (by priority, then
 * distance and angle, not on the hero's own team, in sight) and turns the hero's head and waist
 * towards it, or towards the locked target, within limits.
 */
void hero_look_at_target_mp(struct MpHero *ratchet) {
    s32 has_lock;
    struct Moby *moby;
    struct DamageRecord *record;
    u8 *best;
    s32 i;
    struct Moby *p;
    struct DamageRecord *q;
    f32 best_priority;
    f32 best_score;
    f32 dist;
    f32 yaw;
    f32 angle;
    f32 score;
    f32 priority;
    f32 pitch;

    has_lock = 0;
    if (ratchet->hand_gun_target != 0) {
        has_lock = ratchet->lockon_target == 0;
    }
    if ((DecU_0063C840(ratchet->state_type) ^ 1) != 0 && (DecU_0063C840(ratchet->state_type) ^ 4) != 0 &&
        (DecU_0063C840(ratchet->state_type) ^ 2) != 0 && (DecU_0063C840(ratchet->state_type) ^ 7) != 0 &&
        DecU_0063C840(ratchet->state_type) != 0) {
        ratchet->unk_2454 = 0;
    } else {
        vu0_v4 target_pos;
        vu0_v4 eye;

    if (!has_lock) {
        if (((frame_count_mp + 4) & 7) == ratchet->player_index) {
            best_score = 100000000.0f;
            best_priority = 0.0f;
            best = 0;
            for (i = 0; (moby = mp_target_mobys[i]) != 0; i++) {
                record = moby_damage_record(moby);
                if (record == 0) {
                    continue;
                }
                if (record->unk_08 == ratchet->team) {
                    continue;
                }
                dist = vec_distance_xy(&ratchet->position, &moby->position);
                if ((f32)record->unk_28 < dist) {
                    continue;
                }
                angle = angle_between(fast_atan2(moby->position.x - ratchet->position.x,
                                                moby->position.y - ratchet->position.y),
                                  ratchet->rotation.z);
                if (1.919862151145935f < angle) {
                    continue;
                }
                if (1.0471975803375244f < fabs_asm(fast_atan2(vec_distance_xy(&moby->position, &ratchet->position),
                                                                 ratchet->position.z - moby->position.z))) {
                    continue;
                }
                score = angle * dist + dist;
                if (moby == (u8 *)ratchet->unk_2454) {
                    score -= 1.5f;
                    if (score < 0.0f) {
                        score = 0.0f;
                    }
                }
                priority = (f32)record->unk_29;
                if (priority > best_priority || score < best_score) {
                    if (best_priority < priority) {
                        best_priority = priority;
                    }
                    best_score = score;
                    best = moby;
                }
            }
            ratchet->unk_2454 = best;
        }
        if ((u8 *)ratchet->unk_2454 != 0) {
            hero_point_local_mp(ratchet, &target_pos, 1, 0.0f, 0.0f, 1.2000000476837158f);
            eye = ((MpHeroUnk2454 *)ratchet->unk_2454)->eye;
            hero_raise_along_up(ratchet, &eye, &eye, 0.5f);
            if (coll_line(&target_pos, &eye, 2, 0, 0)) {
                ratchet->unk_2454 = 0;
            }
        }
    }
    if ((u8 *)ratchet->unk_2454 != 0 || has_lock) {
    p = has_lock ? (u8 *)ratchet->hand_gun_target : ratchet->unk_2454;
    target_pos = p->position;
    q = moby_damage_record(p);
    if (q != 0) {
        if (has_lock) {
            target_pos.z += q->aim_height;
        } else {
            target_pos.z += (f32)q->unk_2A * 0.125f;
        }
    }
    if (has_lock) {
        hero_point_local_mp(ratchet, &eye, 1, 0.5f, 0.0f, 0.550000011920929f);
    } else {
        hero_point_local_mp(ratchet, &eye, 1, 0.30000001192092896f, 0.0f, 0.8500000238418579f);
    }
    yaw = angle_sub(fast_atan2(target_pos.x - eye.x, target_pos.y - eye.y), ratchet->rotation.z);
    pitch = fast_atan2(vec_distance_xy(&target_pos, &eye), eye.z - target_pos.z);
    if (1.029744267463684f < yaw) {
        yaw = 1.029744267463684f;
    } else if (yaw < -1.029744267463684f) {
        yaw = -1.029744267463684f;
    }
    if (0.6108652353286743f < pitch) {
        pitch = 0.6108652353286743f;
    }
    if (pitch < -0.4363323152065277f) {
        pitch = -0.4363323152065277f;
    }
    if (Gt16_0063C840(ratchet->unk_311, -3)) {
        if (0.296705961227417f < yaw) {
            yaw = 0.296705961227417f;
        } else if (yaw < -0.296705961227417f) {
            yaw = -0.296705961227417f;
        }
        pitch = 0.0f;
    }
    if (has_lock) {
        hero_chest_spring_set_gains_mp(ratchet, 0.05328000336885452f, 0.4320000410079956f);
        ratchet->yaw = yaw;
        hero_waist_spring_set_gains_mp(ratchet, 0.05328000336885452f, 0.4320000410079956f);
        ratchet->unk_874 = pitch;
    } else {
        hero_neck_spring_set_gains_mp(ratchet, 0.030240001156926155f, 0.3888000249862671f);
        ratchet->unk_9D4 = pitch;
        ratchet->unk_9D8 = yaw * 0.699999988079071f;
        hero_chest_spring_set_gains_mp(ratchet, 0.020160000771284103f, 0.4320000410079956f);
        ratchet->yaw = ratchet->unk_9D8 * 0.550000011920929f;
    }
    }
    }
    ratchet->hand_gun_target = 0;
}
/* localdecomp:end func_L39_0063C840 */

/* localdecomp:start func_L39_0063D0F0 */
/* Returns its second argument. */
s32 hero_body_anim_id_mp(s32 unused, s32 value) {
    return value;
}
/* localdecomp:end func_L39_0063D0F0 */

/* localdecomp:start func_L39_0063D0F8 */


extern struct MpRequestSlots mp_request_slots[];
extern s32 pad_buttons_pressed_mp(void *);
extern s32 pad_buttons_released_mp(void *);
void quick_select_cancel_mp(u8);

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ s32 get_state_0063D0F8(u8 *handle) {
    Buf_0063BE00 buf;
    u8 *dst;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    long t;

    t = *handle;
    if (t == 0) {
        return 0;
    }
    n = *handle;
    m = n + 1;
    k = ((s32)handle - n) & 7;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/*
 * Watches for a quick tap of triangle: on release within 17 frames of the press, requests a weapon
 * swap and marks the player's flag (`quick_select_cancel_mp`). Skipped in state 0x37 and while a
 * menu or +0x251C is active.
 */
void hero_weapon_tap_check_mp(struct MpHero *ratchet) {
    timer_tick_short(&ratchet->timer_24A6);
    timer_tick_short(&ratchet->timer_24A8);
    if ((get_state_0063D0F8(&ratchet->state) ^ 0x37) == 0) {
        return;
    }
    if (ratchet->unk_251C != 0 || ratchet->tilt_disabled != 0 || mp_request_slots[ratchet->player_index].unk_00 != 0) {
        return;
    }
    if (pad_buttons_pressed_mp(ratchet->pad) & 0x10) {
        ratchet->timer_24A6 = 0x11;
    }
    if (ratchet->timer_24A6 != 0) {
        if (pad_buttons_released_mp(ratchet->pad) & 0x10) {
            ratchet->unk_24AA = 1;
            quick_select_cancel_mp(ratchet->local_player);
            if (ratchet->timer_24A8 == 0) {
                ratchet->timer_24A8 = 0x11;
            }
        }
    }
}
/* localdecomp:end func_L39_0063D0F8 */

/* localdecomp:start func_L39_0063D240 */
void quick_select_cancel_mp(u8);

/* If +0x251C is set (for a local hero, or with force), clears it, requests a weapon swap and
   marks the player's flag. */
void hero_drop_flag_mp(struct MpHero *ratchet, s32 force) {
    if ((((ratchet->is_local) != 0) || (force != 0)) && ((ratchet->unk_251C) != 0)) {
        ratchet->unk_251C = 0;
        ratchet->unk_24AA = 1;
        quick_select_cancel_mp((ratchet->local_player));
        if ((ratchet->timer_24A8) == 0) {
            ratchet->timer_24A8 = 0x11;
        }
    }
}
/* localdecomp:end func_L39_0063D240 */

/* localdecomp:start func_L39_0063D2A8 */
typedef union Buf_0063D2A8 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_0063D2A8;

extern u8 hero_value16_decode_table[];
extern u8 hero_value16_spare_handle[];
extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_bits_spare_handle[];
extern u32 mp_menu_frame_count;

typedef struct G_0063D2A8 {
    u8 pad0[0x1A32];
    u8 unk_1A32[8];
    u8 pad1A3A[0x1A52 - 0x1A3A];
    u8 unk_1A52[16];
} G_0063D2A8;

/* reads a 16-bit value stored obfuscated in table 0x480760 */
static __inline__ s32 GetA_0063D2A8(u8 *handle) {
    Buf_0063D2A8 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_value16_decode_table[((k + i) & 7) * 193 + m];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.w[1];
}

/* stores a value obfuscated in table 0x480760 */
static __inline__ void SetA_0063D2A8(u8 *handle, s32 value) {
    u8 *hk = handle;
    Buf_0063D2A8 buf;
    u32 key;
    s32 t;
    s32 k;
    s32 m;
    s32 i;
    u8 *src;

    if (*handle == 0) {
        *handle = ++hero_value16_decode_table[0];
    } else {
        t = *handle;
        *handle = hero_value16_spare_handle[0];
        hero_value16_spare_handle[0] = t;
    }
    key = ((u32 *)hero_value16_decode_table)[((u32)hk * mp_menu_frame_count) % 386];
    k = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((value & 0xFFFF) | (value << 16)) ^ key;
    m = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value16_decode_table[((k + i) & 7) * 193 + m] = *src++;
    }
}

/* reads a byte stored obfuscated in table 0x483A00 */
static __inline__ s16 GetCb_0063D2A8(u8 *handle) {
    Buf_0063D2A8 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 ix = ((k + i) & 7) * 209 + m;
        *dst++ = hero_weapon_bits_decode_table[ix];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.b[4];
}

/* reads a halfword stored obfuscated in table 0x483A00 */
static __inline__ s16 GetCh_0063D2A8(u8 *handle) {
    u8 *q = handle;
    Buf_0063D2A8 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_weapon_bits_decode_table[((k + i) & 7) * 209 + m];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* stores a byte obfuscated in table 0x483A00 */
static __inline__ void SetCb_0063D2A8(u8 *handle, u8 value) {
    u8 *hk = handle;
    Buf_0063D2A8 buf;
    u32 key;
    s32 t;
    s32 k;
    s32 m;
    s32 i;
    u8 *src;

    if (*handle == 0) {
        *handle = ++hero_weapon_bits_decode_table[0];
    } else {
        t = *handle;
        *handle = hero_weapon_bits_spare_handle[0];
        hero_weapon_bits_spare_handle[0] = t;
    }
    key = ((u32 *)hero_weapon_bits_decode_table)[((u32)hk * mp_menu_frame_count) % 418];
    k = ((u32)handle - *handle) & 7;
    buf.b[4] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    m = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 ix = ((k + i) & 7) * 209 + m;
        hero_weapon_bits_decode_table[ix] = *src++;
    }
}

/* Copies one protected byte to another. */
static __inline__ void CopyCb_0063D2A8(u8 *dst_handle, u8 *src_handle) {
    u8 *q = src_handle;

    SetCb_0063D2A8(dst_handle, GetCb_0063D2A8(q));
}

/*
 * Carries out a requested weapon swap: with the wrench (item 10) in hand it brings back the last
 * weapon, otherwise it equips the previous one from the recent-weapons list and reorders the list,
 * dropping an entry whose value (probably ammo) is 0.
 */
void hero_weapon_swap_mp(struct MpHero *ratchet) {
    G_0063D2A8 *g = (G_0063D2A8 *)ratchet;
    s32 recent;
    s32 i;
    s32 pending;

    if (ratchet->unk_24AA == 0) {
        return;
    }
    ratchet->unk_24AA = 0;
    ratchet->timer_24A6 = 0;
    ratchet->timer_24A8 = 0;
    ratchet->unk_31E = 0;
    if (ratchet->item_in_hand == 10) {
        if (ratchet->is_local == 0) {
            return;
        }
        SetA_0063D2A8(ratchet->unk_1A19, ratchet->unk_18D0);
        pending = GetA_0063D2A8(ratchet->unk_1A1F);
        if (GetA_0063D2A8(ratchet->unk_1A19) == pending) {
            SetA_0063D2A8(ratchet->unk_1A1F, 0);
        }
        return;
    }
    if (GetCb_0063D2A8(&g->unk_1A32[1]) == 0) {
        if (ratchet->item_in_hand != 11) {
            return;
        }
        if (GetCb_0063D2A8(&g->unk_1A32[0]) == 0) {
            return;
        }
    }
    if (ratchet->is_local != 0) {
        if (ratchet->unk_1A13 != 0) {
            SetA_0063D2A8(ratchet->unk_1A25, GetCb_0063D2A8(&g->unk_1A32[1]));
        } else if (ratchet->item_in_hand == 11) {
            SetA_0063D2A8(ratchet->unk_1A19, GetCb_0063D2A8(&g->unk_1A32[0]));
            return;
        } else {
            SetA_0063D2A8(ratchet->unk_1A19, GetCb_0063D2A8(&g->unk_1A32[1]));
        }
    }
    recent = GetCb_0063D2A8(&g->unk_1A32[0]);
    if (GetCh_0063D2A8(&g->unk_1A52[recent]) == 0 && recent != 9) {
        for (i = 0; i < 7; i++) {
            CopyCb_0063D2A8(&g->unk_1A32[i], &g->unk_1A32[i + 1]);
        }
        return;
    }
    CopyCb_0063D2A8(&g->unk_1A32[0], &g->unk_1A32[1]);
    if (GetCb_0063D2A8(&g->unk_1A32[2]) != 0) {
        CopyCb_0063D2A8(&g->unk_1A32[1], &g->unk_1A32[2]);
        SetCb_0063D2A8(&g->unk_1A32[2], recent);
    } else {
        SetCb_0063D2A8(&g->unk_1A32[1], recent);
    }
}
/* localdecomp:end func_L39_0063D2A8 */

/* localdecomp:start func_L39_0063E3D0 */


typedef struct MpHeroProtectedHandles {
    u8 pad0[0x1A19];
    u8 unk_1A19;
    u8 pad1A1A[0x1A32 - 0x1A1A];
    u8 unk_1A32[8];
} MpHeroProtectedHandles;

extern struct MpWeaponTable mp_weapon_table[];

/* Gives a handle of the 0x480760 pool an entry before it is rewritten: a new one if empty,
   otherwise it swaps with the spare. */
static __inline__ void PrepA_0063E3D0(u8 *handle) {
    s32 old;
    if (*handle == 0) {
        *handle = ++hero_value16_decode_table[0];
    } else {
        old = *handle;
        *handle = hero_value16_spare_handle[0];
        hero_value16_spare_handle[0] = old;
    }
}

/* Gives a handle of the 0x483A00 pool an entry before it is rewritten: a new one if empty,
   otherwise it swaps with the spare. */
static __inline__ void PrepC_0063E3D0(u8 *handle) {
    s32 old;
    if (*handle == 0) {
        *handle = ++hero_weapon_bits_decode_table[0];
    } else {
        old = *handle;
        *handle = hero_weapon_bits_spare_handle[0];
        hero_weapon_bits_spare_handle[0] = old;
    }
}

/* Stores a 16-bit value in the protected word of the handle (pool `hero_value16_decode_table`). */
static __inline__ void Set16A_0063E3D0(u8 *handle, s32 value) {
    Buf_0063D2A8 buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *src;

    PrepA_0063E3D0(handle);
    key = ((u32 *)hero_value16_decode_table)[((u32)handle * mp_menu_frame_count) % 386];
    k = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((value & 0xFFFF) | (value << 16)) ^ key;
    m = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value16_decode_table[((k + i) & 7) * 193 + m] = *src++;
    }
}

/* Reads the protected byte of the handle (pool `hero_weapon_bits_decode_table`), 0 for an empty handle. */
static __inline__ u8 DecBC_0063E3D0(u8 *handle) {
    Buf_0063D2A8 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 ix = ((k + i) & 7) * 209 + m;
        *dst++ = hero_weapon_bits_decode_table[ix];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.b[4];
}

/* Stores a byte in the protected value of the handle (pool `hero_weapon_bits_decode_table`). */
static __inline__ void SetBC_0063E3D0(u8 *handle, u8 value) {
    u8 *hk = handle;
    Buf_0063D2A8 buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *src;

    PrepC_0063E3D0(handle);
    key = ((u32 *)hero_weapon_bits_decode_table)[((u32)hk * mp_menu_frame_count) % 418];
    k = ((u32)handle - *handle) & 7;
    buf.b[4] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    m = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 ix = ((k + i) & 7) * 209 + m;
        hero_weapon_bits_decode_table[ix] = *src++;
    }
}

/* Copies one protected byte to another. */
static __inline__ void CopyBC_0063E3D0(u8 *dst_handle, u8 *src_handle) {
    u8 *q = src_handle;

    SetBC_0063E3D0(dst_handle, DecBC_0063E3D0(q));
}

/* Requests an item as the hero's next weapon and, if its table row is marked (or it is item 12),
   moves it to the front of the recent-weapons list. */
void hero_weapon_request_mp(void *hero_ptr, s32 item) {
    MpHeroProtectedHandles *ratchet = hero_ptr;
    s32 i;
    s32 j;
    u8 id;

    Set16A_0063E3D0(&ratchet->unk_1A19, item);
    if ((mp_weapon_table + item)->unk_08 == 0 && item != 12) {
        return;
    }
    id = item;
    for (i = 0; i < 8; i++) {
        if (DecBC_0063E3D0(&ratchet->unk_1A32[i]) == id) {
            break;
        }
    }
    if (i == 0) {
        return;
    }
    if (i < 8) {
        for (j = i; j < 7; j++) {
            CopyBC_0063E3D0(&ratchet->unk_1A32[j], &ratchet->unk_1A32[j + 1]);
        }
    }
    for (i = 7; i > 0; i--) {
        CopyBC_0063E3D0(&ratchet->unk_1A32[i], &ratchet->unk_1A32[i - 1]);
    }
    SetBC_0063E3D0(&ratchet->unk_1A32[0], id);
}
/* localdecomp:end func_L39_0063E3D0 */
