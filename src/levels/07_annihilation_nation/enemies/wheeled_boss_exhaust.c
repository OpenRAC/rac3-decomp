#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/enemies/wheeled_boss_exhaust.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by earlier blocks of L07_003AF600.c, which this file was cut from */
extern u8 zero_vector[] __attribute__((section(".sdata")));
typedef struct {
    u8 pad[0x144];
    void *w144;
    s32 w148;
} CameraClaimSlot;
extern void enemy_find_target(void *, f32, f32, f32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void angle_approach(char *a0, char *a1, int a2, float f12, float f13,
                              float f14, float f15);
extern void moby_point_position(void *, s32, void *);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_set_triggered(void *, s32);
extern s32 sound_stream_queue_add(u8, s32, u8, s16);
extern s32 timer_tick_short(void *);
extern f32 dist2_xy(void *, void *);
extern void wheeled_boss_flame_jets(void *, s16, f32);
extern f32 moby_hit_damage(void *, s32);
extern void item_damage_tally_add(void *, s32, f32);
extern void moby_hit_flash_start_front(void *, void *);
extern void moby_colour_pulse_update(void *, void *);
extern void moby_set_colour_packed(void *, s32);
extern void moby_set_colour(void *, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32);
extern void sound_stream_queue_clear(void);
extern void enemy_group_kill(void *);
extern s32 arena_controller_target_zone(s32);
extern void wheeled_boss_exhaust(u8 *);

/* localdecomp:start func_L07_003B4DF8 */
typedef struct { u8 pad[0x1F0]; u8 *p; } ParticleTextureLists;
extern ParticleTextureLists particle_texture_lists_l07;
/* Emits exhaust flames from joints 14 and 15, two particles each, blown backwards along the
   moby's axis. */
void wheeled_boss_exhaust(u8 *moby) {
    extern void moby_point_position(void *, s32, void *);
    extern f32 rand_range(f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_jitter(void *, f32);
    extern s32 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern u8 *particle_spawn_flame(void *, void *, s32, u32, s32, s32, s32, s32, f32, f32, f32);
    f32 position[4];
    f32 velocity[4];
    s32 joint_or_life, j, next;
    s32 spin_speed = 3;
    ParticleTextureLists *effect_table = &particle_texture_lists_l07;
    f32 start_size, end_size, growth;
    u8 *particle;
    joint_or_life = 0;
    do {
        moby_point_position(moby, joint_or_life + 14, position);
        next = joint_or_life + 1;
        for (j = 1; j >= 0; j--) {
            vec_scale(velocity, moby + 0xC0, -rand_range(0.20000001788139343f, 0.30000001192092896f));
            vec_jitter(velocity, 0.08000000566244125f);
            joint_or_life = rand_int(40, 60);
            start_size = rand_range(63000.00390625f, 147000.0f);
            end_size = rand_range(315000.0f, 525000.0f);
            growth = rand_range(-0.004000000189989805f, -0.00800000037997961f);
            particle = particle_spawn_flame(position, velocity, joint_or_life, 0x202020, rand_below(2) ? spin_speed : -3, 96, 0, 0, start_size, end_size, growth);
            if (particle) {
                u8 color = effect_table->p[1];
                particle[3] = 0x44;
                particle[2] = color;
            }
        }
        joint_or_life = next;
    } while (joint_or_life < 2);
}
/* localdecomp:end func_L07_003B4DF8 */

/* localdecomp:start func_L07_003B4FD0 */
extern s32 walker_step_in_place(void *);
extern s32 walker_step_facing_point(void *, void *);
extern void jumping_boss_init(u8 *);
extern void jumping_boss_update_common(u8 *);
extern void jumping_boss_set_state(u8 *, s32);
extern s32 fast_subtract_rotations_cf(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 moby_anim_frame_number(void *);
extern f32 fast_fmod(f32, f32);
extern s32 rand_below(s32);
extern void moby_debris_throw(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void jumping_boss_start_attack(u8 *, s32);
extern void jumping_boss_aim_joints(u8 *);
extern f32 jumping_boss_lead_yaw(u8 *, u8 *);
extern void jumping_boss_fire_beam(u8 *, u8);
extern s32 jumping_boss_should_switch(u8 *, u8);
extern void jumping_boss_throw(u8 *, u8);
extern void jumping_boss_strike(u8 *);
extern void jumping_boss_leap_around(u8 *);
extern void jumping_boss_leap_to_point(u8 *);
extern void jumping_boss_thrusters(void *);
extern void jumping_boss_face(u8 *);
extern void arena_boss_flame_burst(u8 *);
extern void jumping_boss_leap_back(u8 *);
extern u8 *annihilation_moby_base;
extern u8 jumping_boss_throw_masks[8];
__asm__(".extern D_L07_001DE478, 8");
extern u8 annihilation_camera[];

typedef struct { f32 rate; s32 pad4; s32 count; s32 phase; u8 pad10[0x10]; } CameraShake;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B4FD0;

/* Main update of a jumping boss. It drives in, then alternates between beam volleys from its
   joints, thrown projectiles, a close-range strike and leaps to new spots, changes tactics when
   hurt, and at state 25 blows up. */
void jumping_boss_update(u8 *moby) {
    u8 *pvars;
    u8 *home;
    u8 *flags;
    f32 turn_limit;
    f32 target_yaw;
    f32 turn_step;
    f32 frame;
    s32 command;
    u8 throw_window;
    s32 attack_set;
    V4_003B4FD0 destination;

    if (moby[0x20] == 0) {
        jumping_boss_init(moby);
    }
    jumping_boss_update_common(moby);
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 1:
        break;
    case 2:
        walker_step_in_place(moby);
        if (timer_tick_short(pvars + 0x19E)) {
            jumping_boss_set_state(moby, 3);
        }
        break;
    case 3:
        jumping_boss_set_state(moby, 4);
        break;
    case 4:
        if (moby_state_entered(moby)) {
            *(u16 *)(moby + 0x34) |= 0x5000;
        }
        walker_step_facing_point(moby, *(u8 **)(pvars + 0x190) + 0x10);
        if (dist2_xy(*(u8 **)(pvars + 0x190) + 0x10, moby + 0x10) < 484.0f) {
            pvars[0x1AE] = 1;
            jumping_boss_set_state(moby, 5);
        }
        break;
    case 5:
        walker_step_in_place(moby);
        jumping_boss_start_attack(moby, 0);
        break;
    case 6:
        if (moby_state_entered(moby) && *(s16 *)(pvars + 0x328) == 0) {
            sound_stream_queue_add(2, (s32)moby, 0, 100);
            *(s16 *)(pvars + 0x328) = 500;
        }
        walker_step_in_place(moby);
        if (moby[0x60] & 2) {
            jumping_boss_set_state(moby, 7);
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            if (*(s16 *)(pvars + 0x32A) == 0) {
                sound_stream_queue_add(14, (s32)(annihilation_moby_base + (*(s32 *)(pvars + 0x300) << 8)), 0, 100);
                *(s16 *)(pvars + 0x32A) = 1000;
            }
            moby_set_triggered(moby, 0);
        }
        walker_step_in_place(moby);
        jumping_boss_aim_joints(moby);
        if (dist2_xy(moby + 0x10, pvars + 0x80) < 64.0f) {
            jumping_boss_set_state(moby, 0x11);
        } else if (moby[0x60] & 2) {
            jumping_boss_set_state(moby, 8);
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            *(s16 *)(pvars + 0x31A) = 75;
            if (pvars[0x321] == 5) {
                *(s16 *)(pvars + 0x318) = 333;
            } else {
                *(s16 *)(pvars + 0x318) = 500;
            }
            pvars[0x31C] = 5;
            pvars[0x31D] = rand_below(4);
        }
        home = pvars + 0x80;
        walker_step_in_place(moby);
        turn_limit = 0.5235988f;
        jumping_boss_aim_joints(moby);
        target_yaw = jumping_boss_lead_yaw(moby, home);
        turn_step = (angle_between(*(f32 *)(moby + 0xF8), target_yaw) / turn_limit * 0.7f + 0.3f) * 0.020943953f;
        if (moby[0x42] == 8) {
            *(f32 *)(moby + 0xF8) = angle_sub(*(f32 *)(moby + 0xF8), turn_step);
            if (angle_sub(*(f32 *)(moby + 0xF8), target_yaw) < -0.5235988f && moby[0x43] != 7) {
                moby_anim_blend(moby, 7, 0, 2);
            }
        } else if (moby[0x42] == 7) {
            *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), turn_step);
            if (turn_limit < angle_sub(*(f32 *)(moby + 0xF8), target_yaw) && moby[0x43] != 8) {
                moby_anim_blend(moby, 8, 0, 2);
            }
        }
        timer_tick_short(pvars + 0x31A);
        if (fast_subtract_rotations_cf(pvars + 0x31C)) {
            jumping_boss_fire_beam(moby, pvars[0x31D]);
            pvars[0x31C] = 5;
            pvars[0x31D] = (pvars[0x31D] + 1) % 4;
        }
        if (dist2_xy(moby + 0x10, pvars + 0x80) < 64.0f) {
            jumping_boss_set_state(moby, 0x11);
        } else if (timer_tick_short(pvars + 0x318) || jumping_boss_should_switch(moby, 1)) {
            *(s32 *)(pvars + 0xD8) &= ~0x10;
            jumping_boss_set_state(moby, 9);
        }
        break;
    case 9:
        walker_step_in_place(moby);
        if (moby[0x60] & 2) {
            jumping_boss_set_state(moby, 10);
        }
        break;
    case 10:
        walker_step_in_place(moby);
        if (moby[0x60] & 2) {
            pvars[0x320]++;
            if (pvars[0x321] == 0 || pvars[0x321] == 5) {
                jumping_boss_leap_around(moby);
            } else if (pvars[0x320] >= 2) {
                pvars[0x320] = 0;
                jumping_boss_leap_around(moby);
            } else {
                if (*(s16 *)(pvars + 0x328) == 0) {
                    sound_stream_queue_add(4, (s32)moby, 0, 100);
                    *(s16 *)(pvars + 0x328) = 500;
                }
                jumping_boss_set_state(moby, 12);
            }
        }
        break;
    case 11:
        walker_step_in_place(moby);
        if (moby[0x60] & 2) {
            jumping_boss_set_state(moby, 12);
        }
        break;
    case 12:
        if (moby_state_entered(moby)) {
            moby_set_triggered(moby, 0);
        }
        walker_step_in_place(moby);
        if (moby[0x60] & 2) {
            jumping_boss_set_state(moby, 13);
        }
        break;
    case 13:
        walker_step_in_place(moby);
        if (moby_state_entered(moby)) {
            pvars[0x31E] = 0xFF;
            *(s16 *)(pvars + 0x318) = 200;
            if (pvars[0x321] == 2) {
                *(s16 *)(pvars + 0x318) = 100;
            }
        }
        throw_window = (s32)(fast_fmod(moby_anim_frame_number(moby) + 1.0f, 10.0f) * 0.5f);
        if (pvars[0x31E] != 0xFF && pvars[0x31E] != throw_window) {
            jumping_boss_throw(moby, jumping_boss_throw_masks[throw_window]);
        }
        pvars[0x31E] = throw_window;
        if (pvars[0x321] == 3) {
            if ((annihilation_moby_base + (*(s32 *)(pvars + 0x300) << 8))[0x20] == 1) {
                pvars[0x321] = 4;
                jumping_boss_set_state(moby, 14);
            } else if (timer_tick_short(pvars + 0x318)) {
                jumping_boss_set_state(moby, 14);
            }
        } else if (timer_tick_short(pvars + 0x318) || jumping_boss_should_switch(moby, 1)) {
            jumping_boss_set_state(moby, 14);
        }
        break;
    case 14:
        walker_step_in_place(moby);
        if (moby[0x60] & 2) {
            if (pvars[0x321] == 5) {
                jumping_boss_set_state(moby, 7);
            } else if (pvars[0x321] == 3) {
                jumping_boss_set_state(moby, 0x16);
            } else if (pvars[0x321] == 4) {
                pvars[0x321] = 5;
                jumping_boss_leap_back(moby);
            } else {
                jumping_boss_set_state(moby, 15);
            }
        }
        break;
    case 15:
        walker_step_in_place(moby);
        if (moby[0x60] & 2) {
            pvars[0x320]++;
            if (pvars[0x321] == 0) {
                jumping_boss_leap_around(moby);
            } else if (pvars[0x320] >= 2) {
                pvars[0x320] = 0;
                jumping_boss_leap_around(moby);
            } else {
                jumping_boss_set_state(moby, 7);
            }
        }
        break;
    case 17:
        frame = moby_anim_frame_number(moby);
        if (moby[0x42] == 14 && 10.0f <= frame && frame <= 20.0f) {
            jumping_boss_strike(moby);
        }
        if (moby[0x60] & 2) {
            jumping_boss_leap_around(moby);
        }
        break;
    case 18:
        if (moby_state_entered(moby)) {
            *(s32 *)(pvars + 0xD8) &= ~0x415;
            *(u16 *)(moby + 0x34) &= 0xAFFF;
            if (0.0f < *(f32 *)(pvars + 0x148)) {
                *(f32 *)(pvars + 0x148) = 0.0f;
            }
        }
        walker_step_in_place(moby);
        if (moby[0x60] & 2) {
            jumping_boss_leap_to_point(moby);
        }
        break;
    /* States 19 to 21 are a leap to the point at pvars+0x2F0: take-off, flight and landing;
       pvars+0x322 is the state to go to after landing, 0xFF to pick a new attack. */
    case 19:
        if (moby_state_entered(moby)) {
            flags = pvars + 0xA0;
            *(s32 *)(flags + 0x38) |= 0x415;
        }
        if (moby[0x42] == 2 && 5.0f < moby_anim_frame_number(moby)) {
            jumping_boss_thrusters(moby);
            jumping_boss_face(moby);
            destination = *(V4_003B4FD0 *)(moby + 0x10);
            destination.z += 50.0f;
            walker_step_facing_point(moby, &destination);
        } else {
            walker_step_in_place(moby);
        }
        if (moby[0x60] & 2) {
            jumping_boss_set_state(moby, 0x14);
        }
        break;
    case 20:
        if (moby_state_entered(moby)) {
            *(f32 *)(pvars + 0x314) = vec_distance_xy(moby + 0x10, pvars + 0x2F0);
        }
        jumping_boss_thrusters(moby);
        jumping_boss_face(moby);
        destination = *(V4_003B4FD0 *)(pvars + 0x2F0);
        destination.z += vec_distance_xy(moby + 0x10, &destination) * 20.0f / *(f32 *)(pvars + 0x314) + 5.0f;
        if (walker_step_facing_point(moby, &destination) & 0x80) {
            jumping_boss_set_state(moby, 0x15);
        }
        break;
    case 21:
        if (moby[0x42] != 4 || moby_anim_frame_number(moby) <= 15.0f) {
            jumping_boss_thrusters(moby);
            jumping_boss_face(moby);
            walker_step_facing_point(moby, pvars + 0x2F0);
        } else {
            if (moby_state_entered(moby)) {
                if (pvars[0x322] != 0x16) {
                    CameraShake *fx = (CameraShake *)annihilation_camera;
                    fx[1].rate = 0.05f;
                    fx[1].count = 12;
                    fx[2].rate = 0.05f;
                    fx[2].count = 12;
                    fx[1].phase = 0;
                }
                arena_boss_flame_burst(moby);
            }
            walker_step_in_place(moby);
        }
        if (moby[0x60] & 2) {
            *(s32 *)(pvars + 0xD8) &= ~0x415;
            if (pvars[0x322] == 0xFF) {
                attack_set = pvars[0x31F];
                if (pvars[0x321] == 5) {
                    attack_set = 1;
                } else if (pvars[0x321] == 1 || jumping_boss_should_switch(moby, 0)) {
                    if (attack_set) {
                        attack_set = 0;
                    } else {
                        attack_set = 1;
                    }
                }
                jumping_boss_start_attack(moby, attack_set);
            } else {
                jumping_boss_set_state(moby, pvars[0x322]);
            }
            if (pvars[0x321] == 5) {
                sound_stream_queue_add(5, (s32)moby, 0, 100);
            }
        }
        break;
    /* pvars+0x321 is the stage of the fight; the byte at +0xBC is a command another moby sets on
       the boss. */
    case 22:
        walker_step_in_place(moby);
        if (moby_state_entered(moby)) {
            *(s16 *)(pvars + 0x318) = rand_below(100) + 200;
        }
        timer_tick_short(pvars + 0x318);
        if (pvars[0x321] == 3) {
            if ((annihilation_moby_base + (*(s32 *)(pvars + 0x300) << 8))[0x20] == 1) {
                pvars[0x321] = 5;
                sound_stream_queue_add(7, (s32)moby, 0, 100);
                jumping_boss_leap_back(moby);
            } else if (*(s16 *)(pvars + 0x318) == 0) {
                jumping_boss_set_state(moby, 12);
            }
        } else {
            command = moby[0xBC];
            if (command == 4) {
                pvars[0x321] = 3;
                jumping_boss_set_state(moby, 12);
                moby[0xBC] = 0;
            } else if (command == 3) {
                jumping_boss_leap_back(moby);
                moby[0xBC] = 0;
            } else if (*(s16 *)(pvars + 0x318) == 0) {
                if (command == 2) {
                    jumping_boss_set_state(moby, 0x17);
                    moby[0xBC] = 0;
                } else if (command == 1) {
                    jumping_boss_set_state(moby, 0x18);
                    moby[0xBC] = 0;
                }
            }
        }
        break;
    case 23:
    case 24:
        walker_step_in_place(moby);
        if (moby[0x60] & 2) {
            jumping_boss_set_state(moby, 0x16);
        }
        break;
    case 25:
        if (moby[0x60] & 2) {
            sound_stream_queue_clear();
            if (rand_below(2)) {
                sound_stream_queue_add(0x4F, (s32)moby, 0, 100);
            } else {
                sound_stream_queue_add(0x50, (s32)moby, 0, 100);
            }
            moby_debris_throw(moby, 0x1FFF, zero_vector, 2, 3, 0xFF, 0xB4, 0,
                3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f);
            enemy_group_kill(moby);
        }
        break;
    }
}
/* localdecomp:end func_L07_003B4FD0 */

/* localdecomp:start func_L07_003B5CC8 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 moby_get_colour_packed(void *);
extern void jumping_boss_start(u8 *);
extern void jumping_boss_reset(u8 *);

/* One-time setup of the jumping boss: fills its movement and turning parameters, saves the base
   health values, registers the spawn and reset callbacks and resets it. */
void jumping_boss_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u16 base_health;

    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    *(f32 *)(pvars + 0x40) = 1.0f;
    pvars[0x3E] = 3;
    *(u16 *)(pvars + 0x32C) = *(u16 *)(pvars + 0x34);
    pvars[0x3F] = 0;
    pvars[0x64] = 0;
    base_health = *(u16 *)(moby + 0xB6);
    pvars[0x39] = 0;
    *(f32 *)(pvars + 0xA0) = 3.0f;
    *(f32 *)(pvars + 0xA4) = 1.2f;
    *(f32 *)(pvars + 0xA8) = 1.2f;
    *(f32 *)(pvars + 0xAC) = 1.2f;
    *(f32 *)(pvars + 0xB0) = 3.1415927f;
    *(f32 *)(pvars + 0xD0) = 0.7853982f;
    *(f32 *)(pvars + 0xCC) = 0.00392f;
    *(f32 *)(pvars + 0xD4) = 0.2f;
    *(u16 *)(pvars + 0x32E) = base_health;
    walker_set_params(moby, 0.072000005f, 0.40000004f, 0.0012566372f, 0.06283186f);
    *(void **)(pvars + 0x194) = jumping_boss_start;
    *(void **)(pvars + 0x198) = jumping_boss_reset;
    *(u8 *)(pvars + 0x1AD) = 0xFF;
    *(s16 *)(pvars + 0x19C) = -1;
    *(s32 *)(pvars + 0x33C) = moby_get_colour_packed(moby);
    jumping_boss_reset(moby);
}
/* localdecomp:end func_L07_003B5CC8 */

