#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/shared_weapons_records.h"
#include "structs/sound.h"
#include "structs/weapons_types.h"
#include "structs/cuboid.h"
#include "structs/weapon.h"

/* localdecomp:start func_L05_003C2EC0 */
extern u8 sound_slots_base_us[];
extern s32 has_varying_gravity_us;
extern u8 *areas_us;
extern u8 *cuboids_us;
extern u8 D_L05_001D66B0[8];
extern s32 machine_gun_enemy_pre_update_us(struct Moby *);
extern void machine_gun_enemy_die(struct Moby *);
extern void machine_gun_enemy_post_update_us(struct Moby *);
extern void machine_gun_enemy_turn_to_target(struct Moby *);
extern void machine_gun_enemy_fire_us(struct Moby *, void *, void *, f32, f32);
extern void moby_remove_us(struct Moby *);
extern s32 moby_substate_entered(struct Moby *);
extern s32 moby_state_entered(struct Moby *);
extern s32 rand_int_us(s32, s32);
extern s32 timer_tick_short_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 enemy_knockback_update(struct Moby *, u8 *);
extern void teleport_fade_start(struct Moby *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(struct Moby *, s32);
extern void walker_turn_towards(struct Moby *, f32);
extern f32 fast_atan2_us(f32, f32);
extern void walker_gravity_move_to(struct Moby *, void *);
extern void walker_step_facing_point(struct Moby *, void *);
extern void walker_gravity_step(struct Moby *, void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 vec_distance_us(void *, void *);
extern f32 angle_between_us(f32, f32);
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void moby_joint_point_local(struct Moby *, s32, void *);
extern s32 anim_frame_reached_us(struct Moby *, f32);
extern void moby_point_position_us(struct Moby *, s32, void *);
extern u8 *particle_spawn_sparkle(void *, s32, s32, s32, s32, void *, f32, f32, f32, s32);


/*
 * Update for the Machine struct WeaponRow Enemy. The sub-state is its behavior (0 idle, 1 lost the target, 2
 * engaged, 3 knocked back) and the state its action: it follows a path, walks to the target or to
 * the point of its group farthest from it, turns to face, then fires for 200 frames from two
 * muzzles.
 */
void machine_gun_enemy_update_us(struct Moby *a0) {
    struct MachineGunEnemyVars *s;
    struct { vu0_v4 v90, va0, vb0, vc0, vd0; } L;
    s32 f;
    s32 i;
    s32 id;
    struct SoundSlot *snd;
    f32 d;
    f32 d1;
    f32 f20;
    f32 f21;
    s = a0->pvar;
    if (machine_gun_enemy_pre_update_us(a0)) {
        moby_remove_us(a0);
        return;
    }
    switch (a0->behavior) {
    case 0:
        if (moby_substate_entered(a0)) {
            s->timer_2F6 = rand_int_us(0, 0x1E);
        }
        if (s->target_info.valid == 1 && timer_tick_short_us(&s->timer_2F6)) {
            moby_set_state(a0, 5, 2);
            if (a0->cur_seq != 1) {
                moby_anim_blend_us(a0, 1, 0, 10);
            }
            if (s->unk_408 != -1) {
                u8 *e = areas_us + s->unk_408 * 0x30;
                if (((MachineGunEnemyUpdateGroup *)e)->unk_32 != 0) {
                    if (a0->cur_seq != 1) {
                        moby_anim_blend_us(a0, 1, 0, 10);
                    }
                    moby_set_state(a0, 6, -1);
                }
            }
            if (s->path_index != -1) {
                moby_set_state(a0, 4, -1);
            }
        } else if (s->unk_2F8 != 0 && timer_tick_short_us(&s->timer_2F6)) {
            moby_set_state(a0, 5, 2);
            if (a0->cur_seq != 1) {
                moby_anim_blend_us(a0, 1, 0, 10);
            }
            if (s->unk_408 != -1) {
                u8 *e = areas_us + s->unk_408 * 0x30;
                if (((MachineGunEnemyUpdateGroup *)e)->unk_32 != 0) {
                    if (a0->cur_seq != 1) {
                        moby_anim_blend_us(a0, 1, 0, 10);
                    }
                    moby_set_state(a0, 6, -1);
                }
            }
            if (s->path_index != -1) {
                moby_set_state(a0, 4, -1);
            }
            s->unk_2F8 = 0;
            if (s->timer_2F0 < 300) {
                s->timer_2F0 = rand_int_us(0x1E0, 0x258);
            }
        }
        break;
    case 1:
        if (s->target_info.valid == 1) {
            moby_set_state(a0, 5, 2);
            if (a0->cur_seq != 1) {
                moby_anim_blend_us(a0, 1, 0, 10);
            }
            if (s->unk_408 != -1) {
                u8 *e = areas_us + s->unk_408 * 0x30;
                if (((MachineGunEnemyUpdateGroup *)e)->unk_32 != 0) {
                    if (a0->cur_seq != 1) {
                        moby_anim_blend_us(a0, 1, 0, 10);
                    }
                    moby_set_state(a0, 6, -1);
                }
            }
            if (s->path_index != -1) {
                moby_set_state(a0, 4, -1);
            }
        } else if (s->timer_2F0 == 0) {
            moby_set_state(a0, 1, 0);
        }
        break;
    case 2:
        if (moby_substate_entered(a0)) {
            if (s->unk_424 != 0) {
                teleport_fade_start(a0, &a0->position, &a0->rotation, 0, 2, 3, 45, 45, 0xFF8040, 0x8F1010);
                s->unk_424 = 0;
            }
        }
        if (s->target_info.valid != 1 && moby_substate_entered(a0) == 0) {
            if (a0->cur_seq != 0) {
                moby_anim_blend_us(a0, 0, 0, 10);
            }
            moby_set_state(a0, 3, 1);
            s->timer_2F0 = rand_int_us(0x244, 0x258);
        }
        break;
    case 3:
        if (moby_substate_entered(a0)) {
            s->path_index = -1;
        }
        f = enemy_knockback_update(a0, &s->reaction);
        if ((f & 1) || s->damage.health <= 0.0f) {
            machine_gun_enemy_die(a0);
            vec_set_length_us(&L.va0, &a0->matrix[2], 3.0f);
            vec_add_ba(&L.v90, &a0->position, &L.va0);
            explosion_spawn_us(&L.v90, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 1, 0, 1,
                              0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                              0x280000FF, 0x3064FF, 0);
            moby_play_sound_us(5, 0, a0);
            id = s->sound_slot;
            if (id != -1) {
                snd = sound_slots_base_us + id * 0x80;
                if (snd->owner == a0 && snd->state != 0) {
                    sound_stop_us(id);
                }
            }
            s->sound_slot = -1;
            moby_remove_us(a0);
            return;
        }
        if (f & 2) {
            if (s->target_info.valid == 1) {
                moby_set_state(a0, 5, 2);
                if (s->unk_408 != -1) {
                    u8 *e = areas_us + s->unk_408 * 0x30;
                    if (((MachineGunEnemyUpdateGroup *)e)->unk_32 != 0) {
                        if (a0->cur_seq != 1) {
                            moby_anim_blend_us(a0, 1, 0, 10);
                        }
                        moby_set_state(a0, 6, -1);
                    }
                }
            } else {
                moby_set_state(a0, 3, 1);
                s->timer_2F0 = rand_int_us(0x244, 0x258);
            }
        }
        break;
    }
    switch (a0->state) {
    case 4:
        if (moby_state_entered(a0)) {
            s32 g = has_varying_gravity_us;
            s->walker.flags |= 0x400;
            if (g != 0) {
                s->walker.flags |= 0x10;
            }
            walker_set_params(a0, s->unk_404 * 2.5f * 0.000277777785f, s->unk_404 * NTSC_FRAME_TIME,
                              DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (walker_follow_path_by_index(a0, s->path_index)) {
            s32 g = has_varying_gravity_us;
            s->path_index = -1;
            s->walker.flags &= ~0x400;
            if (g != 0) {
                s->walker.flags &= ~0x10;
            }
            qzero(&s->walker.velocity);
            moby_set_state(a0, 5, -1);
            if (s->unk_408 != -1) {
                u8 *e = areas_us + s->unk_408 * 0x30;
                if (((MachineGunEnemyUpdateGroup *)e)->unk_32 != 0) {
                    if (a0->cur_seq != 1) {
                        moby_anim_blend_us(a0, 1, 0, 10);
                    }
                    moby_set_state(a0, 6, -1);
                }
            }
        } else {
            walker_turn_towards(a0, fast_atan2_us(s->target_info.position.x - a0->position.x,
                                                s->target_info.position.y - a0->position.y));
        }
        break;
    case 5:
        if (s->holds_position == 0) {
            if (has_varying_gravity_us != 0) {
                walker_gravity_move_to(a0, &s->target_info.position);
            } else {
                walker_step_facing_point(a0, &s->target_info.position);
            }
        }
        if (vec_distance_xy_us(&a0->position, &s->target_info.position) < 25.0f || s->holds_position != 0) {
            moby_set_state(a0, 7, -1);
            if (a0->cur_seq != 3) {
                moby_anim_blend_us(a0, 3, 0, 10);
            }
        }
        break;
    case 7:
        if (s->holds_position != 0) {
            machine_gun_enemy_turn_to_target(a0);
        } else if (has_varying_gravity_us != 0) {
            vec_sub_ab(&L.v90, &s->target_info.position, &a0->position);
            walker_gravity_step(a0, &a0->position, &L.v90);
        } else {
            walker_turn_towards(a0, fast_atan2_us(s->target_info.position.x - a0->position.x,
                                                s->target_info.position.y - a0->position.y));
        }
        if (a0->anim_flags & 2) {
            if (a0->cur_seq != 4) {
                moby_anim_blend_us(a0, 4, 0, 10);
            }
            moby_set_state(a0, 8, -1);
        }
        break;
    case 6:
        if (moby_state_entered(a0)) {
            if (s->unk_408 != -1) {
                u8 *e = areas_us + s->unk_408 * 0x30;
                if (((MachineGunEnemyUpdateGroup *)e)->unk_32 != 0) { u8 *e2;
                    *(vu0_q *)&s->goal_410 =
                        *(vu0_q *)&((Cuboid *)((u8 *)cuboids_us + (*((MachineGunEnemyUpdateAreas *)(areas_us + s->unk_408 * 0x30))->unk_40 << 7)))->position;
                    for (i = 0; i < ((MachineGunEnemyUpdateGroup *)(e2 = areas_us + s->unk_408 * 0x30))->unk_32; i++) {
                        u8 *w = cuboids_us +
                                (((s32 *)((((MachineGunEnemyUpdateAreas *)(areas_us + s->unk_408 * 0x30))->unk_40)))[i] << 7);
                        f20 = vec_distance_xy_us(w + 0x30, &s->target_info.position);
                        if ((vec_distance_xy_us(&s->goal_410, &s->target_info.position) < f20 || vec_distance_xy_us(&a0->position, &s->goal_410) < 2.0f) &&
                            2.0f < vec_distance_xy_us(&a0->position, w + 0x30)) {
                            *(vu0_q *)&s->goal_410 = *(vu0_q *)&((Cuboid *)w)->position;
                        }
                    }
                }
            }
        }
        if (has_varying_gravity_us != 0) {
            if (vec_distance_us(&a0->position, &s->goal_410) < 3.0f) {
                if (has_varying_gravity_us == 0) {
                    walker_turn_towards(a0, fast_atan2_us(s->target_info.position.x - a0->position.x,
                                                        s->target_info.position.y - a0->position.y));
                    if (((angle_between_us(a0->rotation.z, fast_atan2_us(s->target_info.position.x - a0->position.x,
                                                                           s->target_info.position.y - a0->position.y)) < DEG_TO_RAD(16.0f)) == 0)) {
                        break;
                    }
                } else {
                    vec_sub_ab(&L.v90, &s->target_info.position, &a0->position);
                    walker_gravity_step(a0, &a0->position, &L.v90);
                    moby_set_state(a0, 7, -1);
                    if (a0->cur_seq != 3) {
                        moby_anim_blend_us(a0, 3, 0, 10);
                    }
                    break;
                }
                moby_set_state(a0, 7, -1);

                if (a0->cur_seq != 3) {
                    moby_anim_blend_us(a0, 3, 0, 10);
                }
            } else if (has_varying_gravity_us != 0) {
                walker_gravity_move_to(a0, &s->goal_410);
            } else {
                walker_step_facing_point(a0, &s->goal_410);
                walker_turn_towards(a0, fast_atan2_us(s->target_info.position.x - a0->position.x,
                                                    s->target_info.position.y - a0->position.y));
            }
        } else {
            if (vec_distance_xy_us(&a0->position, &s->goal_410) < 1.0f) {
                if (has_varying_gravity_us != 0) {
                    vec_sub_ab(&L.v90, &s->target_info.position, &a0->position);
                    walker_gravity_step(a0, &a0->position, &L.v90);
                    moby_set_state(a0, 7, -1);
                    if (a0->cur_seq != 3) {
                        moby_anim_blend_us(a0, 3, 0, 10);
                    }
                    break;
                } else {

                    walker_turn_towards(a0, fast_atan2_us(s->target_info.position.x - a0->position.x,
                                                        s->target_info.position.y - a0->position.y));
                    if (((angle_between_us(a0->rotation.z, fast_atan2_us(s->target_info.position.x - a0->position.x,
                                                                           s->target_info.position.y - a0->position.y)) < DEG_TO_RAD(16.0f)) == 0)) {
                        break;
                    }
                }
                moby_set_state(a0, 7, -1);
                if (a0->cur_seq != 3) {
                    moby_anim_blend_us(a0, 3, 0, 10);
                }
            } else if (has_varying_gravity_us != 0) {
                walker_gravity_move_to(a0, &s->goal_410);
            } else {
                walker_step_facing_point(a0, &s->goal_410);
                walker_turn_towards(a0, fast_atan2_us(s->target_info.position.x - a0->position.x,
                                                    s->target_info.position.y - a0->position.y));
            }
        }
        break;
    case 8:
        if (has_varying_gravity_us == 0) {
            matrix_invert_rotation(&L.vb0, a0->matrix);
            vec_sub_ab(&L.v90, &s->target_info.position, &a0->position);
            vec_rotate_by_matrix_us(&L.v90, &L.v90, &L.vb0);
            moby_joint_point_local(a0, 0, &L.va0);
            s->layer_300.target.y = -fast_atan2_us(vec_distance_xy_us(&L.va0, &L.v90), L.v90.z - L.va0.z);
            moby_joint_point_local(a0, 1, &L.va0);
            s->layer_380.target.y = -fast_atan2_us(vec_distance_xy_us(&L.va0, &L.v90), L.v90.z - L.va0.z);
        }
        if (s->holds_position != 0) {
            machine_gun_enemy_turn_to_target(a0);
        } else {
            walker_turn_towards(a0, fast_atan2_us(s->target_info.position.x - a0->position.x,
                                                s->target_info.position.y - a0->position.y));
        }
        if (has_varying_gravity_us != 0) {
            vec_sub_ab(&L.v90, &s->target_info.position, &a0->position);
            walker_gravity_step(a0, &a0->position, &L.v90);
        }
        if (a0->state_time >= 241) {
            moby_set_state(a0, 9, -1);
            if (a0->cur_seq != 5) {
                moby_anim_blend_us(a0, 5, 0, 10);
            }
        }
        if ((anim_frame_reached_us(a0, 2.0f) || anim_frame_reached_us(a0, 6.0f) || anim_frame_reached_us(a0, 10.0f) ||
             anim_frame_reached_us(a0, 14.0f) || anim_frame_reached_us(a0, 18.0f) || anim_frame_reached_us(a0, 22.0f) ||
             anim_frame_reached_us(a0, 26.0f)) &&
            a0->prev_seq == 4) {
            moby_point_position_us(a0, 2, &L.v90);
            f21 = 1.0f;
            f20 = 0.0f;
            vec_sub_ab(&L.va0, &s->target_info.position, &L.v90);
            machine_gun_enemy_fire_us(a0, &L.v90, &L.va0, (f32)s->damage.damage, s->param_b);
            vec_set_length_us(&L.vb0, &L.va0, f21);
            vec_add_ab(&L.vb0, &L.vb0, &L.v90);
            particle_spawn_sparkle(&L.vb0, 3, 0x7F1040FF, 0, 2, D_L05_001D66B0, 3.0f, 10.0f, f20, 0);
            particle_spawn_sparkle(&L.vb0, 3, 0x5F5F5F5F, 0, 2, D_L05_001D66B0, f21, 7.0f, f20, 0);
        }
        if ((anim_frame_reached_us(a0, 4.0f) || anim_frame_reached_us(a0, 8.0f) || anim_frame_reached_us(a0, 12.0f) ||
             anim_frame_reached_us(a0, 16.0f) || anim_frame_reached_us(a0, 20.0f) || anim_frame_reached_us(a0, 24.0f) ||
             anim_frame_reached_us(a0, 28.0f)) &&
            a0->prev_seq == 4) {
            moby_point_position_us(a0, 3, &L.v90);
            f21 = 1.0f;
            f20 = 0.0f;
            vec_sub_ab(&L.va0, &s->target_info.position, &L.v90);
            machine_gun_enemy_fire_us(a0, &L.v90, &L.va0, (f32)s->damage.damage, s->param_b);
            vec_set_length_us(&L.vb0, &L.va0, f21);
            vec_add_ab(&L.vb0, &L.vb0, &L.v90);
            particle_spawn_sparkle(&L.vb0, 3, 0x7F1040FF, 0, 2, D_L05_001D66B0, 3.0f, 10.0f, f20, 0);
            particle_spawn_sparkle(&L.vb0, 3, 0x5F5F5F5F, 0, 2, D_L05_001D66B0, f21, 7.0f, f20, 0);
        }
        break;
    case 9:
        if (a0->anim_flags & 2) {
            s->unk_42A = 0;
            moby_set_state(a0, 5, -1);
            if (a0->cur_seq != 1) {
                moby_anim_blend_us(a0, 1, 0, 10);
            }
            if (s->unk_408 != -1) {
                u8 *e = areas_us + s->unk_408 * 0x30;
                if (((MachineGunEnemyUpdateGroup *)e)->unk_32 != 0) {
                    if (a0->cur_seq != 1) {
                        moby_anim_blend_us(a0, 1, 0, 10);
                    }
                    moby_set_state(a0, 6, -1);
                }
            }
        }
        break;
    case 1:
    case 2:
    case 3:
        break;
    }
    machine_gun_enemy_post_update_us(a0);
}
/* localdecomp:end func_L05_003C2EC0 */
