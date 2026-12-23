#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef struct CutsceneSceneActors {
    u8 pad0[0x44];
    s16 count;
    u8 pad46[0x1A0 - 0x46];
    u32 *entries[1];
} CutsceneSceneActors;

/* localdecomp:start func_L11_003AE1B0 */
extern s32 game_mode_obani;
extern u8 cutscene_joint_scale_enabled;
extern CutsceneSceneActors cutscene_scene;
extern u8 cutscene_joint_layer_obani;
extern u8 cutscene_joint_layer_hooked_obani;
extern f32 cutscene_joint_scale_x_obani;
extern f32 cutscene_joint_scale_y_obani;
extern f32 cutscene_joint_scale_z_obani;
extern void joint_layer_hook(u32 *, s32, u8 *);

/* In a cutscene with `cutscene_joint_scale_enabled` set (probably the big-head cheat), scales joint 0 of the scene's
   mobys of the same class as this one to 2.75. */
void cutscene_joint_scale_by_class_obani(u8 *moby) {
    u32 *actor;
    s32 i;

    if (game_mode_obani == 2) {
        if (cutscene_joint_scale_enabled != 0) {
            for (i = 0; i < cutscene_scene.count; i++) {
                actor = cutscene_scene.entries[i];
                if (*(s16 *)((u8 *)actor + 0xAA) == *(s16 *)(moby + 0xAA)) {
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
typedef int q_3AE290 __attribute__((mode(TI)));
extern s32 game_mode_obani;
extern u8 cheat_big_clank;

extern u8 D_001D5545;
typedef struct {
    u8 pad0[0x80];
    u8 f80[0x60];
    vu0_v4 fE0;
    u8 pad0F0[0x20];
    u8 f110[0x250];
    s32 f360;
} LookNpcHeroView;
extern LookNpcHeroView hero;
extern vu0_v4 coll_hit_point_obani;
extern u8 *moby_array;
extern u8 game_cameras[];
extern s32 game_mode_in_cutscene(void);
extern void cutscene_joint_scale_by_class_obani(u8 *);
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

/* Update of a standing character that watches Ratchet: it snaps to the ground, then turns two
   joints towards him while he is close and in front, or towards a random nearby point otherwise,
   and plays its second sequence every so often. When Ratchet is within 100 units and the hero
   word at +0x360 is set, it triggers the moby named at pvar +0x120. Hidden during cutscenes. */
void obani_look_at_hero_npc_update(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0x68);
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
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        moby[0x31] = 1;
        *(u16 *)(moby + 0x34) &= 0xFFFE;
    }
    cutscene_joint_scale_by_class_obani(moby);
    switch (moby[0x20]) {
    case 0: {
        q_3AE290 qa, qb, qp;
        gravity_direction(moby + 0x10, &target, 0);
        matrix_align_to_down(moby + 0xC0, &target, &eye);
        vec_set_length(&probe_top, moby + 0xE0, 0.5f);
        vec_set_length(&probe_bottom, moby + 0xE0, -4.0f);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)(moby + 0x10)));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(probe_top));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qp));
        __asm__("sqc2 %1, %0" : "=m"(probe_top) : "j"(qa));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(probe_bottom));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qp));
        __asm__("sqc2 %1, %0" : "=m"(probe_bottom) : "j"(qb));
        if (coll_line(&probe_top, &probe_bottom, 2, (s32)moby, 0) != 0) {
            *(vu0_v4 *)(moby + 0x10) = coll_hit_point_obani;
            gravity_direction(moby + 0x10, &gravity_dir, 0);
            matrix_align_to_down(moby + 0xC0, &gravity_dir, &aligned_dir);
        }
        moby_set_state(moby, 1, -1);
        if (D_001D5545 != 0) {
            moby_remove(moby);
            return;
        }
        break;
    }
    case 1:
        if (vec_distance_squared(moby + 0x10, hero.f80) < 100.0f) {
            if (hero.f360 != 0) {
                moby_set_triggered(moby_array + (*(s32 *)(vars + 0x120) << 8), 1);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    }
    if (moby[0x20] != 0) {
        if (moby[0x43] == 0 && timer_tick(vars + 0x11C) != 0) {
            *(s32 *)(vars + 0x11C) = (s32)((rand_range(1200.0f, 2400.0f) * 5.0f + 2.0f) / 6.0f);
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        } else if (moby[0x60] & 2) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
    }
    gain = 0.02f;
    damping = 0.3f;
    track_target = 0;
    if (moby[0x43] == 0) {
        f32 angle;
        track_target = 1;
        if (vec_distance_xy(moby + 0x10, hero.f80) < 8.0f) {
            angle = fast_atan2(hero.fE0.x - *(f32 *)(moby + 0x10), hero.fE0.y - *(f32 *)(moby + 0x14));
            angle = angle_between(*(f32 *)(moby + 0xF8), angle);
            if (angle < 1.5707964f) {
                if (0.01f < vec_length(hero.f110)) {
                    *(s32 *)(vars + 0x114) = 100;
                } else {
                    timer_tick(vars + 0x114);
                }
            } else {
                goto z;
            }
        } else {
z:
            if (*(s32 *)(vars + 0x114) != 0) {
                *(s32 *)(vars + 0x114) = 0;
                *(q_3AE290 *)(vars + 0x100) = *(q_3AE290 *)&hero.fE0;
            }
        }
        if (timer_tick(vars + 0x118) != 0) {
            glance_distance = 6.0f;
            *(s32 *)(vars + 0x118) = (s32)((rand_range(180.0f, 300.0f) * 5.0f + 2.0f) / glance_distance);
            angle = angle_add(*(f32 *)(moby + 0xF8), rand_range(-90.0f, 90.0f) * 0.017453292f);
            glance_pitch = rand_range(0.0f, 30.0f) * 0.017453292f;
            dir_from_angles(vars + 0x100, glance_distance, angle, glance_pitch);
            {
                q_3AE290 qa, qb, qr;
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(vars + 0x100)));
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(moby + 0x10)));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(vars + 0x100)) : "j"(qr));
            }
        }
        if (*(s32 *)(vars + 0x114) != 0) {
            gain = 0.04f;
            damping = 0.3f;
            *(q_3AE290 *)&target = *(q_3AE290 *)&hero.fE0;
        } else {
            target = *(vu0_v4 *)(vars + 0x100);
        }
    }
    if (track_target != 0) {
        f32 angle, tilt;
        eye = *(vu0_v4 *)(moby + 0x10);
        eye.z += 2.0f;
        vec_sub_ab(&to_target, &target, &eye);
        angle = angle_sub(fast_atan2(to_target.x, to_target.y), *(f32 *)(moby + 0xF8));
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
        *(f32 *)(vars + 0x64) = tilt;
        *(f32 *)(vars + 0x68) = angle * 0.6f;
        *(f32 *)(vars + 0xE8) = angle * 0.4f;
    }
    if ((&cheat_big_clank)[1] != 0) {
        *(f32 *)(vars + 0x70) = 2.75f;
    }
    joint_layer_drive(moby, vars, 0, gain * 1.44f, damping * 1.44f);
    joint_layer_drive(moby, vars + 0x80, 1, gain * 1.44f, damping * 1.44f);
    if (moby[0x31] != 0) {
        if (vec_distance_squared(game_cameras, moby + 0x10) < 1024.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 30;
        }
    }
}
/* localdecomp:end func_L11_003AE290 */