/* localdecomp:start func_L07_003B5E08 */
typedef struct { u8 bytes[16]; } JumpingBossDamageBlock;
typedef struct { u8 pad0[0x20]; u8 state; u8 pad21[0x89]; s16 oclass; } JumpingBossChildMoby;
typedef struct {
    u8 pad0[0x30]; f32 health; s16 max_health; u8 pad36[0x11]; u8 color;
    u8 pad48[0x16]; u8 flag5E, pad5F, flag60; u8 pad61[0xF]; JumpingBossDamageBlock damage;
    u8 pad80[0x110]; s32 anim; u8 pad194[0x11C]; u8 bone[0x50]; s32 child_index;
    u8 pad304[4]; JumpingBossChildMoby *child; u8 pad30C[0x15]; u8 phase; u8 pad322[2]; u8 tracking;
    u8 pad325; u8 effect; u8 pad327; s16 timer; u8 pad32A[6]; s16 cooldown;
    u8 pad332[10]; s32 saved;
} JumpingBossVars;
extern u8 *annihilation_moby_base;
extern u8 annihilation_camera[];
extern u8 zero_vector[] __attribute__((section(".sdata")));
/* Handles damage and per-frame upkeep for the jumping boss: health and the two stage changes at
   66 and 33 percent, death, the camera+0x144 slot, the health gauge, target search and nearby
   ground probe. */
