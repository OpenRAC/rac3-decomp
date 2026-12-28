#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L13_003AA178 */
extern s32 D_001D545C_sda_003AA178;
__asm__(".extern D_001D545C_sda_003AA178, 4");
extern s32 D_001D545C_003AA178;
__asm__(".extern D_001D545C_003AA178, 16");
extern u8 D_0014275C_003AA178[];
extern u8 D_0014275B_003AA178[];
extern s32 game_mode_current_kerwan_us;
__asm__(".extern D_L13_001D6694, 4");
extern s32 D_L13_001DE734;
__asm__(".extern D_L13_001DE734, 4");
extern f32 tyhrranoid_health_scale_override_us;
__asm__(".extern D_L13_001DA930, 4");
extern f32 tyhrranoid_damage_scale_override_us;
__asm__(".extern D_L13_001DA938, 4");
extern f32 tyhrranoid_path_max_speed_us;
__asm__(".extern D_L13_001DE690, 4");
extern f32 tyhrranoid_path_acceleration_us;
__asm__(".extern D_L13_001DE694, 4");
extern f32 tyhrranoid_path_deceleration_us;
__asm__(".extern D_L13_001DE698, 4");
extern f32 D_L13_001DE6A8;
__asm__(".extern D_L13_001DE6A8, 4");
extern f32 D_L13_001DE6AC;
__asm__(".extern D_L13_001DE6AC, 4");
extern f32 D_L13_001DE6C0;
__asm__(".extern D_L13_001DE6C0, 4");
extern f32 D_L13_001DE6C4;
__asm__(".extern D_L13_001DE6C4, 4");
extern f32 D_L13_001DE6C8;
__asm__(".extern D_L13_001DE6C8, 4");
extern f32 D_L13_001DE6D0;
__asm__(".extern D_L13_001DE6D0, 4");
extern f32 D_L13_001DE6D4;
__asm__(".extern D_L13_001DE6D4, 4");
extern f32 tyhrranoid_turn_anim_speed_us;
__asm__(".extern D_L13_001DE6D8, 4");
extern f32 tyhrranoid_timer_random_fraction_us;
__asm__(".extern D_L13_001DE6F0, 4");
extern s32 tyhrranoid_idle_fidget_frames_us;
__asm__(".extern D_L13_001DE6F4, 4");
extern s32 tyhrranoid_wait_frames_us;
__asm__(".extern D_L13_001DE6F8, 4");
extern s32 tyhrranoid_wait_fidget_frames_us;
__asm__(".extern D_L13_001DE6FC, 4");
extern s32 tyhrranoid_aim_hold_frames_us;
__asm__(".extern D_L13_001DE700, 4");
extern u16 tyhrranoid_fire_frames_us;
__asm__(".extern D_L13_001DE704, 4");
extern s32 D_L13_001DE708;
__asm__(".extern D_L13_001DE708, 4");
extern f32 tyhrranoid_appear_scale_rate_us;
__asm__(".extern D_L13_001DE728, 4");
extern f32 D_L13_001DE72C;
__asm__(".extern D_L13_001DE72C, 4");
extern s32 tyhrranoid_appear_frames_us;
__asm__(".extern D_L13_001DE730, 4");
extern f32 tyhrranoid_health_scale_by_level_us[];
extern f32 tyhrranoid_damage_scale_by_level_us[];
extern s32 *path_table_kerwan_us[];
extern s32 D_L13_001D66B0_003AA178;

