#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "names/variants/levels/shared/weapons/machine_gun_enemy_update.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C4F88 */
extern u8 sound_slots_base[];
extern s32 has_varying_gravity;
extern u8 *areas;
extern u8 *cuboids;
extern u8 triple_beam_aim_offset_from[8];
extern s32 machine_gun_enemy_pre_update(u8 *);
extern void machine_gun_enemy_die(u8 *);
extern void machine_gun_enemy_post_update(u8 *);
extern void machine_gun_enemy_turn_to_target(u8 *);
extern void machine_gun_enemy_fire(u8 *, void *, void *, f32, f32);
extern void moby_remove(u8 *);
extern s32 moby_substate_entered(u8 *);
extern s32 moby_state_entered(u8 *);
extern s32 rand_int(s32, s32);
extern s32 timer_tick_short(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 enemy_knockback_update(u8 *, u8 *);
extern void teleport_fade_start(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(u8 *, s32);
extern void walker_turn_towards(u8 *, f32);
extern f32 fast_atan2(f32, f32);
extern void walker_gravity_move_to(u8 *, void *);
extern void walker_step_facing_point(u8 *, void *);
extern void walker_gravity_step(u8 *, void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_distance(void *, void *);
extern f32 angle_between(f32, f32);
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_joint_point_local(u8 *, s32, void *);
extern s32 anim_frame_reached(u8 *, f32);
extern void moby_point_position(u8 *, s32, void *);
extern u8 *particle_spawn_sparkle(void *, s32, s32, s32, s32, void *, f32, f32, f32, s32);
/* Update for the Machine Gun Enemy. The sub-state (+0x95) is its behavior (0 idle, 1 lost the
   target, 2 engaged, 3 knocked back) and the state (+0x20) its action: it follows a path, walks
   to the target or to the point of its group farthest from it, turns to face, then fires for 200
   frames from two muzzles. */
void machine_gun_enemy_update(u8 *moby) {
    u8 *pvars;
    struct { vu0_v4 v90, va0, vb0, vc0, vd0; } L;
    s32 hit_flags;
    s32 i;
    s32 sound_slot;
    u8 *sound;
    f32 d;
    f32 d1;
    f32 f20;
    f32 f21;
    pvars = *(u8 **)(moby + 0x68);
    if (machine_gun_enemy_pre_update(moby)) {
        moby_remove(moby);
        return;
    }
    /* First the behavior: decides when to engage, give up or react to being knocked back. */
    switch (moby[0x95]) {
    case 0:
        if (moby_substate_entered(moby)) {
            *(s16 *)(pvars + 0x2F6) = (rand_int(0, 0x1E) * 5 + 2) / 6;
        }
        if (*(s16 *)(pvars + 0x234) == 1 && timer_tick_short(pvars + 0x2F6)) {
            moby_set_state(moby, 5, 2);
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            if (*(s32 *)(pvars + 0x408) != -1) {
                u8 *group = areas + *(s32 *)(pvars + 0x408) * 0x30;
                if (*(s16 *)(group + 0x32) != 0) {
                    if (moby[0x43] != 1) {
                        moby_anim_blend(moby, 1, 0, 8);
                    }
                    moby_set_state(moby, 6, -1);
                }
            }
            if (*(s32 *)(pvars + 0x2FC) != -1) {
                moby_set_state(moby, 4, -1);
            }
        } else if (*(s32 *)(pvars + 0x2F8) != 0 && timer_tick_short(pvars + 0x2F6)) {
            moby_set_state(moby, 5, 2);
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            if (*(s32 *)(pvars + 0x408) != -1) {
                u8 *group = areas + *(s32 *)(pvars + 0x408) * 0x30;
                if (*(s16 *)(group + 0x32) != 0) {
                    if (moby[0x43] != 1) {
                        moby_anim_blend(moby, 1, 0, 8);
                    }
                    moby_set_state(moby, 6, -1);
                }
            }
            if (*(s32 *)(pvars + 0x2FC) != -1) {
                moby_set_state(moby, 4, -1);
            }
            *(s32 *)(pvars + 0x2F8) = 0;
            if (*(s32 *)(pvars + 0x2F0) < 0xFA) {
                *(s32 *)(pvars + 0x2F0) = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (*(s16 *)(pvars + 0x234) == 1) {
            moby_set_state(moby, 5, 2);
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            if (*(s32 *)(pvars + 0x408) != -1) {
                u8 *group = areas + *(s32 *)(pvars + 0x408) * 0x30;
                if (*(s16 *)(group + 0x32) != 0) {
                    if (moby[0x43] != 1) {
                        moby_anim_blend(moby, 1, 0, 8);
                    }
                    moby_set_state(moby, 6, -1);
                }
            }
            if (*(s32 *)(pvars + 0x2FC) != -1) {
                moby_set_state(moby, 4, -1);
            }
        } else if (*(s32 *)(pvars + 0x2F0) == 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2:
        if (moby_substate_entered(moby)) {
            if (*(s32 *)(pvars + 0x424) != 0) {
                teleport_fade_start(moby, moby + 0x10, moby + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                *(s32 *)(pvars + 0x424) = 0;
            }
        }
        if (*(s16 *)(pvars + 0x234) != 1 && moby_substate_entered(moby) == 0) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 3, 1);
            *(s32 *)(pvars + 0x2F0) = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3:
        if (moby_substate_entered(moby)) {
            *(s32 *)(pvars + 0x2FC) = -1;
        }
        hit_flags = enemy_knockback_update(moby, pvars + 0x160);
        if ((hit_flags & 1) || *(f32 *)(pvars + 0x30) <= 0.0f) {
            machine_gun_enemy_die(moby);
            vec_set_length(&L.va0, moby + 0xE0, 3.0f);
            vec_add_ba(&L.v90, moby + 0x10, &L.va0);
            explosion_spawn(&L.v90, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 1, 0, 1,
                              0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                              0x280000FF, 0x3064FF, 0);
            moby_play_sound(5, 0, moby);
            sound_slot = *(s32 *)(pvars + 0x420);
            if (sound_slot != -1) {
                sound = sound_slots_base + sound_slot * 0x80;
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    sound_stop(sound_slot);
                }
            }
            *(s32 *)(pvars + 0x420) = -1;
            moby_remove(moby);
            return;
        }
        if (hit_flags & 2) {
            if (*(s16 *)(pvars + 0x234) == 1) {
                moby_set_state(moby, 5, 2);
                if (*(s32 *)(pvars + 0x408) != -1) {
                    u8 *group = areas + *(s32 *)(pvars + 0x408) * 0x30;
                    if (*(s16 *)(group + 0x32) != 0) {
                        if (moby[0x43] != 1) {
                            moby_anim_blend(moby, 1, 0, 8);
                        }
                        moby_set_state(moby, 6, -1);
                    }
                }
            } else {
                moby_set_state(moby, 3, 1);
                *(s32 *)(pvars + 0x2F0) = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    /* Then the action for the current state. */
    switch (moby[0x20]) {
    case 4:
        if (moby_state_entered(moby)) {
            s32 varying_gravity = has_varying_gravity;
            *(s32 *)(pvars + 0xA8) |= 0x400;
            if (varying_gravity != 0) {
                *(s32 *)(pvars + 0xA8) |= 0x10;
            }
            walker_set_params(moby, *(f32 *)(pvars + 0x404) * 2.5f * 0.00040000002f, *(f32 *)(pvars + 0x404) * 0.020000001f,
                              0.010053097f, 0.25132743f);
        }
        if (walker_follow_path_by_index(moby, *(s32 *)(pvars + 0x2FC))) {
            s32 varying_gravity = has_varying_gravity;
            *(s32 *)(pvars + 0x2FC) = -1;
            *(s32 *)(pvars + 0xA8) &= ~0x400;
            if (varying_gravity != 0) {
                *(s32 *)(pvars + 0xA8) &= ~0x10;
            }
            qzero(pvars + 0x110);
            moby_set_state(moby, 5, -1);
            if (*(s32 *)(pvars + 0x408) != -1) {
                u8 *group = areas + *(s32 *)(pvars + 0x408) * 0x30;
                if (*(s16 *)(group + 0x32) != 0) {
                    if (moby[0x43] != 1) {
                        moby_anim_blend(moby, 1, 0, 8);
                    }
                    moby_set_state(moby, 6, -1);
                }
            }
        } else {
            walker_turn_towards(moby, fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
        }
        break;
    case 5:
        if (*(s16 *)(pvars + 0x428) == 0) {
            if (has_varying_gravity != 0) {
                walker_gravity_move_to(moby, pvars + 0x220);
            } else {
                walker_step_facing_point(moby, pvars + 0x220);
            }
        }
        if (vec_distance_xy(moby + 0x10, pvars + 0x220) < 25.0f || *(s16 *)(pvars + 0x428) != 0) {
            moby_set_state(moby, 7, -1);
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        }
        break;
    case 7:
        if (*(s16 *)(pvars + 0x428) != 0) {
            machine_gun_enemy_turn_to_target(moby);
        } else if (has_varying_gravity != 0) {
            vec_sub_ab(&L.v90, pvars + 0x220, moby + 0x10);
            walker_gravity_step(moby, moby + 0x10, &L.v90);
        } else {
            walker_turn_towards(moby, fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
            moby_set_state(moby, 8, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            if (*(s32 *)(pvars + 0x408) != -1) {
                u8 *group = areas + *(s32 *)(pvars + 0x408) * 0x30;
                if (*(s16 *)(group + 0x32) != 0) { u8 *group_again;
                    *(vu0_q *)(pvars + 0x410) =
                        *(vu0_q *)(cuboids + (**(s32 **)(areas + *(s32 *)(pvars + 0x408) * 0x30 + 0x40) << 7) + 0x30);
                    /* Picks the point of the group farthest from the target and more than 2
                       units from the moby. */
                    for (i = 0; i < *(s16 *)((group_again = areas + *(s32 *)(pvars + 0x408) * 0x30) + 0x32); i++) {
                        u8 *cuboid = cuboids +
                                (*(s32 *)(*(u8 **)(areas + *(s32 *)(pvars + 0x408) * 0x30 + 0x40) + i * 4) << 7);
                        f20 = vec_distance_xy(cuboid + 0x30, pvars + 0x220);
                        if ((vec_distance_xy(pvars + 0x410, pvars + 0x220) < f20 || vec_distance_xy(moby + 0x10, pvars + 0x410) < 2.0f) &&
                            2.0f < vec_distance_xy(moby + 0x10, cuboid + 0x30)) {
                            *(vu0_q *)(pvars + 0x410) = *(vu0_q *)(cuboid + 0x30);
                        }
                    }
                }
            }
        }
        if (has_varying_gravity != 0) {
            if (vec_distance(moby + 0x10, pvars + 0x410) < 3.0f) {
                if (has_varying_gravity == 0) {
                    walker_turn_towards(moby, fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                        *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
                    if (!(angle_between(*(f32 *)(moby + 0xF8), fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                                           *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14))) < 0.27925268f)) {
                        break;
                    }
                } else {
                    vec_sub_ab(&L.v90, pvars + 0x220, moby + 0x10);
                    walker_gravity_step(moby, moby + 0x10, &L.v90);
                    moby_set_state(moby, 7, -1);
                    if (moby[0x43] != 3) {
                        moby_anim_blend(moby, 3, 0, 8);
                    }
                    break;
                }
                moby_set_state(moby, 7, -1);

                if (moby[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, 8);
                }
            } else if (has_varying_gravity != 0) {
                walker_gravity_move_to(moby, pvars + 0x410);
            } else {
                walker_step_facing_point(moby, pvars + 0x410);
                walker_turn_towards(moby, fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                    *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
            }
        } else {
            if (vec_distance_xy(moby + 0x10, pvars + 0x410) < 1.0f) {
                if (has_varying_gravity != 0) {
                    vec_sub_ab(&L.v90, pvars + 0x220, moby + 0x10);
                    walker_gravity_step(moby, moby + 0x10, &L.v90);
                    moby_set_state(moby, 7, -1);
                    if (moby[0x43] != 3) {
                        moby_anim_blend(moby, 3, 0, 8);
                    }
                    break;
                } else {

                    walker_turn_towards(moby, fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                        *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
                    if (!(angle_between(*(f32 *)(moby + 0xF8), fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                                           *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14))) < 0.27925268f)) {
                        break;
                    }
                }
                moby_set_state(moby, 7, -1);
                if (moby[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, 8);
                }
            } else if (has_varying_gravity != 0) {
                walker_gravity_move_to(moby, pvars + 0x410);
            } else {
                walker_step_facing_point(moby, pvars + 0x410);
                walker_turn_towards(moby, fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                    *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
            }
        }
        break;
    /* Aims its two arm joint layers at the target (only without varying gravity) and fires on
       alternating animation frames. */
    case 8:
        if (has_varying_gravity == 0) {
            matrix_invert_rotation(&L.vb0, moby + 0xC0);
            vec_sub_ab(&L.v90, pvars + 0x220, moby + 0x10);
            vec_rotate_by_matrix(&L.v90, &L.v90, &L.vb0);
            moby_joint_point_local(moby, 0, &L.va0);
            *(f32 *)(pvars + 0x364) = -fast_atan2(vec_distance_xy(&L.va0, &L.v90), L.v90.z - L.va0.z);
            moby_joint_point_local(moby, 1, &L.va0);
            *(f32 *)(pvars + 0x3E4) = -fast_atan2(vec_distance_xy(&L.va0, &L.v90), L.v90.z - L.va0.z);
        }
        if (*(s16 *)(pvars + 0x428) != 0) {
            machine_gun_enemy_turn_to_target(moby);
        } else {
            walker_turn_towards(moby, fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
        }
        if (has_varying_gravity != 0) {
            vec_sub_ab(&L.v90, pvars + 0x220, moby + 0x10);
            walker_gravity_step(moby, moby + 0x10, &L.v90);
        }
        if (*(u16 *)(moby + 0x96) >= 0xC9) {
            moby_set_state(moby, 9, -1);
            if (moby[0x43] != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
        }
        if ((anim_frame_reached(moby, 2.0f) || anim_frame_reached(moby, 6.0f) || anim_frame_reached(moby, 10.0f) ||
             anim_frame_reached(moby, 14.0f) || anim_frame_reached(moby, 18.0f) || anim_frame_reached(moby, 22.0f) ||
             anim_frame_reached(moby, 26.0f)) &&
            moby[0x42] == 4) {
            moby_point_position(moby, 2, &L.v90);
            f21 = 1.0f;
            f20 = 0.0f;
            vec_sub_ab(&L.va0, pvars + 0x220, &L.v90);
            machine_gun_enemy_fire(moby, &L.v90, &L.va0, (f32)pvars[0x44], *(f32 *)(pvars + 0x40C));
            vec_set_length(&L.vb0, &L.va0, f21);
            vec_add_ab(&L.vb0, &L.vb0, &L.v90);
            particle_spawn_sparkle(&L.vb0, 2, 0x7F1040FF, 0, 2, triple_beam_aim_offset_from, 3.0f, 10.0f, f20, 0);
            particle_spawn_sparkle(&L.vb0, 2, 0x5F5F5F5F, 0, 2, triple_beam_aim_offset_from, f21, 7.0f, f20, 0);
        }
        if ((anim_frame_reached(moby, 4.0f) || anim_frame_reached(moby, 8.0f) || anim_frame_reached(moby, 12.0f) ||
             anim_frame_reached(moby, 16.0f) || anim_frame_reached(moby, 20.0f) || anim_frame_reached(moby, 24.0f) ||
             anim_frame_reached(moby, 28.0f)) &&
            moby[0x42] == 4) {
            moby_point_position(moby, 3, &L.v90);
            f21 = 1.0f;
            f20 = 0.0f;
            vec_sub_ab(&L.va0, pvars + 0x220, &L.v90);
            machine_gun_enemy_fire(moby, &L.v90, &L.va0, (f32)pvars[0x44], *(f32 *)(pvars + 0x40C));
            vec_set_length(&L.vb0, &L.va0, f21);
            vec_add_ab(&L.vb0, &L.vb0, &L.v90);
            particle_spawn_sparkle(&L.vb0, 2, 0x7F1040FF, 0, 2, triple_beam_aim_offset_from, 3.0f, 10.0f, f20, 0);
            particle_spawn_sparkle(&L.vb0, 2, 0x5F5F5F5F, 0, 2, triple_beam_aim_offset_from, f21, 7.0f, f20, 0);
        }
        break;
    case 9:
        if (moby[0x60] & 2) {
            *(s16 *)(pvars + 0x42A) = 0;
            moby_set_state(moby, 5, -1);
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            if (*(s32 *)(pvars + 0x408) != -1) {
                u8 *group = areas + *(s32 *)(pvars + 0x408) * 0x30;
                if (*(s16 *)(group + 0x32) != 0) {
                    if (moby[0x43] != 1) {
                        moby_anim_blend(moby, 1, 0, 8);
                    }
                    moby_set_state(moby, 6, -1);
                }
            }
        }
        break;
    case 1:
    case 2:
    case 3:
        break;
    }
    machine_gun_enemy_post_update(moby);
}
/* localdecomp:end func_L05_003C4F88 */

/* localdecomp:start func_L05_003C6080 */
extern u8 sound_slots_base[];
extern s32 level_current;
extern s32 machine_gun_enemy_init_003C6080(void);
extern s32 moby_play_sound(s32, s32, void *);
extern void machine_gun_enemy_die_003C6080(u8 *a0);
extern s32 func_L01_00452FB0_003C6080(void *, void *, s32, s32, s32);
extern void machine_gun_enemy_alert_group(void *);
extern void moby_bangles_break_by_health(void *, void *, void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, f32);

/* Runs before the Machine Gun Enemy's own states: initializes it, keeps its looping sound going,
   handles hits, infection and death, and picks a target. Returns 1 when the rest of the update
   must be skipped. */
s32 machine_gun_enemy_pre_update(u8 *moby) {
    u8 *pvars;
    u8 *sound;
    s32 sound_slot;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        if (machine_gun_enemy_init_003C6080() != 0) {
            return 1;
        }
    }
    sound_slot = *(s32 *)(pvars + 0x420);
    if (sound_slot == -1 || (sound = sound_slots_base + sound_slot * 0x80, *(u8 **)(sound + 0xDC) != moby) || sound[0xD0] == 0) {
        *(s32 *)(pvars + 0x420) = moby_play_sound(3, 4, moby);
    }
    if (pvars[0x3E] == 2) {
        machine_gun_enemy_die_003C6080(moby);
        return 1;
    }
    if (moby[0xBC] != 0) {
        moby[0xBC] = moby[0xBC] - 1;
    }
    if (moby[0x20] == 4 && level_current == 0xB) {
        if (func_L01_00452FB0_003C6080(moby, pvars + 0x160, 0, 0, 1) != 0) {
            if (moby[0xBC] == 0) {
                moby_play_sound(4, 0, moby);
                moby[0xBC] = 0x19;
            }
            *(s16 *)(pvars + 0x42A) = 1;
            machine_gun_enemy_alert_group(moby);
        }
    } else {
        if (func_L01_00452FB0_003C6080(moby, pvars + 0x160, 0, 0, 0) != 0) {
            if (moby[0xBC] == 0) {
                moby_play_sound(4, 0, moby);
                moby[0xBC] = 0x19;
            }
            *(s16 *)(pvars + 0x42A) = 1;
            machine_gun_enemy_alert_group(moby);
        }
    }
    moby_bangles_break_by_health(moby, pvars + 0x240, pvars + 0x30);
    enemy_infection_update(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
        machine_gun_enemy_die_003C6080(moby);
        return 1;
    }
    if (pvars[0x5F] != 0) {
        enemy_roster_add(moby, 5);
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2E0), *(f32 *)(pvars + 0x2E4), 10.0f, 0, 0, 0, 0, 3, 0, 0, 0, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2E8), *(f32 *)(pvars + 0x2EC), 10.0f, 0, 0, 0, 0, 3, 0, 0, 0, 1.0f);
        }
    } else {
        enemy_roster_add(moby, 3);
        if (*(s16 *)(pvars + 0x42A) != 0) {
            enemy_find_target(moby, -1, 256.0f, 256.0f, 0, 0, 0, 0, 1, 0, 0, 0, 1.0f);
        } else if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2E0), *(f32 *)(pvars + 0x2E4), 10.0f, 0, 0, 0, 0, 1, 0, 0, 0, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2E8), *(f32 *)(pvars + 0x2EC), 10.0f, 0, 0, 0, 0, 1, 0, 0, 0, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L05_003C6080 */

/* localdecomp:start func_L05_003C63A8 */
struct MachineGunEnemyVars;
typedef struct {
    u8 pad0[0x68];
    struct MachineGunEnemyVars *v68;
    u8 pad6C[0x10];
    s16 h7C;
} MachineGunEnemyMoby;
typedef struct MachineGunEnemyVars {
    u8 pad0[0x30];
    f32 health;
    s16 max_health;
    u8 pad36[0x3];
    u8 b39;
    u8 pad3A[0x4];
    u8 b3E;
    u8 b3F;
    f32 f40;
    u8 pad44[0x14];
    u8 b58;
    u8 pad59[0x1];
    u8 b5A;
    u8 pad5B[0x9];
    u8 b64;
    u8 pad65[0xB];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    u8 pad84[0x18];
    union { f32 f; s32 i; } u9C;
    f32 fA0;
    u8 padA4[0x4];
    s32 wA8;
    u8 padAC[0xC4];
    u8 b170;
    u8 pad171[0x1F];
    f32 f190;
    f32 f194;
    u8 pad198[0x4];
    f32 f19C;
    u8 pad1A0[0x8];
    u8 b1A8;
    u8 pad1A9[0x2E];
    u8 b1D7;
    u8 b1D8;
    u8 b1D9;
    u8 b1DA;
    u8 b1DB;
    u8 pad1DC[0x244];
    s32 sound_slot;
    s32 w424;
    s16 holds_position;
} MachineGunEnemyVars;
extern s32 has_varying_gravity;
extern s32 frame_counter;
extern s32 machine_gun_enemy_kill_count;
extern vu0_v4 collision_hit_point;
extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Sets up a new Machine Gun Enemy: walker settings, health (100 unless set), a few pvar defaults
   and the first state. In levels with varying gravity it also drops the moby onto the ground
   below along its up axis. Returns 0. */
s32 machine_gun_enemy_init(u8 *moby) {
    MachineGunEnemyVars *pvars = ((MachineGunEnemyMoby *)moby)->v68;
    vu0_v4 basis[4];
    vu0_v4 probe_top;
    vu0_v4 probe_bottom;
    vu0_v4 landed_basis[4];

    ((MachineGunEnemyMoby *)moby)->h7C = 0x7F;
    if (has_varying_gravity != 0) {
        *(s16 *)(moby + 0x32) = 0xFF;
        *(u16 *)(moby + 0x34) |= 0x100;
        gravity_direction(moby + 0x10, basis, 0);
        matrix_align_to_down(moby + 0xC0, &basis[0], &basis[1]);
        vec_set_length(&probe_top, moby + 0xE0, 0.5f);
        vec_set_length(&probe_bottom, moby + 0xE0, -4.0f);
        vec_add_ba(&probe_top, &probe_top, moby + 0x10);
        vec_add_ba(&probe_bottom, &probe_bottom, moby + 0x10);
        if (coll_line(&probe_top, &probe_bottom, 2, moby, 0) != 0) {
            *(vu0_v4 *)(moby + 0x10) = collision_hit_point;
            gravity_direction(moby + 0x10, landed_basis, 0);
            matrix_align_to_down(moby + 0xC0, &landed_basis[0], &landed_basis[1]);
        }
        pvars->holds_position = 0;
    }
    pvars->b170 = 0xA;
    pvars->b1A8 = 3;
    pvars->b1D7 = 1;
    pvars->b1DB = 0xFF;
    pvars->b1D8 = 0;
    pvars->b1D9 = 0;
    pvars->b1DA = 0;
    pvars->f19C = 0.15f;
    pvars->f70 = 0.7f;
    pvars->f78 = pvars->f74 = pvars->f194 = pvars->f190 = 0.5f;
    pvars->f7C = 1.0f;
    pvars->f80 = 0.7853982f;
    pvars->fA0 = 0.34906584f;
    pvars->u9C.f = 0.00392f;
    if (has_varying_gravity != 0) {
        pvars->u9C.i = 0;
    }
    pvars->wA8 |= 4;
    if (has_varying_gravity == 0) {
        pvars->wA8 |= 0x14;
    }
    walker_set_params(moby, 0.012f, 0.20000002f, 0.010053097f, 0.25132743f);
    pvars->b58 = 0x14;
    pvars->b5A = 0xE;
    if (pvars->max_health == 0) {
        pvars->max_health = 0x64;
        pvars->health = 100.0f;
    }
    pvars->b39 = 1;
    pvars->b3E = 1;
    pvars->b3F = 0;
    pvars->b64 = 0;
    pvars->sound_slot = -1;
    pvars->f40 = 2.0f;
    moby_set_state(moby, 1, 0);
    if (moby[0x43] != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    if (pvars->w424 != 0) {
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    if (pvars->holds_position != 0) {
        pvars->wA8 |= 4;
        *(u16 *)(moby + 0x34) |= 0x100;
        pvars->f80 = 12.566371f;
        pvars->wA8 |= 1;
    }
    if (frame_counter == 0) {
        machine_gun_enemy_kill_count = 0;
    }
    return 0;
}
/* localdecomp:end func_L05_003C63A8 */

/* localdecomp:start func_L05_003C66F0 */
extern void moby_killed(void *, s32, s32);
extern void moby_break_apart(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                              f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern void skill_point_award(s32);
extern s32 level_current;
extern s32 machine_gun_enemy_kill_count;
extern u8 triple_beam_aim_offset_from[8];

/* Kills the Machine Gun Enemy and throws its debris. In level 0x11, kills of one kind (pvars
   +0x60 set or +0x47 equal to 0x87, probably the weapon used) are counted, and the 40th awards
   skill point 0x13. */
void machine_gun_enemy_die(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (level_current == 0x11 && (pvars[0x60] != 0 || pvars[0x47] == 0x87)) {
        machine_gun_enemy_kill_count = machine_gun_enemy_kill_count + 1;
        if (machine_gun_enemy_kill_count >= 0x28) {
            skill_point_award(0x13);
        }
    }
    moby_killed(moby, 0, 3);
    moby_break_apart(moby, 0x3FFF, triple_beam_aim_offset_from, 1, 0x28, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0);
}
/* localdecomp:end func_L05_003C66F0 */

/* localdecomp:start func_L05_003C67C0 */
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern u8 camera_position[];

/* Per-frame housekeeping for the Machine Gun Enemy: ticks its timers and frame counter, drives
   its joint layers, pulses its color and, when it is drawn and within 32 units of (probably) the
   camera, probes for the ground. */
void machine_gun_enemy_post_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 gain;
    f32 damping;
    timer_tick(pvars + 0x2F0);
    timer_tick_short(pvars + 0x2F4);
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        (*(u16 *)(moby + 0x96))++;
    }
    joint_layer_target_scale_by_flag(moby, pvars + 0x260, 4, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_position, moby + 0x10) < 1024.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x1E;
        }
    }
    gain = 0.0432000011f;
    *(f32 *)(pvars + 0x42C) = angle_add(*(f32 *)(pvars + 0x42C), 0.069813177f);
    damping = 0.432000041f;
    *(s32 *)(moby + 0x78) = colour_lerp(0x80A0A0A0, 0x60101010, (fast_sin(*(f32 *)(pvars + 0x42C)) + 1.0f) * 0.5f);
    joint_layer_drive(moby, pvars + 0x300, 0, gain, damping);
    joint_layer_drive(moby, pvars + 0x380, 1, gain, damping);
}
/* localdecomp:end func_L05_003C67C0 */
