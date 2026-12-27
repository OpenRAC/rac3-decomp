#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_0062D0C8 */
#include "vu0.h"

extern f32 hero_flat_length_mp(void *, void *);
extern void hero_set_up_component_mp(void *, void *, void *, f32);
extern void hero_set_flat_length_mp(void *, void *, void *, f32);

/* Shortens the horizontal momentum kept at +0x190 by decel and adds what is left to the
   velocity; once it is under 0.001 the vector is cleared. */
void hero_decay_momentum_mp(struct MpHero *ratchet, f32 decel) {
    u8 *momentum = &ratchet->momentum;
    f32 speed = hero_flat_length_mp(ratchet, momentum);
    f32 new_speed;

    if (0.001f < speed) {
        hero_set_up_component_mp(ratchet, momentum, momentum, 0.0f);
        new_speed = speed - decel;
        if (new_speed < 0.0f) {
            new_speed = 0.0f;
        }
        hero_set_flat_length_mp(ratchet, momentum, momentum, new_speed);
        vec_add_ab(&ratchet->velocity, &ratchet->velocity, momentum);
    } else {
        qzero(momentum);
    }
}
/* localdecomp:end func_L39_0062D0C8 */

/* localdecomp:start func_L39_0062D190 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x120];
    vu0_v4 velocity;
    u8 pad130[0x1A4 - 0x130];
    f32 flat_speed;
    f32 unk_1A8;
    u8 pad1AC[0x216 - 0x1AC];
    u8 wall_hit;
    u8 pad217[0x2DA - 0x217];
    s16 unk_2DA;
    u8 pad2DC[0x3E4 - 0x2DC];
    s16 lockon_strafing;
    u8 pad3E6[0xFB0 - 0x3E6];
    f32 target_speed;
    f32 speed;
    u8 padFB8[0xFC0 - 0xFB8];
    vu0_q move_vector;
    f32 move_angle;
    u8 padFD4[0x1310 - 0xFD4];
    s32 look_cam_mode;
    u8 pad1314[0x1534 - 0x1314];
    s16 unk_1534;
    u8 pad1536[0x15A0 - 0x1536];
    vu0_q unk_15A0;
    u8 pad15B0[0x19E4 - 0x15B0];
    u8 state;
    u8 pad19E5;
    u8 unk_19E6;
    u8 pad19E7[0x1A06 - 0x19E7];
    u8 gravity_mode;
    u8 pad1A07[0x2534 - 0x1A07];
    s32 unk_2534;
} HeroDecayMomentumHeroMp;

extern u8 hero_value_decode_table[];
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_length_xy(void *);
extern void set_vector_length_xy(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 hero_forward_component_mp(void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);

/*
 * Steers the hero's velocity toward the stick's target (move angle and target speed, or the move
 * vector under other gravity) by at most accel a tick, up to 3 times that when turning against it,
 * and updates his current speed.
 */
