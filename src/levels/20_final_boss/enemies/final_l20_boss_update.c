#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_ui_records.h"
#include "structs/sound.h"
#include "structs/globals_enemies.h"
#include "structs/enemies_types.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"
#include "structs/globals_camera.h"
#include "structs/particle.h"
#include "structs/enemy.h"

typedef union Pv_ {
    u8 b[0x400];
    s8 c[0x400];
    s16 h[0x200];
    u16 uh[0x200];
    s32 i[0x100];
    u32 u[0x100];
    f32 f[0x100];
    void *p[0x100];
    struct Moby *mp[0x100];
    vu0_q q[0x40];
} Pv;

/* localdecomp:start func_L20_003AF880 */
#include "vu0.h"
/* Stores a + b in dest for x, y and z (w comes from a), loading b before a. */
static __inline__ void vec_add_bt(void *dest, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(qa) : "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dest) : "j"(qa));
}

extern struct Hero hero;
/* KEPT: reads StreamState by index; the named fields change how its address is loaded.
   0x24 is voice_request, 0x6C channels[1], 0x94 channels[2]. */
extern GBig sound_stream_state;
__asm__(".extern D_001A4BE0, 16");
__asm__(".extern D_001CCFD0, 16");
extern struct Moby *moby_array;
extern f32 final_boss_death_seconds;
extern struct CameraTransform final_boss_game_camera;
__asm__(".extern D_L20_001E2E80, 16");
extern char popup_queue[];
extern Beam final_boss_death_blast_params;
extern char final_boss_zero_vector[] __attribute__((section(".sdata")));
extern u8 *final_boss_spark_texture_list[];

