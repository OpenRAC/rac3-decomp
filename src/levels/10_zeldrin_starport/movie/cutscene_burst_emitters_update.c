#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"
#include "structs/zeldrin_starport_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/movie_types.h"
#include "structs/render_types.h"
#include "structs/hero.h"
#include "structs/cutscene.h"
#include "structs/particle.h"

/* localdecomp:start func_L10_003B5B48 */
#include "vu0.h"


extern f32 D_L10_001DEC58;
__asm__(".extern D_L10_001DEC58, 16");
extern CutscenePlayback cutscene_scene;
extern Mark *D_L10_001E0154;
extern Mark *D_L10_001E0158;
extern u8 D_L10_0023A300[];
extern struct ParticleTextureLists particle_texture_lists_zeldrin;
extern CutsceneBurstEmitter cutscene_burst_emitters[4];
extern s32 cutscene_burst_box_center;
extern s32 cutscene_burst_box_extent;

/* Copies all 16 bytes of the vector s to d with one quadword load and store. */
static __inline__ void vcopy_3B5B48(vu0_v4 *d, vu0_v4 *s) { *(vu0_q *)d = *(vu0_q *)s; }
/* Cutscene effect. On frame 1 it takes the bounding box of the matching point records and sets
   up four emitters along its x extent; from frame 59 each emitter repeatedly bursts into sparks
   and debris with a sound. It also ramps the value at D_L10_001DEC58 up and back down around
   frames 329 to 343. */
