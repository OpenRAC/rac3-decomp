#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L34_0034F718 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0034F718;

extern u8 hero[];
extern f32 hero_position[];
__asm__(".extern D_001A4C60, 16");
extern u8 zero_vector_phoenix_attack;
extern u8 *vidcomic_particle_type_textures_l34[];
extern u8 *D_L34_0021F228[];
extern u8 *D_L34_0021F2EC[];
extern u8 *D_L34_0021F384[];
extern f32 vidcomic_gunner_stance_shot_frame;
extern s32 vidcomic_gunner_wake_aim_frames;
extern f32 vidcomic_gunner_side_scale;
extern s32 vidcomic_gunner_aim_frames;
extern f32 vidcomic_gunner_shot_frame;
extern f32 vidcomic_gunner_turn_accel_degrees;
extern f32 vidcomic_gunner_turn_speed_degrees;
extern f32 vidcomic_gunner_spline_speed;
extern f32 vidcomic_gunner_walk_speed;
extern f32 vidcomic_gunner_acceleration;
extern f32 vidcomic_gunner_view_margin;
__asm__(".extern D_L34_001DD724, 4");
__asm__(".extern D_L34_001DD728, 4");
__asm__(".extern D_L34_001DD72C, 4");
__asm__(".extern D_L34_001DD730, 4");
__asm__(".extern D_L34_001DD734, 4");
__asm__(".extern D_L34_001DD738, 4");
__asm__(".extern D_L34_001DD73C, 4");
__asm__(".extern D_L34_001DD740, 4");
__asm__(".extern D_L34_001DD744, 4");
__asm__(".extern D_L34_001DD748, 4");
__asm__(".extern D_L34_001DD74C, 4");