extern struct FinalBossParticleTextureLists final_boss_particle_texture_lists;
__asm__(".extern D_L20_00220258, 16");
extern struct DamageRecord *moby_damage_record(void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void rand_direction(void *, f32, f32);
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 popup_queue_push();
extern s32 popup_queue_show_next(void *);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void stream_voice_play_preloaded(void);
extern void stream_voice_request(s32, s32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void update_moby_grids(void *, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern struct Moby *explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_empty_update_10(void *);
extern void moby_empty_update_11(void *);
extern void moby_empty_update_12(void *);
extern void draw_callback2_add(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern f32 rand_range_signed(f32, f32);
extern void vec_random_direction_length(f32 *, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern f32 ballistic_launch_vz(f32 *, f32 *, f32 *, f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern s32 moby_is_triggered(void *);
extern s32 walker_turn_towards(void *, f32);
extern struct Particle *particle_spawn_ember(void *, f32, void *, s32, s32, s32, s32, f32, f32, f32, f32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void moby_sounds_stop(void *, s32);
extern s32 game_mode_in_cutscene(void);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void glow_shot_spawn(void *, void *, void *, s32, s32, s32, f32, f32, f32);
extern s32 final_boss_upkeep();
extern void final_boss_killed(s32);
extern void final_boss_tick(u8 *);
extern void final_boss_anim_blend(void *, s32, s32, s32);
extern void final_boss_explosion_spawn(void *);

extern struct SoundSlot sound_slots_base;
__asm__(".extern D_001A30B0, 16");
extern s32 frame_counter;
extern s32 final_boss_coll_hit_moby[];
extern f32 final_boss_orb_speed;
extern f32 final_boss_orb_gravity_min;
extern f32 final_boss_orb_gravity_max;
__asm__(".extern D_L20_001DE2F8, 4");
__asm__(".extern D_L20_001DE2FC, 4");
__asm__(".extern D_L20_001DE300, 4");
extern void final_boss_beam_draw(void);
extern void final_boss_glow_draw(void);
extern void homing_missile_spawn(void *, void *, void *, void *);
extern void energy_orb_spawn(void *, void *, void *, s32, f32, f32);
extern void moby_1d91_spawn(void *, f32, f32);


#define SND(h) ((struct SoundSlot *)((u8 *)&D_001A30B0 + (h) * 0x80))


/* Per-frame update of the final boss and its two part mobys (pvars +0x2E0 and +0x2E4): runs the
   phase logic by sub-state, including the defeat sequence, then the current attack by state, and
   queues its glow drawing. */
void final_l20_boss_update(struct Moby *moby) {
    struct FinalL20BossVars *pvars = moby->pvar;
    s32 vehicle_hurt;
    AmoeboidUpdateView v90, vA0;
    union {
        Beam b;
        struct { AmoeboidUpdateView b0, c0, d0, e0, f0, x100; } s;
    } u;
    AmoeboidUpdateView v110[4];
    AmoeboidUpdateView v150;
    s32 spin;
    struct Particle *particle;

    if (final_boss_upkeep() != 0) {
        moby_remove(moby);
        return;
    }
    vehicle_hurt = 0;
    if (hero.vehicle_moby != 0) {
        struct DamageRecord *p = moby_damage_record((void *)hero.vehicle_moby);
        if (p != 0) {
            f32 f = p->health;
            if (pvars->unk_394 != f) {
                if (f < pvars->unk_394) {
                    vehicle_hurt = 1;
                }
                pvars->unk_394 = f;
            }
        }
    } else {
        pvars->unk_394 = 0.0f;
    }
    if ((vehicle_hurt != 0) || ((hero.attacker != 0) && (hero.vehicle_moby == 0))) {
        if ((rand_below(10) == 0) && (moby->behavior == 2)) {
            moby_empty_update_12(moby);
        }
    }
    /* Sub-state is the phase: 4 waits to be triggered, 0 to 2 are the fight, 3 is the defeat and
       5 is what follows it. */
    switch (moby->behavior) {
    case 5:
        if (game_mode_in_cutscene() == 0) {
            game_mode_push(9, 1, 0, 0, 0);
        }
        break;
    case 4:
        if (moby_is_triggered(moby) != 0) {
            struct MobyClass *c;
            final_boss_anim_blend(moby, 2, 0, 0);
            c = *(struct Moby * *)&moby->pclass;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= c->mode_flags & 0x1000;
            moby->collision = c->collision;
            ((struct Moby *)pvars->turret)->mode_flags &= 0xFFBE;
            ((struct Moby *)pvars->turret)->mode_flags |= pvars->turret->pclass->mode_flags & 0x1000;
            ((struct Moby *)pvars->turret)->collision = pvars->turret->pclass->collision;
            ((struct Moby *)pvars->cannon)->mode_flags &= 0xFFBE;
            ((struct Moby *)pvars->cannon)->mode_flags |= pvars->cannon->pclass->mode_flags & 0x1000;
            ((struct Moby *)pvars->cannon)->collision = pvars->cannon->pclass->collision;
            moby_set_state(moby, 3, 2);
        }
        break;
    case 0:
        walker_turn_towards(moby, fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
        if (moby_substate_entered(moby) != 0) {
            pvars->react_delay = (rand_int(0, 30) * 5 + 2) / 6;
        }
        if ((pvars->target_info.valid == 1) && (timer_tick_short((u8 *)&pvars->react_delay) != 0)) {
            moby_set_state(moby, 4, 2);
        } else if ((pvars->alerted != 0) && (timer_tick_short((u8 *)&pvars->react_delay) != 0)) {
            moby_set_state(moby, 2, 1);
            pvars->alerted = 0;
            if (pvars->give_up_timer < 0xFA) {
                pvars->give_up_timer = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->target_info.valid == 1) {
            moby_set_state(moby, 4, 2);
        } else if (pvars->give_up_timer == 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2:
        if (moby_substate_entered(moby) != 0) {
            stream_voice_request((pvars->unk_364 & 0x3FFF) + 0x7D0, 0);
            pvars->unk_398 = rand_int(0xB4, 0x168);
        }
        if (sound_stream_state.i[0x6C / 4] == 0) {
            if ((sound_stream_state.i[0x24 / 4] == -1) && (sound_stream_state.i[0x94 / 4] == 0) && (pvars->unk_390 == 0) &&
                (hero.health > 0) && (timer_tick((u8 *)&pvars->unk_398) != 0)) {
                moby_empty_update_10(moby);
            }
            if ((sound_stream_state.i[0x6C / 4] == 0) && (sound_stream_state.i[0x24 / 4] == -1) && (sound_stream_state.i[0x94 / 4] == 0) &&
                (pvars->unk_390 == 0) && (hero.health < 0)) {
                moby_empty_update_11(moby);
            }
        }
        if ((sound_stream_state.h[0x76 / 2] == 0) && (sound_stream_state.h[0x9E / 2] == 3) && (sound_stream_state.h[0x98 / 2] < 7000)) {
            stream_voice_play_preloaded();
            pvars->unk_390 = 0;
        }
        if (hero.vehicle_moby != 0) {
            walker_turn_towards(moby, fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
        } else {
            struct Moby *aim_target = &moby_array[pvars->moby_index];
            walker_turn_towards(moby, fast_atan2(aim_target->position.x - moby->position.x, aim_target->position.y - moby->position.y));
        }
        if (pvars->target_info.valid != 1) {
            moby_substate_entered(moby);
        }
        break;
    case 3: {
        s32 r = enemy_knockback_update(moby, (u8 *)&pvars->reaction);
        if ((moby_substate_entered(moby) != 0) && (pvars->damage.health <= 0.0f)) {
            final_boss_anim_blend(moby, 0x11, 0, 0x11);
            moby->anim_speed = 0.65f;
            moby_point_position(moby, 0, &v90);
            moby_point_position(pvars->cannon, 1, &vA0);
            explosion_spawn(&vA0, 1, 10, 10, 10, 10, 0x14, 0, 9.0f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 1, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_play_sound(rand_int(5, 9), 0, moby);
            final_boss_game_camera.unk_40 = 0.1f;
            final_boss_game_camera.unk_48 = 0x4B;
            final_boss_game_camera.shake = 0.2f;
            final_boss_game_camera.timer = 0x9E;
            final_boss_game_camera.timer_2C = 0;
        }
        /* Health is gone: the frame counter at +0x96 drives the explosions, a fade and, at 184
           frames, the hiding of the boss and its parts. */
        if (pvars->damage.health <= 0.0f) {
            if (moby->state_time == 0x96) {
                moby->anim_speed = 0.65f;
            }
            if (*(u16 *)&*(s16 *)&moby->state_time >= 0x96) {
                final_boss_death_seconds = (f32)(moby->state_time - 0x96) / 60.0f;
            }
            if (moby->state_time == 0x7D) {
                moby_point_position(moby, 0, &v90);
                moby_point_position(pvars->cannon, 1, &vA0);
                moby_play_sound(10, 0, moby);
                explosion_spawn(&vA0, 1, 0, 0, 0, 0, 0, 0, 9.0f, 0.0f, 0.0f, 2.0f,
                                  1, 1, 1, 1, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
            if (moby->state_time >= 0xB8) {
                final_boss_killed((s32)moby);
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
                ((struct Moby *)pvars->turret)->mode_flags |= 0x41;
                ((struct Moby *)pvars->turret)->mode_flags &= 0xEFFF;
                ((struct Moby *)pvars->turret)->collision = 0;
                moby_sounds_stop(pvars->turret, 1);
                ((struct Moby *)pvars->cannon)->mode_flags |= 0x41;
                ((struct Moby *)pvars->cannon)->mode_flags &= 0xEFFF;
                ((struct Moby *)pvars->cannon)->collision = 0;
                moby_sounds_stop(pvars->cannon, 1);
                moby_set_state(moby, 0x12, 5);
                popup_queue_push(popup_queue, 0x16);
                popup_queue_show_next(popup_queue);
            } else {
                s32 joint_picked;
                f32 sign;
                hero.invulnerable_frames = 3;
                u.b = final_boss_death_blast_params;
                joint_picked = 0;
                u.b.unk_20[1] = rand_range(2.0f, 5.0f);
                u.b.unk_20[13] = 1.4f;
                u.b.unk_20[0] = 1.0f;
                if (rand_below(25) == 0) {
                    moby_joint_matrix(pvars->cannon, 1, v110);
                    joint_picked = 1;
                }
                if (rand_below(25) == 0) {
                    moby_joint_matrix(pvars->cannon, 2, v110);
                    joint_picked = 1;
                }
                if (rand_below(25) == 0) {
                    moby_joint_matrix(pvars->turret, 2, v110);
                    joint_picked = 1;
                }
                if (rand_below(25) == 0) {
                    moby_joint_matrix(pvars->turret, 3, v110);
                    joint_picked = 1;
                }
                if (rand_below(25) == 0) {
                    moby_joint_matrix(moby, 1, v110);
                    joint_picked = 1;
                }
                if (rand_below(25) == 0) {
                    moby_joint_matrix(moby, 2, v110);
                    joint_picked = 1;
                }
                if (joint_picked != 0) {
                    u.b.pos = v110[3];
                    moby_point_position(moby, 0, &v90);
                    sign = -1.0f;
                    if (rand_below(2) == 0) {
                        sign = 1.0f;
                    }
                    vec_set_length(&u.b.dir, &v110[rand_below(3)], sign);
                    vec_sub_ab(&vA0, &u.b.pos, &v90);
                    vec_set_length(&vA0, &vA0, 1.0f);
                    v150 = u.b.dir;
                    math_lerp_vec4(&u.b.dir, &vA0, &v150, rand_range(0.1f, 0.5f));
                    final_boss_explosion_spawn(&u.b);
                    if (rand_below(3) == 0) {
                        moby_play_sound(rand_int(5, 9), 0, moby);
                    }
                }
            }
        } else if ((r & 2) && (pvars->damage.health > 0.0f)) {
            if (pvars->target_info.valid == 1) {
                moby_set_state(moby, 4, 2);
            } else {
                moby_set_state(moby, 2, 1);
                pvars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    }
    /* State is the attack: 6 throws shots during its animation, 8 and 9 lob shells, 10 and 11
       fire streams of shots, 13 charges the beam and 14 fires it. */
    switch (moby->state) {
    case 1: {
        struct Particle *particle_ptr;
        s32 i;
        f32 particle_scale = 1680000.0f;
        moby_joint_matrix(pvars->cannon, 1, &v90);
        vec_set_length(&u.s.e0, &v90, 3.0f);
        vec_add_ab(&u.s.d0, &u.s.e0, &u.s.c0);
        if (rand_below(2) != 0) {
            particle_ptr = (u8 *)&u.s.d0;
            spin = (s32)rand_range_signed(1.0f, -1.0f);
            particle_ptr = particle_spawn_ember(particle_ptr, particle_scale * 6.0f, final_boss_zero_vector, 0xC, 6, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
            if (particle_ptr != 0) {
                particle_ptr->texture = final_boss_spark_texture_list[0][1];
            }
        }
        u.s.f0.f[0] = u.s.d0.f[0] + rand_range_signed(0.0f, 0.04f);
        u.s.f0.f[1] = u.s.d0.f[1] + rand_range_signed(0.0f, 0.04f);
        u.s.f0.f[2] = u.s.d0.f[2] + rand_range_signed(0.0f, 0.04f);
        if (rand_below(2) != 0) {
            particle_ptr = (u8 *)&u.s.f0;
            spin = (s32)rand_range_signed(1.0f, -1.0f);
            particle_ptr = particle_spawn_ember(particle_ptr, particle_scale * 2.4f, final_boss_zero_vector, 0xC, 0x7F, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
            if (particle_ptr != 0) {
                particle_ptr->blend = rand_below(2) ? 0x48 : 0x44;
                particle_ptr->texture = final_boss_spark_texture_list[0][0];
            }
        }
        for (i = 0; i < 20; i++) {
            rand_direction(&u.s.x100, 5.0f, 8.0f);
            vec_add_ab(&v110[0], &u.s.x100, &u.s.d0);
            vec_sub_ab(&u.s.x100, &u.s.d0, &v110[0]);
            vec_set_length(&u.s.x100, &u.s.x100, 0.240000010f);
            particle = particle_spawn_sprite(&v110[0], &u.s.x100, 0x19, 0, (s32)rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F,
                                  rand_range(0.8f, 1.25f) * 210000.0f, 2100.0f, 0.00584f, 6);
            if (particle != 0) {
                particle->blend = 0x44;
                particle->texture = final_boss_particle_texture_lists.unk_D4[0];
            }
            particle = particle_spawn_sprite(&v110[0], &u.s.x100, 0x19, 0, (s32)rand_range_signed(2.0f, 5.0f), 0x30, 0x30,
                                  rand_range(0.8f, 1.25f) * 210000.0f * 3.0f, 4200.0f, 0.00584f, 0);
            if (particle != 0) {
                particle->blend = 0x44;
                particle->texture = final_boss_particle_texture_lists.unk_D4[0];
            }
        }
        break;
    }
    case 3:
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 6, -1);
            final_boss_anim_blend(moby, 0xC, 0, 7);
        }
        break;
    case 6: {
        f32 anim_frame = moby_anim_frame_number(moby);
        if ((13.0f < anim_frame) && (anim_frame < 28.0f)) {
            f32 a;
            struct Moby *aim_target;
            moby_play_sound(2, 0, moby);
            moby_point_position(pvars->cannon, 1, &v90);
            a = moby->rotation.z;
            a = angle_add(a, rand_range_signed(15.0f, 65.0f) * 0.0174532924f);
            vA0.f[0] = fast_cos(a);
            vA0.f[1] = fast_sin(a);
            vA0.i[2] = 0;
            vA0.f[2] = rand_range_signed(vA0.f[2], 45.0f) * 0.0174532924f;
            vec_set_length(&vA0, &vA0, 1.00000012f);
            if (hero.vehicle_moby != 0) {
                aim_target = *(struct Moby **)&hero.body_moby;
            } else if (rand_below(2) != 0) {
                aim_target = *(struct Moby **)&hero.body_moby;
            } else {
                aim_target = &moby_array[pvars->moby_index];
            }
            homing_missile_spawn(pvars->cannon, &v90, &vA0, aim_target);
        }
        if (moby->anim_flags & 2) {
            final_boss_anim_blend(moby, 7, 0, 0xF);
            moby_set_state(moby, 7, -1);
        }
        break;
    }
    case 7:
        if (moby->anim_flags & 2) {
            final_boss_anim_blend(moby, 8, 0, 2);
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        if (moby->anim_flags & 2) {
            final_boss_anim_blend(moby, 9, 0, 4);
            moby_set_state(moby, 9, -1);
        }
        if ((anim_frame_reached(moby, 0.5f) != 0) || (anim_frame_reached(moby, 15.0f) != 0)) {
            f32 speed, r;
            moby_play_sound(0, 0, moby);
            vec_random_direction_length(v90.f, 0.0f, 1.0f);
            moby_point_position(pvars->turret, 0, &vA0);
            vec_scale(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            u.s.c0.q = *(vu0_q *)&hero.body_center;
            if (hero.vehicle_moby == 0) {
                u.s.c0.q = *(vu0_q *)&((struct Moby *)((u8 *)moby_array + (pvars->moby_index << 8)))->position;
            }
            vec_add_ba(&u.s.b0, &u.s.b0, &u.s.c0);
            speed = final_boss_orb_speed * 0.0200000014f;
            r = rand_range(final_boss_orb_gravity_min, final_boss_orb_gravity_max) * 0.000400000019f;
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            u.s.d0.f[2] = 0.0f;
            vec_set_length(&u.s.d0, &u.s.d0, speed);
            u.s.d0.f[2] = ballistic_launch_vz(vA0.f, u.s.b0.f, 0, final_boss_orb_speed * 0.0200000014f, -r);
            explosion_spawn(&vA0, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            energy_orb_spawn(pvars->turret, &vA0, &u.s.d0, 0, r, 150.0f);
        }
        break;
    case 11:
        if (moby->anim_flags & 2) {
            final_boss_anim_blend(moby, 0xC, 0, 8);
            moby_set_state(moby, 6, -1);
        }
        if ((frame_counter & 5) == (((s32)moby >> 8) & 5)) {
            struct Moby *h;
            moby_play_sound(0, 0, moby);
            vec_random_direction_length(v90.f, 0.0f, 1.0f);
            moby_point_position(pvars->turret, 1, &vA0);
            u.s.c0.q = *(vu0_q *)&hero.body_center;
            if (hero.vehicle_moby == 0) {
                u.s.c0.q = *(vu0_q *)&((struct Moby *)((u8 *)moby_array + (pvars->moby_index << 8)))->position;
            }
            vec_scale(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            u.s.b0 = u.s.c0;
            h = *(struct Moby **)&hero.vehicle_moby;
            if ((h != 0) && (h->oclass == 0x107E)) {
                vec_set_length(&u.s.d0, (u8 *)h->pvar + 0x290, rand_range(4.0f, 10.0f));
                vec_add_ab(&u.s.b0, &u.s.d0, &u.s.b0);
            }
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            vec_set_length(&u.s.d0, &u.s.d0, 1.60000014f);
            explosion_spawn(&vA0, 0, 0, 0, 0, 5, 0, 0, 2.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            glow_shot_spawn(moby, &vA0, &u.s.d0, 1, 0xC8, 0, 45.0f, 3.0f, 0.0f);
        }
        break;
    case 10:
        if (moby->anim_flags & 2) {
            final_boss_anim_blend(moby, 9, 0, 4);
            moby_set_state(moby, 0xB, -1);
        }
        if ((frame_counter & 5) == (((s32)moby >> 8) & 5)) {
            struct Moby *h;
            moby_play_sound(0, 0, moby);
            vec_random_direction_length(v90.f, 0.0f, 1.0f);
            moby_point_position(pvars->turret, 0, &vA0);
            vec_scale(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            u.s.c0.q = *(vu0_q *)&hero.body_center;
            h = *(struct Moby **)&hero.vehicle_moby;
            if (h == 0) {
                u.s.c0.q = *(vu0_q *)&((struct Moby *)((u8 *)moby_array + (pvars->moby_index << 8)))->position;
            }
            u.s.b0 = u.s.c0;
            if ((h != 0) && (h->oclass == 0x107E)) {
                vec_set_length(&u.s.d0, (u8 *)h->pvar + 0x290, rand_range(14.0f, 24.0f));
                vec_add_ab(&u.s.b0, &u.s.d0, &u.s.b0);
            }
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            vec_set_length(&u.s.d0, &u.s.d0, 1.60000014f);
            explosion_spawn(&vA0, 0, 0, 0, 0, 5, 0, 0, 2.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            glow_shot_spawn(pvars->turret, &vA0, &u.s.d0, 1, 0x96, 0, 45.0f, 3.0f, 0.0f);
        }
        break;
    case 9:
        if (moby->anim_flags & 2) {
            final_boss_anim_blend(moby, 0xA, 0, 7);
            moby_set_state(moby, 0xC, -1);
        }
        if ((anim_frame_reached(moby, 4.0f) != 0) || (anim_frame_reached(moby, 18.0f) != 0)) {
            f32 speed, r;
            moby_play_sound(0, 0, moby);
            vec_random_direction_length(v90.f, 0.0f, 1.0f);
            moby_point_position(pvars->turret, 1, &vA0);
            u.s.c0.q = *(vu0_q *)&hero.body_center;
            if (hero.vehicle_moby == 0) {
                u.s.c0.q = *(vu0_q *)&((struct Moby *)((u8 *)moby_array + (pvars->moby_index << 8)))->position;
            }
            vec_scale(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            vec_add_ba(&u.s.b0, &u.s.b0, &u.s.c0);
            speed = final_boss_orb_speed * 0.0200000014f;
            r = rand_range(final_boss_orb_gravity_min, final_boss_orb_gravity_max) * 0.000400000019f;
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            u.s.d0.f[2] = 0.0f;
            vec_set_length(&u.s.d0, &u.s.d0, speed);
            u.s.d0.f[2] = ballistic_launch_vz(vA0.f, u.s.b0.f, 0, final_boss_orb_speed * 0.0200000014f, -r);
            explosion_spawn(&vA0, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            energy_orb_spawn(pvars->turret, &vA0, &u.s.d0, 0, r, 150.0f);
        }
        break;
    case 12:
        if (moby->anim_flags & 2) {
            if (moby->prev_seq == 10) {
                final_boss_anim_blend(moby, 0xB, 0, 7);
            }
            if ((moby->anim_flags & 2) && (moby->prev_seq == 11)) {
                final_boss_anim_blend(moby, 8, 0, 0xC);
                moby_set_state(moby, 0xA, -1);
            }
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)&pvars->unk_2F4 = 0;
            *(s32 *)&pvars->unk_2FC = 0;
            *(s32 *)&pvars->unk_2F8 = 0;
        }
        pvars->unk_2F4 += 0.0299999993f;
        if (moby->anim_flags & 2) {
            final_boss_anim_blend(moby, 0xD, 0, 0x11);
            moby_set_state(moby, 0xE, -1);
            moby_point_position(pvars->cannon, 2, &v90);
            *(vu0_q *)&pvars->unk_310 = v90.q;
            vA0.q = *(vu0_q *)&hero.body_center;
            if (hero.vehicle_moby == 0) {
                vA0.q = *(vu0_q *)&((struct Moby *)((u8 *)moby_array + (pvars->moby_index << 8)))->position;
            }
            *(vu0_q *)&pvars->unk_300 = vA0.q;
        } else {
            f32 particle_scale = pvars->unk_2F4 * 262500.0f;
            struct Particle *particle_ptr;
            s32 i;
            moby_joint_matrix(pvars->cannon, 1, &u.s.b0);
            vec_set_length(&u.s.f0, &u.s.b0, 3.0f);
            vec_add_ab(&v90, &u.s.e0, &u.s.f0);
            if (rand_below(2) != 0) {
            particle_ptr = (u8 *)&v90;
                spin = (s32)rand_range_signed(1.0f, -1.0f);
                particle_ptr = particle_spawn_ember(particle_ptr, particle_scale * 6.0f, final_boss_zero_vector, 0xC, 6, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
                if (particle_ptr != 0) {
                    particle_ptr->texture = final_boss_spark_texture_list[0][1];
                }
            }
            vA0.f[0] = v90.f[0] + rand_range_signed(0.0f, 0.04f);
            vA0.f[1] = v90.f[1] + rand_range_signed(0.0f, 0.04f);
            vA0.f[2] = v90.f[2] + rand_range_signed(0.0f, 0.04f);
            if (rand_below(2) != 0) {
            particle_ptr = (u8 *)&vA0;
                spin = (s32)rand_range_signed(1.0f, -1.0f);
                particle_ptr = particle_spawn_ember(particle_ptr, particle_scale * 2.4f, final_boss_zero_vector, 0xC, 0x7F, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
                if (particle_ptr != 0) {
                    particle_ptr->blend = rand_below(2) ? 0x48 : 0x44;
                    particle_ptr->texture = final_boss_spark_texture_list[0][0];
                }
            }
            for (i = 0; i < 6; i++) {
                rand_direction(&u.s.x100, pvars->unk_2F4 * 0.100000009f, pvars->unk_2F4 * 0.140000015f);
                particle = particle_spawn_sprite(&v90, &u.s.x100, 0xC, 0, (s32)rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F,
                                      rand_range(0.8f, 1.25f) * 210000.0f * pvars->unk_2F4,
                                      pvars->unk_2F4 * 2100.0f, 0.00584f, 6);
                if (particle != 0) {
                    particle->blend = 0x44;
                    particle->texture = final_boss_particle_texture_lists.unk_D4[0];
                }
                particle = particle_spawn_sprite(&v90, &u.s.x100, 0xC, 0, (s32)rand_range_signed(2.0f, 5.0f), 0x30, 0x30,
                                      rand_range(0.8f, 1.25f) * 210000.0f * 3.0f * pvars->unk_2F4,
                                      pvars->unk_2F4 * 4200.0f, 0.00584f, 0);
                if (particle != 0) {
                    particle->blend = 0x44;
                    particle->texture = final_boss_particle_texture_lists.unk_D4[0];
                }
            }
        }
        break;
    case 14: {
        struct Particle *particle_ptr;
        s32 i, h, h2, h3;
        f32 particle_scale;
        draw_callback2_add(final_boss_beam_draw, moby);
        pvars->unk_2FC += 0.0600000024f;
        if (2.5f < pvars->unk_2FC) {
            pvars->unk_2FC = 2.5f;
        }
        pvars->unk_2F8 += 0.0200000014f;
        if (2.5f < pvars->unk_2F8) {
            pvars->unk_2F8 = 2.5f;
        }
        moby_joint_matrix(pvars->cannon, 1, &vA0);
        vec_set_length(&u.s.e0, &vA0, 3.0f);
        vec_add_ba(&v90, &u.s.d0, &u.s.e0);
        ((struct Moby *)pvars->turret)->collision = 0;
        ((struct Moby *)pvars->cannon)->collision = 0;
        update_moby_grids(pvars->turret, 0x80807F7F);
        update_moby_grids(pvars->cannon, 0x80807F7F);
        coll_line_damage(moby, &v90, (u8 *)&pvars->unk_310, 1, 0, 1, 0, 45.0f, 1.0f);
        ((struct Moby *)pvars->turret)->collision = pvars->turret->pclass->collision;
        ((struct Moby *)pvars->cannon)->collision = pvars->cannon->pclass->collision;
        update_moby_grids(pvars->turret, 0x80807F7F);
        update_moby_grids(pvars->cannon, 0x80807F7F);
        vec_sub_ba(&u.s.f0, (u8 *)&pvars->unk_300, &v90);
        vec_set_length(&u.s.f0, &u.s.f0, pvars->unk_2F8 * 120.0f);
        vec_add_ab(&u.s.f0, &u.s.f0, &v90);
        if (coll_line(&v90, &u.s.f0, 2, moby, 0) != 0) {
            if (final_boss_coll_hit_moby[0] == 0) {
                h2 = pvars->unk_2EC;
                if ((h2 == -1) || (SND(h2)->owner != moby) || (SND(h2)->state == 0)) {
                    pvars->unk_2EC = moby_play_sound(4, 4, moby);
                }
                moby_1d91_spawn((u8 *)&pvars->unk_310, 2.0f, 3.0f);
            }
        } else {
            h = pvars->unk_2EC;
            if ((h != -1) && (SND(h)->owner == moby) && (SND(h)->state != 0)) {
                sound_stop(h);
            }
            pvars->unk_2EC = -1;
        }
        particle_scale = pvars->unk_2F4 * 262500.0f;
        if (rand_below(2) != 0) {
            spin = (s32)rand_range_signed(1.0f, -1.0f);
            particle_ptr = particle_spawn_ember(&v90, particle_scale * 6.0f, final_boss_zero_vector, 0xC, 6, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
            if (particle_ptr != 0) {
                particle_ptr->texture = final_boss_spark_texture_list[0][1];
            }
        }
        u.s.x100.f[0] = v90.f[0] + rand_range_signed(0.0f, 0.04f);
        u.s.x100.f[1] = v90.f[1] + rand_range_signed(0.0f, 0.04f);
        u.s.x100.f[2] = v90.f[2] + rand_range_signed(0.0f, 0.04f);
        if (rand_below(2) != 0) {
            particle_ptr = (u8 *)&u.s.x100;
            spin = (s32)rand_range_signed(1.0f, -1.0f);
            particle_ptr = particle_spawn_ember(particle_ptr, particle_scale * 2.4f, final_boss_zero_vector, 0xC, 0x7F, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
            if (particle_ptr != 0) {
                particle_ptr->blend = rand_below(2) ? 0x48 : 0x44;
                particle_ptr->texture = final_boss_spark_texture_list[0][0];
            }
        }
        for (i = 0; i < 6; i++) {
            rand_direction(&v110[0], pvars->unk_2F4 * 0.100000009f, pvars->unk_2F4 * 0.140000015f);
            particle = particle_spawn_sprite(&v90, &v110[0], 0xC, 0, (s32)rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F,
                                  rand_range(0.8f, 1.25f) * 210000.0f * pvars->unk_2F4,
                                  pvars->unk_2F4 * 2100.0f, 0.00584f, 6);
            if (particle != 0) {
                particle->blend = 0x44;
                particle->texture = final_boss_particle_texture_lists.unk_D4[0];
            }
            particle = particle_spawn_sprite(&v90, &v110[0], 0xC, 0, (s32)rand_range_signed(2.0f, 5.0f), 0x30, 0x30,
                                  rand_range(0.8f, 1.25f) * 210000.0f * 3.0f * pvars->unk_2F4,
                                  pvars->unk_2F4 * 4200.0f, 0.00584f, 0);
            if (particle != 0) {
                particle->blend = 0x44;
                particle->texture = final_boss_particle_texture_lists.unk_D4[0];
            }
        }
        h3 = pvars->unk_2E8;
        if ((h3 == -1) || (SND(h3)->owner != moby) || (SND(h3)->state == 0)) {
            pvars->unk_2E8 = moby_play_sound(1, 4, moby);
        }
        if (moby->state_time > 0x96) {
            h = pvars->unk_2EC;
            if ((h != -1) && (SND(h)->owner == moby) && (SND(h)->state != 0)) {
                sound_stop(h);
            }
            pvars->unk_2EC = -1;
            h = pvars->unk_2E8;
            if ((h != -1) && (SND(h)->owner == moby) && (SND(h)->state != 0)) {
                sound_stop(h);
            }
            *(s32 *)&pvars->unk_2F8 = 0;
            *(s32 *)&pvars->unk_2F4 = 0;
            *(s32 *)&pvars->unk_2FC = 0;
            pvars->unk_2E8 = -1;
            final_boss_anim_blend(moby, 0xC, 0, 8);
            moby_set_state(moby, 6, -1);
        }
        break;
    }
    }
    final_boss_tick((u8 *)moby);
    if ((u8)(moby->behavior - 4) >= 2) {
        draw_callback2_add(final_boss_glow_draw, moby);
    }
}
/* localdecomp:end func_L20_003AF880 */

/* localdecomp:start func_L20_003B1E58 */
#include "vu0.h"

extern s32 final_l20_boss_init(struct Moby *);
extern s32 damage_queue_get(void *, s32, s32);
extern void damage_queue_add(void *, s32, s32, f32, void *, void *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void moby_empty_update_8(void *);
extern void moby_group_flag_pvar_2d8(void *);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_update_bounds(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);

/* The boss's shared upkeep each frame: initializes it, passes hits on its part mobys on to the
   body, handles damage, keeps the parts attached and reports targeting and the health gauge.
   Returns 1 when the rest of the update must be skipped. */
s32 final_boss_upkeep(struct Moby *moby) {
    struct FinalL20BossVars *pvars = moby->pvar;
    s32 body_hit;
    struct LevelUpEffectD001A4EA0 *part2_hit;
    struct LevelUpEffectD001A4EA0 *part1_hit;
    u8 *part;

    if (moby->state == 0 && final_l20_boss_init(moby) != 0) return 1;
    if (pvars->damage.life_state == 2) {
        final_boss_killed((s32)moby);
        return 1;
    }
    body_hit = damage_queue_get(moby, 0x10000, 1);
    part2_hit = (struct LevelUpEffectD001A4EA0 *)damage_queue_get(pvars->turret, 0x10000, 0);
    part1_hit = (struct LevelUpEffectD001A4EA0 *)damage_queue_get(&pvars->cannon->bsphere, 0x10000, 0);
    if (body_hit == 0) {
        if (part2_hit != 0) {
            damage_queue_add(moby, part2_hit->attacker, 0x10000, part2_hit->position, part2_hit, &part2_hit->unk_04[12]);
        } else if (part1_hit != 0) {
            damage_queue_add(moby, part1_hit->attacker, 0x10000, part1_hit->position, part1_hit, &part1_hit->unk_04[12]);
        }
        ((u8 *)(void *)pvars->turret)[0xA8] = 0xFF;
        pvars->cannon->hit = 0xFF;
    }
    if (enemy_take_hit(moby, &pvars->reaction, 0, 0, 0) != 0) {
        if (sound_stream_state.i[0x6C / 4] == 0 && sound_stream_state.i[0x24 / 4] == -1
            && sound_stream_state.i[0x94 / 4] == 0 && pvars->unk_390 == 0
            && rand_below(10) == 0) {
            moby_empty_update_8(moby);
        }
        moby_group_flag_pvar_2d8(moby);
    }
    if ((u8 *)&pvars->cannon->bsphere != 0) moby_attach_to_joint(moby, &pvars->cannon->bsphere, 0, 0);
    if ((u8 *)(void *)pvars->turret != 0 && (u8 *)&pvars->cannon->bsphere != 0) {
        if (moby->prev_seq != 1 && moby->cur_seq != 1) {
            moby_attach_to_joint(&pvars->cannon->bsphere, pvars->turret, 0, 0);
            *(unsigned long *)&((struct Moby *)pvars->turret)->light = (u64)moby->light;
            pvars->cannon->light = (u64)moby->light;
        } else {
            *(vu0_q *)&((struct Moby *)pvars->turret)->position = *(vu0_q *)&moby->position;
            ((struct Moby *)pvars->turret)->position.z += 40.0f;
            *(vu0_q *)&((struct Moby *)pvars->turret)->rotation = *(vu0_q *)&moby->rotation;
            part = pvars->turret;
            mat3_from_euler_vu0(part + 0xC0, part + 0xF0);
            moby_update_bounds(pvars->turret);
        }
    }
    enemy_infection_update(moby, &pvars->damage, 0);
    if (pvars->damage.swallowed != 0) {
        final_boss_killed((s32)moby);
        return 1;
    }
    if (pvars->damage.infected != 0) {
        enemy_roster_add(moby, 5);
        if (moby->behavior == 0) enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
        else enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
    } else {
        enemy_roster_add(moby, 3);
        if (moby->behavior == 0) enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
        else enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
    }
    if ((u8)(moby->behavior - 2) < 2) {
        hud_l01_health_gauge_show(0, 0, pvars->damage.health / (f32)pvars->damage.max_health);
    }
    return 0;
}
/* localdecomp:end func_L20_003B1E58 */

/* localdecomp:start func_L20_003B2200 */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, struct Moby *);
extern void walker_set_params(struct Moby *, f32, f32, f32, f32);
extern s32 challenge_mode_active(void);

/* Sets up the boss: spawns its two part mobys (classes 0x199B and 0x199C), fills in health
   (32000), movement and reaction settings, hides all three and puts the boss in its waiting
   state. Returns 0. */
s32 final_l20_boss_init(struct Moby *moby) {
    struct FinalL20BossVars *pvars;
    struct Moby *part;

    moby->update_dist = 0xFF;
    moby->draw_dist = 0xFF;
    pvars = moby->pvar;
    part = moby_spawn(0x199B, 0x80);
    pvars->cannon = part;
    if (part != 0) moby_follow_parent(part, moby);
    part = moby_spawn(0x199C, 0x80);
    pvars->turret = part;
    if (part != 0) moby_follow_parent(part, moby);
    moby->draw_dist = 500;
    ((struct Moby *)pvars->turret)->draw_dist = 500;
    pvars->cannon->draw_dist = 500;
    pvars->reaction.finish_frame = 0xFF;
    pvars->reaction.no_flinch = 1;
    pvars->reaction.light_hit_key = 0;
    pvars->reaction.heavy_hit_key = 0;
    pvars->reaction.death_key = 0;
    pvars->reaction.state = 0x10;
    pvars->reaction.behavior = 3;
    pvars->reaction.repel = 0.15f;
    pvars->walker.radius = 0.7f;
    pvars->walker.step_up = pvars->walker.clearance = pvars->reaction.probe_offset = pvars->reaction.probe_range = 0.5f;
    pvars->walker.step_down = 1.0f;
    pvars->walker.max_slope = 0.7853982f;
    pvars->walker.turn_limit = 0.34906584f;
    pvars->walker.gravity = 0.00392f;
    walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 32000;
        pvars->damage.health = 32000.0f;
    }
    if (challenge_mode_active() != 0) {
        pvars->damage.max_health = 32000;
        pvars->damage.health = 32000.0f;
    }
    if (pvars->damage.damage == 0) {
        pvars->damage.damage = 0x2D;
        pvars->damage.damage2 = 0x2D;
        pvars->damage.damage3 = 0x2D;
    }
    pvars->damage.hit_sound = 1;
    pvars->damage.aim_height = 2.0f;
    pvars->damage.life_state = 1;
    moby->collision = 0;
    moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
    moby_sounds_stop(moby, 1);
    ((struct Moby *)pvars->turret)->mode_flags |= 0x41;
    ((struct Moby *)pvars->turret)->mode_flags &= ~0x1000;
    ((struct Moby *)pvars->turret)->collision = 0;
    moby_sounds_stop(pvars->turret, 1);
    pvars->cannon->mode_flags |= 0x41;
    pvars->cannon->mode_flags &= ~0x1000;
    pvars->cannon->collision = 0;
    moby_sounds_stop(&pvars->cannon->bsphere, 1);
    moby_set_state(moby, 1, 0);
    final_boss_anim_blend(moby, 1, 0, 0);
    moby_set_state(moby, 0x11, 4);
    return 0;
}
/* localdecomp:end func_L20_003B2200 */
