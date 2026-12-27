#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/obani_moons_records.h"
#include "structs/sound.h"
#include "structs/globals_movie.h"
#include "structs/cutscene.h"
#include "structs/particle.h"
#include "structs/enemy.h"


/* localdecomp:start func_L11_003AE1B0 */
extern s32 game_mode_obani;
extern u8 cutscene_joint_scale_enabled;
extern CutscenePlayback cutscene_scene;
extern u8 cutscene_joint_layer_obani;
extern u8 cutscene_joint_layer_hooked_obani;
extern f32 cutscene_joint_scale_x_obani;
extern f32 cutscene_joint_scale_y_obani;
extern f32 cutscene_joint_scale_z_obani;
extern void joint_layer_hook(struct Moby *, s32, u8 *);

/* In a cutscene with `cutscene_joint_scale_enabled` set (probably the big-head cheat), scales joint 0 of the scene's
   mobys of the same class as this one to 2.75. */
void cutscene_joint_scale_by_class_obani(struct Moby *moby) {
    struct Moby *actor;
    s32 i;

    if (game_mode_obani == 2) {
        if (cutscene_joint_scale_enabled != 0) {
            for (i = 0; i < cutscene_scene.actor_count; i++) {
                actor = ((u32 **)&cutscene_scene.actors[0])[i];
                if (actor->oclass == moby->oclass) {
                    if (cutscene_joint_layer_hooked_obani == 0) {
                        joint_layer_hook(actor, 0, &cutscene_joint_layer_obani);
                        cutscene_joint_scale_x_obani = 2.75f;
                        cutscene_joint_scale_y_obani = 2.75f;
                        cutscene_joint_scale_z_obani = 2.75f;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L11_003AE1B0 */

/* localdecomp:start func_L11_003AE290 */
extern u8 cheat_big_clank;

extern u8 D_001D5545;
extern struct Hero hero;
extern vu0_v4 coll_hit_point_obani;
extern u8 *moby_array;
extern u8 game_cameras[];
extern s32 game_mode_in_cutscene(void);
extern void cutscene_joint_scale_by_class_obani(struct Moby *);
extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_set_triggered(void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 timer_tick(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 rand_range(f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_length(void *);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec_length_xy(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void moby_ground_probe(void *);

/*
 * Update of a standing character that watches Ratchet: it snaps to the ground, then turns two
 * joints towards him while he is close and in front, or towards a random nearby point otherwise,
 * and plays its second sequence every so often. When Ratchet is within 100 units and the hero word
 * is set, it triggers the moby named at pvar +0x120. Hidden during cutscenes.
 */
void obani_look_at_hero_npc_update(struct Moby *moby)
{
    struct ObaniLookAtHeroNpcVars *vars = moby->pvar;
    vu0_v4 target;
    vu0_v4 eye;
    vu0_v4 to_target;
    vu0_v4 u0;
    vu0_v4 probe_top;
    vu0_v4 probe_bottom;
    vu0_v4 gravity_dir;
    vu0_v4 aligned_dir;
    vu0_v4 u1[2];
    s32 track_target;
    f32 gain, damping, glance_distance, glance_pitch;

    if (game_mode_obani == 2) {
        moby->in_view = 0;
        moby->mode_flags |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        moby->in_view = 1;
        moby->mode_flags &= 0xFFFE;
    }
    cutscene_joint_scale_by_class_obani(moby);
    switch (moby->state) {
    case 0: {
        vu0_q qa, qb, qp;
        gravity_direction(&moby->position, &target, 0);
        matrix_align_to_down(moby->matrix, &target, &eye);
        vec_set_length(&probe_top, &moby->matrix[2], 0.5f);
        vec_set_length(&probe_bottom, &moby->matrix[2], -4.0f);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(moby->position));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(probe_top));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qp));
        __asm__("sqc2 %1, %0" : "=m"(probe_top) : "j"(qa));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(probe_bottom));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qp));
        __asm__("sqc2 %1, %0" : "=m"(probe_bottom) : "j"(qb));
        if (coll_line(&probe_top, &probe_bottom, 2, (s32)moby, 0) != 0) {
            moby->position = coll_hit_point_obani;
            gravity_direction(&moby->position, &gravity_dir, 0);
            matrix_align_to_down(moby->matrix, &gravity_dir, &aligned_dir);
        }
        moby_set_state(moby, 1, -1);
        if (D_001D5545 != 0) {
            moby_remove(moby);
            return;
        }
        break;
    }
    case 1:
        if (vec_distance_squared(&moby->position, &hero.pos) < 100.0f) {
            if (hero.ground_frames != 0) {
                moby_set_triggered(moby_array + (vars->moby_index << 8), 1);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    }
    if (moby->state != 0) {
        if (moby->cur_seq == 0 && timer_tick(&vars->timer_11C) != 0) {
            vars->timer_11C = (s32)((rand_range(1200.0f, 2400.0f) * 5.0f + 2.0f) / 6.0f);
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        } else if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
    }
    gain = 0.02f;
    damping = 0.3f;
    track_target = 0;
    if (moby->cur_seq == 0) {
        f32 angle;
        track_target = 1;
        if (vec_distance_xy(&moby->position, &hero.pos) < 8.0f) {
            angle = fast_atan2(hero.pickup_point.x - moby->position.x, hero.pickup_point.y - moby->position.y);
            angle = angle_between(moby->rotation.z, angle);
            if (angle < 1.5707964f) {
                if (0.01f < vec_length(&hero.vel)) {
                    vars->timer_114 = 100;
                } else {
                    timer_tick(&vars->timer_114);
                }
            } else {
                goto z;
            }
        } else {
z:
            if (vars->timer_114 != 0) {
                vars->timer_114 = 0;
                *(vu0_q *)&vars->target = *(vu0_q *)&hero.pickup_point;
            }
        }
        if (timer_tick(&vars->timer_118) != 0) {
            glance_distance = 6.0f;
            vars->timer_118 = (s32)((rand_range(180.0f, 300.0f) * 5.0f + 2.0f) / glance_distance);
            angle = angle_add(moby->rotation.z, rand_range(-90.0f, 90.0f) * 0.017453292f);
            glance_pitch = rand_range(0.0f, 30.0f) * 0.017453292f;
            dir_from_angles(&vars->target, glance_distance, angle, glance_pitch);
            {
                vu0_q qa, qb, qr;
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(vars->target));
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(moby->position));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                __asm__("sqc2 %1, %0" : "=m"(vars->target) : "j"(qr));
            }
        }
        if (vars->timer_114 != 0) {
            gain = 0.04f;
            damping = 0.3f;
            *(vu0_q *)&target = *(vu0_q *)&hero.pickup_point;
        } else {
            target = vars->target;
        }
    }
    if (track_target != 0) {
        f32 angle, tilt;
        eye = moby->position;
        eye.z += 2.0f;
        vec_sub_ab(&to_target, &target, &eye);
        angle = angle_sub(fast_atan2(to_target.x, to_target.y), moby->rotation.z);
        tilt = -fast_atan2(vec_length_xy(&to_target), to_target.z);
        if (1.5707964f < angle) {
            angle = 1.5707964f;
        } else if (angle < -1.5707964f) {
            angle = -1.5707964f;
        }
        if (0.5235988f < tilt) {
            tilt = 0.5235988f;
        } else if (tilt < -0.5235988f) {
            tilt = -0.5235988f;
        }
        vars->layer_0.target.y = tilt;
        vars->layer_0.target.z = angle * 0.6f;
        vars->layer_80.target.z = angle * 0.4f;
    }
    if ((&cheat_big_clank)[1] != 0) {
        vars->layer_0.factor = 2.75f;
    }
    joint_layer_drive(moby, vars, 0, gain * 1.44f, damping * 1.44f);
    joint_layer_drive(moby, &vars->layer_80, 1, gain * 1.44f, damping * 1.44f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(game_cameras, &moby->position) < 1024.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 30;
        }
    }
}
/* localdecomp:end func_L11_003AE290 */

/* localdecomp:start func_L11_003AE938 */
__asm__(".extern D_L11_001DE138, 4");
__asm__(".extern D_L11_001DE13C, 4");
__asm__(".extern D_L11_001DE140, 4");
__asm__(".extern D_L11_001DE144, 4");
__asm__(".extern D_L11_001DE148, 4");
__asm__(".extern D_L11_001DE14C, 4");
__asm__(".extern D_L11_001DE150, 4");
extern s32 D_L11_001DE138;
extern s32 D_L11_001DE13C;
extern f32 obani_force_field_scale_x;
extern f32 obani_force_field_scale_y;
extern f32 obani_force_field_scale_z;
extern f32 obani_force_field_scroll;
extern f32 obani_force_field_scroll_speed;
extern void vec_scale(void *, void *, f32);
extern void fx_ring_fan(void *, s32, s32, f32, s32, s32);

/* Draw callback of the force field: draws a textured dome around the moby, its axes scaled and
   its alpha taken from pvar +0xC, and scrolls the texture. */
void obani_force_field_draw(struct Moby *moby)
{
    vu0_q matrix[4];
    vu0_q position;
    struct ObaniForceFieldVars *vars;
    f32 scroll;

    position = *(vu0_q *)&moby->position;
    matrix[0] = *(vu0_q *)&moby->matrix[0];
    matrix[1] = *(vu0_q *)&moby->matrix[1];
    matrix[2] = *(vu0_q *)&moby->matrix[2];
    matrix[3] = position;
    vars = moby->pvar;
    vec_scale(&matrix[0], &matrix[0], obani_force_field_scale_x);
    vec_scale(&matrix[1], &matrix[1], obani_force_field_scale_y);
    vec_scale(&matrix[2], &matrix[2], obani_force_field_scale_z);
    scroll = obani_force_field_scroll + obani_force_field_scroll_speed * 1.2f;
    obani_force_field_scroll = scroll;
    if (1.0f < scroll) {
        obani_force_field_scroll = scroll - 1.0f;
    }
    fx_ring_fan(matrix, D_L11_001DE138, (vars->unk_0C << 24) | 0x20AF20, obani_force_field_scroll, D_L11_001DE13C, 1);
}
/* localdecomp:end func_L11_003AE938 */

/* localdecomp:start func_L11_003AEA18 */
extern s32 level_current;
extern u8 progress_flags[];
extern u8 sound_slots_base[];
extern u8 story_flags[];
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern s32 moby_is_triggered(void *);
extern void objectives_refresh_all(void *);
extern void draw_callback3_add(void (*)(u8 *), void *);
extern void obani_force_field_draw(struct Moby *);

/* Update of a force field dome: keeps its loop sound playing until the moby named at pvar +4 is
   triggered, then plays the switch-off sound, refreshes the objectives the first time, fades out
   and deletes itself. It deletes itself at once if its progress flag is already set. */
void obani_force_field_update(struct Moby *moby)
{
    struct ObaniForceFieldVars *vars = moby->pvar;
    vu0_v4 axes[4];
    s32 slot;
    struct SoundSlot *sound_slot;

    if (moby->state == 0) {
        moby->mode_flags |= 0x141;
        gravity_direction(&moby->position, axes, 0);
        matrix_align_to_down(moby->matrix, &axes[0], &axes[1]);
        moby->state = 1;
        if (progress_flags[moby->mission + level_current * 16] & 0x80) {
            goto kill;
        }
        if (vars->unk_08 == -1) {
            goto spawn;
        }
        sound_slot = sound_slots_base + (vars->unk_08 << 7);
        if (sound_slot->owner != moby || sound_slot->state == 0) {
spawn:
            vars->unk_08 = moby_play_sound(0, 4, moby);
        }
        vars->unk_0C = 0xFF;
    }
    if (moby->state == 1) {
        if (moby_is_triggered(moby_array + (vars->moby_index << 8)) != 0) {
            slot = vars->unk_08;
            if (slot != -1) {
                sound_slot = sound_slots_base + (slot << 7);
                if (sound_slot->owner == moby && sound_slot->state != 0) {
                    sound_stop(slot);
                }
            }
            vars->unk_08 = -1;
            moby_play_sound(1, 0, moby);
            if (story_flags[0x21] == 0) {
                story_flags[0x21] = 1;
                objectives_refresh_all(moby);
            }
            moby_set_state(moby, 2, -1);
        }
    }
    if (moby->state == 2) {
        vars->unk_0C -= 2;
        if (vars->unk_0C < 0) {
kill:
            moby_remove(moby);
            return;
        }
    }
    draw_callback3_add(obani_force_field_draw, moby);
}
/* localdecomp:end func_L11_003AEA18 */

/* localdecomp:start func_L11_003AEBE8 */
extern s32 trooper_shot_arc_slots[12] __attribute__((section(".sdata")));
__asm__(".extern D_L11_001DE160, 4");
extern s32 trooper_shot_life_frames;
extern struct Moby *moby_spawn(s32, s32);
extern void moby_gravity_up(void *, void *, s32);
extern s32 projectile_curve_acquire(void *, s32, s32, f32, f32, f32);
extern void obani_trooper_shot_build_arc(struct Moby *);

/* Spawns the Obani Trooper's shot (class 0x1C55) at pos, moved onto any surface found within 3
   units along the up axis, with the given velocity and owner. Takes one of the 12 arc buffers
   and returns the shot, or 0 if no moby slot is free. */
struct Moby *obani_trooper_fire(vu0_v4 *pos, s32 owner, vu0_v4 *velocity)
{
    vu0_v4 velocity_copy[2];
    vu0_v4 up;
    vu0_v4 probe_top;
    vu0_v4 probe_bottom;
    struct Moby *shot;
    struct ObaniTrooperFireVars *vars;
    s32 i;

    velocity_copy[0] = *velocity;
    shot = moby_spawn(0x1C55, 0x80);
    if (shot != 0) {
        *(s32 *)&shot->parent = owner;
        shot->update_dist = 0xFF;
        shot->draw_dist = 0xFF;
        shot->in_view = 1;
        shot->state = 0;
        vars = shot->pvar;
        shot->position = *pos;
        moby_gravity_up(shot, &up, 1);
        vec_set_length(&probe_top, &up, 3.0f);
        vec_set_length(&probe_bottom, &up, -3.0f);
        vec_add_ba(&probe_top, &probe_top, &shot->position);
        vec_add_ab(&probe_bottom, &probe_bottom, &shot->position);
        if (coll_line(&probe_top, &probe_bottom, 2, (s32)shot->parent, 0) != 0) {
            shot->position = coll_hit_point_obani;
            vec_set_length(&probe_top, &up, 0.75f);
            vec_add_ab(&shot->position, &shot->position, &probe_top);
        }
        vars->unk_14 = (trooper_shot_life_frames * 5 + 2) / 6;
        vars->unk_00 = velocity_copy[0];
        vars->curve = projectile_curve_acquire(shot, 0, 6, 1.0f, 1.0f, 1.0f);
        shot->state = 0;
        vars->unk_18 = 0;
        obani_trooper_shot_build_arc(shot);
        vars->unk_2C = 4;
        for (i = 0; i < 12; i++) {
            if (trooper_shot_arc_slots[i] == 0) {
                trooper_shot_arc_slots[i] = 1;
                vars->unk_40 = i;
                break;
            }
        }
    }
    return shot;
}
/* localdecomp:end func_L11_003AEBE8 */

/* localdecomp:start func_L11_003AEDE8 */
extern void projectile_curve_update(s32, void *, s32);
extern void projectile_curve_release(s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 vec3_cross(void *, void *, void *);
extern struct DamageRecord *moby_damage_record(s32);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void obani_trooper_shot_animate_arc(struct Moby *);
extern void obani_trooper_shot_draw_arc(struct Moby *);
extern void obani_trooper_shot_draw_glows(struct Moby *);
extern void draw_callback2_add(void *, void *);

/* Update of the Obani Trooper's shot: moves it, keeps its sound playing and damages whatever
   crosses the line between its two ends, which spread apart up to 1.5 units each side. Rebuilds
   the electric arc when the last one runs out, and deletes the shot when its life ends. */
void obani_trooper_shot_update(struct Moby *moby)
{
    struct ObaniTrooperShotVars *vars = moby->pvar;
    vu0_v4 up;
    vu0_v4 side;
    vu0_v4 left_end;
    vu0_v4 right_end;
    s32 slot;
    struct SoundSlot *sound_slot;
    struct DamageRecord *record;
    f32 damage;
    f32 half_width;

    projectile_curve_update(vars->curve_record, vars, 0);
    vec_add_ab(&moby->position, &moby->position, vars);
    if (timer_tick(vars->unk_14) != 0) {
        projectile_curve_release(vars->curve_record);
        trooper_shot_arc_slots[vars->arc_slot] = 0;
        slot = vars->sound_slot;
        if (slot != -1) {
            sound_slot = sound_slots_base + (slot << 7);
            if (sound_slot->owner == moby && sound_slot->state != 0) {
                sound_stop(slot);
            }
        }
        vars->sound_slot = -1;
        moby_remove(moby);
        return;
    }
    if (vars->sound_slot == -1) {
        goto spawn;
    }
    sound_slot = sound_slots_base + (vars->sound_slot << 7);
    if (sound_slot->owner != moby || sound_slot->state == 0) {
spawn:
        vars->sound_slot = class_sound_play(7, 4, moby, 0x1BF6);
    }
    damage = 1.0f;
    moby_gravity_up(moby, &up, 1);
    vec3_cross(&side, &up, vars);
    vec_set_length(&left_end, &side, vars->half_width);
    vec_add_ba(&left_end, &left_end, &moby->position);
    vec_set_length(&right_end, &side, -vars->half_width);
    vec_add_ab(&right_end, &right_end, &moby->position);
    record = moby_damage_record((s32)moby->parent);
    if (record != 0) {
        damage = (f32)record->damage;
    }
    coll_line_damage(moby, &left_end, &right_end, 1, 0, 1, 0, damage, 0.0f);
    if (vars->arc_frames_left == 0) {
        vars->unk_2C = 4;
        obani_trooper_shot_build_arc(moby);
    }
    obani_trooper_shot_animate_arc(moby);
    draw_callback2_add(obani_trooper_shot_draw_arc, moby);
    draw_callback2_add(obani_trooper_shot_draw_glows, moby);
    half_width = vars->half_width + 0.040000003f;
    vars->half_width = half_width;
    if (1.5f < half_width) {
        vars->half_width = 1.5f;
    }
}
/* localdecomp:end func_L11_003AEDE8 */

/* localdecomp:start func_L11_003AF058 */
extern u8 zero_vector;
extern u8 *D_L11_0021E6C8[];
extern void rand_direction(void *, f32, f32);
extern void particle_spawn_ray(void *, void *, s32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Draw callback of the trooper's shot: at each end of the arc spawns a short spark ray and, at
   random, glow particles. */
void obani_trooper_shot_draw_glows(struct Moby *moby)
{
    struct ObaniTrooperShotVars *vars = moby->pvar;
    vu0_v4 up;
    vu0_v4 side;
    vu0_v4 left_end;
    vu0_v4 right_end;
    vu0_v4 point;
    vu0_v4 spark_start;
    vu0_v4 spark_tail;
    f32 size;
    struct Particle *particle;

    moby_gravity_up(moby, &up, 1);
    vec3_cross(&side, &up, vars);
    vec_set_length(&left_end, &side, vars->half_width);
    vec_add_ab(&left_end, &left_end, &moby->position);
    vec_set_length(&right_end, &side, -vars->half_width);
    vec_add_ab(&right_end, &right_end, &moby->position);
    point = left_end;
    rand_direction(&spark_start, 0.025f, 0.15f);
    vec_add_ba(&spark_start, &spark_start, &point);
    vec_sub_ab(&spark_tail, &point, &spark_start);
    vec_set_length(&spark_tail, &spark_tail, 0.015000001f);
    particle_spawn_ray(&spark_start, &spark_tail, 6, 1.0f);
    size = (rand_range_signed(0.0f, 0.15f) + 0.75f) * 210000.0f;
    if (rand_below(2) != 0) {
        particle = particle_spawn_ember(&point, &zero_vector, 6, 6, 0x904020, (s32)rand_range_signed(1.0f, -1.0f), size * 3.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle->texture = D_L11_0021E6C8[0][1];
        }
    }
    point.x += rand_range_signed(0.0f, 0.04f);
    point.y += rand_range_signed(0.0f, 0.04f);
    point.z += rand_range_signed(0.0f, 0.04f);
    if (rand_below(2) != 0) {
        particle = particle_spawn_ember(&point, &zero_vector, 6, 0x6F, 0x804020, (s32)rand_range_signed(1.0f, -1.0f), size * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle->blend = rand_below(2) != 0 ? 0x48 : 0x44;
            particle->texture = D_L11_0021E6C8[0][0];
        }
        particle = particle_spawn_ember(&point, &zero_vector, 6, 0x6F, 0x802080, (s32)rand_range_signed(1.0f, -1.0f), size * 1.25f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle->blend = rand_below(2) != 0 ? 0x48 : 0x44;
            particle->texture = D_L11_0021E6C8[0][0];
        }
    }
    point = right_end;
    rand_direction(&spark_start, 0.025f, 0.15f);
    vec_add_ba(&spark_start, &spark_start, &point);
    vec_sub_ab(&spark_tail, &point, &spark_start);
    vec_set_length(&spark_tail, &spark_tail, 0.015000001f);
    particle_spawn_ray(&spark_start, &spark_tail, 6, 1.0f);
    size = (rand_range_signed(0.0f, 0.15f) + 0.75f) * 210000.0f;
    if (rand_below(2) != 0) {
        particle = particle_spawn_ember(&point, &zero_vector, 6, 6, 0x904020, (s32)rand_range_signed(1.0f, -1.0f), size * 3.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle->texture = D_L11_0021E6C8[0][1];
        }
    }
    point.x += rand_range_signed(0.0f, 0.04f);
    point.y += rand_range_signed(0.0f, 0.04f);
    point.z += rand_range_signed(0.0f, 0.04f);
    if (rand_below(2) != 0) {
        particle = particle_spawn_ember(&point, &zero_vector, 6, 0x6F, 0x804020, (s32)rand_range_signed(1.0f, -1.0f), size * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle->blend = rand_below(2) != 0 ? 0x48 : 0x44;
            particle->texture = D_L11_0021E6C8[0][0];
        }
        particle = particle_spawn_ember(&point, &zero_vector, 6, 0x6F, 0x802080, (s32)rand_range_signed(1.0f, -1.0f), size * 1.25f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle->blend = rand_below(2) != 0 ? 0x48 : 0x44;
            particle->texture = D_L11_0021E6C8[0][0];
        }
    }
}
/* localdecomp:end func_L11_003AF058 */

/* localdecomp:start func_L11_003AF6B8 */

__asm__(".extern D_L11_001DE1E0, 4");
__asm__(".extern D_L11_001DE1E4, 4");
__asm__(".extern D_L11_001DE1B8, 4");
__asm__(".extern D_L11_001DE1BC, 4");
__asm__(".extern D_L11_001DE1D0, 4");
extern s32 trooper_arc_min_life_frames;
extern s32 trooper_arc_max_life_frames;
extern f32 trooper_arc_point_jitter;
extern f32 trooper_arc_drift_speed;
extern f32 D_L11_001DE1D0;
extern vu0_v4 trooper_arc_points[][32];
extern vu0_v4 trooper_arc_point_velocities[][32];
extern vu0_v4 trooper_arc_branch_points[][4][4];
extern vu0_v4 trooper_arc_branch_velocities[][4][4];
extern u8 camera_position[];
extern s32 rand_int(s32, s32);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 rand_angle();
extern void matrix_from_angles(void *, void *);
extern void matrix_to_angles(void *, void *);
extern void vec4_transform(void *, void *, void *);

static __inline__ void vcopy_3AF6B8(vu0_v4 *d, vu0_v4 *s)
{
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Builds a new electric arc for the shot: 32 jittered points and their drift velocities,
   smoothed with their neighbors, and four short side branches off random points, then sets how
   many frames the arc lasts and the angles of its frame. */
void obani_trooper_shot_build_arc(struct Moby *moby)
{
    vu0_v4 points[32];
    vu0_v4 drifts[32];
    vu0_v4 tmp;
    vu0_v4 jitter;
    vu0_v4 basis[4];
    vu0_v4 point;
    struct ObaniTrooperShotVars *vars;
    s32 arc_life;
    s32 min_life;
    s32 max_life;
    f32 length;
    f32 offset;
    s32 i;
    s32 p;
    s32 q;
    s32 j;
    s32 jj;
    s32 root;
    s32 kk;
    vu0_q row;

    min_life = (trooper_arc_min_life_frames * 5 + 2) / 6;
    max_life = (trooper_arc_max_life_frames * 5 + 2) / 6;
    moby->position.w = 1.0f;
    vars = moby->pvar;
    arc_life = rand_int(min_life, max_life);
    vars->arc_frames_left = arc_life;
    vars->arc_life = arc_life;
    length = rand_range(vars->half_width * 1.9f, vars->half_width * 2.1f);
    for (i = 0; i < 32; i++) {
        offset = (f32)i / 31.0f;
        offset = (0.5f - offset) * length;
        if (i < 3 || i > 28) {
            qzero(&points[i]);
            qzero(&drifts[i]);
        } else {
            vec_random_direction_length(&points[i], 0.0f, trooper_arc_point_jitter);
            vec_random_direction_length(&drifts[i], 0.0f, trooper_arc_drift_speed * 0.0200000014f);
        }
        points[i].w = 1.0f;
        points[i].y += offset;
    }
    for (p = 0; p < 32; p++) {
        if (p == 0 || p == 31) {
            vcopy_3AF6B8(&trooper_arc_points[vars->arc_slot][p], &points[p]);
            vcopy_3AF6B8(&trooper_arc_point_velocities[vars->arc_slot][p], &drifts[p]);
        } else {
            vec_add_ab(&tmp, &points[p - 1], &points[p]);
            vec_add_ba(&tmp, &tmp, &points[p + 1]);
            vec_scale(&trooper_arc_points[vars->arc_slot][p], &tmp, 0.333f);
            vec_add_ba(&tmp, &drifts[p - 1], &drifts[p]);
            vec_add_ba(&tmp, &tmp, &drifts[p + 1]);
            vec_scale(&trooper_arc_point_velocities[vars->arc_slot][p], &tmp, 0.333f);
        }
    }
    for (q = 0; q < 4; q++) {
        vec_random_direction_length(&tmp, trooper_arc_point_jitter, trooper_arc_point_jitter);
        root = (s32)rand_range((f32)q * 6.0f, (f32)(q + 1) * 6.0f) + 4;
        (vars->roots)[q] = root;
        vcopy_3AF6B8(&trooper_arc_branch_points[vars->arc_slot][0][q], &trooper_arc_points[vars->arc_slot][root]);
        vcopy_3AF6B8(&trooper_arc_branch_velocities[vars->arc_slot][0][q], &trooper_arc_point_velocities[vars->arc_slot][root]);
        for (j = 1; j < 4; j++) {
            vec_random_direction_length(&jitter, 0.1f, 0.1f);
            vec_random_direction_length(&trooper_arc_branch_velocities[vars->arc_slot][j][q], 0.0f, trooper_arc_drift_speed * 0.0200000014f);
            vec_add_ba(&trooper_arc_branch_points[vars->arc_slot][j][q], &trooper_arc_branch_points[vars->arc_slot][j - 1][q], &tmp);
            vec_add_ba(&trooper_arc_branch_points[vars->arc_slot][j][q], &trooper_arc_branch_points[vars->arc_slot][j][q], &jitter);
        }
    }
    if (vec_distance_xy(&moby->position, camera_position) >= 4.0f) {
        vars->rotation_z = moby->rotation.z;
        vars->rotation_y = moby->rotation.y;
        vars->rotation_y += rand_range_signed(0.0f, 30.0f) * 0.017453292f;
        vars->angle = rand_angle();
        matrix_from_angles(basis, &vars->angle);
        row = *(vu0_q *)&vars->pos;
        *(vu0_q *)&basis[0] = row;
        moby_gravity_up(moby, &tmp, 1);
        row = *(vu0_q *)&tmp;
        *(vu0_q *)&basis[2] = row;
        vec3_cross(&basis[1], &basis[0], &basis[2]);
        vec_set_length(&basis[0], &basis[0], 1.0f);
        vec_set_length(&basis[1], &basis[1], 1.0f);
        vec_set_length(&basis[2], &basis[2], 1.0f);
        row = *(vu0_q *)&moby->position;
        *(vu0_q *)&basis[3] = row;
        matrix_to_angles(basis, &vars->angle);
        /* The points transformed in these two loops are not used afterwards. */
        for (kk = 0; kk < 32; kk += 8) {
            vec4_transform(&jitter, &trooper_arc_points[vars->arc_slot][kk], basis);
            vcopy_3AF6B8(&point, &trooper_arc_point_velocities[vars->arc_slot][kk]);
            point.w = D_L11_001DE1D0;
            rand_below(2);
        }
        for (jj = 0; jj < 2; jj++) {
            vec4_transform(&point, &trooper_arc_branch_points[vars->arc_slot][3][jj], basis);
            vcopy_3AF6B8(&jitter, &trooper_arc_branch_velocities[vars->arc_slot][3][jj]);
            jitter.w = D_L11_001DE1D0;
            rand_below(2);
        }
    }
}
/* localdecomp:end func_L11_003AF6B8 */

/* localdecomp:start func_L11_003AFD48 */
extern s32 trooper_arc_color_start;
extern s32 trooper_arc_color_middle;
extern s32 trooper_arc_color_end;
extern s32 trooper_arc_middle_frames;
extern s32 trooper_arc_fade_end_frames;
__asm__(".extern D_L11_001DE188, 4");
__asm__(".extern D_L11_001DE18C, 4");
__asm__(".extern D_L11_001DE190, 4");
__asm__(".extern D_L11_001DE1E8, 4");
__asm__(".extern D_L11_001DE1EC, 4");
extern s32 colour_lerp(s32, s32, f32);

/* Animates the arc: while it has frames left, drifts the inner points and the branches and keeps
   each branch attached to its root. Sets the arc's color from the time left, fading through
   three colors to nothing. */
void obani_trooper_shot_animate_arc(struct Moby *moby)
{
    struct ObaniTrooperShotVars *vars = moby->pvar;
    s32 i, j, k;

    if (vars->arc_frames_left != 0) {
        vars->arc_frames_left--;
        for (i = 4; i < 27; i++) {
            vec_add_ab(&trooper_arc_points[vars->arc_slot][i], &trooper_arc_points[vars->arc_slot][i], &trooper_arc_point_velocities[vars->arc_slot][i]);
        }
        for (j = 0; j < 4.0f; j++) {
            for (k = 1; k < 4; k++) {
                vec_add_ab(&trooper_arc_branch_points[vars->arc_slot][k][j], &trooper_arc_branch_points[vars->arc_slot][k][j], &trooper_arc_branch_velocities[vars->arc_slot][k][j]);
            }
        }
        for (i = 0; i < 4; i++) {
            *(vu0_q *)&trooper_arc_branch_points[vars->arc_slot][0][i] = *(vu0_q *)&trooper_arc_points[vars->arc_slot][(vars->roots)[i]];
        }
    }
    if (vars->arc_frames_left > trooper_arc_middle_frames) {
        vars->color = colour_lerp(trooper_arc_color_middle, trooper_arc_color_start, (f32)(vars->arc_frames_left - trooper_arc_middle_frames) / (f32)(vars->arc_life - trooper_arc_middle_frames));
    } else if (vars->arc_frames_left > trooper_arc_fade_end_frames) {
        vars->color = colour_lerp(trooper_arc_color_end, trooper_arc_color_middle, (f32)(vars->arc_frames_left - trooper_arc_fade_end_frames) / (f32)(trooper_arc_middle_frames - trooper_arc_fade_end_frames));
    } else {
        vars->color = 0;
    }
}
/* localdecomp:end func_L11_003AFD48 */

/* localdecomp:start func_L11_003AFF60 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4];
    s32 c[4];
    Vec2f uvs[4];
    long g0;
    long texture;
    long g2;
    long blend;
} ArcRibbonQuad;
__asm__(".extern D_L11_001DE174_003AFF60, 4");
__asm__(".extern D_L11_001DE178_003AFF60, 4");
__asm__(".extern D_L11_001DE17C_003AFF60, 4");
__asm__(".extern D_L11_001DE180_003AFF60, 4");
__asm__(".extern D_L11_001DE184, 4");
__asm__(".extern D_L11_001DE198, 4");
extern s32 D_L11_001DE174_003AFF60;
extern s32 D_L11_001DE178_003AFF60;
extern s32 D_L11_001DE17C_003AFF60;
extern s32 D_L11_001DE180_003AFF60;
extern s32 trooper_arc_alpha_d;
extern Vec2f trooper_arc_corner_uvs[] __attribute__((section(".sdata")));
extern void matrix_transpose_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern long fx_tex0(s32);
extern void fx_quad_draw(void *, void *, s32);

static __inline__ void vcopy_3AFF60(vu0_v4 *d, vu0_v4 *s)
{
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Draw callback of the arc: draws the main line and its four branches as narrow textured ribbons
   turned towards the camera. */
void obani_trooper_shot_draw_arc(struct Moby *moby)
{
    struct ObaniTrooperShotVars *vars = moby->pvar;
    ArcRibbonQuad quads[3];
    vu0_v4 matrix[4];
    vu0_v4 inverse[4];
    vu0_v4 camera_local;
    vu0_v4 prev_width;
    vu0_v4 width;
    vu0_v4 to_camera;
    vu0_v4 along;
    Vec2f *uvs;
    u8 *roots;
    long texture;
    long blend;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 root;
    s32 corner;
    s32 u;
    s32 lo = 0;

    matrix_from_angles(matrix, &vars->angle);
    matrix_transpose_rotation(inverse, matrix);
    matrix[3] = moby->position;
    vec_sub_ba(&camera_local, camera_position, &moby->position);
    vec_rotate_by_matrix(&camera_local, &camera_local, inverse);
    texture = fx_tex0(D_L11_001DE174_003AFF60);
    uvs = quads[0].uvs;
    blend = D_L11_001DE178_003AFF60 | ((long)D_L11_001DE17C_003AFF60 << 2) |
         ((long)D_L11_001DE180_003AFF60 << 4) | ((long)trooper_arc_alpha_d << 6) | 0x8000000000L;
    quads[0].g2 = quads[1].g2 = quads[2].g2 = 0xFF9000000260L;
    quads[0].texture = quads[1].texture = quads[2].texture = texture;
    quads[0].g0 = quads[1].g0 = quads[2].g0 = 0;
    quads[0].blend = quads[1].blend = quads[2].blend = blend;
    for (corner = 0; corner < 4; corner++) {
        quads[0].uvs[corner].y = quads[1].uvs[corner].y = quads[2].uvs[corner].y = trooper_arc_corner_uvs[corner].y;
        quads[0].c[corner] = quads[1].c[corner] = quads[2].c[corner] = vars->color;
    }
    qzero(&width);
    roots = vars->roots;
    for (i = 0; i < 0x1F; i++) {
        prev_width = width;
        if (i < 0x1E) {
            vec_sub_ab(&along, &trooper_arc_points[vars->arc_slot][i], &trooper_arc_points[vars->arc_slot][i + 2]);
            vec_sub_ba(&to_camera, &trooper_arc_points[vars->arc_slot][i + 1], &camera_local);
            vec3_cross(&width, &to_camera, &along);
            vec_set_length(&width, &width, 0.1f);
        } else {
            qzero(&width);
        }
        for (j = 0; j < 4; j++) {
            if (j < 2) {
                vcopy_3AFF60(&quads[0].v[j], &trooper_arc_points[vars->arc_slot][i]);
                if (j & 1) {
                    vec_add_ab(&quads[0].v[j], &quads[0].v[j], &prev_width);
                } else {
                    vec_sub_ab(&quads[0].v[j], &quads[0].v[j], &prev_width);
                }
            } else {
                vcopy_3AFF60(&quads[0].v[j], &trooper_arc_points[vars->arc_slot][i + 1]);
                if (j & 1) {
                    vec_add_ab(&quads[0].v[j], &quads[0].v[j], &width);
                } else {
                    vec_sub_ab(&quads[0].v[j], &quads[0].v[j], &width);
                }
            }
            uvs[j].x = trooper_arc_corner_uvs[j].x + (f32)(i % 4) * 0.25f;
        }
        fx_quad_draw(&quads[0], matrix, 0);
    }
    for (n = 0; n < 4; n++) {
        qzero(&width);
        root = roots[n];
        if (root < 0x1F && root >= lo) {
            for (k = 0; k < 3; k++) {
                prev_width = width;
                if (k < 2) {
                    vec_sub_ba(&along, &trooper_arc_branch_points[vars->arc_slot][k][n], &trooper_arc_branch_points[vars->arc_slot][k + 2][n]);
                    vec_sub_ba(&to_camera, &trooper_arc_branch_points[vars->arc_slot][k + 1][n], &camera_local);
                    vec3_cross(&width, &to_camera, &along);
                    vec_set_length(&width, &width, 0.1f);
                } else {
                    qzero(&width);
                }
                if (k == 0) {
                    prev_width = width;
                }
                for (u = 0; u < 4; u++) {
                    if (u < 2) {
                        vcopy_3AFF60(&quads[0].v[u], &trooper_arc_branch_points[vars->arc_slot][k][n]);
                        if (u & 1) {
                            vec_add_ab(&quads[0].v[u], &quads[0].v[u], &prev_width);
                        } else {
                            vec_sub_ab(&quads[0].v[u], &quads[0].v[u], &prev_width);
                        }
                    } else {
                        vcopy_3AFF60(&quads[0].v[u], &trooper_arc_branch_points[vars->arc_slot][k + 1][n]);
                        if (u & 1) {
                            vec_add_ab(&quads[0].v[u], &quads[0].v[u], &width);
                        } else {
                            vec_sub_ab(&quads[0].v[u], &quads[0].v[u], &width);
                        }
                    }
                    uvs[u].x = trooper_arc_corner_uvs[u].x + (f32)(k % 4) * 0.25f;
                }
                fx_quad_draw(&quads[0], matrix, 0);
            }
        }
    }
}
/* localdecomp:end func_L11_003AFF60 */