void jumping_boss_update_common(u8 *moby)
{
    extern s32 damage_queue_get(void *, s32, s32);
    extern f32 moby_hit_damage(void *, s32);
    extern s32 class_sound_play(s32, s32, void *, s32);
    extern void item_damage_tally_add(void *, s32, f32);
    extern void moby_hit_flash_start_front(void *, void *);
    extern void moby_colour_pulse_update(void *, void *);
    extern void moby_set_colour_packed(void *, s32);
    extern s32 timer_tick_short(void *);
    extern s32 sound_stream_queue_add(u8, s32, u8, s16);
    extern void jumping_boss_set_state(u8 *, s32);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, f32, f32, f32, f32,
                                s32, s32, s32, s32, s32, s32, s32);
    extern void enemy_group_kill(void *);
    extern void hud_l01_gauge_show(s32, s32, s32, f32);
    extern void enemy_roster_add(void *, s32);
    extern s32 arena_controller_target_zone(s32);
    extern void enemy_find_target(void *, f32, f32, f32, s32, s32, s32, s32, s32,
                                s32, s32, s32, s32);
    extern void jumping_boss_update_joint_layers(u8 *);
    extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
    extern f32 vec_distance_squared(void *, void *);
    extern void moby_ground_probe(void *);
    JumpingBossDamageBlock damage_data;
    JumpingBossVars *pvars = *(JumpingBossVars **)(moby + 0x68);
    JumpingBossDamageBlock *damage_block;
    u8 *helper;
    f32 damage_taken;
    s32 damage_record;
    CameraClaimSlot *pool;
    if (moby[0x20] == 1) return;
    damage_record = damage_queue_get(moby, -1, 0);
    damage_block = &pvars->damage;
    damage_taken = moby_hit_damage(moby, damage_record);
    moby[0xA8] = 255;
    if ((*(u16 *)(moby + 0x34) & 0x4000) && damage_taken > 0.0f) {
        if (pvars->cooldown == 0) {
            class_sound_play(0, 0, moby, 0x1A1C);
            pvars->cooldown = 50;
        }
        pvars->health -= damage_taken;
        item_damage_tally_add(moby, pvars->color, damage_taken);
        pvars->damage.bytes[7] = 255;
        moby_hit_flash_start_front(moby, damage_block);
        if ((f32)pvars->max_health * 0.1f <= damage_taken) {
            helper = annihilation_moby_base + (pvars->child_index << 8);
            if (helper[0xBC] == 0) helper[0xBC] = 2;
        }
    }
    moby_colour_pulse_update(moby, damage_block);
    if (*(s16 *)&pvars->damage == 0) moby_set_colour_packed(moby, pvars->saved);
    timer_tick_short(&pvars->cooldown);
    if (pvars->phase == 0) {
        if (pvars->health < (f32)pvars->max_health * 0.66f) {
            sound_stream_queue_add(6, (s32)moby, 0, 100);
            jumping_boss_set_state(moby, 18);
            pvars->phase = 1;
            pvars->effect = 3;
            pvars->health = (f32)pvars->max_health * 0.66f;
        }
    } else if (pvars->phase == 1) {
        if (pvars->health < (f32)pvars->max_health * 0.33f) {
            jumping_boss_set_state(moby, 18);
            pvars->phase = 2;
            pvars->effect = 3;
            pvars->health = (f32)pvars->max_health * 0.33f;
        }
    }
    if (pvars->effect) {
        JumpingBossChildMoby *linked = pvars->child;
        if (linked) {
            if (linked->oclass != 0x1C81 || linked->state == 0xFE || linked->state == 0xFD) pvars->child = 0;
        } else {
            ((u8 *)((pvars->child_index << 8) + (s32)annihilation_moby_base))[0xBC] = pvars->effect;
            pvars->effect = 0;
        }
    }
    if (pvars->health <= 0.0f) {
        damage_data = pvars->damage;
        moby_set_colour(moby, damage_data.bytes[4], damage_data.bytes[5], damage_data.bytes[6]);
        func_L01_00451FE0(moby, 0x3FFF, zero_vector,
                          8.0f, 12.0f, 8.0f, 12.0f, -1.0f, -1.0f, 1.0f, 1.0f, 255, 180, 0, 0, 35, 0, 3);
        enemy_group_kill(moby);
        return;
    }
    if (pvars->flag5E) {
        enemy_group_kill(moby);
        pvars->flag5E = 0;
        return;
    }
    if (pvars->flag60) {
        enemy_group_kill(moby);
        pvars->flag60 = 0;
        return;
    }
    if (pvars->tracking) {
        CameraClaimSlot *g = (CameraClaimSlot *)annihilation_camera;
        if (g->w144 != moby && g->w144 == 0) {
            g->w144 = moby;
            g->w148 = 0;
        }
    } else {
        CameraClaimSlot *g = (CameraClaimSlot *)annihilation_camera;
        if (g->w144 == moby) g->w144 = 0;
    }
    pool = (CameraClaimSlot *)annihilation_camera;
    hud_l01_gauge_show(2, 0, pool->w144 != moby, pvars->health / (f32)pvars->max_health);
    enemy_roster_add(moby, 3);
    damage_record = arena_controller_target_zone(pvars->anim);
    enemy_find_target(moby, 0.0f, 0.0f, 1.0f, damage_record, 0, 0, 0, 0, 1, 0, 0, 0);
    jumping_boss_update_joint_layers(moby);
    timer_tick_short(&pvars->timer);
    joint_layer_scale_by_flag(moby, 17, pvars->bone, 2.5f);
    if (vec_distance_squared(pool, moby + 0x10) < 5625.0f) {
        moby_ground_probe(moby);
        moby[0x6F] = 70;
    }
}
/* localdecomp:end func_L07_003B5E08 */