/* localdecomp:start func_L11_003AE938 */
typedef int q_3AE938 __attribute__((mode(TI)));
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
void obani_force_field_draw(u8 *moby)
{
    q_3AE938 matrix[4];
    q_3AE938 position;
    u8 *vars;
    f32 scroll;

    position = *(q_3AE938 *)(moby + 0x10);
    matrix[0] = *(q_3AE938 *)(moby + 0xC0);
    matrix[1] = *(q_3AE938 *)(moby + 0xD0);
    matrix[2] = *(q_3AE938 *)(moby + 0xE0);
    matrix[3] = position;
    vars = *(u8 **)(moby + 0x68);
    vec_scale(&matrix[0], &matrix[0], obani_force_field_scale_x);
    vec_scale(&matrix[1], &matrix[1], obani_force_field_scale_y);
    vec_scale(&matrix[2], &matrix[2], obani_force_field_scale_z);
    scroll = obani_force_field_scroll + obani_force_field_scroll_speed * 1.2f;
    obani_force_field_scroll = scroll;
    if (1.0f < scroll) {
        obani_force_field_scroll = scroll - 1.0f;
    }
    fx_ring_fan(matrix, D_L11_001DE138, (*(s32 *)(vars + 0xC) << 24) | 0x20AF20, obani_force_field_scroll, D_L11_001DE13C, 1);
}
/* localdecomp:end func_L11_003AE938 */