void hero_steer_velocity_mp(HeroDecayMomentumHeroMp *ratchet, f32 accel) {
    vu0_v4 target;
    HeroDecayMomentumHeroValueDecodeBuffer tmp;
    vu0_v4 flat_velocity;
    f32 move_angle;
    f32 factor;
    f32 target_length;
    f32 velocity_length;

    switch (ratchet->gravity_mode) {
    case 0:
        move_angle = ratchet->move_angle;
        factor = ratchet->target_speed;
        {
            u8 *handle = &ratchet->unk_19E6;
            u32 value;
            if (*handle == 0) {
                value = 0;
            } else {
                u32 accel;
                u32 word;
                s32 slot;
                s32 rotation;
                s32 column;
                s32 i;
                u8 *out;

                slot = *handle;
                rotation = ((u32)handle - slot) & 7;
                column = slot + 1;
                out = tmp.b;
                for (i = 0; i < 40; i += 5) {
                    *out++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
                }
                accel = tmp.w[0] ^ (u32)handle;
                word = tmp.w[1] ^ accel;
                tmp.w[0] = accel;
                tmp.w[1] = word;
                value = word;
            }
            if ((value ^ 4) == 0 && ratchet->unk_1534 != 0 && ratchet->wall_hit != 0) {
                factor = 0.10000001f;
            }
        }
        if (ratchet->unk_2DA != 0) {
            {
                u8 *handle = &ratchet->state;
                u32 value;
                if (*handle == 0) {
                    value = 0;
                } else {
                    u32 accel;
                    u32 word;
                    s32 slot;
                    s32 rotation;
                    s32 column;
                    s32 i;
                    u8 *out;

                    slot = *handle;
                    rotation = ((u32)handle - slot) & 7;
                    column = slot + 1;
                    out = tmp.b;
                    for (i = 0; i < 40; i += 5) {
                        *out++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
                    }
                    accel = tmp.w[0] ^ (u32)handle;
                    word = tmp.w[1] ^ accel;
                    tmp.w[0] = accel;
                    tmp.w[1] = word;
                    value = word;
                }
                if ((value ^ 0xE) == 0 && 0.020000001f < factor) {
                    factor = 0.020000001f;
                }
            }
        }
        target.x = fast_cos(move_angle) * factor;
        target.y = fast_sin(move_angle) * factor;
        target.z = ratchet->velocity.z;
        factor = -(ratchet->velocity.x * target.x + ratchet->velocity.y * target.y);
        target_length = vec_length_xy(&target);
        velocity_length = vec_length_xy(&ratchet->velocity);
        if (target_length == 0.0f || velocity_length == 0.0f) {
            factor = 0.0f;
        } else {
            factor /= target_length;
            factor /= velocity_length;
        }
        factor += 1.0f;
        factor *= 1.5f;
        if (3.0f < factor) {
            factor = 3.0f;
        }
        if (factor < 1.0f) {
            factor = 1.0f;
        }
        vec_sub_ab(&target, &target, &ratchet->velocity);
        accel *= factor;
        if (accel < vec_length_xy(&target)) {
            set_vector_length_xy(&target, &target, accel);
        }
        vec_add_ab(&ratchet->velocity, &ratchet->velocity, &target);
        tmp.move_vector = ratchet->unk_15A0;
        ratchet->speed = ratchet->unk_1A8 - hero_forward_component_mp(ratchet, &tmp);
        if (ratchet->lockon_strafing != 0 ||
            (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, ratchet->unk_2534) != 0 && hero_held_item_mp(ratchet) != 10)) {
            {
                u8 *handle = &ratchet->state;
                u32 value;
                if (*handle == 0) {
                    value = 0;
                } else {
                    u32 accel;
                    u32 word;
                    s32 slot;
                    s32 rotation;
                    s32 column;
                    s32 i;
                    u8 *out;

                    slot = *handle;
                    rotation = ((u32)handle - slot) & 7;
                    column = slot + 1;
                    out = tmp.b;
                    for (i = 0; i < 40; i += 5) {
                        *out++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
                    }
                    accel = tmp.w[0] ^ (u32)handle;
                    word = tmp.w[1] ^ accel;
                    tmp.w[0] = accel;
                    tmp.w[1] = word;
                    value = word;
                }
                if ((value ^ 0x10) != 0) {
                    ratchet->speed = ratchet->flat_speed;
                }
            }
        }
        break;
    case 1:
    case 2:
        tmp.move_vector = ratchet->move_vector;
        factor = ratchet->target_speed;
        hero_set_up_component_mp(ratchet, &target, &tmp, 0.0f);
        vec_set_length(&target, &target, factor);
        hero_set_up_component_mp(ratchet, &flat_velocity, &ratchet->velocity, 0.0f);
        factor = -vec3_dot(&flat_velocity, &target);
        target_length = hero_flat_length_mp(ratchet, &target);
        velocity_length = hero_flat_length_mp(ratchet, &ratchet->velocity);
        if (target_length == 0.0f || velocity_length == 0.0f) {
            factor = 0.0f;
        } else {
            factor /= target_length;
            factor /= velocity_length;
        }
        factor += 1.0f;
        factor *= 1.5f;
        if (3.0f < factor) {
            factor = 3.0f;
        }
        if (factor < 1.0f) {
            factor = 1.0f;
        }
        vec_sub_ab(&target, &target, &ratchet->velocity);
        hero_set_up_component_mp(ratchet, &target, &target, 0.0f);
        accel *= factor;
        if (accel < hero_flat_length_mp(ratchet, &target)) {
            hero_set_flat_length_mp(ratchet, &target, &target, accel);
        }
        vec_add_ab(&ratchet->velocity, &ratchet->velocity, &target);
        ratchet->speed = ratchet->unk_1A8;
        if (ratchet->lockon_strafing != 0 ||
            (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, ratchet->unk_2534) != 0 && hero_held_item_mp(ratchet) != 10)) {
            {
                u8 *handle = &ratchet->state;
                HeroDecayMomentumHeroValueDecodeBuffer tmp;
                u32 value;
                if (*handle == 0) {
                    value = 0;
                } else {
                    u32 accel;
                    u32 word;
                    s32 slot;
                    s32 rotation;
                    s32 column;
                    s32 i;
                    u8 *out;

                    slot = *handle;
                    rotation = ((u32)handle - slot) & 7;
                    column = slot + 1;
                    out = tmp.b;
                    for (i = 0; i < 40; i += 5) {
                        *out++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
                    }
                    accel = tmp.w[0] ^ (u32)handle;
                    word = tmp.w[1] ^ accel;
                    tmp.w[0] = accel;
                    tmp.w[1] = word;
                    value = word;
                }
                if ((value ^ 0x10) != 0) {
                    ratchet->speed = ratchet->flat_speed;
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L39_0062D190 */
