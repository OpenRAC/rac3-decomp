#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_006481E0 */
#include "vu0.h"


extern struct MpPlayerSettings mp_player_settings_us;
extern u8 hero_value_decode_table_us[];
extern u8 hero_weapon_bits_decode_table_us[];
extern s32 hero_walk_anim_start_keyframes_us;

extern s32 hero_stop_at_ledge_mp(void *, f32, f32, f32);
extern s32 hero_stand_fire_anim_start_mp_us(void *);
extern void hero_stick_move_mp(void *, s32, f32);
extern void hero_turn_towards_mp_us(void *, s32, f32, f32, f32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern void hero_anim_speed_to_frame_mp(void *, f32, f32, f32, f32);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_decay_momentum_mp(void *, f32);
extern void hero_apply_gravity_mp(void *, void *, void *, f32);
extern void hero_wall_collide_mp_us(void *, s32);
extern void hero_slide_off_steep_mp_us(void *);

static inline u32 Dec_0064AA70(u8 *q) {
    HeroStateStandHeroValueDecodeBuffer buf;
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
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

static inline s32 DecEq_0064AA70(u8 *q, s32 v) {
    return Dec_0064AA70(q) == v;
}

static inline s32 Busy_0064AA70(u8 *o) {
    return DecEq_0064AA70(o + 0x19E4, 1) || DecEq_0064AA70(o + 0x19E4, 0x1D) ||
           o[0x24FE] != 0 || o[0x2500] != 0;
}

static inline f32 DecF_0064AA70(u8 *q) {
    HeroStateStandHeroValueDecodeBuffer buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0.0f;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return buf.f[1];
}

static inline s32 DecFEq_0064AA70(u8 *q, f32 v) {
    return DecF_0064AA70(q) == v;
}

static inline u16 Dec2_0064AA70(u8 *q) {
    HeroStateStandHeroValueDecodeBuffer buf;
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
        *d++ = hero_weapon_bits_decode_table_us[((k + i) & 7) * 209 + m];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* State handler for the standing and crouching states: faces the hero along the camera or stick,
   plays the turn-on-the-spot or idle animation, brakes to a stop (or accelerates in state 3) and
   moves the hero. */
void hero_state_stand_mp_us(struct MpHero *o) {
    f32 v;
    f32 s;
    s32 a;
    s32 r;
    u8 c;

    if (DecEq_0064AA70(o->prev_state, 0x76) && DecEq_0064AA70(&o->state, 0x90)) {
        ((HeroStateStandHeroVtable *)o->vtable)->fn30(o);
        return;
    }
    hero_stop_at_ledge_mp(o, 3.7f, 0.0f, 0.35f);
    if (mp_player_settings_us.time[o->player_index] != 0 ||
        ((c = Busy_0064AA70(o)) != 0 && (o->can_look != 0 || o->is_local == 0))) {
        o->move_dir = o->look_cam_matrix;
        o->move_yaw = o->look_cam_yaw;
    } else if (o->lockon_strafing != 0) {
        o->move_dir = o->forward_23C0;
        o->move_yaw = o->look_angles.z;
    } else {
        hero_stick_move_mp(o, 0, 1.0f);
    }
    if (DecEq_0064AA70(&o->state, 3)) {
        if (hero_stand_fire_anim_start_mp_us(o) != 0) {
            return;
        }
    }
    if (o->unk_24FE == 0 && o->timer_320 == 0) {
        if (DecEq_0064AA70(&o->state, 4) || DecEq_0064AA70(&o->state, 1) ||
            DecEq_0064AA70(&o->state, 0x1D) || o->unk_24FD != 0) {
            if (DecEq_0064AA70(&o->state, 4)) {
                hero_turn_towards_mp_us(o, 0, 0.002f, 0.07f, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
            } else {
                hero_turn_towards_mp_us(o, 0, 0.037f, 0.13f, DEG_TO_RAD(700.0f) * NTSC_FRAME_TIME);
            }
            v = o->yaw_rate;
            if ((DEG_TO_RAD(20.0f) * NTSC_FRAME_TIME) < fabs_asm(v)) {
                a = v < 0.0f;
                if (DecEq_0064AA70(&o->state, 4) || o->unk_24FD != 0) {
                    a += 14;
                } else {
                    a = 3;
                }
                if (((struct Moby *)o->body_moby)->cur_seq != a &&
                    (((struct Moby *)o->body_moby)->cur_seq != 40 || 21.0f <= o->anim_frame)) {
                    r = 8;
                    if (DecFEq_0064AA70(o->health, 1.0f)) {
                        r = 12;
                    }
                    if (DecEq_0064AA70(o->prev_state2, 0x22) || DecEq_0064AA70(o->prev_state, 0x22)) {
                        r = 15;
                    }
                    if (DecEq_0064AA70(o->prev_state2, 0x85) || DecEq_0064AA70(o->prev_state, 0x85)) {
                        r = 15;
                    }
                    if (DecEq_0064AA70(o->prev_state, 0x13)) {
                        r = 13;
                    }
                    if (DecEq_0064AA70(o->prev_state2, 6) || DecEq_0064AA70(o->prev_state2, 0x2C)) {
                        r = 18;
                    }
                    if (DecEq_0064AA70(o->prev_state_type2, 4) && o->landed_frames >= 6) {
                        r = 13;
                    }
                    if (a == 3) {
                        hero_anim_set_mp(o, 3, hero_walk_anim_start_keyframes_us, 0, r);
                    } else {
                        hero_anim_set_mp(o, a, 0, 0, r);
                    }
                    o->anim_speed = fabs_asm(o->yaw_rate) / (DEG_TO_RAD(190.0f) * NTSC_FRAME_TIME);
                    if (o->anim_speed < 0.55f) {
                        o->anim_speed = 0.55f;
                    }
                    if (2.5f < o->anim_speed) {
                        o->anim_speed = 2.5f;
                    }
                }
            } else if (v == 0.0f && o->firing == 0) {
                if (DecEq_0064AA70(&o->state, 4) || o->unk_24FD != 0) {
                    a = 13;
                } else {
                    a = 0;
                }
                if (((struct Moby *)o->body_moby)->cur_seq != a) {
                    hero_anim_set_mp(o, a, 0, 0, 7.0f);
                }
            }
        }
    }
    *(s32 *)&o->target_speed = 0;
    if (DecEq_0064AA70(&o->state, 3)) {
        f32 t = o->unk_1AC + 1.0f;
        struct Moby *an;
        if (1.0f < t) {
            t = 1.0f;
        }
        s = t * 0.0075000003f;
        o->deceleration = s;
        an = (struct Moby *)o->body_moby;
        if (an->prev_seq == an->cur_seq) {
            f32 q = o->flat_speed / s;
            if (5.0f < q && (f32)an->cur_key < 5.5f) {
                hero_anim_speed_to_frame_mp(o, 13.0f, q, 0.5f, -1.0f);
                if (1.1f < o->anim_speed) {
                    o->anim_speed = 1.1f;
                }
            } else if (6.5f < (f32)((struct Moby *)o->body_moby)->cur_key) {
                o->anim_speed = 1.0f;
            }
        }
    } else if (DecEq_0064AA70(&o->state, 4) || o->unk_24FD != 0) {
        s = 0.0075000003f;
    } else {
        s = 0.004916667f;
    }
    hero_approach_speed_mp(o, 0.0f, s);
    qzero(&o->velocity);
    hero_decay_momentum_mp(o, s);
    if (o->on_magnet_ground != 0 && (Dec2_0064AA70(o->owned_items) >> 14) & 1) {
        if (0.2f < o->ground_distance) {
            hero_apply_gravity_mp(o, &o->velocity, &o->resolved_velocity, 0.0061111115f);
            return;
        }
        hero_apply_gravity_mp(o, &o->velocity, &o->velocity, 0.015000001f);
        if (o->unk_2CC != 0) {
            o->position = o->ground_point;
            o->ground_distance = 0.0f;
            o->air_frames = 0;
        }
        return;
    }
    hero_wall_collide_mp_us(o, 0);
    if (o->air_frames != 0) {
        hero_apply_gravity_mp(o, &o->velocity, &o->vertical_velocity, 0.0069444445f);
        hero_slide_off_steep_mp_us(o);
    } else {
        hero_apply_gravity_mp(o, &o->velocity, &o->velocity, 0.015000001f);
    }
}
/* localdecomp:end func_L39_006481E0 */