/* localdecomp:start func_L07_003B62C8 */
extern u8 annihilation_camera[];
extern void arena_enemy_deactivate(void *);
extern void jumping_boss_set_state(u8 *, s32);
/* Reset callback: clears the tint, releases the camera+0x144 slot and goes to state 1. */
void jumping_boss_reset(u8 *moby) {
    u8 *camera = annihilation_camera;
    u8 *pvars = *(u8 **)(moby + 0x68);
    pvars[0x77] = 0;
    pvars[0x78] = 0;
    pvars[0x79] = 0;
    if (*(u8 **)(camera + 0x144) == moby) *(u8 **)(camera + 0x144) = 0;
    arena_enemy_deactivate(moby);
    jumping_boss_set_state(moby, 1);
}
/* localdecomp:end func_L07_003B62C8 */

/* localdecomp:start func_L07_003B6320 */
extern u8 story_flags[];
extern u8 player_bolts[];
/* Spawn callback: scales health by challenge mode or by the player's level (probably maximum
   health), clears the fight's progress and starts in state 2. */
void jumping_boss_start(u8 *moby) {
    extern s32 challenge_mode_active(void);
    extern f32 annihilation_scale_curve(s32);
    extern f32 hero_armor_damage_factor(s32);
    extern void arena_enemy_activate(u8 *);
    u8 *save_data = story_flags;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 ratio, hit_points;
    u8 tint;
    if (!save_data[0x83]) {
        save_data[0x83] = player_bolts[8];
        save_data[0xD7] = player_bolts[0x40];
    }
    if (challenge_mode_active()) {
        *(s16 *)(pvars + 0x34) = 1000;
        *(f32 *)(pvars + 0x30) = 1000.0f;
        ratio = 1000.0f / (f32)*(s16 *)(pvars + 0x32C);
    } else {
        ratio = annihilation_scale_curve(save_data[0x83]);
        *(s16 *)(pvars + 0x34) = (f32)*(s16 *)(pvars + 0x32C) * ratio;
        *(f32 *)(pvars + 0x30) = (f32)*(s16 *)(pvars + 0x34);
    }
    hit_points = ratio * (f32)*(s16 *)(pvars + 0x32E);
    if (hit_points > 65535.0f) hit_points = 65535.0f;
    *(s16 *)(moby + 0xB6) = hit_points;
    tint = (u8)(((f32)story_flags[0x83] / hero_armor_damage_factor(story_flags[0xD7])) * 0.125f);
    {
    s32 one = 1;
    pvars[0x327] = 0;
    pvars[0x321] = 0;
    *(s16 *)(pvars + 0x328) = 0;
    pvars[0x324] = one;
    *(f32 *)(pvars + 0x310) = (f32)*(s16 *)(pvars + 0x34);
    pvars[0x44] = tint;
    pvars[0x45] = tint;
    pvars[0x46] = tint;
    arena_enemy_activate(moby);
    }
    jumping_boss_set_state(moby, 2);
}
/* localdecomp:end func_L07_003B6320 */