extern f32 vec_distance_xy(void *, void *);
extern void vidcomic_gunner_take_hit(u8 *);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_gunner_init(u8 *);
extern s32 timer_tick(void *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 vidcomic_gunner_turn_to_hero(u8 *);
extern s32 vidcomic_gunner_should_wake(u8 *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_follow_spline_index(void *, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void walker_step_facing_point(void *, void *);
extern s32 vidcomic_point_in_view(void *, f32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern s32 colour_lerp(s32, s32, f32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 anim_frame_reached(void *, f32);
extern void vidcomic_gunner_fire(u8 *);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_remove(void *);
extern f32 fabsf(f32);

/* Update of an armed vid-comic enemy: it waits for its trigger or the hero (states 1 and 2), may
   follow a spline (3), walks toward the hero (4), takes aim (6) and fires (7), turns to the hero
   once (9), flinches (8) and is removed once dead (0x42). State 10 is a reaction to hero state
   0x9E. */
void vidcomic_gunner_update(u8 *moby) {
    u8 *pvars;
    u8 *g;
    f32 hero_distance;
    f32 walk_speed;
    u8 fade;
    s32 color;
    s32 end_color;
    s32 i;
    u8 *particle;
    V4_0034F718 joint_pos;
    V4_0034F718 muzzle_pos;
    V4_0034F718 velocity;
    s32 lifetime;

    pvars = *(u8 **)(moby + 0x68);
    hero_distance = vec_distance_xy(moby + 0x10, hero_position);
    vidcomic_gunner_take_hit(moby);
    mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
    vec_set_length(moby + 0xD0, moby + 0xD0, vidcomic_gunner_side_scale);
    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        vidcomic_gunner_init(moby);
        break;
    case 1:
        if (*(s32 *)(pvars + 0x270) != 0 && timer_tick(pvars + 0x274)) {
            *(u16 *)(moby + 0x34) &= ~0x41;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (*(s32 *)(pvars + 0x260) != -1) {
            moby_set_state(moby, 3, -1);
            return;
        }
        if (moby_state_entered(moby)) {
            *(s32 *)(pvars + 0x250) = vidcomic_gunner_wake_aim_frames;
            if (*(s32 *)(pvars + 0x254) != 0) {
                if (*(u8 *)(moby + 0x43) != 2) {
                    moby_anim_blend(moby, 2, 0, 9);
                }
            } else {
                if (*(u8 *)(moby + 0x43) != 0) {
                    moby_anim_blend(moby, 0, 0, 9);
                }
            }
        }
        vidcomic_gunner_turn_to_hero(moby);
        if (vidcomic_gunner_should_wake(moby)) {
            moby_set_state(moby, 5, -1);
        }
        break;
    case 3:
        walker_set_params(moby, vidcomic_gunner_acceleration * 0.00040000002f, vidcomic_gunner_spline_speed * 0.020000001f,
                          vidcomic_gunner_turn_accel_degrees * 0.017453292f * 0.00040000002f,
                          vidcomic_gunner_turn_speed_degrees * 0.017453292f * 0.020000001f);
        walker_follow_spline_index(moby, *(s32 *)(pvars + 0x260));
        if (*(u8 *)(moby + 0x43) != 0xC) {
            moby_anim_blend(moby, 0xC, 0, 7);
        }
        *(f32 *)(moby + 0x48) = 0.92f;
        if (vidcomic_gunner_should_wake(moby)) {
            moby_set_state(moby, 5, -1);
        }
        break;
    case 10:
        if (*(u8 *)(moby + 0x43) != 0xE) {
            moby_anim_blend(moby, 0xE, 2, 6);
        }
        if (*(u8 *)(moby + 0x60) & 2) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 5:
        if (*(f32 *)(pvars + 0x268) + 1.5f < hero_distance) {
            moby_set_state(moby, 4, -1);
            break;
        }
        if (*(s32 *)(pvars + 0x27C) != 0) {
            u8 *g = hero;
            if (angle_between(*(f32 *)(moby + 0xF8),
                              fast_atan2(*(f32 *)(g + 0x80) - *(f32 *)(moby + 0x10),
                                            *(f32 *)(g + 0x84) - *(f32 *)(moby + 0x14))) < 0.17453292f) {
                if (*(u8 *)(moby + 0x43) != 0xF) {
                    moby_anim_blend(moby, 0xF, 8, 9);
                }
                moby_set_state(moby, 9, -1);
                *(s32 *)(pvars + 0x27C) = 0;
                break;
            }
        }
        *(s32 *)(pvars + 0x254) = 1;
        if (*(u8 *)(moby + 0x43) != 9) {
            moby_anim_blend(moby, 9, 0, 7);
        }
        {
            s32 prev = *(s32 *)(pvars + 0x278);
            *(s32 *)(pvars + 0x278) = vidcomic_gunner_aim_frames;
            *(s32 *)(pvars + 0x250) = prev;
        }
        moby_set_state(moby, 6, -1);
        break;
    case 4:
        walk_speed = vidcomic_gunner_walk_speed;
        if (*(f32 *)(pvars + 0x280) != 0.0f) {
            walk_speed = *(f32 *)(pvars + 0x280);
        }
        walker_set_params(moby, vidcomic_gunner_acceleration * 0.00040000002f, walk_speed * 0.020000001f,
                          vidcomic_gunner_turn_accel_degrees * 0.017453292f * 0.00040000002f,
                          vidcomic_gunner_turn_speed_degrees * 0.017453292f * 0.020000001f);
        walker_step_facing_point(moby, hero_position);
        if (hero_distance < *(f32 *)(pvars + 0x268)) {
            moby_set_state(moby, 5, -1);
        }
        if (*(u8 *)(moby + 0x43) != 0xD) {
            moby_anim_blend(moby, 0xD, 0, 6);
        }
        break;
    case 6:
        vidcomic_gunner_turn_to_hero(moby);
        if (moby_state_entered(moby) && vidcomic_point_in_view(moby + 0x10, vidcomic_gunner_view_margin)) {
            moby_play_sound(6, 0, moby);
        }
        moby_point_position(moby, 0, &joint_pos);
        muzzle_pos = joint_pos;
        muzzle_pos.x += -*(f32 *)(moby + 0xC0) * 0.6f;
        muzzle_pos.y -= 0.24f;
        muzzle_pos.z += 0.15f;
        fade = 0x7F - *(s32 *)(pvars + 0x250) * 4;
        color = colour_lerp(0x95227E, 0xFF45DA, (f32)fade / 127.0f) | (fade << 24);
        particle = particle_spawn_spinning_sprite(&muzzle_pos, &zero_vector_phoenix_attack, 2, 1, color, color, 315000.0f, 315000.0f, 0.0f, 0);
        if (particle != 0) {
            particle[2] = *D_L34_0021F2EC[0];
            particle[3] = rand_below(2) ? 0x44 : 0x48;
        }
        muzzle_pos = joint_pos;
        muzzle_pos.x += *(f32 *)(moby + 0xC0) * 0.2f;
        vec_scale(&velocity, moby + 0xC0, 0.060000002f);
        particle = particle_spawn_spinning_sprite(&muzzle_pos, &velocity, 0xE, 1, 0x7F00B4FF, 0xB4FF, 147000.0f, 42000.0f, -5.0f, 0);
        if (particle != 0) {
            particle[2] = *D_L34_0021F228[0];
            particle[3] = rand_below(2) ? 0x44 : 0x48;
        }
        particle = particle_spawn_spinning_sprite(&muzzle_pos, &velocity, 7, 1, 0x50007EFF, 0x7EFF, 63000.004f, 21000.0f, 0.0f, 0);
        if (particle != 0) {
            particle[2] = *D_L34_0021F384[0];
            particle[3] = 0x48;
        }
        for (i = 0; i < 2; i++) {
            color = rand_below(4) ? 0x504A5053 : 0x40111111;
            end_color = color & 0xFFFFFF;
            vec_scale(&velocity, moby + 0xC0, rand_range(0.6f, 3.0f) * 0.020000001f);
            lifetime = rand_int(0x19, 0x23);
            particle = particle_spawn_spinning_sprite(&muzzle_pos, &velocity, lifetime, 1, color, end_color, 105000.0f, 262500.0f, rand_range(-5.0f, -10.0f), 0);
            if (particle != 0) {
                particle[2] = *vidcomic_particle_type_textures_l34[4];
                particle[3] = rand_below(2) ? 0x44 : 0x48;
            }
        }
        if (timer_tick(pvars + 0x250)) {
            u8 *g = hero;
            if (angle_between(*(f32 *)(moby + 0xF8),
                              fast_atan2(*(f32 *)(g + 0x80) - *(f32 *)(moby + 0x10),
                                            *(f32 *)(g + 0x84) - *(f32 *)(moby + 0x14))) < 0.17453292f) {
                if (*(s32 *)(pvars + 0x254) != 0) {
                    if (*(u8 *)(moby + 0x43) != 0xA) {
                        moby_anim_blend(moby, 0xA, 1, 3);
                    }
                } else {
                    if (*(u8 *)(moby + 0x43) != 6) {
                        moby_anim_blend(moby, 6, 1, 3);
                    }
                }
                moby_set_state(moby, 7, -1);
            }
        }
        break;
    case 7:
        vidcomic_gunner_turn_to_hero(moby);
        *(f32 *)(moby + 0x48) = 0.57f;
        if (anim_frame_reached(moby, *(s32 *)(pvars + 0x254) != 0 ? vidcomic_gunner_stance_shot_frame : vidcomic_gunner_shot_frame)) {
            if (vidcomic_point_in_view(moby + 0x10, vidcomic_gunner_view_margin)) {
                vidcomic_gunner_fire(moby);
            }
            g = hero;
            if (angle_between(*(f32 *)(moby + 0xF8),
                              fast_atan2(*(f32 *)(g + 0x80) - *(f32 *)(moby + 0x10),
                                            *(f32 *)(g + 0x84) - *(f32 *)(moby + 0x14))) > 1.5707964f
                || fabsf(*(f32 *)(g + 0x88) - *(f32 *)(moby + 0x18)) > 2.0f) {
                *(s32 *)(pvars + 0x250) = 0x2A;
                if (*(s32 *)(pvars + 0x254) != 0) {
                    if (*(u8 *)(moby + 0x43) != 9) {
                        moby_anim_blend(moby, 9, 0, 7);
                    }
                } else {
                    if (*(u8 *)(moby + 0x43) != 5) {
                        moby_anim_blend(moby, 5, 0, 7);
                    }
                }
                moby_set_state(moby, 6, -1);
                break;
            }
        }
        if (*(u8 *)(moby + 0x60) & 2) {
            if (*(u8 *)(moby + 0x43) != 2) {
                moby_anim_blend(moby, 2, 0, 9);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 9:
        *(f32 *)(moby + 0x48) = 0.8f;
        if (anim_frame_reached(moby, 28.0f) || (*(u8 *)(moby + 0x60) & 2)) {
            if (*(u8 *)(moby + 0x43) != 5) {
                moby_anim_blend(moby, 5, 0, 7);
            }
            moby_set_state(moby, 6, -1);
        }
        break;
    case 8:
        enemy_knockback_update(moby, pvars + 0x190);
        if (anim_frame_reached(moby, 13.0f)) {
            if (*(s32 *)(pvars + 0x254) != 0) {
                if (*(u8 *)(moby + 0x43) != 9) {
                    moby_anim_blend(moby, 9, 0, 7);
                }
            } else {
                if (*(u8 *)(moby + 0x43) != 5) {
                    moby_anim_blend(moby, 5, 0, 7);
                }
            }
            *(s32 *)(pvars + 0x250) = 0xC;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 0x42:
        if (moby_state_entered(moby)) {
            moby_remove(moby);
            return;
        }
        break;
    }
    {
        u8 *h = hero;
        if (*(s32 *)(h + 0x25C4) == 0x9E && *(s32 *)(h + 0x1B8) < 0x1F
            && vec_distance_xy(moby + 0x10, h + 0x80) < 10.0f) {
            u8 st = *(u8 *)(moby + 0x20);
            if (st != 0x42 && st != 1 && st != 10 && !rand_below(9)) {
                moby_set_state(moby, 10, -1);
            }
        }
    }
}
/* localdecomp:end func_L34_0034F718 */

/* localdecomp:start func_L34_003502C8 */
extern u8 hero[];
extern void tyhrranoid_saucer_alert_group(void *);
extern s32 timer_tick(void *);
extern f32 fabsf(f32);

/* Returns 1 once the enemy should wake: it has been triggered, or the hero is level with it and
   within the range at pvars+0x264 along x. It then alerts its group and waits out the delay at
   pvars+0x274. */
s32 vidcomic_gunner_should_wake(u8 *moby) {
    u8 *pvars;
    u8 *ratchet;

    pvars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(pvars + 0x270) != 0
        || ((ratchet = hero),
            fabsf(*(f32 *)(ratchet + 0x338) - *(f32 *)(moby + 0x18)) < 1.0f
            && fabsf(*(f32 *)(ratchet + 0x80) - *(f32 *)(moby + 0x10)) < *(f32 *)(pvars + 0x264))) {
        tyhrranoid_saucer_alert_group(moby);
        return timer_tick(pvars + 0x274) != 0;
    }
    return 0;
}
/* localdecomp:end func_L34_003502C8 */
