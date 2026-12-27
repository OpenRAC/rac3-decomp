#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/flame_enemy_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/enemy.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"

typedef struct FlameEnemyVars {
    /* 0x000 */ u8  pad00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0xF0];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ struct TargetInfo target_info;
    /* 0x240 */ u8 unk_240[0x58];
    /* 0x298 */ s32  give_up_timer;
    /* 0x29C */ u8  pad29C[2];
    /* 0x29E */ s16  timer;
    /* 0x2A0 */ s32  alerted;
    /* 0x2A4 */ s32  unk_2A4;
    /* 0x2A8 */ u8  pad2A8[4];
    /* 0x2AC */ s32  path_index;
    /* 0x2B0 */ u8  pad2B0[0x3B4 - 0x2B0];
    /* 0x3B4 */ s32  unk_3B4;
    /* 0x3B8 */ u8  pad3B8[0x444 - 0x3B8];
    /* 0x444 */ s32  sound_slot;
    /* 0x448 */ u8  pad448[4];
    /* 0x44C */ s32  moby_group;
    /* 0x450 */ u8  pad450[4];
    /* 0x454 */ s32  shot_cooldown;
    /* 0x458 */ s32  unk_458;
} FlameEnemyVars;

/* localdecomp:start func_L07_0034FC78 */
/*
 * Case 3's 0x32 store goes through $a3 because sched1 issues the `moby_break_apart` argument moves
 * before it: `zero_vector` is an 8-byte object, so its address is one `la` (adjacent lui/addiu)
 * instead of a split %hi that took an ALU slot.
 */
#include "vu0.h"


extern u8 sound_slots_base[];
extern s32 level_current;
extern struct MapPathTable *map_path_table_annihilation[];
extern struct AnnihilationCamera annihilation_camera;
extern u8 zero_vector[8];
extern struct ParticleTextureLists particle_texture_lists_l07;