void cutscene_burst_emitters_update(struct Moby *moby) {
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern f32 rand_range_signed(f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_add_dir_from_angles(void *, void *, f32, f32, f32);
    extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void vec_jitter(void *, f32);
    extern s32 class_sound_play(s32, s32, void *, s32);
    s32 cutscene_frame;
    s32 i;

    cutscene_frame = cutscene_scene.frame;
    if (cutscene_frame == 1) {
        vu0_v4 box_min;
        vu0_v4 box_max;
        vu0_v4 point;
        vu0_v4 center;
        vu0_v4 extent;
        Mark *mark;
        s32 mark_count;

        mark_count = 0;
        for (mark = D_L10_001E0154; mark < D_L10_001E0158; mark++) {
            mark->unk_1C = 0xFF;
            if (D_L10_0023A300[0x1834] == mark->unk_1D) {
                mark_count++;
            }
        }
        box_max.z = box_max.y = box_max.x = -9999.0f;
        box_min.z = box_min.y = box_min.x = 9999.0f;
        if (mark_count != 0) {
            Mark *member;
            for (member = D_L10_001E0154; member < D_L10_001E0158; member++) {
                if (D_L10_0023A300[0x1834] == member->unk_1D) {
                    point.x = member->x;
                    point.y = member->y;
                    point.z = member->z;
                    if (point.x > box_max.x) box_max.x = point.x;
                    if (point.y > box_max.y) box_max.y = point.y;
                    if (point.z > box_max.z) box_max.z = point.z;
                    if (point.x < box_min.x) box_min.x = point.x;
                    if (point.y < box_min.y) box_min.y = point.y;
                    if (point.z < box_min.z) box_min.z = point.z;
                }
            }
        }
        center = box_max;
        extent = box_max;
        center.x = box_min.x;
        vec_sub_ab(&cutscene_burst_box_extent, &extent, &center);
        center.y = (box_max.y + box_min.y) * 0.5f;
        center.z = (box_max.z + box_min.z) * 0.5f;
        *(vu0_v4 *)&cutscene_burst_box_center = center;
        for (i = 0; i < 4; i++) {
            cutscene_burst_emitters[i].life = 0;
            cutscene_burst_emitters[i].delay = 0;
        }
    } else if ((u32)(cutscene_frame - 0x149) < 5) {
        D_L10_001DEC58 = (f32)(cutscene_frame - 0x149) / 5.0f;
    } else if ((u32)(cutscene_frame - 0x14E) < 10) {
        D_L10_001DEC58 = (f32)(0x157 - cutscene_frame) / 10.0f;
        if (1.0f < D_L10_001DEC58) {
            D_L10_001DEC58 = 1.0f;
        }
    }
    if (cutscene_scene.frame < 0x3B) {
        return;
    }
    for (i = 0; i < 4; i++) {
                vu0_v4 position;
        vu0_v4 velocity;
        struct Particle *particle;

        if (cutscene_burst_emitters[i].life == 0 && cutscene_burst_emitters[i].delay == 0) {
            s32 spark_count;
            s32 k;
            f32 speed_scale;
            f32 kick_length, kick_angle;

            cutscene_burst_emitters[i].life = rand_int(20, 25);
            /* BUG: the limits are the wrong way round, so this gives 10 to 13. */
            cutscene_burst_emitters[i].delay = rand_int(10, 5);
            vec_scale(&position, &cutscene_burst_box_extent, rand_range(0.0f, 1.8f));
            vec_add_ba(&cutscene_burst_emitters[i].pos, &cutscene_burst_box_center, &position);
            qzero(&cutscene_burst_emitters[i].vel);
            kick_length = rand_range(25.0f, 30.0f);
            kick_angle = rand_range(-3.1415927f, 3.1415927f);
            vec_add_dir_from_angles(&cutscene_burst_emitters[i].vel, &cutscene_burst_emitters[i].vel, kick_length, kick_angle, rand_range(-3.1415927f, 3.1415927f));
            cutscene_burst_emitters[i].vel.x = 0.0f;
            vec_add_ab(&cutscene_burst_emitters[i].pos, &cutscene_burst_emitters[i].pos, &cutscene_burst_emitters[i].vel);
            vec_set_length(&cutscene_burst_emitters[i].vel, &cutscene_burst_emitters[i].vel, rand_range(4.0f, 6.0f));
            spark_count = rand_int(20, 30);
            speed_scale = rand_range(0.0f, 0.25f);
            for (k = 0; k < spark_count; k++) {
                s32 lifetime;
                f32 start_size, end_size, distance, angle;

                lifetime = (rand_int(90, 120) * 5 + 2) / 6;
                start_size = rand_range(15.0f, 18.0f);
                end_size = start_size + start_size;
                vcopy_3B5B48(&position, &cutscene_burst_emitters[i].pos);
                distance = rand_range(10.0f, 14.0f);
                angle = rand_range(-3.1415927f, 3.1415927f);
                vec_add_dir_from_angles(&position, &position, distance, angle, rand_range(-3.1415927f, 3.1415927f));
                vec_sub_ab(&velocity, &position, &cutscene_burst_emitters[i].pos);
                vec_set_length(&velocity, &velocity, speed_scale);
                velocity.z += rand_range(0.0f, 0.2f);
                particle = particle_spawn_spinning_sprite(&position, &velocity, lifetime, rand_int(-1, 1), 0x7F407FFF, 0x1020FF,
                                        start_size * 210000.0f, end_size * 210000.0f, 0.0f, 0);
                if (particle != 0) {
                    particle->draw_range = 0xF2;
                    particle->texture = particle_texture_lists_zeldrin.unk_184[3];
                    if (rand_below(2) == 0) {
                        particle->blend = 0x44;
                    }
                }
                if (rand_below(2) == 0) {
                    s32 lt2, sprite_lifetime;

                    vec_set_length(&velocity, &velocity, rand_range(1.5f, 3.0f));
                    lt2 = rand_range_signed(2.0f, 5.0f);
                    sprite_lifetime = (rand_int(40, 65) * 5 + 2) / 6;
                    particle = particle_spawn_sprite(&position, &velocity, sprite_lifetime, 0x7F407FFF, lt2, 0x7F, 0x7F,
                                            rand_range(2.0f, 5.0f) * 210000.0f, 0.0f, 0.0f, 1);
                    if (particle != 0) {
                        particle->draw_range = 0xF2;
                        if (rand_below(2) == 0) {
                            particle->blend = 0x44;
                        }
                    }
                }
            }
            class_sound_play(0, 0, moby, 0x1F7B);
        } else if (cutscene_burst_emitters[i].life > 0) {
            cutscene_burst_emitters[i].life--;
            if (cutscene_burst_emitters[i].life >= 11) {
                s32 lifetime;
                f32 start_size, end_size, fade;

                position = cutscene_burst_emitters[i].pos;
                qzero(&velocity);
                vec_jitter(&velocity, 0.15f);
                velocity.z += rand_range(0.0f, 0.2f);
                lifetime = (rand_int(50, 70) * 5 + 2) / 6;
                start_size = rand_range(16.0f, 20.0f);
                end_size = start_size + start_size;
                fade = (f32)cutscene_burst_emitters[i].life / 20.0f * 0.8f + 0.2f;
                start_size *= fade;
                end_size *= fade;
                particle = particle_spawn_spinning_sprite(&position, &velocity, lifetime, rand_int(-1, 1), 0x7F407FFF, 0x1020FF,
                                        start_size * 210000.0f, end_size * 210000.0f, 0.0f, 0);
                if (particle != 0) {
                    particle->draw_range = 0xF2;
                    particle->texture = particle_texture_lists_zeldrin.unk_184[3];
                    if (rand_below(2) == 0) {
                        particle->blend = 0x44;
                    }
                }
                vec_add_ab(&cutscene_burst_emitters[i].pos, &cutscene_burst_emitters[i].vel, &cutscene_burst_emitters[i].pos);
            }
        } else {
            cutscene_burst_emitters[i].delay--;
        }
    }
}
/* localdecomp:end func_L10_003B5B48 */

/* localdecomp:start func_L10_003B64C8 */
extern s32 *level_splines[];
extern f32 armed_walker_grow_step;
__asm__(".extern D_L10_001DE75C, 4");
extern f32 armed_walker_jump_takeoff_frame;
__asm__(".extern D_L10_001DE764, 4");
extern f32 armed_walker_jump_apex_frame;
__asm__(".extern D_L10_001DE768, 4");
extern f32 armed_walker_jump_land_frame;
__asm__(".extern D_L10_001DE76C, 4");
extern s32 rand_int(s32, s32);
extern s32 timer_tick_short(void *);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern void game_spring(void *, f32, void *, f32, f32, f32);
extern void vec_spring(void *, void *, void *, f32, f32, f32);
extern void angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void walker_step_facing_point(void *, void *);
extern void walker_step(void *, void *, f32);
extern void walker_step_in_place(void *);
extern void walker_turn_towards(void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void walker_set_path(void *, void *, s32, s32);
extern s32 walker_jump_step(void *, f32, f32, f32);
extern void spawn_lobbed_projectile(void *, void *, void *, f32);
extern s32 armed_walker_common_update(struct Moby *);
extern void armed_walker_remove_weapon(struct Moby *, s32);
extern void armed_walker_tick(struct Moby *);
extern void armed_walker_anim_blend(void *, s32, s32, s32);
extern s32 armed_walker_has_line_of_fire(void *);
#include "vu0.h"
/* Update for an enemy that carries a separate weapon moby. After the shared health and damage
   pass it runs idle reactions by animation group, then its state machine: aiming and lobbing
   shots at the target, following spline paths, growing in and leaping into place, and walking
   back to its spot. */
void armed_walker_update(struct Moby *moby) {
    WalkerThrowerUpdateView muzzle;
    WalkerThrowerUpdateView shot_velocity;
    f32 ground_z;
    f32 new_grow;
    f32 grow;
    f32 first_distance;
    f32 start_distance;
    void *target;
    s32 *temp_16_6;
    s32 *temp_17_11;
    s32 *temp_17_3;
    s32 *temp_17_4;
    s32 *temp_17_5;
    s32 *temp_17_6;
    s32 temp_2_10;
    s32 temp_2_3;
    s32 temp_2_5;
    s32 temp_2_6;
    s32 temp_3_2;
    s32 temp_3_3;
    s32 temp_5;
    void *angle;
    void *point;
    void *temp_16_11;
    void *temp_16_12;
    void *temp_16_13;
    void *temp_16_14;
    void *temp_16_16;
    void *temp_16_17;
    void *temp_16_18;
    void *temp_16_19;
    void *temp_16_22;
    void *temp_16_2;
    void *position;
    void *temp_16_5;
    void *temp_16_7;
    void *temp_16_8;
    void *temp_17_2;
    void *temp_17_7;
    void *temp_17_8;
    void *temp_17_9;
    NinjabotPvarsRecord *pvars;
    struct Moby *ratchet;
    struct ArmedWalkerRecord *temp_2_9;
    struct ArmedWalkerRecord *temp_3_4;
    struct ArmedWalkerRecord *temp_4_3;
    struct ArmedWalkerRecord *temp_4_4;
    struct ArmedWalkerRecord *temp_4_5;
    struct ArmedWalkerRecord *temp_4_6;
    struct ArmedWalkerRecord *temp_4_7;
    struct ArmedWalkerRecord *temp_4_8;
    struct Moby *hero_data;
    void *waypoint;
    void *var_21;
    void *var_21_2;

    pvars = moby->pvar;
    if ((pvars->unk_33C != 0) && (moby->state == 0x1D)) {
        return;
    }
    if (armed_walker_common_update(((u8 *)moby)) != 0) {
        return;
    }
    switch (moby->behavior) {
    case 0:
        if (moby_substate_entered(moby) != 0) {
            pvars->react_delay = (rand_int(0, 0x1E) * 5 + 2) / 6;
        }
        if (pvars->target_valid == 1) {
                armed_walker_anim_blend(moby, 6, 0, 8);
                moby_set_state(moby, 9, 2);
                temp_3_2 = pvars->unk_310;
                if (temp_3_2 != -1) {
                    moby_set_state(moby, 0xC, 2);
                    armed_walker_anim_blend(moby, 6, 0, 8);
                    if (pvars->z_speed2 != 0) {
                        moby_anim_blend(pvars->held_moby, 9, 0, 8);
                        if (moby->cur_seq != 6) {
                            moby_anim_blend(((u8 *)moby), 6, 0, 8);
                        }
                        moby_set_state(moby, 0x11, -1);
                    }
                } else if (pvars->unk_314 != temp_3_2) {
                    moby_set_state(moby, 0xD, 2);
                    armed_walker_anim_blend(moby, 6, 0, 8);
                    if (pvars->z_speed2 != 0) {
                        moby_anim_blend(pvars->held_moby, 9, 0, 8);
                        if (moby->cur_seq != 6) {
                            moby_anim_blend(((u8 *)moby), 6, 0, 8);
                        }
                        moby_set_state(moby, 0xF, -1);
                    }
                }
                if (pvars->unk_328 != 0) {
                    moby_set_state(moby, 0xE, -1);
                    armed_walker_anim_blend(moby, 0xD, 0, 2);
                    moby_anim_blend(pvars->held_moby, 2, 0, 8);
                    if (pvars->z_speed2 != 0) {
                        moby_anim_blend(pvars->held_moby, 9, 0, 8);
                        moby_set_state(moby, 0x10, -1);
                    }
                    if (pvars->unk_310 != -1) {
                        moby_anim_blend(pvars->held_moby, 2, 0, 8);
                        moby_set_state(moby, 0x10, -1);
                    }
                }
        } else if ((pvars->alerted != 0) && (timer_tick_short(&pvars->react_delay) != 0)) {
            pvars->alerted = 0;
            if (pvars->give_up_timer < 0xFA) {
                pvars->give_up_timer = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->target_valid == 1) {
            moby_set_state(moby, 9, 2);
        } else if (pvars->give_up_timer == 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2:
        if ((pvars->target_valid != 1) && (moby->state != 0x10) && (moby->state != 0xE)) {
            armed_walker_anim_blend(moby, 0, 0, 8);
            moby_set_state(moby, 2, 1);
            pvars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3:
        {
            s32 r = enemy_knockback_update(moby, &pvars->reaction.pulse.timer);
            if (pvars->damage.health <= 0.0f) {
                armed_walker_remove_weapon(moby, 0);
                moby_play_sound(4, 0, moby);
                explosion_spawn(&moby->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f, 1, 1, 1, 0, 1, 0, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                moby_remove(moby);
                return;
            }
            if (r & 2) {
                if (pvars->target_valid == 1) {
                    armed_walker_anim_blend(moby, 6, 0, 8);
                    moby_set_state(moby, 9, 2);
                } else {
                    armed_walker_anim_blend(moby, 0, 0, 8);
                    moby_set_state(moby, 2, 1);
                    pvars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
                }
            }
        }
        break;
    case 5:
        break;
    }
                switch (moby->state) {                   /* switch 2 */
                case 1:
                    break;
                case 12:                            /* switch 2 */
                    angle_spring(pvars->held_moby + 0xF8, moby->rotation.z, &pvars->timer, 0.0030717796f, 0.0008377581f, 0.15358898f, 0);
                    if (moby_state_entered(moby) != 0) {
                        pvars->alerted = 0;
                    }
                    if (walker_follow_path_by_index(moby, pvars->unk_310) != 0) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    if ((vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) < 10.0f) && ((u16) moby->state_time >= 5U) && (((s32 *)pvars)[0xD2] == 0)) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    break;
                case 17:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        pvars->alerted = 0;
                    }
                    angle = pvars->held_moby + 0xF8;
                    { f32 ang = fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y); angle_spring(angle, ang, &pvars->timer, 0.0030717796f, 0.0008377581f, 0.15358898f, 0); }
                    if (walker_follow_path_by_index(moby, pvars->unk_310) != 0) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    if (vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) < 8.0f) {
                        if ((u16) moby->state_time >= 5U) {
                            armed_walker_anim_blend(moby, 9, 0, 8);
                            moby_set_state(moby, 0x1B, 2);
                        }
                    }
                    if ((moby->state_time >= 0x5BU) && (armed_walker_has_line_of_fire(moby) != 0)) {
                        moby_anim_blend(pvars->held_moby, 0xA, 0, 5);
                        moby_set_state(moby, 0x13, -1);
                    }
                    break;
                case 19:                            /* switch 2 */
                    temp_16_2 = pvars->held_moby + 0xF8;
                    { f32 ang = fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y); angle_spring(temp_16_2, ang, &pvars->timer, 0.0030717796f, 0.0008377581f, 0.15358898f, 0); }
                    if (((struct Moby *)(pvars->held_moby))->anim_flags & 2) {
                        moby_set_state(moby, 0x11, 2);
                        moby_anim_blend(pvars->held_moby, 9, 0, 5);
                    }
                    if ((walker_follow_path_by_index(moby, pvars->unk_310) != 0) && (moby->cur_seq != 9)) {
                        moby_anim_blend(((u8 *)moby), 9, 0, 8);
                    }
                    if (anim_frame_reached(pvars->held_moby, 0.5f) != 0) {
                        temp_4_3 = pvars->held_moby;
                        if (temp_4_3->unk_42 == 0xA) {
                            moby_point_position(temp_4_3, 0, &muzzle);
                            /* BUG: both branches do the same; 6 times in this function. */
                            if (fabs_asm(moby->position.z - pvars->unk_228) < 2.0f) {
                                u8 *src = pvars->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) / 1.3f) * 0.020000001f);
                            } else {
                                u8 *src = pvars->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) / 1.3f) * 0.020000001f);
                            }
                            shot_velocity.f[2] = ballistic_launch_vz(&muzzle, &pvars->unk_220, 0, vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) * 0.020000001f, -0.0044f);
                            spawn_lobbed_projectile(&muzzle, &shot_velocity, moby, 5.0f);
                        }
                    }
                    break;
                case 14:                            /* switch 2 */
                    temp_17_2 = &moby->position;
                    target = (u8 *)level_splines[pvars->unk_314] + 0x10;
                    vec_spring(temp_17_2, target, pvars->pad_2E8, 0.0032000002f, 0.014400001f, 0.080000006f);
                    if (vec_distance(temp_17_2, target) < 0.25f) {
                        if (pvars->cuboid_index == 0) {
                            armed_walker_anim_blend(moby, 0xE, 0, 8);
                            moby_set_state(moby, 8, -1);
                            pvars->unk_334 = 0;
                        } else {
                            moby_anim_blend(pvars->held_moby, 9, 0, 8);
                            moby_set_state(moby, 0x1B, -1);
                        }
                    }
                    break;
                case 16:                            /* switch 2 */
                    position = &moby->position;
                    temp_17_3 = level_splines[pvars->unk_310];
                    vec_spring(position, (u8 *)temp_17_3 + ((pvars->unk_334 * 0x10) + 0x10), pvars->pad_2E8, 0.0032000002f, 0.014400001f, 0.080000006f);
                    if (vec_distance(position, (u8 *)temp_17_3 + ((pvars->unk_334 * 0x10) + 0x10)) < 0.25f) {
                        temp_2_3 = pvars->unk_334 + 1;
                        pvars->unk_334 = temp_2_3;
                        if (temp_2_3 >= *temp_17_3) {
                            if (pvars->cuboid_index == 0) {
                                armed_walker_anim_blend(moby, 0xE, 0, 8);
                                moby_set_state(moby, 8, -1);
                                pvars->unk_334 = 0;
                            } else {
                                moby_anim_blend(pvars->held_moby, 9, 0, 8);
                                moby_set_state(moby, 0x1B, -1);
                            }
                        }
                    }
                    if (((u16) moby->state_time >= 0x5BU) && (armed_walker_has_line_of_fire(moby) != 0) && (((struct Moby *)(pvars->held_moby))->prev_seq == 9)) {
                        moby_set_state(moby, 0x14, -1);
                        moby_anim_blend(pvars->held_moby, 0xA, 0, 3);
                    }
                    break;
                case 20:                            /* switch 2 */
                    temp_16_5 = &moby->position;
                    temp_17_4 = level_splines[pvars->unk_310];
                    var_21_2 = temp_16_5;
                    vec_spring(temp_16_5, (u8 *)temp_17_4 + ((pvars->unk_334 * 0x10) + 0x10), pvars->pad_2E8, 0.0032000002f, 0.014400001f, 0.080000006f);
                    if (vec_distance(temp_16_5, (u8 *)temp_17_4 + ((pvars->unk_334 * 0x10) + 0x10)) < 0.25f) {
                        temp_2_10 = pvars->unk_334 + 1;
                        pvars->unk_334 = temp_2_10;
                        temp_3_3 = *temp_17_4;
                        if (temp_2_10 >= temp_3_3) {
                            pvars->unk_334 = (s32) (temp_3_3 - 1);
                        }
                    }
                    if (anim_frame_reached(pvars->held_moby, 0.5f) != 0) {
                        temp_4_4 = pvars->held_moby;
                        if (temp_4_4->unk_42 == 0xA) {
                            moby_point_position(temp_4_4, 0, &muzzle);
                            if (fabs_asm(moby->position.z - pvars->unk_228) < 2.0f) {
                                u8 *src = pvars->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) / 1.3f) * 0.020000001f);
                            } else {
                                u8 *src = pvars->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) / 1.3f) * 0.020000001f);
                            }
                            shot_velocity.f[2] = ballistic_launch_vz(&muzzle, &pvars->unk_220, 0, vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) * 0.020000001f, -0.0044f);
                            spawn_lobbed_projectile(&muzzle, &shot_velocity, moby, 5.0f);
                        }
                    }
                    if (((struct Moby *)(pvars->held_moby))->anim_flags & 2) {
                        moby_set_state(moby, 0x10, 2);
                        moby_anim_blend(pvars->held_moby, 9, 0, 5);
                    }
                    break;
                case 24:                            /* switch 2 */
                    pvars->walker.flags = (s32) (pvars->walker.flags | 4);
                    temp_16_6 = level_splines[pvars->unk_314];
                    waypoint = (u8 *)temp_16_6 + (pvars->unk_334 * 0x10);
                    game_spring(&moby->position.z, ((struct Hero *)waypoint)->unk_18, pvars->pad_2E8, 0.0032000002f, 0.014400001f, 0.080000006f);
                    if (walker_follow_path_by_index(moby, pvars->unk_314) != 0) {
                        temp_2_5 = pvars->unk_334 + 1;
                        pvars->unk_334 = temp_2_5;
                        if (temp_2_5 >= *temp_16_6) {
                            moby_anim_blend(pvars->held_moby, 9, 0, 8);
                            moby_set_state(moby, 0x1B, -1);
                        }
                    }
                    break;
                case 25:                            /* switch 2 */
                    game_spring(&moby->position.z, ((struct Moby *)((u8 *)level_splines[pvars->unk_314] + (pvars->unk_334 << 4)))->position.z, pvars->pad_2E8, 0.0032000002f, 0.014400001f, 0.080000006f);
                    pvars->walker.flags = (s32) (pvars->walker.flags | 4);
                    if (walker_follow_path_by_index(moby, pvars->unk_314) != 0) {
                        temp_16_7 = &moby->position;
                        temp_17_5 = level_splines[pvars->unk_314];
                        first_distance = vec_distance_xy(temp_16_7, (u8 *)temp_17_5 + 0x10);
                        if (vec_distance_xy(temp_16_7, (u8 *)temp_17_5 + (*temp_17_5 * 0x10)) < first_distance) {
                            walker_set_path(moby, level_splines[pvars->unk_314], 0, *temp_17_5 - 1);
                        } else {
                            walker_set_path(moby, level_splines[pvars->unk_314], *temp_17_5 - 1, 0);
                        }
                    }
                    if (((u16) moby->state_time >= 0x5BU) && (armed_walker_has_line_of_fire(moby) != 0)) {
                        moby_set_state(moby, 0x1A, -1);
                        moby_anim_blend(pvars->held_moby, 0xA, 0, 3);
                    }
                    break;
                case 26:                            /* switch 2 */
                    pvars->walker.flags = (s32) (pvars->walker.flags | 4);
                    temp_17_6 = level_splines[pvars->unk_314];
                    temp_16_8 = &moby->position;
                    var_21_2 = temp_16_8;
                    vec_spring(temp_16_8, (u8 *)temp_17_6 + ((pvars->unk_334 * 0x10) + 0x10), pvars->pad_2E8, 0.0032000002f, 0.014400001f, 0.080000006f);
                    if (vec_distance(temp_16_8, (u8 *)temp_17_6 + ((pvars->unk_334 * 0x10) + 0x10)) < 0.25f) {
                        temp_2_6 = pvars->unk_334 + 1;
                        pvars->unk_334 = temp_2_6;
                        temp_5 = *temp_17_6;
                        if (temp_2_6 >= temp_5) {
                            pvars->unk_334 = (s32) (temp_5 - 1);
                        }
                    }
                    if (anim_frame_reached(pvars->held_moby, 0.5f) != 0) {
                        temp_4_5 = pvars->held_moby;
                        if (temp_4_5->unk_42 == 0xA) {
                            moby_point_position(temp_4_5, 0, &muzzle);
                            if (fabs_asm(moby->position.z - pvars->unk_228) < 2.0f) {
                                u8 *src = pvars->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) / 1.3f) * 0.020000001f);
                            } else {
                                u8 *src = pvars->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) / 1.3f) * 0.020000001f);
                            }
                            shot_velocity.f[2] = ballistic_launch_vz(&muzzle, &pvars->unk_220, 0, vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) * 0.020000001f, -0.0044f);
                            spawn_lobbed_projectile(&muzzle, &shot_velocity, moby, 5.0f);
                        }
                    }
                    if (((struct Moby *)(pvars->held_moby))->anim_flags & 2) {
                        moby_set_state(moby, 0x10, 2);
                        moby_anim_blend(pvars->held_moby, 9, 0, 5);
                    }
                    break;
                case 3:                             /* switch 2 */
                    if (moby->anim_flags & 2) {
                        pvars->unk_338 = 1;
                        if (pvars->unk_314 != -1) {
                            moby_set_state(moby, 0x18, -1);
                            armed_walker_anim_blend(moby, 0xD, 0, 5);
                            pvars->unk_334 = 1;
                        }
                    }
                    break;
                case 8:                             /* switch 2 */
                    if (anim_frame_reached(moby, 8.0f) != 0) {
                        pvars->unk_338 = 0;
                        moby_set_state(moby, 0x1B, -1);
                        armed_walker_anim_blend(moby, 9, 0, 8);
                    }
                    if (moby_anim_frame_number(moby) > 4.0f) {
                        ground_z = raycast_down_height_front((&moby->position), 0, 0, 0.5f);
                        muzzle.q = *(vu0_q *)&moby->position;
                        muzzle.f[2] = ground_z;
                        vec_spring((&moby->position), &muzzle, pvars->pad_2E8, 0.0072000003f, 0.010400001f, 0.28000003f);
                    }
                    break;
                case 13:                            /* switch 2 */
                    angle_spring(pvars->held_moby + 0xF8, moby->rotation.z, &pvars->timer, 0.0030717796f, 0.0008377581f, 0.15358898f, 0);
                    if (moby_state_entered(moby) != 0) {
                        pvars->alerted = 0;
                    }
                    temp_17_7 = &moby->position;
                    point = (u8 *)level_splines[pvars->unk_314] + 0x10;
                    walker_step_facing_point(moby, point);
                    if (vec_distance_xy(temp_17_7, point) < 0.5f) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    if ((vec_distance_xy(temp_17_7, &((struct Moby *)pvars->target_moby)->position) < 10.0f) && ((u16) moby->state_time >= 5U)) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    break;
                case 15:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        pvars->alerted = 0;
                    }
                    temp_17_8 = &moby->position;
                    temp_16_11 = pvars->held_moby + 0xF8;
                    { f32 ang = fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y); angle_spring(temp_16_11, ang, &pvars->timer, 0.0030717796f, 0.0008377581f, 0.15358898f, 0); }
                    temp_16_12 = (u8 *)level_splines[pvars->unk_314] + 0x10;
                    walker_step_facing_point(moby, temp_16_12);
                    if (vec_distance_xy(temp_17_8, temp_16_12) < 0.5f) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    if (vec_distance_xy(temp_17_8, &((struct Moby *)pvars->target_moby)->position) < 8.0f) {
                        if ((u16) moby->state_time >= 5U) {
                            armed_walker_anim_blend(moby, 9, 0, 8);
                            moby_set_state(moby, 0x1B, 2);
                        }
                    }
                    if ((moby->state_time >= 0x5BU) && (armed_walker_has_line_of_fire(moby) != 0)) {
                        moby_anim_blend(pvars->held_moby, 0xA, 0, 5);
                        moby_set_state(moby, 0x12, -1);
                    }
                    break;
                case 18:                            /* switch 2 */
                    temp_16_13 = pvars->held_moby + 0xF8;
                    { f32 ang = fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y); angle_spring(temp_16_13, ang, &pvars->timer, 0.0030717796f, 0.0008377581f, 0.15358898f, 0); }
                    if (((struct Moby *)(pvars->held_moby))->anim_flags & 2) {
                        moby_set_state(moby, 0xF, 2);
                        moby_anim_blend(pvars->held_moby, 9, 0, 5);
                    }
                    temp_17_9 = &moby->position;
                    var_21 = temp_17_9;
                    temp_16_14 = (u8 *)level_splines[pvars->unk_314] + 0x10;
                    walker_step_facing_point(moby, temp_16_14);
                    if ((vec_distance_xy(temp_17_9, temp_16_14) < 0.5f) && (moby->cur_seq != 9)) {
                        moby_anim_blend(((u8 *)moby), 9, 0, 8);
                    }
                    if (anim_frame_reached(pvars->held_moby, 0.5f) != 0) {
                        temp_4_6 = pvars->held_moby;
                        if (temp_4_6->unk_42 == 0xA) {
                            moby_point_position(temp_4_6, 0, &muzzle);
                            if (fabs_asm(moby->position.z - pvars->unk_228) < 2.0f) {
                                u8 *src = pvars->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) / 1.3f) * 0.020000001f);
                            } else {
                                u8 *src = pvars->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) / 1.3f) * 0.020000001f);
                            }
                            shot_velocity.f[2] = ballistic_launch_vz(&muzzle, &pvars->unk_220, 0, vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) * 0.020000001f, -0.0044f);
                            spawn_lobbed_projectile(&muzzle, &shot_velocity, moby, 5.0f);
                        }
                    }
                    break;
                case 21:                            /* switch 2 */
                    angle_spring(pvars->held_moby + 0xF8, moby->rotation.z, &pvars->timer, 0.0030717796f, 0.0008377581f, 0.15358898f, 0);
                    if (moby_state_entered(moby) != 0) {
                        pvars->alerted = 0;
                    }
                    vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position);
                    if (walker_follow_path_by_index(moby, pvars->unk_314) != 0) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    break;
                case 22:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        pvars->alerted = 0;
                    }
                    temp_16_16 = pvars->held_moby + 0xF8;
                    { f32 ang = fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y); angle_spring(temp_16_16, ang, &pvars->timer, 0.0030717796f, 0.0008377581f, 0.15358898f, 0); }
                    if (walker_follow_path_by_index(moby, pvars->unk_314) != 0) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    if (((u16) moby->state_time >= 0x5BU) && (armed_walker_has_line_of_fire(moby) != 0)) {
                        moby_anim_blend(pvars->held_moby, 0xA, 0, 5);
                        moby_set_state(moby, 0x17, -1);
                    }
                    break;
                case 23:                            /* switch 2 */
                    temp_16_17 = pvars->held_moby + 0xF8;
                    { f32 ang = fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y); angle_spring(temp_16_17, ang, &pvars->timer, 0.0030717796f, 0.0008377581f, 0.15358898f, 0); }
                    if (((struct Moby *)(pvars->held_moby))->anim_flags & 2) {
                        moby_set_state(moby, 0x16, 2);
                        moby_anim_blend(pvars->held_moby, 9, 0, 5);
                    }
                    if ((walker_follow_path_by_index(moby, pvars->unk_314) != 0) && (moby->cur_seq != 9)) {
                        moby_anim_blend(((u8 *)moby), 9, 0, 8);
                    }
                    if (anim_frame_reached(pvars->held_moby, 0.5f) != 0) {
                        temp_4_7 = pvars->held_moby;
                        if (temp_4_7->unk_42 == 0xA) {
                            moby_point_position(temp_4_7, 0, &muzzle);
                            if (fabs_asm(moby->position.z - pvars->unk_228) < 2.0f) {
                                u8 *src = pvars->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) / 1.3f) * 0.020000001f);
                            } else {
                                u8 *src = pvars->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) / 1.3f) * 0.020000001f);
                            }
                            shot_velocity.f[2] = ballistic_launch_vz(&muzzle, &pvars->unk_220, 0, vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) * 0.020000001f, -0.0044f);
                            spawn_lobbed_projectile(&muzzle, &shot_velocity, moby, 5.0f);
                        }
                    }
                    break;
                case 27:                            /* switch 2 */
                    temp_16_18 = pvars->held_moby + 0xF8;
                    { f32 ang = fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y); angle_spring(temp_16_18, ang, &pvars->timer, 0.0050265486f, 0.0050265486f, 0.25132743f, 0); }
                    if (((u16) moby->state_time >= 0x5BU) && (armed_walker_has_line_of_fire(moby) != 0)) {
                        if (moby->prev_seq == 0xD) {
                            moby_anim_blend(pvars->held_moby, 0xA, 0, 8);
                            moby_set_state(moby, 0xA, -1);
                        } else {
                            armed_walker_anim_blend(moby, 0xA, 0, 8);
                            moby_set_state(moby, 0xA, -1);
                        }
                    }
                    break;
                case 9:                             /* switch 2 */
                    armed_walker_anim_blend(moby, 6, 0, 8);
                    angle_spring(pvars->held_moby + 0xF8, moby->rotation.z, &pvars->timer, 0.0030717796f, 0.0008377581f, 0.15358898f, 0);
                    walker_step_facing_point(moby, &pvars->unk_220);
                    if (((vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) < 14.0f) || (fabs_asm(moby->position.z - pvars->unk_228) > 3.0f)) && (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < 0.5235988f)) {
                        armed_walker_anim_blend(moby, 0xA, 0, 8);
                        moby_set_state(moby, 0xA, -1);
                    }
                    break;
                case 10:                            /* switch 2 */
                    temp_16_19 = pvars->held_moby + 0xF8;
                    { f32 ang = fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y); angle_spring(temp_16_19, ang, &pvars->timer, 0.0050265486f, 0.0050265486f, 0.25132743f, 0); }
                    if (anim_frame_reached(pvars->held_moby, 5.0f) != 0) {
                        moby_point_position(pvars->held_moby, 0, &muzzle);
                        if (fabs_asm(moby->position.z - pvars->unk_228) < 2.0f) {
                            u8 *src = pvars->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &shot_velocity;
                            vec_set_length(dst, src, (vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) / 1.3f) * 0.020000001f);
                        } else {
                            u8 *src = pvars->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &shot_velocity;
                            vec_set_length(dst, src, (vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) / 1.3f) * 0.020000001f);
                        }
                        shot_velocity.f[2] = ballistic_launch_vz(&muzzle, &pvars->unk_220, 0, vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) * 0.020000001f, -0.0044f);
                        spawn_lobbed_projectile(&muzzle, &shot_velocity, moby, 5.0f);
                    }
                    temp_4_8 = pvars->held_moby;
                    if (temp_4_8->unk_60 & 2) {
                        if (pvars->cuboid_index == 0) {
                            armed_walker_anim_blend(moby, 9, 0, 8);
                            moby_set_state(moby, 0x1B, 2);
                        } else {
                            moby_anim_blend(temp_4_8, 9, 0, 8);
                            moby_set_state(moby, 0x1B, 2);
                        }
                        if (pvars->unk_314 != -1) {
                            temp_16_22 = &moby->position;
                            moby_set_state(moby, 0x15, -1);
                            armed_walker_anim_blend(moby, 6, 0, 8);
                            temp_17_11 = level_splines[pvars->unk_314];
                            start_distance = vec_distance_xy(temp_16_22, (u8 *)temp_17_11 + 0x10);
                            if (vec_distance_xy(temp_16_22, (u8 *)temp_17_11 + (*temp_17_11 * 0x10)) < start_distance) {
                                walker_set_path(moby, level_splines[pvars->unk_314], 0, *temp_17_11 - 1);
                            } else {
                                walker_set_path(moby, level_splines[pvars->unk_314], *temp_17_11 - 1, 0);
                            }
                            if (pvars->unk_324 != 0) {
                                moby_anim_blend(pvars->held_moby, 9, 0, 8);
                                moby_set_state(moby, 0x16, -1);
                            }
                            if (pvars->cuboid_index != 0) {
                                if (pvars->unk_338 == 0) {
                                    moby_set_state(moby, 3, -1);
                                    armed_walker_anim_blend(moby, 0xC, 0, 5);
                                    pvars->unk_334 = 1;
                                } else {
                                    moby_set_state(moby, 0x18, -1);
                                    armed_walker_anim_blend(moby, 0xD, 0, 5);
                                    pvars->unk_334 = 1;
                                }
                            }
                        }
                    }
                    break;
                /* Scales the body and weapon up to full size while the jump plays. */
                case 30:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        pvars->reaction.light_hit_share = 2.0f;
                        pvars->reaction.heavy_hit_share = 2.0f;
                    }
                    grow = pvars->unk_2F8;
                    if (grow < 1.0f) {
                        new_grow = grow + armed_walker_grow_step;
                        pvars->unk_2F8 = new_grow;
                        if (new_grow > 1.0f) {
                            pvars->unk_2F8 = 1.0f;
                        }
                        moby->scale = (f32) (((struct Hero *)(*(void **)&moby->pclass))->unk_20.y * pvars->unk_2F8);
                        temp_3_4 = pvars->held_moby;
                        temp_3_4->unk_2C = (f32) (((struct Hero *)(((void **)((struct Hero *)(void *)temp_3_4))[0x9]))->unk_20.y * pvars->unk_2F8);
                    }
                    ratchet = *(void **)&pvars->path_index;
                    if (ratchet != 0) {
                        ratchet->collision = 0;
                    }
                    if (walker_jump_step(moby, armed_walker_jump_takeoff_frame, armed_walker_jump_apex_frame, armed_walker_jump_land_frame) != 0) {
                        moby->anim_speed = 1.0f;
                        ((struct Moby *)(pvars->held_moby))->anim_speed = 1.0f;
                        walker_step_in_place(moby);
                        pvars->reaction.heavy_hit_share = 0.75f;
                        pvars->reaction.light_hit_share = 0.2f;
                        if (pvars->unk_2F0 != 0) {
                            moby_set_state(moby, 0x1F, 5);
                            armed_walker_anim_blend(moby, 4, 0, 8);
                        } else {
                            moby_set_state(moby, 1, 0);
                            armed_walker_anim_blend(moby, 0, 0, 8);
                        }
                    } else {
                        temp_2_9 = pvars->held_moby;
                        if (temp_2_9 != 0) {
                            temp_2_9->anim_speed = (f32) moby->anim_speed;
                        }
                    }
                    hero_data = *(void **)&pvars->path_index;
                    if (hero_data != 0) {
                        hero_data->collision = hero_data->pclass->collision;
                    }
                    break;
                case 31:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        walker_set_params(moby, 0.0064000003f, 0.060000002f, 0.010053097f, 0.25132743f);
                    }
                    if (vec_distance_xy(&moby->position, (pvars->pad_300)) > 0.5f) {
                        walker_step_facing_point(moby, (pvars->pad_300));
                    } else {
                        walker_step(moby, (pvars->pad_300), pvars->unk_2FC);
                    }
                    if (pvars->target_valid == 1) {
                        walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
                        moby_set_state(moby, 2, 1);
                        armed_walker_anim_blend(moby, 0, 0, 8);
                        pvars->give_up_timer = (s32) ((s32) ((rand_int(0x244, 0x258) * 5) + 2) / 6);
                    } else if (vec_distance_xy(&moby->position, (pvars->pad_300)) <= pvars->walker.stop_distance) {
                        if (pvars->walker.turn_limit < fabs_asm(angle_between(moby->rotation.z, pvars->unk_2FC))) {
                            walker_turn_towards(moby, pvars->unk_2FC);
                        } else {
                            walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
                            moby_set_state(moby, 1, 0);
                            armed_walker_anim_blend(moby, 0, 0, 8);
                        }
                    }
                    break;
                }
            armed_walker_tick(((u8 *)moby));
}
/* localdecomp:end func_L10_003B64C8 */