/* localdecomp:start func_L11_003AEA18 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3AEA18;
extern s32 level_current;
extern u8 progress_flags[];
extern u8 sound_slots_base[];
extern u8 story_flags[];
extern u8 *moby_array;
extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern s32 moby_is_triggered(void *);
extern void objectives_refresh_all(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);
extern void draw_callback3_add(void (*)(u8 *), void *);
extern void obani_force_field_draw(u8 *);

/* Update of a force field dome: keeps its loop sound playing until the moby named at pvar +4 is
   triggered, then plays the switch-off sound, refreshes the objectives the first time, fades out
   and deletes itself. It deletes itself at once if its progress flag is already set. */
void obani_force_field_update(u8 *moby)
{
    s32 *vars = *(s32 **)(moby + 0x68);
    V4_3AEA18 axes[4];
    s32 slot;
    u8 *sound_slot;

    if (moby[0x20] == 0) {
        *(u16 *)(moby + 0x34) |= 0x141;
        gravity_direction(moby + 0x10, axes, 0);
        matrix_align_to_down(moby + 0xC0, &axes[0], &axes[1]);
        moby[0x20] = 1;
        if (progress_flags[moby[0xB0] + level_current * 16] & 0x80) {
            goto kill;
        }
        if (vars[2] == -1) {
            goto spawn;
        }
        sound_slot = sound_slots_base + (vars[2] << 7);
        if (*(u8 **)(sound_slot + 0xDC) != moby || sound_slot[0xD0] == 0) {
spawn:
            vars[2] = moby_play_sound(0, 4, moby);
        }
        vars[3] = 0xFF;
    }
    if (moby[0x20] == 1) {
        if (moby_is_triggered(moby_array + (vars[1] << 8)) != 0) {
            slot = vars[2];
            if (slot != -1) {
                sound_slot = sound_slots_base + (slot << 7);
                if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    sound_stop(slot);
                }
            }
            vars[2] = -1;
            moby_play_sound(1, 0, moby);
            if (story_flags[0x21] == 0) {
                story_flags[0x21] = 1;
                objectives_refresh_all(moby);
            }
            moby_set_state(moby, 2, -1);
        }
    }
    if (moby[0x20] == 2) {
        vars[3] -= 2;
        if (vars[3] < 0) {
kill:
            moby_remove(moby);
            return;
        }
    }
    draw_callback3_add(obani_force_field_draw, moby);
}
/* localdecomp:end func_L11_003AEA18 */

