#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

typedef int q128_51E8E0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } V4_51E8E0;

/* localdecomp:start func_L39_0064C7E0 */
extern u8 scramble_table[];
extern s32 coll_sphere_hit_mobys_mp[];

extern s32 hero_anim_passed_frame_mp(f32, u8 *);
extern void hero_play_sound_mp(u8 *, s32, s32);
extern void hero_stick_move_mp(f32, u8 *, s32);
extern void hero_turn_towards_mp(f32, f32, f32, u8 *, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(u8 *);
extern void hero_set_velocity_mp(f32, u8 *);
extern void hero_approach_speed_mp(f32, f32, u8 *);
extern void hero_decay_momentum_mp(f32, u8 *);
extern void func_L40_00509C28(f32, f32, u8 *);
extern void hero_add_forward_mp(f32, u8 *, void *, void *);
extern void hero_add_up_mp(f32, u8 *, void *, void *);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern f32 hero_up_component_mp(u8 *, void *);
extern void update_moby_transform_history(u8 *, s32);
extern void hero_point_local_mp(f32, f32, f32, u8 *, void *, s32);
extern s32 ball_damage(f32, void *, s32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern s32 moby_is_class_type_9_mp(s32);
extern void damage_queue_add(s32, s32, s32, void *, void *, f32);
extern void hero_vertical_velocity_mp(u8 *);
extern void func_L40_004FF6B8(u8 *);
extern void hero_state_move_mp(u8 *);
extern void hero_joint_lean_mp(u8 *);

/* Reads a value kept scrambled behind a byte (here the hero's state at +0x19E4): the byte
   selects eight entries of `scramble_table`, XORed with the byte's address. A zero byte means 0. */
static inline u32 dec_51E8E0(u8 *scrambled) {
    u32 value;
    if (*scrambled == 0) {
        value = 0;
    } else {
        u32 buf[2];
        u8 *b;
        s32 i;
        s32 n = *scrambled;
        s32 m = n + 1;
        s32 k = ((s32)scrambled - n) & 7;
        b = (u8 *)buf;
        for (i = 0; i < 40; i += 5) {
            *b++ = scramble_table[m + ((k + i) & 7) * 255];
        }
        buf[0] ^= (u32)scrambled;
        buf[1] ^= buf[0];
        value = buf[1];
    }
    return value;
}

#define F32(p, o) (*(f32 *)((p) + (o)))
#define S32(p, o) (*(s32 *)((p) + (o)))
#define S16(p, o) (*(s16 *)((p) + (o)))
#define U8(p, o) (*(u8 *)((p) + (o)))

/* State handler for the multiplayer hero's jump states: turns and moves him with the stick,
   applies the jump's forward step and height tracking, marks when he starts to fall, records the
   afterimage history for some states and, in state 0x10, damages what is in front of him. */
void mp_hero_state_jump(u8 *ratchet) {
    if ((dec_51E8E0(ratchet + 0x19E4) ^ 0x1B) == 0 && S16(ratchet, 0x2480) == 0 && S32(ratchet, 0x568) == 3 && hero_anim_passed_frame_mp(10.0f, ratchet) != 0) {
        hero_play_sound_mp(ratchet, 4, 0);
    }
    if (S16(ratchet, 0x1538) != 0 && U8(ratchet, 0x372) != 0) {
        F32(ratchet, 0xFB0) = F32(ratchet, 0xFB4);
    } else {
        if (U8(ratchet, 0x14AC) != 0) {
            hero_stick_move_mp(0.14500001f, ratchet, 0);
        }
        hero_stick_move_mp(F32(ratchet, 0x14B4), ratchet, 0);
    }
    if (S32(ratchet, 0x2F0) == S16(ratchet, 0x14BC)) {
        *(q128_51E8E0 *)(ratchet + 0x1470) = *(q128_51E8E0 *)(ratchet + 0xA0);
    }
    if (U8(ratchet, 0x14AC) != 0 || (S32(ratchet, 0x2F0) < S16(ratchet, 0x14BC) && (dec_51E8E0(ratchet + 0x19E4) ^ 0xB) != 0 && (dec_51E8E0(ratchet + 0x19E4) ^ 0x10) != 0 &&
                            (dec_51E8E0(ratchet + 0x19E4) ^ 0xC) != 0 && (dec_51E8E0(ratchet + 0x19E4) ^ 0x11) != 0 && (dec_51E8E0(ratchet + 0x19E4) ^ 0x1B) != 0)) {
        f32 saved_fb4;
        hero_turn_towards_mp(0.021600001f, 0.28800002f, 0.30019665f, ratchet, 0);
        saved_fb4 = F32(ratchet, 0xFB4);
        if (U8(ratchet, 0x14AC) >= 2) {
            F32(ratchet, 0xFB4) = saved_fb4 * 0.4f;
        }
        if ((S16(ratchet, 0x3E4) != 0 || (S32(ratchet, 0x1310) == 1 && pad_pressed_within(0x28, 2, 0, S32(ratchet, 0x2534)) != 0 && hero_held_item_mp(ratchet) != 0xA)) &&
            (dec_51E8E0(ratchet + 0x19E4) ^ 0x10) != 0) {
            hero_set_velocity_mp(F32(ratchet, 0x3E8), ratchet);
        } else {
            hero_set_velocity_mp(99999.0f, ratchet);
        }
        F32(ratchet, 0xFB4) = saved_fb4;
        if (U8(ratchet, 0x14AC) != 1) {
            hero_approach_speed_mp(F32(ratchet, 0x1510), F32(ratchet, 0x1514), ratchet);
        }
        if (U8(ratchet, 0x14AC) != 0) {
            if (*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1D4) != 0 && S16(ratchet, 0x2DA) != 0) {
                F32(ratchet, 0xFB4) = 0.0f;
            }
            if (U8(ratchet, 0x14AC) != 0) {
                hero_decay_momentum_mp(F32(ratchet, 0x1514), ratchet);
            }
        }
        func_L40_00509C28(0.5f, 0.040000003f, ratchet);
        if ((dec_51E8E0(ratchet + 0x19E4) ^ 9) == 0) {
            s32 t = S32(ratchet, 0x2F0);
            if (t < S16(ratchet, 0x14BC) + 3) {
                hero_add_forward_mp((f32)t * 0.0064000003f, ratchet, ratchet + 0x120, ratchet + 0x120);
            }
        }
        if ((dec_51E8E0(ratchet + 0x19E4) ^ 0xA) == 0) {
            s32 t = S32(ratchet, 0x2F0);
            if (t < 0x1C) {
                hero_add_forward_mp((f32)t * 0.021200001f, ratchet, ratchet + 0x120, ratchet + 0x120);
            }
        }
        if (S32(ratchet, 0x2F0) < 8 && F32(ratchet, 0x2468) > 0.2f) {
            V4_51E8E0 a;
            V4_51E8E0 b;
            *(q128_51E8E0 *)&a = *(q128_51E8E0 *)(ratchet + 0xA0);
            hero_add_up_mp(0.5f, ratchet, &a, &a);
            hero_add_forward_mp(0.95f, ratchet, &b, &a);
            if (coll_line(&a, &b, 4, S32(ratchet, 0x2524), 0) != 0) {
                S16(ratchet, 0x1534) = 1;
            }
        }
    } else {
        hero_state_move_mp(ratchet);
    }
    if (F32(ratchet, 0x2A8) > F32(ratchet, 0x14A0)) {
        F32(ratchet, 0x14A0) = F32(ratchet, 0x14A0) + 0.120000005f;
        if (F32(ratchet, 0x14A0) > F32(ratchet, 0x2A8)) {
            F32(ratchet, 0x14A0) = F32(ratchet, 0x2A8);
        }
    }
    if (F32(ratchet, 0xA8) < F32(ratchet, 0x14A0)) {
        F32(ratchet, 0x14A0) = F32(ratchet, 0xA8);
    }
    if (S16(ratchet, 0x14BC) < S32(ratchet, 0x2F0) && hero_up_component_mp(ratchet, ratchet + 0x120) < 0.001f && (U8(ratchet, 0x14AD) == 0 || S32(ratchet, 0x2F0) > S32(ratchet, 0x1444))) {
        if ((dec_51E8E0(ratchet + 0x19E4) ^ 0xE) != 0 || S32(ratchet, 0x2F0) >= 0xF) {
            U8(ratchet, 0x14AE) = 1;
            if (F32(ratchet, 0x1468) != 0.0f) {
                F32(ratchet, 0x1530) = F32(ratchet, 0x1468);
            }
        }
    }
    hero_joint_lean_mp(ratchet);
    if (U8(ratchet, 0x1A14) == 0 || S32(ratchet, 0x1310) != 2) {
        if ((dec_51E8E0(ratchet + 0x19E4) ^ 0x10) == 0 || (dec_51E8E0(ratchet + 0x19E4) ^ 0xD) == 0) {
            update_moby_transform_history(ratchet + 0x1630, S32(ratchet, 0x2F0) < 0xB ? 0 : 2);
        }
    }
    if (U8(ratchet, 0x1A14) == 0 || S32(ratchet, 0x1310) != 2) {
        if ((dec_51E8E0(ratchet + 0x19E4) ^ 0x83) == 0) {
            update_moby_transform_history(ratchet + 0x1630, S32(ratchet, 0x2F0) < 0xC ? 0 : 2);
        }
    }
    if ((dec_51E8E0(ratchet + 0x19E4) ^ 0x10) == 0 && S32(ratchet, 0x2F0) >= 8 && F32(ratchet, 0x628) < 28.0f) {
        V4_51E8E0 a;
        V4_51E8E0 b;
        s32 hit_count;
        hero_point_local_mp(0.8f, 0.0f, 0.3f, ratchet, &a, 1);
        hit_count = ball_damage(0.9f, &a, 0, S32(ratchet, 0x2524), 0);
        if (hit_count != 0) {
            s32 i;
            vec_scale(&b, ratchet + 0x140, 7.0f);
            for (i = 0; i < hit_count; i++) {
                if (moby_is_class_type_9_mp(coll_sphere_hit_mobys_mp[i]) != 0) {
                    damage_queue_add(coll_sphere_hit_mobys_mp[i], S32(ratchet, 0x2524), 0x10000, ratchet + 0xA0, &b, 1.0f);
                }
            }
        }
    }
    hero_vertical_velocity_mp(ratchet);
    func_L40_004FF6B8(ratchet);
}
/* localdecomp:end func_L39_0064C7E0 */
