#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/enemies/wheeled_boss_exhaust.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/enemies_types.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"

/* declared by earlier blocks of L07_003AF600.c, which this file was cut from */
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern void enemy_find_target(void *, f32, f32, f32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_set_triggered(void *, s32);
extern s32 sound_stream_queue_add(u8, s32, u8, s16);
extern s32 timer_tick_short(void *);
extern f32 dist2_xy(void *, void *);
extern f32 moby_hit_damage(void *, s32);
extern void item_damage_tally_add(void *, s32, f32);
extern void moby_hit_flash_start_front(void *, void *);
extern void moby_colour_pulse_update(void *, void *);
extern void moby_set_colour_packed(void *, s32);
extern void moby_set_colour(void *, s32, s32, s32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32);
extern void sound_stream_queue_clear(void);
extern void enemy_group_kill(void *);
extern s32 arena_controller_target_zone(s32);
extern void wheeled_boss_exhaust(struct Moby *);

/* localdecomp:start func_L07_003B4DF8 */
typedef struct {
    /* 0x000 */ u8 pad[0x1F0];
    /* 0x1F0 */ u8 *p;
} ParticleTextureLists;
extern ParticleTextureLists particle_texture_lists_l07;
/* Emits exhaust flames from joints 14 and 15, two particles each, blown backwards along the
   moby's axis. */
void wheeled_boss_exhaust(struct Moby *moby) {
    extern void moby_point_position(void *, s32, void *);
    extern f32 rand_range(f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_jitter(void *, f32);
    extern s32 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern struct Particle *particle_spawn_flame(void *, void *, s32, u32, s32, s32, s32, s32, f32, f32, f32);
    f32 position[4];
    f32 velocity[4];
    s32 joint_or_life, j, next;
    s32 spin_speed = 3;
    ParticleTextureLists *effect_table = &particle_texture_lists_l07;
    f32 start_size, end_size, growth;
    struct Particle *particle;
    joint_or_life = 0;
    do {
        moby_point_position(moby, joint_or_life + 14, position);
        next = joint_or_life + 1;
        for (j = 1; j >= 0; j--) {
            vec_scale(velocity, moby->matrix, -rand_range(0.20000001788139343f, 0.30000001192092896f));
            vec_jitter(velocity, 0.08000000566244125f);
            joint_or_life = rand_int(40, 60);
            start_size = rand_range(63000.00390625f, 147000.0f);
            end_size = rand_range(315000.0f, 525000.0f);
            growth = rand_range(-0.004000000189989805f, -0.00800000037997961f);
            particle = particle_spawn_flame(position, velocity, joint_or_life, 0x202020, rand_below(2) ? spin_speed : -3, 96, 0, 0, start_size, end_size, growth);
            if (particle) {
                u8 color = effect_table->p[1];
                particle->blend = 0x44;
                particle->texture = color;
            }
        }
        joint_or_life = next;
    } while (joint_or_life < 2);
}
/* localdecomp:end func_L07_003B4DF8 */

/* localdecomp:start func_L07_003B4FD0 */
extern s32 walker_step_in_place(void *);
extern s32 walker_step_facing_point(void *, void *);
extern void jumping_boss_init(struct Moby *);
extern void jumping_boss_update_common(struct Moby *);
extern void jumping_boss_set_state(struct Moby *, s32);
extern s32 timer_tick_byte(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 moby_anim_frame_number(void *);
extern f32 fast_fmod(f32, f32);
extern s32 rand_below(s32);
extern void moby_debris_throw(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void jumping_boss_start_attack(struct Moby *, s32);
extern void jumping_boss_aim_joints(struct Moby *);
extern f32 jumping_boss_lead_yaw(struct Moby *, u8 *);
extern void jumping_boss_fire_beam(struct Moby *, u8);
extern s32 jumping_boss_should_switch(struct Moby *, u8);
extern void jumping_boss_throw(struct Moby *, u8);
extern void jumping_boss_strike(struct Moby *);
extern void jumping_boss_leap_around(struct Moby *);
extern void jumping_boss_leap_to_point(struct Moby *);
extern void jumping_boss_thrusters(void *);
extern void jumping_boss_face(struct Moby *);
extern void arena_boss_flame_burst(struct Moby *);
extern void jumping_boss_leap_back(struct Moby *);
extern u8 *annihilation_moby_base;
extern u8 jumping_boss_throw_masks[8];
__asm__(".extern D_L07_001DE478, 8");
extern u8 annihilation_camera[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
} WheeledBossExhaustFlags;


/* Main update of a jumping boss. It drives in, then alternates between beam volleys from its
   joints, thrown projectiles, a close-range strike and leaps to new spots, changes tactics when
   hurt, and at state 25 blows up. */
void jumping_boss_update(struct Moby *moby) {
    struct JumpingBossVars *pvars;
    u8 *home;
    WheeledBossExhaustFlags *flags;
    f32 turn_limit;
    f32 target_yaw;
    f32 turn_step;
    f32 frame;
    s32 command;
    u8 throw_window;
    s32 attack_set;
    vu0_v4 destination;

    if (moby->state == 0) {
        jumping_boss_init(moby);
    }
    jumping_boss_update_common(moby);
    pvars = moby->pvar;
    switch (moby->state) {
    case 1:
        break;
    case 2:
        walker_step_in_place(moby);
        if (timer_tick_short(pvars->unk_19E)) {
            jumping_boss_set_state(moby, 3);
        }
        break;
    case 3:
        jumping_boss_set_state(moby, 4);
        break;
    case 4:
        if (moby_state_entered(moby)) {
            moby->mode_flags |= 0x5000;
        }
        walker_step_facing_point(moby, (u8 *)pvars->anim + 0x10);
        if (dist2_xy((u8 *)pvars->anim + 0x10, &moby->position) < 484.0f) {
            pvars->unk_1AE = 1;
            jumping_boss_set_state(moby, 5);
        }
        break;
    case 5:
        walker_step_in_place(moby);
        jumping_boss_start_attack(moby, 0);
        break;
    case 6:
        if (moby_state_entered(moby) && pvars->timer_328 == 0) {
            sound_stream_queue_add(2, (s32)moby, 0, 100);
            pvars->timer_328 = 500;
        }
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            jumping_boss_set_state(moby, 7);
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            if (pvars->unk_32A == 0) {
                sound_stream_queue_add(14, (s32)(annihilation_moby_base + (pvars->child_index << 8)), 0, 100);
                pvars->unk_32A = 1000;
            }
            moby_set_triggered(moby, 0);
        }
        walker_step_in_place(moby);
        jumping_boss_aim_joints(moby);
        if (dist2_xy(&moby->position, &pvars->target_info.position) < 64.0f) {
            jumping_boss_set_state(moby, 0x11);
        } else if (moby->anim_flags & 2) {
            jumping_boss_set_state(moby, 8);
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            pvars->timer_31A = 75;
            if (pvars->phase == 5) {
                pvars->timer_318 = 333;
            } else {
                pvars->timer_318 = 500;
            }
            pvars->unk_31C = 5;
            pvars->shot = rand_below(4);
        }
        home = &pvars->target_info.position;
        walker_step_in_place(moby);
        turn_limit = 0.5235988f;
        jumping_boss_aim_joints(moby);
        target_yaw = jumping_boss_lead_yaw(moby, home);
        turn_step = (angle_between(moby->rotation.z, target_yaw) / turn_limit * 0.7f + 0.3f) * 0.020943953f;
        if (moby->prev_seq == 8) {
            moby->rotation.z = angle_sub(moby->rotation.z, turn_step);
            if (angle_sub(moby->rotation.z, target_yaw) < -0.5235988f && moby->cur_seq != 7) {
                moby_anim_blend(moby, 7, 0, 2);
            }
        } else if (moby->prev_seq == 7) {
            moby->rotation.z = angle_add(moby->rotation.z, turn_step);
            if (turn_limit < angle_sub(moby->rotation.z, target_yaw) && moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, 2);
            }
        }
        timer_tick_short(&pvars->timer_31A);
        if (timer_tick_byte(&pvars->unk_31C)) {
            jumping_boss_fire_beam(moby, pvars->shot);
            pvars->unk_31C = 5;
            pvars->shot = (pvars->shot + 1) % 4;
        }
        if (dist2_xy(&moby->position, &pvars->target_info.position) < 64.0f) {
            jumping_boss_set_state(moby, 0x11);
        } else if (timer_tick_short(&pvars->timer_318) || jumping_boss_should_switch(moby, 1)) {
            pvars->walker.flags &= ~0x10;
            jumping_boss_set_state(moby, 9);
        }
        break;
    case 9:
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            jumping_boss_set_state(moby, 10);
        }
        break;
    case 10:
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            pvars->counter++;
            if (pvars->phase == 0 || pvars->phase == 5) {
                jumping_boss_leap_around(moby);
            } else if (pvars->counter >= 2) {
                pvars->counter = 0;
                jumping_boss_leap_around(moby);
            } else {
                if (pvars->timer_328 == 0) {
                    sound_stream_queue_add(4, (s32)moby, 0, 100);
                    pvars->timer_328 = 500;
                }
                jumping_boss_set_state(moby, 12);
            }
        }
        break;
    case 11:
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            jumping_boss_set_state(moby, 12);
        }
        break;
    case 12:
        if (moby_state_entered(moby)) {
            moby_set_triggered(moby, 0);
        }
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            jumping_boss_set_state(moby, 13);
        }
        break;
    case 13:
        walker_step_in_place(moby);
        if (moby_state_entered(moby)) {
            pvars->throw_window = 0xFF;
            pvars->timer_318 = 200;
            if (pvars->phase == 2) {
                pvars->timer_318 = 100;
            }
        }
        throw_window = (s32)(fast_fmod(moby_anim_frame_number(moby) + 1.0f, 10.0f) * 0.5f);
        if (pvars->throw_window != 0xFF && pvars->throw_window != throw_window) {
            jumping_boss_throw(moby, jumping_boss_throw_masks[throw_window]);
        }
        pvars->throw_window = throw_window;
        if (pvars->phase == 3) {
            if ((annihilation_moby_base + (pvars->child_index << 8))[0x20] == 1) {
                pvars->phase = 4;
                jumping_boss_set_state(moby, 14);
            } else if (timer_tick_short(&pvars->timer_318)) {
                jumping_boss_set_state(moby, 14);
            }
        } else if (timer_tick_short(&pvars->timer_318) || jumping_boss_should_switch(moby, 1)) {
            jumping_boss_set_state(moby, 14);
        }
        break;
    case 14:
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            if (pvars->phase == 5) {
                jumping_boss_set_state(moby, 7);
            } else if (pvars->phase == 3) {
                jumping_boss_set_state(moby, 0x16);
            } else if (pvars->phase == 4) {
                pvars->phase = 5;
                jumping_boss_leap_back(moby);
            } else {
                jumping_boss_set_state(moby, 15);
            }
        }
        break;
    case 15:
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            pvars->counter++;
            if (pvars->phase == 0) {
                jumping_boss_leap_around(moby);
            } else if (pvars->counter >= 2) {
                pvars->counter = 0;
                jumping_boss_leap_around(moby);
            } else {
                jumping_boss_set_state(moby, 7);
            }
        }
        break;
    case 17:
        frame = moby_anim_frame_number(moby);
        if (moby->prev_seq == 14 && 10.0f <= frame && frame <= 20.0f) {
            jumping_boss_strike(moby);
        }
        if (moby->anim_flags & 2) {
            jumping_boss_leap_around(moby);
        }
        break;
    case 18:
        if (moby_state_entered(moby)) {
            pvars->walker.flags &= ~0x415;
            moby->mode_flags &= 0xAFFF;
            if (0.0f < pvars->walker.velocity.z) {
                pvars->walker.velocity.z = 0.0f;
            }
        }
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            jumping_boss_leap_to_point(moby);
        }
        break;
    /* States 19 to 21 are a leap to the point at pvars+0x2F0: take-off, flight and landing;
       pvars+0x322 is the state to go to after landing, 0xFF to pick a new attack. */
    case 19:
        if (moby_state_entered(moby)) {
            flags = &pvars->walker.radius;
            flags->unk_38 |= 0x415;
        }
        if (moby->prev_seq == 2 && 5.0f < moby_anim_frame_number(moby)) {
            jumping_boss_thrusters(moby);
            jumping_boss_face(moby);
            destination = *(vu0_v4 *)&moby->position;
            destination.z += 50.0f;
            walker_step_facing_point(moby, &destination);
        } else {
            walker_step_in_place(moby);
        }
        if (moby->anim_flags & 2) {
            jumping_boss_set_state(moby, 0x14);
        }
        break;
    case 20:
        if (moby_state_entered(moby)) {
            pvars->distance = vec_distance_xy(&moby->position, &pvars->destination);
        }
        jumping_boss_thrusters(moby);
        jumping_boss_face(moby);
        destination = *(vu0_v4 *)&pvars->destination;
        destination.z += vec_distance_xy(&moby->position, &destination) * 20.0f / pvars->distance + 5.0f;
        if (walker_step_facing_point(moby, &destination) & 0x80) {
            jumping_boss_set_state(moby, 0x15);
        }
        break;
    case 21:
        if (moby->prev_seq != 4 || moby_anim_frame_number(moby) <= 15.0f) {
            jumping_boss_thrusters(moby);
            jumping_boss_face(moby);
            walker_step_facing_point(moby, &pvars->destination);
        } else {
            if (moby_state_entered(moby)) {
                if (pvars->state != 0x16) {
                    WheeledBossExhaustCameraShake *fx = (WheeledBossExhaustCameraShake *)annihilation_camera;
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
        if (moby->anim_flags & 2) {
            pvars->walker.flags &= ~0x415;
            if (pvars->state == 0xFF) {
                attack_set = pvars->attack_set;
                if (pvars->phase == 5) {
                    attack_set = 1;
                } else if (pvars->phase == 1 || jumping_boss_should_switch(moby, 0)) {
                    if (attack_set) {
                        attack_set = 0;
                    } else {
                        attack_set = 1;
                    }
                }
                jumping_boss_start_attack(moby, attack_set);
            } else {
                jumping_boss_set_state(moby, pvars->state);
            }
            if (pvars->phase == 5) {
                sound_stream_queue_add(5, (s32)moby, 0, 100);
            }
        }
        break;
    /* pvars+0x321 is the stage of the fight; the byte at +0xBC is a command another moby sets on
       the boss. */
    case 22:
        walker_step_in_place(moby);
        if (moby_state_entered(moby)) {
            pvars->timer_318 = rand_below(100) + 200;
        }
        timer_tick_short(&pvars->timer_318);
        if (pvars->phase == 3) {
            if ((annihilation_moby_base + (pvars->child_index << 8))[0x20] == 1) {
                pvars->phase = 5;
                sound_stream_queue_add(7, (s32)moby, 0, 100);
                jumping_boss_leap_back(moby);
            } else if (pvars->timer_318 == 0) {
                jumping_boss_set_state(moby, 12);
            }
        } else {
            command = moby->class_byte;
            if (command == 4) {
                pvars->phase = 3;
                jumping_boss_set_state(moby, 12);
                moby->class_byte = 0;
            } else if (command == 3) {
                jumping_boss_leap_back(moby);
                moby->class_byte = 0;
            } else if (pvars->timer_318 == 0) {
                if (command == 2) {
                    jumping_boss_set_state(moby, 0x17);
                    moby->class_byte = 0;
                } else if (command == 1) {
                    jumping_boss_set_state(moby, 0x18);
                    moby->class_byte = 0;
                }
            }
        }
        break;
    case 23:
    case 24:
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            jumping_boss_set_state(moby, 0x16);
        }
        break;
    case 25:
        if (moby->anim_flags & 2) {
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
extern void jumping_boss_start(struct Moby *);
extern void jumping_boss_reset(struct Moby *);

/* One-time setup of the jumping boss: fills its movement and turning parameters, saves the base
   health values, registers the spawn and reset callbacks and resets it. */
void jumping_boss_init(struct Moby *moby) {
    struct JumpingBossVars *pvars = moby->pvar;
    u16 base_health;

    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    pvars->damage.aim_height = 1.0f;
    pvars->damage.life_state = 3;
    pvars->max_health = pvars->damage.max_health;
    pvars->damage.suckable = 0;
    pvars->damage.riftable = 0;
    base_health = moby->xp;
    pvars->damage.hit_sound = 0;
    pvars->walker.radius = 3.0f;
    pvars->walker.clearance = 1.2f;
    pvars->walker.step_up = 1.2f;
    pvars->walker.step_down = 1.2f;
    pvars->walker.max_slope = 3.1415927f;
    pvars->walker.turn_limit = 0.7853982f;
    pvars->walker.gravity = 0.00392f;
    pvars->walker.stop_distance = 0.2f;
    pvars->base_health = base_health;
    walker_set_params(moby, 0.072000005f, 0.40000004f, 0.0012566372f, 0.06283186f);
    pvars->unk_194 = jumping_boss_start;
    pvars->unk_198 = jumping_boss_reset;
    pvars->unk_1AD = 0xFF;
    pvars->unk_19C = -1;
    pvars->saved = moby_get_colour_packed(moby);
    jumping_boss_reset(moby);
}
/* localdecomp:end func_L07_003B5CC8 */

/* localdecomp:start func_L07_003B5E08 */
typedef struct {
    /* 0x00 */ u8 bytes[16];
} JumpingBossDamageBlock;
typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 health;
    /* 0x034 */ s16 max_health;
    /* 0x036 */ u8 pad36[0x11];
    /* 0x047 */ u8 color;
    /* 0x048 */ u8 pad48[0x16];
    /* 0x05E */ u8 flag5E;
    /* 0x05F */ u8 pad5F;
    /* 0x060 */ u8 flag60;
    /* 0x061 */ u8 pad61[0xF];
    /* 0x070 */ JumpingBossDamageBlock damage;
    /* 0x080 */ u8 pad80[0x110];
    /* 0x190 */ s32 anim;
    /* 0x194 */ u8 pad194[0x11C];
    /* 0x2B0 */ u8 bone[0x50];
    /* 0x300 */ s32 child_index;
    /* 0x304 */ u8 pad304[4];
    /* 0x308 */ struct Moby *child;
    /* 0x30C */ u8 pad30C[0x15];
    /* 0x321 */ u8 phase;
    /* 0x322 */ u8 pad322[2];
    /* 0x324 */ u8 tracking;
    /* 0x325 */ u8 pad325;
    /* 0x326 */ u8 effect;
    /* 0x327 */ u8 pad327;
    /* 0x328 */ s16 timer;
    /* 0x32A */ u8 pad32A[6];
    /* 0x330 */ s16 cooldown;
    /* 0x332 */ u8 pad332[10];
    /* 0x33C */ s32 saved;
} JumpingBossVars;
/* Handles damage and per-frame upkeep for the jumping boss: health and the two stage changes at
   66 and 33 percent, death, the camera+0x144 slot, the health gauge, target search and nearby
   ground probe. */
void jumping_boss_update_common(struct Moby *moby)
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
    extern void jumping_boss_set_state(struct Moby *, s32);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, f32, f32, f32, f32,
                                s32, s32, s32, s32, s32, s32, s32);
    extern void enemy_group_kill(void *);
    extern void hud_l01_gauge_show(s32, s32, s32, f32);
    extern void enemy_roster_add(void *, s32);
    extern s32 arena_controller_target_zone(s32);
    extern void enemy_find_target(void *, f32, f32, f32, s32, s32, s32, s32, s32,
                                s32, s32, s32, s32);
    extern void jumping_boss_update_joint_layers(struct Moby *);
    extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
    extern f32 vec_distance_squared(void *, void *);
    extern void moby_ground_probe(void *);
    JumpingBossDamageBlock damage_data;
    JumpingBossVars *pvars = moby->pvar;
    JumpingBossDamageBlock *damage_block;
    u8 *helper;
    f32 damage_taken;
    s32 damage_record;
    struct AnnihilationCamera *pool;
    if (moby->state == 1) return;
    damage_record = damage_queue_get(moby, -1, 0);
    damage_block = &pvars->damage;
    damage_taken = moby_hit_damage(moby, damage_record);
    moby->hit = 255;
    if ((moby->mode_flags & 0x4000) && damage_taken > 0.0f) {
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
        struct Moby *linked = pvars->child;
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
        crate_debris_spawn(moby, 0x3FFF, zero_vector,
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
        struct AnnihilationCamera *g = (struct AnnihilationCamera *)annihilation_camera;
        if (g->moby != moby && g->moby == 0) {
            g->moby = moby;
            g->count = 0;
        }
    } else {
        struct AnnihilationCamera *g = (struct AnnihilationCamera *)annihilation_camera;
        if (g->moby == moby) g->moby = 0;
    }
    pool = (struct AnnihilationCamera *)annihilation_camera;
    hud_l01_gauge_show(2, 0, pool->moby != moby, pvars->health / (f32)pvars->max_health);
    enemy_roster_add(moby, 3);
    damage_record = arena_controller_target_zone(pvars->anim);
    enemy_find_target(moby, 0.0f, 0.0f, 1.0f, damage_record, 0, 0, 0, 0, 1, 0, 0, 0);
    jumping_boss_update_joint_layers(moby);
    timer_tick_short(&pvars->timer);
    joint_layer_scale_by_flag(moby, 17, pvars->bone, 2.5f);
    if (vec_distance_squared(pool, &moby->position) < 5625.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 70;
    }
}
/* localdecomp:end func_L07_003B5E08 */

/* localdecomp:start func_L07_003B62C8 */
extern void arena_enemy_deactivate(void *);
/* Reset callback: clears the tint, releases the camera+0x144 slot and goes to state 1. */
void jumping_boss_reset(struct Moby *moby) {
    struct AnnihilationCameraRecord *camera = annihilation_camera;
    struct JumpingBossVars *pvars = moby->pvar;
    ((u8 *)pvars)[0x77] = 0;
    *(u8 *)&pvars->damage_70.z = 0;
    ((u8 *)pvars)[0x79] = 0;
    if (camera->unk_144 == moby) camera->unk_144 = 0;
    arena_enemy_deactivate(moby);
    jumping_boss_set_state(moby, 1);
}
/* localdecomp:end func_L07_003B62C8 */

/* localdecomp:start func_L07_003B6320 */
extern u8 story_flags[];
extern u8 player_bolts[];
/* Spawn callback: scales health by challenge mode or by the player's level (probably maximum
   health), clears the fight's progress and starts in state 2. */
void jumping_boss_start(struct Moby *moby) {
    extern s32 challenge_mode_active(void);
    extern f32 annihilation_scale_curve(s32);
    extern f32 hero_armor_damage_factor(s32);
    extern void arena_enemy_activate(struct Moby *);
    struct StoryFlag *save_data = story_flags;
    struct JumpingBossVars *pvars = moby->pvar;
    f32 ratio, hit_points;
    u8 tint;
    if (!save_data->unk_83) {
        save_data->unk_83 = player_bolts[8];
        save_data->unk_D7 = player_bolts[0x40];
    }
    if (challenge_mode_active()) {
        pvars->damage.max_health = 1000;
        pvars->damage.health = 1000.0f;
        ratio = 1000.0f / (f32)(s16)pvars->max_health;
    } else {
        ratio = annihilation_scale_curve(save_data->unk_83);
        pvars->damage.max_health = (f32)(s16)pvars->max_health * ratio;
        pvars->damage.health = (f32)pvars->damage.max_health;
    }
    hit_points = ratio * (f32)(s16)pvars->base_health;
    if (hit_points > 65535.0f) hit_points = 65535.0f;
    moby->xp = hit_points;
    tint = (u8)(((f32)story_flags[0x83] / hero_armor_damage_factor(story_flags[0xD7])) * 0.125f);
    {
    s32 one = 1;
    pvars->unk_327 = 0;
    pvars->phase = 0;
    pvars->timer_328 = 0;
    pvars->tracking = one;
    pvars->health = (f32)pvars->damage.max_health;
    pvars->damage.damage = tint;
    pvars->damage.damage2 = tint;
    pvars->damage.damage3 = tint;
    arena_enemy_activate(moby);
    }
    jumping_boss_set_state(moby, 2);
}
/* localdecomp:end func_L07_003B6320 */