extern s32 rand_below_us(s32);
extern s32 timer_tick_short_us(s16 *);
extern void vec_scale_us(f32, void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void moby_joint_matrix_us(TyhrranoidFourEyedMoby *, s32, void *);
extern void moby_point_position_us(TyhrranoidFourEyedMoby *, s32, void *);
extern void moby_anim_blend_us(u8 *, s32, s32, s32);
extern f32 raycast_down_height_us(f32, void *, s32, s32);
extern void ball_damage_us(f32, void *, s32, TyhrranoidFourEyedMoby *, void *);
extern void death_list_add(TyhrranoidFourEyedMoby *, s32, void *);
extern s32 challenge_mode_active(void);
extern f32 moby_anim_frame_number(TyhrranoidFourEyedMoby *);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_class_change(TyhrranoidFourEyedMoby *, s32, s32);
extern void damage_info_fill(void *, TyhrranoidFourEyedMoby *, s32, f32, void *);
extern s32 anim_frame_reached_us(f32, TyhrranoidFourEyedMoby *);
extern void moby_gravity_up(TyhrranoidFourEyedMoby *, void *, s32);
extern void matrix_align_to_down(void *, void *, s32);
extern s32 enemy_knockback_update(TyhrranoidFourEyedMoby *, void *);
extern s32 moby_state_entered(TyhrranoidFourEyedMoby *);
extern s32 walker_step_facing_point(TyhrranoidFourEyedMoby *, void *);
extern s32 walker_step_in_place(TyhrranoidFourEyedMoby *);
extern void walker_step_in_place_yaw(f32, TyhrranoidFourEyedMoby *);
extern void walker_turn_towards(f32, TyhrranoidFourEyedMoby *);
extern void walker_set_params(f32, f32, f32, f32, TyhrranoidFourEyedMoby *);
extern s32 walker_follow_path_by_index(TyhrranoidFourEyedMoby *, s32);
extern void walker_set_path(TyhrranoidFourEyedMoby *, s32 *, s32, s32);
extern void moby_sounds_stop(TyhrranoidFourEyedMoby *, s32);
extern s32 game_mode_in_cutscene(void);
extern s16 path_nearest_point(void *, s32 *, s32);
extern void tyhrranoid_reset(u8 *, u8 *);
extern s32 tyhrranoid_init_us(TyhrranoidFourEyedMoby *);
extern s32 tyhrranoid_four_eyed_perceive_us(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_die(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_remove(u8 *, s32);
extern void func_L13_003AC890_003AA178(u8 *);
extern void tyhrranoid_path_or_attack(u8 *);
extern void tyhrranoid_start_attack_us(u8 *);
extern void tyhrranoid_path_or_engage(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_start_engage(u8 *);
extern void tyhrranoid_choose_attack_us(u8 *);
extern void tyhrranoid_start_move_seq2_us(void *);
extern void tyhrranoid_start_move_seq3_us(void *);
extern void tyhrranoid_hover_us(TyhrranoidFourEyedMoby *);
extern s32 tyhrranoid_fly_to_point_us(TyhrranoidFourEyedMoby *, void *);
extern s32 tyhrranoid_fly_path_us(TyhrranoidFourEyedMoby *, s32);
extern void walker_set_speed_params(u8 *, f32, f32, f32);
extern void walker_set_turn_params(void *, f32, f32, f32);
extern f32 *tyhrranoid_pick_spot(TyhrranoidFourEyedMoby *, s32, s32);
extern s32 tyhrranoid_can_engage(u8 *);
extern void tyhrranoid_aim_joint(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_four_eyed_volley_fire_us(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_four_eyed_melee_hit(TyhrranoidFourEyedMoby *);
extern void tyhrranoid_four_eyed_shot_spawn_us(TyhrranoidFourEyedMoby *, void *, void *, s32, s32);


/* Update of the class 0x1B39 Tyhrranoid, flying with what is probably a jetpack or on foot: a
   state machine for waiting, path following, moving to attack spots, shooting, melee, retreating
   and appearing. */
void tyhrranoid_four_eyed_update_us(TyhrranoidFourEyedMoby *m) {
    TyhrranoidFourEyedUpdateTyhrranoidFourEyedVars *p = m->pvars;
    vu0_v4 buf[4];
    vu0_v4 d;

    if (m->state == 0 && tyhrranoid_init_us(m) == 0) {
        return;
    }
    if (tyhrranoid_four_eyed_perceive_us(m) == 0) {
        tyhrranoid_remove((u8 *)m, 1);
        return;
    }
    if (game_mode_current_kerwan_us == 2) {
        if (((u8)m->flags ^ 1) & 1) {
            m->collision = 0;
            m->flags = (m->flags | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            p->unk_3EC = 1;
        }
        return;
    }
    if (p->unk_3EC != 0) {
        TyhrranoidMobyClass *c = m->cls;
        m->flags &= 0xFFBE;
        m->flags |= c->unk_44 & 0x1000;
        m->collision = c->collision;
        p->unk_3EC = 0;
    }
    if ((D_L13_001DE734 != 0 || D_0014275C_003AA178[0] != 0 || D_001D545C_003AA178 == 0x16) && p->unk_3CC == 0) {
        if (D_001D545C_sda_003AA178 != 0x16) {
            moby_class_change(m, 0x1BA3, 0x1B39);
            if (D_001D545C_003AA178 == 0x10 || D_001D545C_003AA178 == 4 || D_001D545C_003AA178 == 9) {
                p->unk_34 = 0x46;
                p->type = 0x2D;
                if (challenge_mode_active() != 0) {
                    p->unk_34 = p->unk_34 * ((D_001D545C_003AA178 == 7 && D_0014275B_003AA178[0] != 0) ? tyhrranoid_health_scale_override_us : tyhrranoid_health_scale_by_level_us[D_001D545C_003AA178]);
                    p->type = p->type * ((D_001D545C_003AA178 == 7 && D_0014275B_003AA178[0] != 0) ? tyhrranoid_damage_scale_override_us : tyhrranoid_damage_scale_by_level_us[D_001D545C_003AA178]);
                }
                p->type2 = p->type;
                p->type22 = p->type;
                p->unk_30 = p->unk_34;
            }
        } else {
            moby_class_change(m, 0x1F07, 0x1B39);
        }
        m->oclass = 0x1B39;
        p->unk_3CC = 1;
    } else if (D_L13_001DE734 == 0 && D_0014275C_003AA178[0] == 0) {
        moby_class_change(m, 0x1B39, 0x1B39);
    }
    if (p->unk_3AD != 0 && game_mode_in_cutscene() != 0) {
        return;
    }
    switch (m->state) {
    case 35:
        if (anim_frame_reached_us(0.0f, m) != 0 && m->anim == 0xB) {
            moby_joint_matrix_us(m, 2, buf);
            vec_sub_ab(&d, &p->tx, &buf[3]);
            vec_set_length_us(&d, &m->vel, 0.5f);
            d.z -= 0.04f;
            tyhrranoid_four_eyed_shot_spawn_us(m, &buf[3], &d, p->type, p->unk_5F ? 0x8010001 : 0x8000001);
        }
        break;
    case 1:
        if (moby_state_entered(m) != 0) {
            p->unk_3BC = (p->unk_3A8);
        }
        tyhrranoid_hover_us(m);
        if (tyhrranoid_can_engage((u8 *)m) != 0 && timer_tick_short_us(&p->unk_3BC) != 0) {
            tyhrranoid_path_or_attack((u8 *)m);
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
            s32 *path;
            walker_set_speed_params(p->unk_150, tyhrranoid_path_max_speed_us * NTSC_FRAME_TIME, tyhrranoid_path_acceleration_us * 0.00027777778450399637f, tyhrranoid_path_deceleration_us * 0.00027777778450399637f);
            path = path_table_kerwan_us[p->path_index2];
            p->path = path;
            buf[0] = m->pos;
            p->unk_218 = path_nearest_point(buf, path, 1);
            if (*path >> 1 < p->unk_218) {
                p->unk_21A = 0;
            } else {
                p->unk_21A = *path - 1;
            }
            if (m->prev != m->state) {
                p->unk_3BC = (p->unk_3A8);
            }
        }
        if (tyhrranoid_can_engage((u8 *)m) != 0) {
            if (timer_tick_short_us(&p->unk_3BC) != 0) {
                tyhrranoid_path_or_attack((u8 *)m);
            }
        } else if (tyhrranoid_fly_path_us(m, p->path_index2) != 0) {
            moby_set_state((u8 *)m, 2, -1);
            break;
        }
        break;
    case 3:
        if (moby_state_entered(m) != 0) {
            s32 *path;
            walker_set_speed_params(p->unk_150, p->unk_3A0 * NTSC_FRAME_TIME, p->unk_3A0 * 0.00027777778450399637f, p->unk_3A0 * 0.00027777778450399637f);
            path = path_table_kerwan_us[p->path_index];
            p->path = path;
            buf[0] = m->pos;
            p->unk_218 = path_nearest_point(buf, path, 1);
            p->unk_21A = 0;
        }
        if (tyhrranoid_can_engage((u8 *)m) != 0) {
            tyhrranoid_start_attack_us((u8 *)m);
        } else if (tyhrranoid_fly_path_us(m, p->path_index) != 0) {
            moby_set_state((u8 *)m, 2, -1);
            break;
        }
        break;
    case 4:
        walker_step_in_place(m);
        if (moby_state_entered(m) != 0) {
            p->unk_3BC = (tyhrranoid_idle_fidget_frames_us + rand_below_us((f32)(tyhrranoid_idle_fidget_frames_us) * tyhrranoid_timer_random_fraction_us));
            if (m->prev != m->state) {
                p->unk_3BE = (p->unk_3A8);
            }
        }
        if (tyhrranoid_can_engage((u8 *)m) != 0) {
            if (timer_tick_short_us(&p->unk_3BE) != 0) {
                tyhrranoid_path_or_engage(m);
            }
        } else if (m->anim == m->anim2) {
            if (m->anim == 0) {
                if (timer_tick_short_us(&p->unk_3BC) != 0 && m->anim2 != 1) {
                    moby_anim_blend_us((u8 *)m, 1, 0, 3);
                }
            } else if (m->anim_flags & 2) {
                moby_anim_blend_us((u8 *)m, 0, 0, 3);
                moby_set_state((u8 *)m, 4, -1);
            }
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            s32 *path = path_table_kerwan_us[p->path_index2];
            f32 d;
            walker_set_params(D_L13_001DE6AC * 0.00027777778450399637f, D_L13_001DE6A8 * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, m);
            d = vec_distance_xy_us(&m->pos, path + 4);
            if (vec_distance_xy_us(&m->pos, path + *path * 4) < d) {
                walker_set_path(m, path, 0, *path - 1);
            } else {
                walker_set_path(m, path, *path - 1, 0);
            }
            p->unk_3BC = (p->unk_3A8);
        }
        if (tyhrranoid_can_engage((u8 *)m) != 0) {
            if (timer_tick_short_us(&p->unk_3BC) != 0) {
                tyhrranoid_path_or_engage(m);
            }
        } else if (walker_follow_path_by_index(m, p->path_index2) != 0) {
            moby_set_state((u8 *)m, 5, -1);
            break;
        }
        break;
    case 6:
        if (moby_state_entered(m) != 0) {
            s32 *path = path_table_kerwan_us[p->path_index];
            p->path = path;
            buf[0] = m->pos;
            p->unk_218 = path_nearest_point(buf, path, 1);
            p->unk_21A = 0;
        }
        if (tyhrranoid_can_engage((u8 *)m) != 0) {
            tyhrranoid_start_engage((u8 *)m);
        } else if (walker_follow_path_by_index(m, p->path_index) != 0) {
            moby_set_state((u8 *)m, 5, -1);
            break;
        }
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            s32 *path = path_table_kerwan_us[p->unk_388];
            p->path = path;
            buf[0] = m->pos;
            p->unk_218 = path_nearest_point(buf, path, 1);
            p->unk_21A = *path - 1;
        }
        if (walker_follow_path_by_index(m, p->unk_388) != 0) {
            m->behavior = 1;
            tyhrranoid_path_or_engage(m);
        }
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            s32 *path;
            walker_set_speed_params(p->unk_150, p->unk_3A0 * NTSC_FRAME_TIME, p->unk_3A0 * 0.00027777778450399637f, p->unk_3A0 * 0.00027777778450399637f);
            path = path_table_kerwan_us[p->path_index];
            p->path = path;
            buf[0] = m->pos;
            p->unk_218 = path_nearest_point(buf, path, 1);
            p->unk_21A = *path - 1;
        }
        if (tyhrranoid_can_engage((u8 *)m) == 0) {
            moby_set_state((u8 *)m, 9, -1);
            break;
        }
        if (tyhrranoid_fly_path_us(m, p->path_index) != 0) {
            tyhrranoid_start_attack_us((u8 *)m);
        }
        break;
    case 9:
        tyhrranoid_hover_us(m);
        if (moby_state_entered(m) != 0) {
            p->unk_3BC = (tyhrranoid_wait_frames_us + rand_below_us((f32)(tyhrranoid_wait_frames_us) * tyhrranoid_timer_random_fraction_us));
        }
        if (tyhrranoid_can_engage((u8 *)m) != 0) {
            tyhrranoid_path_or_attack((u8 *)m);
        } else if (timer_tick_short_us(&p->unk_3BC) != 0) {
            if (p->path_index2 != -1) {
                if (p->path_index != -1) {
                    moby_set_state((u8 *)m, 3, -1);
                } else {
                    moby_set_state((u8 *)m, 2, -1);
                }
            } else {
                if (m->anim2 != 0x18) {
                    moby_anim_blend_us((u8 *)m, 0x18, 0, 0xA);
                }
                moby_set_state((u8 *)m, 1, -1);
            }
        }
        break;
    case 10:
        if (moby_state_entered(m) != 0) {
            walker_set_speed_params(p->unk_150, p->unk_3A4 * NTSC_FRAME_TIME, p->unk_3A4 * 0.00027777778450399637f, p->unk_3A4 * 0.00027777778450399637f);
            p->tgt = tyhrranoid_pick_spot(m, p->area_index2, 1);
        }
        if (tyhrranoid_can_engage((u8 *)m) == 0) {
            moby_set_state((u8 *)m, 9, -1);
            break;
        }
        if ((tyhrranoid_fly_to_point_us(m, p->tgt + 12) & 0x80) || vec_distance_xy_us(&m->pos, p->tgt + 12) < 0.5f) {
            if (m->anim2 != 0x1A) {
                moby_anim_blend_us((u8 *)m, 0x1A, 0, 0xC);
            }
            moby_set_state((u8 *)m, 0xD, -1);
            break;
        }
        break;
    case 11:
        walker_turn_towards(fast_atan2_us(p->tx - m->pos.x, p->ty - m->pos.y), m);
        tyhrranoid_hover_us(m);
        if (m->anim_flags & 2) {
            if (m->anim2 != 0xA) {
                moby_anim_blend_us((u8 *)m, 0xA, 0, 0);
            }
            moby_set_state((u8 *)m, 0xC, -1);
            break;
        }
        break;
    case 12:
        walker_turn_towards(fast_atan2_us(p->tx - m->pos.x, p->ty - m->pos.y), m);
        tyhrranoid_hover_us(m);
        if (moby_state_entered(m) != 0) {
            p->unk_3BC = (tyhrranoid_aim_hold_frames_us + rand_below_us((f32)(tyhrranoid_aim_hold_frames_us) * tyhrranoid_timer_random_fraction_us));
        }
        if (timer_tick_short_us(&p->unk_3BC) != 0) {
            if (m->anim2 != 0xB) {
                moby_anim_blend_us((u8 *)m, 0xB, 0xC, 0);
            }
            moby_set_state((u8 *)m, 0xD, -1);
            break;
        }
        break;
    case 13:
        walker_turn_towards(fast_atan2_us(p->tx - m->pos.x, p->ty - m->pos.y), m);
        if (moby_state_entered(m) != 0) {
            p->unk_3BC = tyhrranoid_fire_frames_us + 1;
        }
        if ((m->anim_flags & 2) && timer_tick_short_us(&p->unk_3BC) != 0) {
            if (m->anim2 != 0x18) {
                moby_anim_blend_us((u8 *)m, 0x18, 0, 0x10);
            }
            moby_set_state((u8 *)m, 0xF, -1);
        }
        if (anim_frame_reached_us(57.0f, m) != 0 && m->anim == 0x1A) {
            tyhrranoid_four_eyed_volley_fire_us(m);
        }
        break;
    case 14:
        walker_turn_towards(fast_atan2_us(p->tx - m->pos.x, p->ty - m->pos.y), m);
        tyhrranoid_hover_us(m);
        if (m->anim_flags & 2) {
            if (m->anim2 != 0xA) {
                moby_anim_blend_us((u8 *)m, 0xA, 0, 0);
            }
            moby_set_state((u8 *)m, 0xF, -1);
            break;
        }
        break;
    case 15:
        walker_turn_towards(fast_atan2_us(p->tx - m->pos.x, p->ty - m->pos.y), m);
        tyhrranoid_hover_us(m);
        if (m->anim_flags & 2) {
            if (tyhrranoid_can_engage((u8 *)m) == 0) {
                if (m->anim2 != 0x18) {
                    moby_anim_blend_us((u8 *)m, 0x18, 0, 6);
                }
                moby_set_state((u8 *)m, 9, -1);
            } else {
                tyhrranoid_start_attack_us((u8 *)m);
            }
        }
        break;
    case 16:
        if (moby_state_entered(m) != 0) {
            m->behavior = 1;
            p->unk_188 &= ~0x414;
            p->unk_17C = 0.011111111380159855f;
            p->unk_3C8 = 0.13333334028720856f;
        }
        if (p->unk_3AE != 0) {
            walker_step_in_place(m);
            damage_info_fill((TyhrranoidDamageInfo *)buf, m, 0x08000000, 1.0f, &D_L13_001D66B0_003AA178);
            ((TyhrranoidDamageInfo *)buf)->unk_18 = 0;
            ((TyhrranoidDamageInfo *)buf)->unk_19 = 1;
            ((TyhrranoidDamageInfo *)buf)->oclass = m->oclass;
            moby_point_position_us(m, 0, &buf[3]);
            ball_damage_us(1.5f, &buf[3], 0x10, m, (TyhrranoidDamageInfo *)buf);
            if (m->pos.z <= raycast_down_height_us(0.5f, &m->pos, 0, 0)) {
                p->unk_17C = 0.0027222223579883575f;
                moby_gravity_up(m, &d, 1);
                matrix_align_to_down(&m->vel, &d, 0);
                m->unk_F0 = 0.0f;
                m->unk_F4 = 0.0f;
                if (m->anim2 != 4) {
                    moby_anim_blend_us((u8 *)m, 4, 1, 4);
                }
                moby_set_state((u8 *)m, 0x11, -1);
                if (p->unk_3AE != 0 && m->anim2 != 0x19) {
                    moby_anim_blend_us((u8 *)m, 0x19, 0, 4);
                }
            }
        } else if (enemy_knockback_update(m, p->unk_70) & 2) {
            p->unk_17C = 0.0027222223579883575f;
            moby_gravity_up(m, buf, 1);
            matrix_align_to_down(&m->vel, buf, 0);
            m->unk_F0 = 0.0f;
            m->unk_F4 = 0.0f;
            walker_set_turn_params(p->unk_150, D_L13_001DE6C0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, D_L13_001DE6C4 * DEG_TO_RAD(1.0f) * 0.00027777778450399637f, D_L13_001DE6C8 * DEG_TO_RAD(1.0f) * 0.00027777778450399637f);
            tyhrranoid_start_engage((u8 *)m);
        }
        break;
    case 17:
        walker_step_in_place(m);
        if (anim_frame_reached_us(20.0f, m) != 0) {
            walker_set_turn_params(p->unk_150, D_L13_001DE6C0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, D_L13_001DE6C4 * DEG_TO_RAD(1.0f) * 0.00027777778450399637f, D_L13_001DE6C8 * DEG_TO_RAD(1.0f) * 0.00027777778450399637f);
            tyhrranoid_start_engage((u8 *)m);
        }
    case 18:
        if (m->anim_flags & 2) {
            walker_set_turn_params(p->unk_150, D_L13_001DE6C0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, D_L13_001DE6C4 * DEG_TO_RAD(1.0f) * 0.00027777778450399637f, D_L13_001DE6C8 * DEG_TO_RAD(1.0f) * 0.00027777778450399637f);
            tyhrranoid_start_engage((u8 *)m);
        }
        break;
    case 19:
        if (moby_state_entered(m) != 0) {
            s32 *path = path_table_kerwan_us[p->path_index];
            p->path = path;
            buf[0] = m->pos;
            p->unk_218 = path_nearest_point(buf, path, 0);
            p->unk_21A = *path - 1;
        }
        if (tyhrranoid_can_engage((u8 *)m) == 0) {
            goto walk;
        }
        if (walker_follow_path_by_index(m, p->path_index) != 0) {
            tyhrranoid_start_engage((u8 *)m);
        }
        break;
    case 20:
        walker_step_in_place(m);
        if (moby_state_entered(m) != 0) {
            if (m->prev != m->state) {
                p->unk_3BC = (tyhrranoid_wait_frames_us + rand_below_us((f32)(tyhrranoid_wait_frames_us) * tyhrranoid_timer_random_fraction_us));
            }
            p->unk_3BE = (tyhrranoid_wait_fidget_frames_us + rand_below_us((f32)(tyhrranoid_wait_fidget_frames_us) * tyhrranoid_timer_random_fraction_us));
        }
        if (tyhrranoid_can_engage((u8 *)m) != 0) {
            tyhrranoid_path_or_engage(m);
            break;
        }
        if (timer_tick_short_us(&p->unk_3BC) != 0) {
            if (p->path_index2 != -1 && m->behavior != 0) {
                tyhrranoid_start_move_seq2_us(m);
                if (p->path_index != -1) {
                    moby_set_state((u8 *)m, 6, -1);
                } else {
                    moby_set_state((u8 *)m, 5, -1);
                }
            } else {
                moby_set_state((u8 *)m, 4, -1);
            }
            break;
        }
        if (m->anim == m->anim2) {
            if (m->anim == 0) {
                if (timer_tick_short_us(&p->unk_3BE) != 0 && m->anim2 != 1) {
                    moby_anim_blend_us((u8 *)m, 1, 0, 3);
                }
            } else if (m->anim_flags & 2) {
                moby_anim_blend_us((u8 *)m, 0, 0, 3);
                moby_set_state((u8 *)m, 0x14, -1);
            }
        }
        break;
    case 21:
        if (moby_state_entered(m) != 0) {
            p->tgt = tyhrranoid_pick_spot(m, p->area_index3, 0);
        }
        if (tyhrranoid_can_engage((u8 *)m) == 0) {
            goto walk;
        }
        if (walker_step_facing_point(m, p->tgt + 12) & 0x80) {
            if (angle_between_us(fast_atan2_us(p->tx - m->pos.x, p->ty - m->pos.y), m->unk_F8) > D_L13_001DE6D0 * DEG_TO_RAD(1.0f)) {
                moby_set_state((u8 *)m, 0x16, -1);
                break;
            }
            tyhrranoid_choose_attack_us((u8 *)m);
        }
        break;
    case 23:
        if (moby_state_entered(m) != 0) {
            p->tgt = tyhrranoid_pick_spot(m, p->area_index, 0);
        }
        if (tyhrranoid_can_engage((u8 *)m) == 0) {
            goto walk;
        }
        if (walker_step_facing_point(m, p->tgt + 12) & 0x80) {
            f32 deg = DEG_TO_RAD(1.0f);
            if (angle_between_us(fast_atan2_us(p->tx - m->pos.x, p->ty - m->pos.y), m->unk_F8) > D_L13_001DE6D0 * deg) {
                if (m->anim2 != 2) {
                    moby_anim_blend_us((u8 *)m, 2, 0, 4);
                }
                moby_set_state((u8 *)m, 0x18, -1);
                break;
            }
                if (angle_between_us(m->unk_F8, fast_atan2_us(p->tgt[0], p->tgt[1]) > D_L13_001DE6D4 * deg ? 1.0f : 0.0f) == 0.0f) {
                if (m->anim2 != 6) {
                    moby_anim_blend_us((u8 *)m, 6, 0, 4);
                }
                moby_set_state((u8 *)m, 0x19, -1);
                break;
            }
            tyhrranoid_choose_attack_us((u8 *)m);
        }
        break;
    case 24:
        {
            f32 deg = DEG_TO_RAD(1.0f);
            TyhrranoidFourEyedUpdateData *q = p->unk_150;
            f32 a = fast_atan2_us(p->tx - m->pos.x, p->ty - m->pos.y);
            walker_step_in_place_yaw(a, m);
            m->anim_speed = q->unk_B4 * tyhrranoid_turn_anim_speed_us;
            if (angle_between_us(m->unk_F8, a) < D_L13_001DE6D0 * 0.5f * deg) {
                if (angle_between_us(m->unk_F8, fast_atan2_us(p->tgt[0], p->tgt[1]) > D_L13_001DE6D4 * deg ? 1.0f : 0.0f) == 0.0f) {
                    if (m->anim2 != 6) {
                        moby_anim_blend_us((u8 *)m, 6, 0, 4);
                    }
                    moby_set_state((u8 *)m, 0x19, -1);
                    break;
                }
                tyhrranoid_choose_attack_us((u8 *)m);
            }
        }
        break;
    case 25:
        walker_step_in_place(m);
        if (m->anim_flags & 2) {
            if (m->anim2 != 7) {
                moby_anim_blend_us((u8 *)m, 7, 0, 4);
            }
            moby_set_state((u8 *)m, 0x1A, -1);
            break;
        }
        break;
    case 26:
        walker_step_in_place(m);
        if (moby_state_entered(m) != 0) {
            p->unk_3BC = (D_L13_001DE708 + rand_below_us((f32)(D_L13_001DE708) * tyhrranoid_timer_random_fraction_us));
        }
        if (timer_tick_short_us(&p->unk_3BC) != 0) {
            if (m->anim2 != 8) {
                moby_anim_blend_us((u8 *)m, 8, 0, 4);
            }
            moby_set_state((u8 *)m, 0x1B, -1);
            break;
        }
        break;
    case 27:
        walker_step_in_place(m);
        if (m->anim_flags & 2) {
            tyhrranoid_start_move_seq2_us(m);
            moby_set_state((u8 *)m, 0x16, -1);
            break;
        }
        break;
    case 22:
        {
            f32 a = fast_atan2_us(p->tx - m->pos.x, p->ty - m->pos.y);
            walker_step_in_place_yaw(a, m);
            if (angle_between_us(m->unk_F8, a) < D_L13_001DE6D0 * 0.5f * DEG_TO_RAD(1.0f)) {
                tyhrranoid_choose_attack_us((u8 *)m);
            }
        }
        break;
    case 28:
        walker_step_in_place(m);
        tyhrranoid_aim_joint(m);
        if (m->anim_flags & 2) {
            if (m->anim2 != 0xA) {
                moby_anim_blend_us((u8 *)m, 0xA, 0, 0);
            }
            moby_set_state((u8 *)m, 0x1D, -1);
            break;
        }
        break;
    case 29:
        walker_step_in_place(m);
        tyhrranoid_aim_joint(m);
        if (moby_state_entered(m) != 0) {
            p->unk_3BC = (tyhrranoid_aim_hold_frames_us + rand_below_us((f32)(tyhrranoid_aim_hold_frames_us) * tyhrranoid_timer_random_fraction_us));
        }
        if (timer_tick_short_us(&p->unk_3BC) != 0) {
            if (m->anim2 != 0xB) {
                moby_anim_blend_us((u8 *)m, 0xB, 0xC, 0);
            }
            moby_set_state((u8 *)m, 0x1E, -1);
            break;
        }
        break;
    case 30:
        walker_step_in_place(m);
        tyhrranoid_aim_joint(m);
        if (moby_state_entered(m) != 0) {
            p->unk_3BC = tyhrranoid_fire_frames_us + 1;
        }
        if (m->anim_flags & 2) {
            if (timer_tick_short_us(&p->unk_3BC) != 0) {
                if (m->anim2 != 0xC) {
                    moby_anim_blend_us((u8 *)m, 0xC, 0, 0);
                }
                moby_set_state((u8 *)m, 0x1F, -1);
                break;
            }
            tyhrranoid_four_eyed_volley_fire_us(m);
        }
        break;
    case 31:
        walker_step_in_place(m);
        tyhrranoid_aim_joint(m);
        if (anim_frame_reached_us(33.0f, m) != 0) {
            if (m->behavior == 2) {
                tyhrranoid_start_move_seq3_us(m);
                moby_set_state((u8 *)m, 7, -1);
                break;
            }
            goto back;
        }
        break;
    case 32:
        walker_step_in_place(m);
        tyhrranoid_aim_joint(m);
        if (m->anim_flags & 2) {
            if (m->behavior == 2) {
                tyhrranoid_start_move_seq3_us(m);
                moby_set_state((u8 *)m, 7, -1);
                break;
            }
            goto back;
        }
        break;
    case 33:
        {
            f32 t;
            walker_step_in_place(m);
            t = moby_anim_frame_number(m);
            if (t > 17.0f && t < 24.0f) {
                tyhrranoid_four_eyed_melee_hit(m);
            }
            if (m->anim_flags & 2) {
            back:
                if (tyhrranoid_can_engage((u8 *)m) != 0) {
                    tyhrranoid_start_engage((u8 *)m);
                } else {
                walk:
                    if (m->anim2 != 1) {
                        moby_anim_blend_us((u8 *)m, 1, 0, 4);
                    }
                    moby_set_state((u8 *)m, 0x14, -1);
                    break;
                }
            }
        }
        break;
    case 34:
        {
            s32 r;
            walker_step_in_place(m);
            r = enemy_knockback_update(m, p->unk_70);
            if (r & 1) {
                tyhrranoid_die(m);
                death_list_add(m, 0, func_L13_003AC890_003AA178);
            } else if (r & 2) {
                if (p->unk_3AB == 0 && p->unk_3AF == 0 && p->unk_388 != -1 && p->unk_30 < p->unk_34 * p->unk_3C4) {
                    tyhrranoid_start_move_seq3_us(m);
                    m->behavior = 2;
                    moby_set_state((u8 *)m, 7, -1);
                    p->unk_3AF = 1;
                } else {
                    tyhrranoid_start_engage((u8 *)m);
                }
            }
        }
        break;
    case 38:
        {
            if (moby_state_entered(m) != 0) {
                walker_set_speed_params(p->unk_150, tyhrranoid_path_max_speed_us * NTSC_FRAME_TIME, tyhrranoid_path_acceleration_us * 0.00027777778450399637f, tyhrranoid_path_deceleration_us * 0.00027777778450399637f);
            }
            if (p->unk_3DC < 1.0f) {
                p->unk_3DC += tyhrranoid_appear_scale_rate_us * NTSC_FRAME_TIME;
                if (p->unk_3DC > 1.0f) {
                    p->unk_3DC = 1.0f;
                }
                m->scale = m->cls->scale * p->unk_3DC;
            }
            if (m->alpha < 0x7F) {
                m->alpha += (s32)(D_L13_001DE72C * NTSC_FRAME_TIME * 127.0f);
                if ((s8)m->alpha < 0) {
                    m->alpha = 0x7F;
                }
                if (m->alpha == 0x7F) {
                    m->flags &= 0xD7FF;
                }
            }
            vec_scale_us(10.0f, buf, &m->vel);
            vec_add_ab(buf, buf, &m->pos);
            tyhrranoid_fly_to_point_us(m, buf);
            m->counter++;
            if ((tyhrranoid_appear_frames_us) < m->counter) {
                m->scale = m->cls->scale;
                m->alpha = 0x7F;
                m->flags &= 0xD7FF;
                tyhrranoid_reset((u8 *)m, (u8 *)p);
            }
        }
        break;
    }
}
/* localdecomp:end func_L13_003AA178 */