/* localdecomp:start func_L10_003B85A0 */
__asm__(".extern D_L10_001DE774, 4");
__asm__(".extern D_L10_001DE778, 4");
extern f32 armed_walker_stun_bob_amplitude;
extern f32 armed_walker_stun_bob_step_degrees;
extern u8 sound_slots_base[];
extern u8 zero_vector_zeldrin[8];
extern s32 armed_walker_init(struct Moby *);
extern void sound_stop(s32);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern f32 rand_angle(void);
extern void particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern int moby_process_hit(struct Moby *, void *, s32);
extern void enemy_group_alert_same_class(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame upkeep for the armed enemy: initializes it on state 0, handles the electric stun
   effect and its sound, keeps the weapon moby attached and facing with the body, applies hits
   and infection, and updates target search. Returns 1 when the caller should stop, having
   initialized or removed the enemy. */
s32 armed_walker_common_update(struct Moby *moby) {
    struct ArmedWalkerVars *pvars = moby->pvar;
    vu0_v4 point_1;
    vu0_v4 point_2;
    struct SoundSlot *slot;
    s32 sound_slot;
    s32 sequence;

    if (moby->state == 0 && armed_walker_init(moby) != 0) {
        return 1;
    }
    if (pvars->unk_338 != 0 && moby->behavior != 4) {
        {
            s32 k = pvars->sound_slot;
            if (k == -1 || ((struct SoundSlot *)(slot = (struct SoundSlot *)(sound_slots_base + (k << 7))))->owner != (u8 *)&pvars->held_moby->bsphere || slot->state == 0) {
                pvars->sound_slot = moby_play_sound(7, 4, &pvars->held_moby->bsphere);
            }
        }
        moby_bob(moby, pvars->phase, pvars->offset, armed_walker_stun_bob_amplitude, armed_walker_stun_bob_step_degrees * 0.017453292f * 0.020000001f, -1.0f);
        sequence = moby->cur_seq;
        if (sequence != 0xE) {
            if (sequence != 0xD) {
                moby_anim_blend(moby, 0xD, 0, 8);
            }
        }
        pvars->unk_171 = 0xFF;
        pvars->unk_172 = 0xFF;
        pvars->unk_1BC = 2.0f;
        pvars->unk_1B8 = 2.0f;
        moby_point_position(&pvars->held_moby->bsphere, 1, &point_1);
        moby_point_position(&pvars->held_moby->bsphere, 2, &point_2);
        particle_spawn_ember(&point_1, zero_vector_zeldrin, 0xC, 0x40, 0x406080, (s32)rand_angle(), 73500.0f, 200.0f, 0.95f, 0.010000001f, 0.0f);
        particle_spawn_ember(&point_2, zero_vector_zeldrin, 0xC, 0x40, 0x406080, (s32)rand_angle(), 73500.0f, 200.0f, 0.95f, 0.010000001f, 0.0f);
    } else {
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            slot = (struct SoundSlot *)(sound_slots_base + (sound_slot << 7));
            if (slot->owner == moby && slot->state != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->unk_171 = 0x11;
        pvars->sound_slot = -1;
        pvars->unk_172 = 0x11;
        pvars->unk_1BC = 0.75f;
        pvars->unk_1B8 = 0.2f;
    }
    moby_point_position(moby, 0, &pvars->held_moby->position);
    pvars->held_moby->rotation.x = moby->rotation.x;
    pvars->held_moby->rotation.y = moby->rotation.y;
    mat3_from_euler_vu0(pvars->held_moby->matrix, &pvars->held_moby->rotation);
    if (pvars->damage.life_state == 2) {
        armed_walker_remove_weapon(moby, 0);
        return 1;
    }
    if (moby_process_hit(moby, pvars->knock, 0) != 0) {
        enemy_group_alert_same_class(moby);
    }
    enemy_infection_update(moby, &pvars->damage, 0);
    if (pvars->damage.infected != 0) {
        if ((*(unsigned long *)&moby->update_dist & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23) || moby->collision != 0) {
            if (0.0f < pvars->damage.health) {
                enemy_roster_add(moby, 5);
            }
        }
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
        }
    } else {
        if ((*(unsigned long *)&moby->update_dist & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23) || moby->collision != 0) {
            if (0.0f < pvars->damage.health) {
                enemy_roster_add(moby, 3);
            }
        }
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L10_003B85A0 */

/* localdecomp:start func_L10_003B8A80 */


/* Initializes the armed enemy: fills in its movement, targeting and collision parameters, spawns
   the weapon moby (class 0x1611) as its child and picks the starting state, hiding both when it
   waits to be spawned. Returns 0. */
s32 armed_walker_init(struct Moby *moby) {
    extern u8 *moby_spawn(s32, s32);
    extern void moby_follow_parent(void *, void *);
    extern void moby_sounds_stop(void *, s32);
    struct ArmedWalkerVars *pvars = moby->pvar;
    s32 one = 1;

    pvars->unk_171 = 0x11;
    pvars->unk_180 = 0.120000005f;
    pvars->unk_190 = 0.5f;
    pvars->unk_194 = 0.5f;
    pvars->unk_1CC = 6;
    pvars->unk_1CD = 0xC;
    pvars->unk_74 = 0.5f;
    pvars->unk_170 = 0x1C;
    pvars->unk_1A8 = 3;
    pvars->unk_334 = one;
    pvars->unk_338 = 0;
    pvars->unk_1D7 = 0;
    pvars->unk_1D8 = 0;
    pvars->unk_1D9 = 0;
    pvars->unk_1DA = 0;
    pvars->unk_198 = 0;
    pvars->unk_172 = 0x11;
    pvars->unk_17C = 0.64000005f;
    pvars->unk_184 = 0.0088f;
    pvars->unk_188 = 0.014800001f;
    pvars->unk_18C = 0.016f;
    pvars->unk_19C = 0.4f;
    pvars->unk_1CE = 6;
    pvars->unk_1CF = 0xC;
    pvars->unk_1DB = 0xFF;
    pvars->unk_70 = 0.7f;
    pvars->unk_78 = 0.5f;
    pvars->unk_7C = 1.0f;
    pvars->unk_80 = 0.7853982f;
    pvars->unk_A0 = 0.34906584f;
    pvars->unk_9C = 0.00392f;
    walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 0xA;
        pvars->damage.health = 10.0f;
    }
    pvars->damage.hit_sound = one;
    pvars->damage.life_state = one;
    pvars->damage.aim_height = 2.0f;
    pvars->held_moby = moby_spawn(0x1611, 0x80);
    moby_follow_parent(&pvars->held_moby->bsphere, moby);
    moby->update_dist = pvars->held_moby->update_dist;
    moby->draw_dist = (u16)pvars->held_moby->draw_dist;
    pvars->held_moby->mode_flags |= 0x100;
    moby_point_position(moby, 0, &pvars->held_moby->position);
    pvars->held_moby->rotation.x = moby->rotation.x;
    pvars->held_moby->rotation.y = moby->rotation.y;
    pvars->held_moby->rotation.z = moby->rotation.z;
    mat3_from_euler_vu0(pvars->held_moby->matrix, &pvars->held_moby->rotation);
    moby->scale = moby->pclass->scale * 1.5f;
    pvars->held_moby->scale = pvars->held_moby->pclass->scale * 1.5f;
    if (pvars->unk_2EC != 0) {
        *(vu0_v4 *)&pvars->start_position = *(vu0_v4 *)&moby->position;
        pvars->rotation_z = moby->rotation.z;
        moby_set_state(moby, 0x1D, 4);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        pvars->held_moby->mode_flags |= 0x41;
        pvars->held_moby->mode_flags &= 0xEFFF;
        pvars->held_moby->collision = 0;
        moby_sounds_stop(&pvars->held_moby->bsphere, 1);
    } else if (pvars->unk_328 != 0) {
        if (pvars->level_spline_index != -1) {
            armed_walker_anim_blend(moby, 0xD, 0, 0);
            *(vu0_v4 *)&moby->position = ((LevelSplinesData *)level_splines[pvars->level_spline_index])->unk_10;
            moby_set_state(moby, 1, 0);
            pvars->unk_338 = one;
        } else {
            armed_walker_anim_blend(moby, 0xD, 0, 0);
            moby_set_state(moby, 1, 0);
            pvars->unk_338 = one;
        }
    } else {
        moby_set_state(moby, 1, 0);
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        moby_anim_blend(&pvars->held_moby->bsphere, 0, 0, 0);
    }
    if (pvars->unk_33C != 0) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        pvars->held_moby->mode_flags |= 0x41;
        pvars->held_moby->mode_flags &= 0xEFFF;
        pvars->held_moby->collision = 0;
        moby_sounds_stop(&pvars->held_moby->bsphere, 1);
        moby_set_state(moby, 0x1D, 4);
    }
    return 0;
}
/* localdecomp:end func_L10_003B8A80 */

LINKER_REMNANT("asm/levels", func_L10_003B8EC0);

/* localdecomp:start func_L10_003B8ED0 */
void moby_remove(void *);
void moby_killed(void *, s32, s32);

/* Removes the enemy's weapon moby. Unless skip_kill is set, an enemy with no health left is also
   reported as killed. */
void armed_walker_remove_weapon(struct Moby *moby, s32 skip_kill) {
    s32 weapon;
    struct ArmedWalkerVars *pvars;

    pvars = moby->pvar;
    weapon = (s32)pvars->held_moby;
    if (weapon != 0) {
        moby_remove((void *)weapon);
        pvars->held_moby = 0;
    }
    if (((pvars->damage.health) <= 0.0f) && (skip_kill == 0)) {
        moby_killed(moby, 0, 3);
    }
}
/* localdecomp:end func_L10_003B8ED0 */

/* localdecomp:start func_L10_003B8F50 */
extern void timer_tick(void *);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);

/* Ticks the armed enemy's two timers in pvars, counts the frames spent in the current state
   (saturating) and updates the joint layer at pvars+0x240. */
void armed_walker_tick(struct Moby *moby) {
    struct ArmedWalkerVars *pvars = moby->pvar;
    u16 state_frames;

    timer_tick(pvars->unk_2D0);
    timer_tick_short(pvars->unk_2D4);
    state_frames = moby->state_time;
    if (state_frames <= 0xFFFEu) {
        moby->state_time = state_frames + 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars->layer, 1, 1, 2.5f);
}
/* localdecomp:end func_L10_003B8F50 */