extern void flame_enemy_upkeep(void *);
extern s32 moby_substate_entered(void *);
extern s32 rand_below(s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 timer_tick_short(void *);
extern s32 timer_tick(void *);
extern void walker_set_path(void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void explosion_mini_spawn(f32, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_break_apart(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                              f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern void moby_killed(void *, s32, s32);
extern void moby_remove(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 walker_follow_path_by_index(void *, s32);
extern void sound_stop(s32);
extern f32 vec_distance_xy(void *, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 ball_damage_pushed(void *, void *, f32, f32, s32, f32, s32, s32, s32);
extern void vec_jitter(void *, f32);
extern f32 rand_range_signed(f32, f32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern s32 glow_shot_spawn(void *, void *, void *, s32, s32, s32, f32, f32, f32);
extern void flame_enemy_aim_update(void *);
extern void moby_empty_update_8(void *);

/*
 * Update of the class 0x161E enemy (probably): patrols and chases along its path, sprays a
 * damaging stream of particles when its target is close, otherwise lobs shots, and reacts to hits
 * and death. The trailing stub call names its level-07 place: the catalogue pairs the 8-byte stub
 * copies of levels 07 and 16 the other way round (level 16 calls the copy it files under
 * `moby_empty_update_10`).
 */
void flame_enemy_update(struct Moby *self) {
    FlameEnemyVars *vars;
    vu0_v4 joint_matrix[4];
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    s32 group_clear;
    s32 path_index;
    s32 r;
    s32 cnt0;
    s32 cnt1;
    s32 k;
    s32 k4;
    struct MapPathTable *path;
    struct SoundSlot *sound_slot;
    struct Particle *particle;

    vars = self->pvar;
    flame_enemy_upkeep(self);
    switch (self->behavior) {
    case 0:
        if (moby_substate_entered(self)) {
            vars->timer = rand_below(30);
        }
        if (vars->moby_group == -1) {
            group_clear = 1;
        } else {
            r = moby_group_count(vars->moby_group, -1, 1);
            group_clear = 1;
            if (r) group_clear = 0;
        }
        if (vars->alerted == 1 && timer_tick_short(&vars->timer) && group_clear) {
            if (vars->path_index != -1) {
                path = map_path_table_annihilation[vars->path_index];
                walker_set_path(self, path, path->count - 1, 0);
            }
            if (self->cur_seq != 2) {
                moby_anim_blend(self, 2, 0, 8);
            }
            moby_set_state(self, 3, 2);
        } else if (vars->unk_2A4 != 0) {
            moby_set_state(self, 2, 1);
            vars->unk_2A4 = 0;
            if (vars->give_up_timer < 250) {
                vars->give_up_timer = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (vars->unk_3B4 == 1 || vars->alerted == 1) {
            if (vars->path_index != -1) {
                path = map_path_table_annihilation[vars->path_index];
                walker_set_path(self, path, path->count - 1, 0);
            }
            moby_set_state(self, 3, 2);
        }
        break;
    case 2:
        if (vars->alerted != 1 && vars->unk_3B4 != 1) {
            moby_set_state(self, 2, 1);
            vars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3:
        r = enemy_knockback_update(self, &vars->reaction.pulse.timer);
        if (r & 1) {
            moby_play_sound(4, 0, self);
            explosion_mini_spawn(1.0f, (u8 *)&self->position, 0, 0x2D, 0x28, 0x28, 0x28, 0x2D, 1, 1, 1);
            annihilation_camera.unk_40 = 0.1f;
            annihilation_camera.unk_48 = 0x4B;
            annihilation_camera.scale = 0.2f;
            annihilation_camera.timer = 0x32;
            annihilation_camera.state = 0;
            moby_break_apart(self, 0x3FF, zero_vector, 3, 0x28, 1.5f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
            moby_killed(self, 0, 3);
            moby_remove(self);
            return;
        }
        if (r & 2) {
            if (vars->alerted == 1 || vars->unk_3B4 == 1) {
                if (self->cur_seq != 2) {
                    moby_anim_blend(self, 2, 0, 8);
                }
                moby_set_state(self, 3, 2);
            } else {
                moby_set_state(self, 2, 1);
                vars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        } else {
            if (moby_state_entered(self)) {
                moby_play_sound(3, 0, self);
            }
        }
        break;
    }

    switch (self->state) {
    case 1:
    case 2:
        break;
    case 3:
        if (moby_state_entered(self)) {
            if (vars->sound_slot == -1 || (sound_slot = (struct SoundSlot *)(sound_slots_base + (vars->sound_slot << 7)))->owner != self || sound_slot->state == 0) {
                vars->sound_slot = moby_play_sound(2, 4, self);
            }
        }
        path_index = vars->path_index;
        if (path_index != -1 && walker_follow_path_by_index(self, path_index)) {
            if (vars->sound_slot != -1) {
                sound_slot = (struct SoundSlot *)(sound_slots_base + (vars->sound_slot << 7));
                if (sound_slot->owner == self && sound_slot->state != 0) {
                    sound_stop(vars->sound_slot);
                }
            }
            vars->sound_slot = -1;
            moby_set_state(self, 4, -1);
            path = map_path_table_annihilation[vars->path_index];
            walker_set_path(self, path, 0, path->count - 1);
        }
        if (vec_distance_xy((u8 *)&self->position, &vars->target_info.position.x) < 12.0f) {
            vars->unk_458 = 0;
            if (self->cur_seq != 2) {
                moby_anim_blend(self, 2, 0, 8);
            }
            moby_joint_matrix(self, 3, joint_matrix);
            v50 = joint_matrix[1];
            v60 = joint_matrix[3];
            vec_set_length(&v70, &v50, -0.85f);
            vec_set_length(&v80, &v50, -2.6f);
            vec_set_length(&v90, &v50, -5.0f);
            vec_set_length(&vA0, &v50, -7.5f);
            vec_add_ba(&v70, &v70, &v60);
            vec_add_ba(&v80, &v80, &v60);
            vec_add_ba(&v90, &v90, &v60);
            vec_add_ab(&vA0, &vA0, &v60);
            v70.z -= 0.1f;
            v80.z -= 0.1f;
            vec_set_length(&vB0, &joint_matrix[1], -(rand_range(15.0f, 25.0f) * 0.0200000007f));
            ball_damage_pushed(self, &v70, 0.5f, (f32)vars->damage.damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v80, 0.75f, (f32)vars->damage.damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v90, 1.25f, (f32)vars->damage.damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &vA0, 1.25f, (f32)vars->damage.damage, 1, 1.0f, 0, 1, 0);
            for (cnt0 = 0; cnt0 < 3; cnt0++) {
                vec_jitter(&v60, 0.1f);
                vec_jitter(&vB0, 0.02f);
                particle_spawn_flame(&v60, &vB0, 0x15, 0x808080, 0x1E, 0x7F, 0x20, 0,
                                  rand_range(0.4f, 0.6f) * 210000.0f,
                                  rand_range(1.0f, 1.5f) * 210000.0f,
                                  rand_range_signed(0.0f, 0.002f));
            }
            for (k = 0; k < 3; k++) {
                vec_jitter(&v60, 0.1f);
                vec_jitter(&vB0, 0.02f);
                particle = particle_spawn_flame(&v60, &vB0, 0x15, 0x800000, 0x1E, 0x7F, 0x60, 0,
                                      rand_range(0.4f, 0.6f) * 210000.0f,
                                      rand_range(1.0f, 1.5f) * 210000.0f,
                                      rand_range_signed(0.0f, 0.002f));
                if (particle != 0) {
                    particle->texture = *particle_texture_lists_l07.unk_5C;
                }
            }
        } else {
            if (vars->sound_slot != -1) {
                sound_slot = (struct SoundSlot *)(sound_slots_base + (vars->sound_slot << 7));
                if (sound_slot->owner == self && sound_slot->state != 0) {
                    sound_stop(vars->sound_slot);
                }
            }
            vars->sound_slot = -1;
            if (timer_tick(&vars->shot_cooldown)) {
                if (self->cur_seq != 1) {
                    moby_anim_blend(self, 1, 0, 8);
                }
            } else {
                if (self->cur_seq != 0) {
                    moby_anim_blend(self, 0, 0, 8);
                }
            }
            if (anim_frame_reached(self, 0.5f) && self->prev_seq == 1) {
                moby_point_position(self, 4, joint_matrix);
                vec_sub_ba(&joint_matrix[1], &vars->target_info.position.x, &joint_matrix[0]);
                vec_set_length(&joint_matrix[1], &joint_matrix[1], 0.90000004f);
                moby_play_sound(5, 0, self);
                glow_shot_spawn(self, &joint_matrix[0], &joint_matrix[1], 1, 0x96, 0, (f32)vars->damage.damage2, 2.0f, 0.0f);
                vars->shot_cooldown = 0x25;
                if (level_current == 7) {
                    vars->unk_458++;
                    if (vars->unk_458 >= 10) {
                        vars->unk_458 = 0x4B;
                    } else {
                        vars->unk_458 = 0x25;
                    }
                }
            }
        }
        break;
    case 4:
        if (moby_state_entered(self)) {
            if (vars->sound_slot == -1 || (sound_slot = (struct SoundSlot *)(sound_slots_base + (vars->sound_slot << 7)))->owner != self || sound_slot->state == 0) {
                vars->sound_slot = moby_play_sound(2, 4, self);
            }
        }
        path_index = vars->path_index;
        if (path_index != -1 && walker_follow_path_by_index(self, path_index)) {
            path = map_path_table_annihilation[vars->path_index];
            walker_set_path(self, path, path->count - 1, 0);
            if (vars->sound_slot != -1) {
                sound_slot = (struct SoundSlot *)(sound_slots_base + (vars->sound_slot << 7));
                if (sound_slot->owner == self && sound_slot->state != 0) {
                    sound_stop(vars->sound_slot);
                }
            }
            vars->sound_slot = -1;
            moby_set_state(self, 3, -1);
        }
        if (vec_distance_xy((u8 *)&self->position, &vars->target_info.position.x) < 7.0f) {
            if (self->cur_seq != 2) {
                moby_anim_blend(self, 2, 0, 8);
            }
            moby_joint_matrix(self, 3, joint_matrix);
            v50 = joint_matrix[1];
            v60 = joint_matrix[3];
            vec_set_length(&v70, &v50, -0.85f);
            vec_set_length(&v80, &v50, -2.6f);
            vec_set_length(&v90, &v50, -5.0f);
            vec_set_length(&vA0, &v50, -7.5f);
            vec_add_ba(&v70, &v70, &v60);
            vec_add_ba(&v80, &v80, &v60);
            vec_add_ba(&v90, &v90, &v60);
            vec_add_ab(&vA0, &vA0, &v60);
            v70.z -= 0.1f;
            v80.z -= 0.1f;
            vec_set_length(&vB0, &joint_matrix[1], -(rand_range(15.0f, 25.0f) * 0.0200000007f));
            ball_damage_pushed(self, &v70, 0.5f, (f32)vars->damage.damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v80, 0.75f, (f32)vars->damage.damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v90, 1.25f, (f32)vars->damage.damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &vA0, 1.25f, (f32)vars->damage.damage, 1, 1.0f, 0, 1, 0);
            for (cnt1 = 0; cnt1 < 3; cnt1++) {
                vec_jitter(&v60, 0.1f);
                vec_jitter(&vB0, 0.02f);
                particle_spawn_flame(&v60, &vB0, 0x15, 0x808080, 0x1E, 0x7F, 0x20, 0,
                                  rand_range(0.4f, 0.6f) * 210000.0f,
                                  rand_range(1.0f, 1.5f) * 210000.0f,
                                  rand_range_signed(0.0f, 0.002f));
            }
            for (k4 = 0; k4 < 3; k4++) {
                vec_jitter(&v60, 0.1f);
                vec_jitter(&vB0, 0.02f);
                particle = particle_spawn_flame(&v60, &vB0, 0x15, 0x800000, 0x1E, 0x7F, 0x60, 0,
                                      rand_range(0.4f, 0.6f) * 210000.0f,
                                      rand_range(1.0f, 1.5f) * 210000.0f,
                                      rand_range_signed(0.0f, 0.002f));
                if (particle != 0) {
                    particle->texture = *particle_texture_lists_l07.unk_5C;
                }
            }
        } else {
            if (vars->sound_slot != -1) {
                sound_slot = (struct SoundSlot *)(sound_slots_base + (vars->sound_slot << 7));
                if (sound_slot->owner == self && sound_slot->state != 0) {
                    sound_stop(vars->sound_slot);
                }
            }
            vars->sound_slot = -1;
            if (timer_tick(&vars->shot_cooldown)) {
                if (self->cur_seq != 1) {
                    moby_anim_blend(self, 1, 0, 8);
                }
            } else {
                if (self->cur_seq != 0) {
                    moby_anim_blend(self, 0, 0, 8);
                }
            }
            if (anim_frame_reached(self, 0.5f) && self->prev_seq == 1) {
                moby_point_position(self, 4, joint_matrix);
                vec_sub_ba(&joint_matrix[1], &vars->target_info.position.x, &joint_matrix[0]);
                vec_set_length(&joint_matrix[1], &joint_matrix[1], 0.90000004f);
                moby_play_sound(5, 0, self);
                glow_shot_spawn(self, &joint_matrix[0], &joint_matrix[1], 1, 0x96, 0, (f32)vars->damage.damage2, 2.0f, 0.0f);
                vars->shot_cooldown = 0x25;
            }
        }
        break;
    case 5:
        path_index = vars->path_index;
        if (path_index != -1) {
            walker_follow_path_by_index(self, path_index);
        }
        if (self->state_time > 0xB4) {
            if (self->cur_seq != 2) {
                moby_anim_blend(self, 2, 0, 8);
            }
            moby_set_state(self, 3, -1);
        }
        break;
    }
    flame_enemy_aim_update(self);
    moby_empty_update_8(self);
}
/* localdecomp:end func_L07_0034FC78 */

/* localdecomp:start func_L07_00350DD8 */
/* from rac2-decomp's func_L16_0040CD88 (store order) */

extern void walker_set_params(void *, f32, f32, f32, f32);
extern void enemy_reset_to_start(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void enemy_group_alert(void *);
extern s32 enemy_find_target(void *, s32, f32, f32, void *, s32, s32, s32, s32, f32, s32, s32, s32);

/* Common per-frame work of this enemy: sets up its pvars on the first frame, probes the ground
   when near the camera, removes it once killed, alerts its group when hit and searches for
   targets. */
void flame_enemy_upkeep(void *self) {
    struct Moby *moby = self;
    struct FlameEnemyUpkeepVars *vars;
    f32 speed;

    vars = moby->pvar;
    if (moby->state == 0) {
        speed = vars->unk_440;
        vars->unk_74 = 0;
        vars->unk_9C = 0;
        vars->reaction.state = 6;
        vars->reaction.behavior = 3;
        vars->reaction.repel = 0.15f;
        vars->walker_radius = 1.868f;
        vars->reaction.probe_range = 0.5f;
        vars->reaction.probe_offset = 0.5f;
        vars->step_up = 0.5f;
        vars->step_down = 0.5f;
        vars->max_slope = 3.1415927f;
        vars->turn_limit = 0.5235988f;
        walker_set_params(moby, (speed + speed) * 0.00040000002f, speed * 0.020000001f, 0.00062831858f, 0.041887905f);
        vars->walker_flags |= 2;
        if (vars->damage.max_health == 0) {
            vars->damage.max_health = 1;
            vars->damage.health = 1.0f;
        }
        vars->damage.suckable = 0;
        vars->damage.life_state = 1;
        vars->damage.riftable = 0;
        moby->scale = moby->pclass->scale * 1.3f;
        vars->damage.look_distance = 0x12;
        vars->damage.look_height = 0x10;
        vars->position_z = moby->position.z;
        vars->unk_260 = moby->position;
        *(vu0_q *)&vars->unk_270 = *(vu0_q *)&moby->rotation;
        if (level_current != 0x10) {
            enemy_reset_to_start(moby);
        } else {
            moby_set_state(moby, 1, 0);
        }
    }
    if (moby->in_view != 0) {
        if (vec_distance_squared(&annihilation_camera, &moby->position) < 1024.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x1E;
        }
    }
    if (vars->damage.life_state == 2) {
        moby_play_sound(4, 0, moby);
        moby_killed(moby, 0, 3);
        moby_remove(moby);
        return;
    }
    if (enemy_take_hit(moby, &vars->reaction, 0, 0, 0) != 0) {
        enemy_group_alert(moby);
    }
    vars->unk_2A0 = enemy_find_target(moby, vars->zone_290, vars->position, 10.0f, 0, 0, 0, 0, 1, 1.0f, 0, 0, 0);
    vars->unk_3B4 = enemy_find_target(moby, vars->zone_3B0, 0.0f, 10.0f, 0, 0, 0, 0, 1, 1.0f, 0, 0, 0);
    moby->position.z = vars->position_z;
}
/* localdecomp:end func_L07_00350DD8 */