/* localdecomp:start func_L11_003AEBE8 */
typedef struct { u8 pad0[0x20]; } M2_3AEBE8;
typedef struct {
    vu0_v4 f0;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[0x2C - 0x1C];
    s32 f2C;
    u8 pad30[0x40 - 0x30];
    s32 f40;
} V_3AEBE8;
extern vu0_v4 coll_hit_point_obani;
extern s32 trooper_shot_arc_slots[12] __attribute__((section(".sdata")));
__asm__(".extern D_L11_001DE160, 4");
extern s32 trooper_shot_life_frames;
extern u8 *moby_spawn(s32, s32);
extern void moby_gravity_up(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern s32 projectile_curve_acquire(void *, s32, s32, f32, f32, f32);
extern void obani_trooper_shot_build_arc(u8 *);

/* Spawns the Obani Trooper's shot (class 0x1C55) at pos, moved onto any surface found within 3
   units along the up axis, with the given velocity and owner. Takes one of the 12 arc buffers
   and returns the shot, or 0 if no moby slot is free. */
u8 *obani_trooper_fire(vu0_v4 *pos, s32 owner, vu0_v4 *velocity)
{
    vu0_v4 velocity_copy[2];
    vu0_v4 up;
    vu0_v4 probe_top;
    vu0_v4 probe_bottom;
    u8 *shot;
    V_3AEBE8 *vars;
    s32 i;

    velocity_copy[0] = *velocity;
    shot = moby_spawn(0x1C55, 0x80);
    if (shot != 0) {
        *(s32 *)(shot + 0xB8) = owner;
        shot[0x30] = 0xFF;
        *(s16 *)(shot + 0x32) = 0xFF;
        shot[0x31] = 1;
        shot[0x20] = 0;
        vars = *(V_3AEBE8 **)(shot + 0x68);
        *(vu0_v4 *)(shot + 0x10) = *pos;
        moby_gravity_up(shot, &up, 1);
        vec_set_length(&probe_top, &up, 3.0f);
        vec_set_length(&probe_bottom, &up, -3.0f);
        vec_add_ba(&probe_top, &probe_top, shot + 0x10);
        vec_add_ab(&probe_bottom, &probe_bottom, shot + 0x10);
        if (coll_line(&probe_top, &probe_bottom, 2, *(s32 *)(shot + 0xB8), 0) != 0) {
            *(vu0_v4 *)(shot + 0x10) = coll_hit_point_obani;
            vec_set_length(&probe_top, &up, 0.75f);
            vec_add_ab(shot + 0x10, shot + 0x10, &probe_top);
        }
        vars->f14 = (trooper_shot_life_frames * 5 + 2) / 6;
        vars->f0 = velocity_copy[0];
        vars->f10 = projectile_curve_acquire(shot, 0, 6, 1.0f, 1.0f, 1.0f);
        shot[0x20] = 0;
        vars->f18 = 0;
        obani_trooper_shot_build_arc(shot);
        vars->f2C = 4;
        for (i = 0; i < 12; i++) {
            if (trooper_shot_arc_slots[i] == 0) {
                trooper_shot_arc_slots[i] = 1;
                vars->f40 = i;
                break;
            }
        }
    }
    return shot;
}
/* localdecomp:end func_L11_003AEBE8 */

/* localdecomp:start func_L11_003AEDE8 */
typedef struct {
    vu0_v4 f0;
    s32 curve_record;
    s32 frames_left;
    f32 half_width;
    s32 arc_frames_left;
    u8 pad20[0x2C - 0x20];
    s32 f2C;
    u8 pad30[0x40 - 0x30];
    s32 arc_slot;
    s32 sound_slot;
} TrooperShotVars;
extern s32 trooper_shot_arc_slots[12] __attribute__((section(".sdata")));
extern u8 sound_slots_base[];
extern void projectile_curve_update(s32, void *, s32);
extern s32 timer_tick(void *);
extern void projectile_curve_release(s32);
extern void sound_stop(s32);
extern void moby_remove(void *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void moby_gravity_up(void *, void *, s32);
extern s32 vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern u8 *moby_damage_record(s32);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void obani_trooper_shot_build_arc(u8 *);
extern void obani_trooper_shot_animate_arc(u8 *);
extern void obani_trooper_shot_draw_arc(u8 *);
extern void obani_trooper_shot_draw_glows(u8 *);
extern void draw_callback2_add(void *, void *);

/* Update of the Obani Trooper's shot: moves it, keeps its sound playing and damages whatever
   crosses the line between its two ends, which spread apart up to 1.5 units each side. Rebuilds
   the electric arc when the last one runs out, and deletes the shot when its life ends. */
void obani_trooper_shot_update(u8 *moby)
{
    TrooperShotVars *vars = *(TrooperShotVars **)(moby + 0x68);
    vu0_v4 up;
    vu0_v4 side;
    vu0_v4 left_end;
    vu0_v4 right_end;
    s32 slot;
    u8 *sound_slot;
    u8 *record;
    f32 damage;
    f32 half_width;

    projectile_curve_update(vars->curve_record, vars, 0);
    vec_add_ab(moby + 0x10, moby + 0x10, vars);
    if (timer_tick(&vars->frames_left) != 0) {
        projectile_curve_release(vars->curve_record);
        trooper_shot_arc_slots[vars->arc_slot] = 0;
        slot = vars->sound_slot;
        if (slot != -1) {
            sound_slot = sound_slots_base + (slot << 7);
            if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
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
    if (*(u8 **)(sound_slot + 0xDC) != moby || sound_slot[0xD0] == 0) {
spawn:
        vars->sound_slot = class_sound_play(7, 4, moby, 0x1BF6);
    }
    damage = 1.0f;
    moby_gravity_up(moby, &up, 1);
    vec3_cross(&side, &up, vars);
    vec_set_length(&left_end, &side, vars->half_width);
    vec_add_ba(&left_end, &left_end, moby + 0x10);
    vec_set_length(&right_end, &side, -vars->half_width);
    vec_add_ab(&right_end, &right_end, moby + 0x10);
    record = moby_damage_record(*(s32 *)(moby + 0xB8));
    if (record != 0) {
        damage = (f32)record[0x14];
    }
    coll_line_damage(moby, &left_end, &right_end, 1, 0, 1, 0, damage, 0.0f);
    if (vars->arc_frames_left == 0) {
        vars->f2C = 4;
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
extern void moby_gravity_up(void *, void *, s32);
extern s32 vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void rand_direction(void *, f32, f32);
extern void particle_spawn_ray(void *, void *, s32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Draw callback of the trooper's shot: at each end of the arc spawns a short spark ray and, at
   random, glow particles. */
void obani_trooper_shot_draw_glows(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 up;
    vu0_v4 side;
    vu0_v4 left_end;
    vu0_v4 right_end;
    vu0_v4 point;
    vu0_v4 spark_start;
    vu0_v4 spark_tail;
    f32 size;
    u8 *particle;

    moby_gravity_up(moby, &up, 1);
    vec3_cross(&side, &up, vars);
    vec_set_length(&left_end, &side, *(f32 *)(vars + 0x18));
    vec_add_ab(&left_end, &left_end, moby + 0x10);
    vec_set_length(&right_end, &side, -*(f32 *)(vars + 0x18));
    vec_add_ab(&right_end, &right_end, moby + 0x10);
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
            particle[2] = D_L11_0021E6C8[0][1];
        }
    }
    point.x += rand_range_signed(0.0f, 0.04f);
    point.y += rand_range_signed(0.0f, 0.04f);
    point.z += rand_range_signed(0.0f, 0.04f);
    if (rand_below(2) != 0) {
        particle = particle_spawn_ember(&point, &zero_vector, 6, 0x6F, 0x804020, (s32)rand_range_signed(1.0f, -1.0f), size * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[3] = rand_below(2) != 0 ? 0x48 : 0x44;
            particle[2] = D_L11_0021E6C8[0][0];
        }
        particle = particle_spawn_ember(&point, &zero_vector, 6, 0x6F, 0x802080, (s32)rand_range_signed(1.0f, -1.0f), size * 1.25f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[3] = rand_below(2) != 0 ? 0x48 : 0x44;
            particle[2] = D_L11_0021E6C8[0][0];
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
            particle[2] = D_L11_0021E6C8[0][1];
        }
    }
    point.x += rand_range_signed(0.0f, 0.04f);
    point.y += rand_range_signed(0.0f, 0.04f);
    point.z += rand_range_signed(0.0f, 0.04f);
    if (rand_below(2) != 0) {
        particle = particle_spawn_ember(&point, &zero_vector, 6, 0x6F, 0x804020, (s32)rand_range_signed(1.0f, -1.0f), size * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[3] = rand_below(2) != 0 ? 0x48 : 0x44;
            particle[2] = D_L11_0021E6C8[0][0];
        }
        particle = particle_spawn_ember(&point, &zero_vector, 6, 0x6F, 0x802080, (s32)rand_range_signed(1.0f, -1.0f), size * 1.25f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[3] = rand_below(2) != 0 ? 0x48 : 0x44;
            particle[2] = D_L11_0021E6C8[0][0];
        }
    }
}
/* localdecomp:end func_L11_003AF058 */

/* localdecomp:start func_L11_003AF6B8 */
typedef struct Obj_3AF6B8 {
    vu0_v4 pos;
    u8 pad10[0x18 - 0x10];
    f32 f18;
    s32 f1C;
    s32 f20;
    u8 f24[0x30 - 0x24];
    f32 f30;
    f32 f34;
    f32 f38;
    u8 pad3C[0x40 - 0x3C];
    s32 f40;
} Obj_3AF6B8;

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
extern f32 rand_range(f32, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_angle();
extern void matrix_from_angles(void *, void *);
extern void moby_gravity_up(void *, void *, s32);
extern s32 vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void matrix_to_angles(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern s32 rand_below(s32);

static __inline__ void vcopy_3AF6B8(vu0_v4 *d, vu0_v4 *s)
{
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Builds a new electric arc for the shot: 32 jittered points and their drift velocities,
   smoothed with their neighbors, and four short side branches off random points, then sets how
   many frames the arc lasts and the angles of its frame. */
void obani_trooper_shot_build_arc(u8 *moby)
{
    vu0_v4 points[32];
    vu0_v4 drifts[32];
    vu0_v4 tmp;
    vu0_v4 jitter;
    vu0_v4 basis[4];
    vu0_v4 point;
    Obj_3AF6B8 *vars;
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
    *(f32 *)(moby + 0x1C) = 1.0f;
    vars = *(Obj_3AF6B8 **)(moby + 0x68);
    arc_life = rand_int(min_life, max_life);
    vars->f1C = arc_life;
    vars->f20 = arc_life;
    length = rand_range(vars->f18 * 1.9f, vars->f18 * 2.1f);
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
            vcopy_3AF6B8(&trooper_arc_points[vars->f40][p], &points[p]);
            vcopy_3AF6B8(&trooper_arc_point_velocities[vars->f40][p], &drifts[p]);
        } else {
            vec_add_ab(&tmp, &points[p - 1], &points[p]);
            vec_add_ba(&tmp, &tmp, &points[p + 1]);
            vec_scale(&trooper_arc_points[vars->f40][p], &tmp, 0.333f);
            vec_add_ba(&tmp, &drifts[p - 1], &drifts[p]);
            vec_add_ba(&tmp, &tmp, &drifts[p + 1]);
            vec_scale(&trooper_arc_point_velocities[vars->f40][p], &tmp, 0.333f);
        }
    }
    for (q = 0; q < 4; q++) {
        vec_random_direction_length(&tmp, trooper_arc_point_jitter, trooper_arc_point_jitter);
        root = (s32)rand_range((f32)q * 6.0f, (f32)(q + 1) * 6.0f) + 4;
        vars->f24[q] = root;
        vcopy_3AF6B8(&trooper_arc_branch_points[vars->f40][0][q], &trooper_arc_points[vars->f40][root]);
        vcopy_3AF6B8(&trooper_arc_branch_velocities[vars->f40][0][q], &trooper_arc_point_velocities[vars->f40][root]);
        for (j = 1; j < 4; j++) {
            vec_random_direction_length(&jitter, 0.1f, 0.1f);
            vec_random_direction_length(&trooper_arc_branch_velocities[vars->f40][j][q], 0.0f, trooper_arc_drift_speed * 0.0200000014f);
            vec_add_ba(&trooper_arc_branch_points[vars->f40][j][q], &trooper_arc_branch_points[vars->f40][j - 1][q], &tmp);
            vec_add_ba(&trooper_arc_branch_points[vars->f40][j][q], &trooper_arc_branch_points[vars->f40][j][q], &jitter);
        }
    }
    if (vec_distance_xy(moby + 0x10, camera_position) >= 4.0f) {
        vars->f38 = *(f32 *)(moby + 0xF8);
        vars->f34 = *(f32 *)(moby + 0xF4);
        vars->f34 += rand_range_signed(0.0f, 30.0f) * 0.017453292f;
        vars->f30 = rand_angle();
        matrix_from_angles(basis, &vars->f30);
        row = *(vu0_q *)&vars->pos;
        *(vu0_q *)&basis[0] = row;
        moby_gravity_up(moby, &tmp, 1);
        row = *(vu0_q *)&tmp;
        *(vu0_q *)&basis[2] = row;
        vec3_cross(&basis[1], &basis[0], &basis[2]);
        vec_set_length(&basis[0], &basis[0], 1.0f);
        vec_set_length(&basis[1], &basis[1], 1.0f);
        vec_set_length(&basis[2], &basis[2], 1.0f);
        row = *(vu0_q *)(moby + 0x10);
        *(vu0_q *)&basis[3] = row;
        matrix_to_angles(basis, &vars->f30);
        /* The points transformed in these two loops are not used afterwards. */
        for (kk = 0; kk < 32; kk += 8) {
            vec4_transform(&jitter, &trooper_arc_points[vars->f40][kk], basis);
            vcopy_3AF6B8(&point, &trooper_arc_point_velocities[vars->f40][kk]);
            point.w = D_L11_001DE1D0;
            rand_below(2);
        }
        for (jj = 0; jj < 2; jj++) {
            vec4_transform(&point, &trooper_arc_branch_points[vars->f40][3][jj], basis);
            vcopy_3AF6B8(&jitter, &trooper_arc_branch_velocities[vars->f40][3][jj]);
            jitter.w = D_L11_001DE1D0;
            rand_below(2);
        }
    }
}
/* localdecomp:end func_L11_003AF6B8 */

/* localdecomp:start func_L11_003AFD48 */
typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    s32 f20;
    u8 f24[4];
    s32 f28;
    u8 pad2C[0x40 - 0x2C];
    s32 f40;
} V_3AFD48;
extern vu0_v4 trooper_arc_points[][32];
extern vu0_v4 trooper_arc_point_velocities[][32];
extern vu0_v4 trooper_arc_branch_points[][4][4];
extern vu0_v4 trooper_arc_branch_velocities[][4][4];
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
void obani_trooper_shot_animate_arc(u8 *moby)
{
    V_3AFD48 *vars = *(V_3AFD48 **)(moby + 0x68);
    s32 i, j, k;

    if (vars->f1C != 0) {
        vars->f1C--;
        for (i = 4; i < 27; i++) {
            vec_add_ab(&trooper_arc_points[vars->f40][i], &trooper_arc_points[vars->f40][i], &trooper_arc_point_velocities[vars->f40][i]);
        }
        for (j = 0; j < 4.0f; j++) {
            for (k = 1; k < 4; k++) {
                vec_add_ab(&trooper_arc_branch_points[vars->f40][k][j], &trooper_arc_branch_points[vars->f40][k][j], &trooper_arc_branch_velocities[vars->f40][k][j]);
            }
        }
        for (i = 0; i < 4; i++) {
            *(vu0_q *)&trooper_arc_branch_points[vars->f40][0][i] = *(vu0_q *)&trooper_arc_points[vars->f40][vars->f24[i]];
        }
    }
    if (vars->f1C > trooper_arc_middle_frames) {
        vars->f28 = colour_lerp(trooper_arc_color_middle, trooper_arc_color_start, (f32)(vars->f1C - trooper_arc_middle_frames) / (f32)(vars->f20 - trooper_arc_middle_frames));
    } else if (vars->f1C > trooper_arc_fade_end_frames) {
        vars->f28 = colour_lerp(trooper_arc_color_end, trooper_arc_color_middle, (f32)(vars->f1C - trooper_arc_fade_end_frames) / (f32)(trooper_arc_middle_frames - trooper_arc_fade_end_frames));
    } else {
        vars->f28 = 0;
    }
}
/* localdecomp:end func_L11_003AFD48 */

/* localdecomp:start func_L11_003AFF60 */
/* MATCH with -g appended to the file's flags (check.py --flags=-g) and with -fno-sched-interblock;
 * 218 diff with the file's current flags. The only cause: the two innermost loops (j and u) are
 * scheduling regions of 79 and 81 insns/notes without line notes, under haifa's limit of 100, so
 * sched1 moves the int-to-float conversion and the counter increment into the loop head. With line
 * notes (-g) the regions are 116 and over, and no interblock motion happens, as in retail. */
#include "vu0.h"
typedef struct { f32 x, y; } ArcRibbonUV;
typedef struct {
    vu0_v4 v[4];
    s32 c[4];
    ArcRibbonUV uv[4];
    long g0;
    long g1;
    long g2;
    long g3;
} ArcRibbonQuad;
typedef struct {
    u8 pad0[0x24];
    u8 f24[4];
    s32 f28;
    u8 pad2C[4];
    f32 f30[4];
    s32 f40;
} V_3AFF60;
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
extern ArcRibbonUV trooper_arc_corner_uvs[] __attribute__((section(".sdata")));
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
void obani_trooper_shot_draw_arc(u8 *moby)
{
    V_3AFF60 *vars = *(V_3AFF60 **)(moby + 0x68);
    ArcRibbonQuad quads[3];
    vu0_v4 matrix[4];
    vu0_v4 inverse[4];
    vu0_v4 camera_local;
    vu0_v4 prev_width;
    vu0_v4 width;
    vu0_v4 to_camera;
    vu0_v4 along;
    ArcRibbonUV *uvs;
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

    matrix_from_angles(matrix, vars->f30);
    matrix_transpose_rotation(inverse, matrix);
    matrix[3] = *(vu0_v4 *)(moby + 0x10);
    vec_sub_ba(&camera_local, camera_position, moby + 0x10);
    vec_rotate_by_matrix(&camera_local, &camera_local, inverse);
    texture = fx_tex0(D_L11_001DE174_003AFF60);
    uvs = quads[0].uv;
    blend = (long)D_L11_001DE178_003AFF60 | ((long)D_L11_001DE17C_003AFF60 << 2) |
         ((long)D_L11_001DE180_003AFF60 << 4) | ((long)trooper_arc_alpha_d << 6) | 0x8000000000L;
    quads[0].g2 = quads[1].g2 = quads[2].g2 = 0xFF9000000260L;
    quads[0].g1 = quads[1].g1 = quads[2].g1 = texture;
    quads[0].g0 = quads[1].g0 = quads[2].g0 = 0;
    quads[0].g3 = quads[1].g3 = quads[2].g3 = blend;
    for (corner = 0; corner < 4; corner++) {
        quads[0].uv[corner].y = quads[1].uv[corner].y = quads[2].uv[corner].y = trooper_arc_corner_uvs[corner].y;
        quads[0].c[corner] = quads[1].c[corner] = quads[2].c[corner] = vars->f28;
    }
    qzero(&width);
    roots = vars->f24;
    for (i = 0; i < 0x1F; i++) {
        prev_width = width;
        if (i < 0x1E) {
            vec_sub_ab(&along, &trooper_arc_points[vars->f40][i], &trooper_arc_points[vars->f40][i + 2]);
            vec_sub_ba(&to_camera, &trooper_arc_points[vars->f40][i + 1], &camera_local);
            vec3_cross(&width, &to_camera, &along);
            vec_set_length(&width, &width, 0.1f);
        } else {
            qzero(&width);
        }
        for (j = 0; j < 4; j++) {
            if (j < 2) {
                vcopy_3AFF60(&quads[0].v[j], &trooper_arc_points[vars->f40][i]);
                if (j & 1) {
                    vec_add_ab(&quads[0].v[j], &quads[0].v[j], &prev_width);
                } else {
                    vec_sub_ab(&quads[0].v[j], &quads[0].v[j], &prev_width);
                }
            } else {
                vcopy_3AFF60(&quads[0].v[j], &trooper_arc_points[vars->f40][i + 1]);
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
                    vec_sub_ba(&along, &trooper_arc_branch_points[vars->f40][k][n], &trooper_arc_branch_points[vars->f40][k + 2][n]);
                    vec_sub_ba(&to_camera, &trooper_arc_branch_points[vars->f40][k + 1][n], &camera_local);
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
                        vcopy_3AFF60(&quads[0].v[u], &trooper_arc_branch_points[vars->f40][k][n]);
                        if (u & 1) {
                            vec_add_ab(&quads[0].v[u], &quads[0].v[u], &prev_width);
                        } else {
                            vec_sub_ab(&quads[0].v[u], &quads[0].v[u], &prev_width);
                        }
                    } else {
                        vcopy_3AFF60(&quads[0].v[u], &trooper_arc_branch_points[vars->f40][k + 1][n]);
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
