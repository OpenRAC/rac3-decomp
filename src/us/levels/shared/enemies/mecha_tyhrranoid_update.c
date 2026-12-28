#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/enemies_types.h"
#include "structs/hero_types.h"
#include "structs/cuboid.h"
#include "structs/particle.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_0039F150 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 p[0x10];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s32 *list1C;
    /* 0x20 */ s32 *list20;
    /* 0x24 */ u8 unk_24[0x0C];
} Rec30;
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 unk_04[0x1C];
    /* 0x20 */ Rec30 recs[1];
} Hdr30;

extern struct Hero hero_us;
extern u8 hero_position_us[];
extern u8 story_flags_us[];
extern s32 level_current_us;
extern s32 D_L01_001D6694_0039F150;
extern s32 D_L01_001D66B0_0039F150;
extern Hdr30 *D_L01_001DFCCC_0039F150;
extern u8 *D_L01_001E009C_0039F150;
extern u8 *D_L01_001E0180_0039F150;
extern s32 *D_L01_0021F740_0039F150[];
extern u8 *D_L01_00221118_0039F150[];
extern f32 D_L01_001DE290_0039F150;
__asm__(".extern D_L01_001DE290_0039F150, 4");
extern f32 D_L01_001DE294_0039F150;
__asm__(".extern D_L01_001DE294_0039F150, 4");
extern f32 D_L01_001DE298_0039F150;
__asm__(".extern D_L01_001DE298_0039F150, 4");
extern f32 D_L01_001DE2A8_0039F150;
__asm__(".extern D_L01_001DE2A8_0039F150, 4");
extern f32 D_L01_001DE2AC_0039F150;
__asm__(".extern D_L01_001DE2AC_0039F150, 4");
extern f32 D_L01_001DE2B0_0039F150;
__asm__(".extern D_L01_001DE2B0_0039F150, 4");
extern f32 D_L01_001DE2B4_0039F150;
__asm__(".extern D_L01_001DE2B4_0039F150, 4");

extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern f32 rand_angle_us(void);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void rand_direction_us(void *, f32, f32);
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern f32 vec_distance_us(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_point_position_us(void *, s32, void *);
extern void moby_anim_blend_us(MechaTyhrranoidUpdateView *, s32, s32, s32);
extern void explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 mecha_tyhrranoid_perceive(MechaTyhrranoidUpdateView *);
extern void mecha_tyhrranoid_remove(MechaTyhrranoidUpdateView *, s32);
extern void mecha_tyhrranoid_die(MechaTyhrranoidUpdateView *);
extern void mecha_tyhrranoid_upkeep_us(MechaTyhrranoidUpdateView *);
extern s32 muzzle_flash_spawn(MechaTyhrranoidUpdateView *, void *, void *, f32);
extern s32 mecha_beam_spawn(MechaTyhrranoidUpdateView *, void *, void *, s32, f32);
extern f32 moby_anim_frame_number(MechaTyhrranoidUpdateView *);
extern f32 rand_range_signed_us(f32, f32);
extern void moby_set_state(MechaTyhrranoidUpdateView *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern s32 moby_class_change(MechaTyhrranoidUpdateView *, s32, s32);
extern void ball_damage_pushed_at_joint(MechaTyhrranoidUpdateView *, f32, f32, f32, s32, s32, s32, s32, s32);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern s32 anim_frame_reached_us(MechaTyhrranoidUpdateView *, f32);
extern s32 enemy_knockback_update(MechaTyhrranoidUpdateView *, void *);
extern s32 moby_state_entered(MechaTyhrranoidUpdateView *);
extern s32 moby_substate_entered(MechaTyhrranoidUpdateView *);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);
extern void nav_goal_update_us(MechaTyhrranoidUpdateView *, void *, s32, s32);
extern void nav_goal_set_moby(MechaTyhrranoidUpdateView *, void *, void *);
extern void nav_goal_set_point(MechaTyhrranoidUpdateView *, void *, void *);
extern void walker_step_facing_point(MechaTyhrranoidUpdateView *, void *);
extern void walker_step(void *, void *, f32);
extern void walker_step_in_place(MechaTyhrranoidUpdateView *);
extern s32 walker_turn_towards(MechaTyhrranoidUpdateView *, f32);
extern void walker_set_params(MechaTyhrranoidUpdateView *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(MechaTyhrranoidUpdateView *, s32);
extern void walker_set_path(MechaTyhrranoidUpdateView *, void *, s32, s32);
extern s32 walker_jump_step_us(MechaTyhrranoidUpdateView *, f32, f32, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void moby_sounds_stop(MechaTyhrranoidUpdateView *, s32);


/* Per-frame update of the Mecha-Tyhrranoid. */
void mecha_tyhrranoid_update_us(MechaTyhrranoidUpdateView *m) {
    vu0_v4 s9, sA, sB;
    MechaTyhrranoidUpdateView *pv;
    s32 x;

    pv = (MechaTyhrranoidUpdateView *)m->pvar;
    if (mecha_tyhrranoid_perceive(m) != 0) {
        mecha_tyhrranoid_remove(m, 1);
        return;
    }
    if (level_current_us == 1 && pv->unk_42C == 0 && pv->variant != 0) {
        moby_class_change(m, 0x1F02, 0x18A2);
        m->oclass = 0x18A2;
        pv->unk_42C = 1;
    }
    if (story_flags_us[0x7C] != 0 && pv->unk_42C == 0) {
        if (moby_class_change(m, 0x1F03, 0x18A2) != 0) {
            m->oclass = 0x18A2;
            pv->unk_42C = 1;
        }
    } else if ((level_current_us == 0xD || level_current_us == 0x10 || level_current_us == 0x1D || level_current_us == 0xC || level_current_us == 0x45)
               && pv->unk_42C == 0 && story_flags_us[0x7C] == 0) {
        pv->unk_42C = 1;
        moby_class_change(m, 0x1ED9, 0x18A2);
        m->oclass = 0x18A2;
    }
    if (D_L01_001D6694_0039F150 == 2) {
        if ((*(u8 *)&m->mode_flags ^ 1) & 1) {
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(m, 1);
            pv->unk_428 = 1;
        }
        return;
    }
    if (pv->unk_428 != 0) {
        MechaTyhrranoidUpdateView *c = (MechaTyhrranoidUpdateView *)m->pclass;
        m->mode_flags &= 0xFFBE;
        m->mode_flags |= *(u16 *)&c->damage & 0x1000;
        m->collision = *(s32 *)&c->position;
        pv->unk_428 = 0;
    }
    x = 1;
    if (pv->unk_5F != 0) {
        x = 0x10001;
    }

    switch (m->unk_95) {
    case 5:
        if (moby_is_triggered(D_L01_001E009C_0039F150 + (pv->moby_index << 8)) != 0) {
            moby_set_state(m, 2, 0);
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 0);
            }
            if (pv->patrol_path_index != -1) {
                moby_set_state(m, 4, -1);
                if (m->cur_seq != 8) {
                    moby_anim_blend_us(m, 8, 0, 0);
                }
            }
        }
        break;
    case 0: {
        s32 found;

        if (moby_substate_entered(m) != 0 && pv->react_delay == 0) {
            pv->react_delay = rand_int_us(0, 0x1E);
        }
        found = 0;
        if (pv->moby_index2 != -1) {
            u8 *e = D_L01_001E009C_0039F150 + (pv->moby_index2 << 8);
            struct DamageRecord *q = moby_damage_record_us(e);
            if (e == 0 || e[0x20] == 0xFE) {
                found = 1;
            } else if (e[0x20] == 0xFD) {
                found = 1;
            } else if (q != 0 && q->health <= 0.0f) {
                found = 1;
            }
        }
        if (pv->moby_group != 0xFF && moby_group_count(pv->moby_group, -1, 1) != 0) {
            found = 0;
        }
        if ((pv->target_valid == 1 || found) && timer_tick_short_us(&pv->react_delay) != 0) {
            if (m->cur_seq != 8) {
                moby_anim_blend_us(m, 8, 0, rand_int_us(6, 0xA));
            }
            moby_set_state(m, 7, 2);
            if (pv->path_index != -1) {
                moby_set_state(m, 9, -1);
                if (m->cur_seq != 8) {
                    moby_anim_blend_us(m, 8, 0, 10);
                }
            } else if (pv->cuboid_index != -1) {
                moby_set_state(m, 0xA, -1);
            } else if (pv->unk_3D0 != -1 && D_L01_001DFCCC_0039F150->recs[pv->unk_3D0].unk_12 != 0) {
                moby_set_state(m, 0xB, -1);
            }
        } else if (pv->unk_418 != 0) {
            if (pv->unk_414 != -1 && D_L01_001DFCCC_0039F150->recs[pv->unk_414].unk_12 != 0) {
                if (m->cur_seq != 8) {
                    moby_anim_blend_us(m, 8, 0, 10);
                }
                moby_set_state(m, 0xB, 3);
            }
        } else if (pv->alerted != 0 && timer_tick_short_us(&pv->react_delay) != 0) {
            moby_set_state(m, 5, 1);
            pv->alerted = 0;
            if (pv->give_up_timer < 0x12C) {
                pv->give_up_timer = rand_int_us(0x1E0, 0x258);
            }
        }
        break;
    }
    case 1:
        if (pv->target_valid == 1) {
            if (m->cur_seq != 8) {
                moby_anim_blend_us(m, 8, 0, 10);
            }
            moby_set_state(m, 7, 2);
            if (pv->path_index != -1) {
                moby_set_state(m, 9, -1);
                if (m->cur_seq != 8) {
                    moby_anim_blend_us(m, 8, 0, 10);
                }
            } else if (pv->cuboid_index != -1) {
                moby_set_state(m, 0xA, -1);
            } else if (pv->unk_3D0 != -1 && D_L01_001DFCCC_0039F150->recs[pv->unk_3D0].unk_12 != 0) {
                moby_set_state(m, 0xB, -1);
            }
        } else if (pv->unk_418 != 0) {
            if (pv->unk_414 != -1 && D_L01_001DFCCC_0039F150->recs[pv->unk_414].unk_12 != 0) {
                if (m->cur_seq != 8) {
                    moby_anim_blend_us(m, 8, 0, 10);
                }
                moby_set_state(m, 0xB, 3);
            }
        } else if (pv->give_up_timer == 0) {
            moby_set_state(m, 2, 0);
        }
        break;
    case 2:
        if (pv->target_valid != 1 && moby_substate_entered(m) == 0 && m->state != 0xE && rand_below_us(0x1E) != 0) {
            if (m->group != 0xFF) {
                alert_group_e81e0(m->group, 0);
            }
            moby_set_state(m, 6, 1);
            if (m->cur_seq != 8) {
                moby_anim_blend_us(m, 8, 0, rand_int_us(6, 0xA));
            }
            pv->give_up_timer = rand_int_us(0x244, 0x258);
        }
        if (level_current_us == 0x1D && pv->unk_418 != 0) {
            if (pv->unk_414 != -1 && D_L01_001DFCCC_0039F150->recs[pv->unk_414].unk_12 != 0) {
                if (m->cur_seq != 8) {
                    moby_anim_blend_us(m, 8, 0, 10);
                }
                moby_set_state(m, 0xB, 3);
            }
        }
        break;
    case 3:
        if (moby_substate_entered(m) != 0 && pv->unk_3B4 == 0 && pv->react_delay == 0) {
            if (level_current_us == 0x1D) {
                pv->path_index = -1;
            }
            pv->react_delay = rand_int_us(0, 0x28);
        }
        if (pv->target_valid == 1 && timer_tick_short_us(&pv->react_delay) != 0
            && (level_current_us != 0x1D || pv->unk_418 == 0)) {
            if (m->cur_seq != 8) {
                moby_anim_blend_us(m, 8, 0, rand_int_us(6, 0xA));
            }
            moby_set_state(m, 7, 2);
            if (pv->path_index != -1) {
                moby_set_state(m, 9, -1);
                if (m->cur_seq != 8) {
                    moby_anim_blend_us(m, 8, 0, 10);
                }
            } else if (pv->cuboid_index != -1) {
                moby_set_state(m, 0xA, -1);
            } else if (pv->unk_3D0 != -1 && D_L01_001DFCCC_0039F150->recs[pv->unk_3D0].unk_12 != 0) {
                moby_set_state(m, 0xB, -1);
            }
        }
        break;
    case 4: {
        s32 r = enemy_knockback_update(m, &pv->unk_160);
        if (level_current_us == 1 && m->unk_B2 == 0x65 && pv->unk_1E8 > 0.1f) {
            pv->unk_1E8 = 0.1f;
        }
        if (pv->unk_30 <= 0.0f || (r & 1)) {
            if (m->group != 0xFF) {
                alert_group_e81e0(m->group, 0);
            }
            mecha_tyhrranoid_die(m);
            moby_point_position_us(m, 4, &s9);
            s9.z += 1.0f;
            explosion_spawn_us(&s9, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            mecha_tyhrranoid_remove(m, 1);
            return;
        }
        if (r & 2) {
            if (pv->target_valid == 1) {
                if (pv->home_cuboid_index != -1 && point_in_cuboid_us(&m->position, pv->home_cuboid_index, 0) == 0) {
                    pv->cuboid_index = -1;
                }
                if (m->cur_seq != 8) {
                    moby_anim_blend_us(m, 8, 0, 10);
                }
                moby_set_state(m, 7, 2);
                if (pv->cuboid_index != -1) {
                    moby_set_state(m, 0xA, -1);
                } else if (pv->unk_3D0 != -1 && D_L01_001DFCCC_0039F150->recs[pv->unk_3D0].unk_12 != 0) {
                    moby_set_state(m, 0xB, -1);
                }
                if (level_current_us == 0x1A && pv->path_index != -1) {
                    moby_set_state(m, 9, -1);
                    if (m->cur_seq != 8) {
                        moby_anim_blend_us(m, 8, 0, 10);
                    }
                }
            } else {
                moby_set_state(m, 2, 1);
                if (m->cur_seq != 0) {
                    moby_anim_blend_us(m, 0, 0, 0);
                }
                if (pv->patrol_path_index != -1) {
                    moby_set_state(m, 4, -1);
                    if (m->cur_seq != 8) {
                        moby_anim_blend_us(m, 8, 0, 0);
                    }
                }
                pv->give_up_timer = rand_int_us(0x244, 0x258);
            }
        }
        break;
    }
    case 6:
    case 7:
    case 8:
        break;
    }

    switch (m->state) {
    case 1:
        break;
    case 2:
        if ((m->anim_flags & 2) && (pv->unk_3A8 == 0 || pv->patrol_path_index != -1)) {
            moby_set_state(m, 3, -1);
            if (m->cur_seq != 8) {
                moby_anim_blend_us(m, 8, 0, 10);
            }
            if (pv->patrol_path_index != -1) {
                s32 *path = D_L01_0021F740_0039F150[pv->patrol_path_index];
                f32 d = vec_distance_xy_us(&m->position, path + 4);
                if (vec_distance_xy_us(&m->position, path + path[0] * 4) < d) {
                    walker_set_path(m, path, 0, path[0] - 1);
                } else {
                    walker_set_path(m, path, path[0] - 1, 0);
                }
                moby_set_state(m, 4, -1);
            }
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.007777777966f, 0.1000000089f, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
        }
        if (walker_follow_path_by_index(m, pv->patrol_path_index) != 0) {
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 15);
            }
            moby_set_state(m, 2, -1);
        }
        break;
    case 3: {
        if (moby_state_entered(m) != 0) {
            f32 a = rand_angle_us();
            f32 r = rand_range_us(6.0f, 9.0f);
            qzero(&pv->wander_point);
            *(f32 *)&pv->wander_point = fast_cos_us(a) * r;
            pv->wander_y = fast_sin_us(a) * r;
            vec_add_ab(&pv->wander_point, &pv->wander_point, &pv->home_position);
            if (pv->zone != -1 && point_in_shape_group(&pv->wander_point, pv->zone) == 0) {
                *(vu0_q *)&pv->wander_point = *(vu0_q *)&pv->home_position;
            }
            pv->unk_3A4 = rand_int_us(0x190, 0x212);
            walker_set_params(m, 0.007777777966f, 0.1000000089f, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
        }
        walker_step(m, &pv->wander_point, m->rotation_z);
        angle_approach(&m->rotation_z, fast_atan2_us(*(f32 *)&pv->wander_point - *(f32 *)&m->position, pv->wander_y - ((vu0_v4 *) m)[1].y), (DEG_TO_RAD(600.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME, &pv->unk_3A0, 0);
        if (vec_distance_xy_us(&m->position, &pv->wander_point) < 0.75f) {
            f32 a = rand_angle_us();
            f32 r = rand_range_us(6.0f, 9.0f);
            qzero(&pv->wander_point);
            *(f32 *)&pv->wander_point = fast_cos_us(a) * r;
            pv->wander_y = fast_sin_us(a) * r;
            vec_add_ab(&pv->wander_point, &pv->wander_point, &pv->home_position);
            if (pv->zone != -1 && point_in_shape_group(&pv->wander_point, pv->zone) == 0) {
                *(vu0_q *)&pv->wander_point = *(vu0_q *)&pv->home_position;
            }
        }
        if (timer_tick_us(&*(u8 *)&pv->unk_3A4) != 0) {
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 15);
            }
            moby_set_state(m, 2, -1);
        }
        break;
    }
    case 6:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.007777777966f, 0.1000000089f, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
        }
        walker_step_facing_point(m, &pv->home_position);
        if (vec_distance_xy_us(&m->position, &pv->home_position) < 0.75f) {
            moby_set_state(m, 2, -1);
            if (m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, 0, 10);
            }
        }
        break;
    case 9:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.007777777966f, 0.1000000089f, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
        }
        if (walker_follow_path_by_index(m, pv->path_index) != 0
            || (vec_distance_xy_us(&m->position, &pv->target_x) < 8.0f && pv->unk_3C4 == 0)) {
            if (level_current_us == 0x1A) {
                pv->path_index = -1;
            }
            moby_set_state(m, 7, -1);
            if (pv->cuboid_index != -1) {
                moby_set_state(m, 0xA, -1);
            } else if (pv->unk_3D0 != -1 && D_L01_001DFCCC_0039F150->recs[pv->unk_3D0].unk_12 != 0) {
                moby_set_state(m, 0xB, -1);
            }
        }
        break;
    case 10: {
        u8 *t = D_L01_001E0180_0039F150 + (pv->cuboid_index << 7);
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.007777777966f, 0.1000000089f, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
            *(vu0_q *)&s9 = ((MechaTyhrranoidUpdateData *)t)->unk_30;
            nav_goal_set_point(m, &s9, &pv->goal);
        }
        if (vec_distance_xy_us(&m->position, t + 0x30) < 0.5f) {
            goto face;
        }
    walk:
        nav_goal_update_us(m, &pv->goal, 0, 0);
        walker_step_facing_point(m, &pv->goal);
        goto count;
    }
    case 11: {
        if (moby_state_entered(m) != 0) {
            s32 k1;
            s32 k2;
            walker_set_params(m, 0.007777777966f, 0.1000000089f, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
            if (m->unk_95 == 3) {
                *(vu0_q *)&pv->unk_3E0 = *(vu0_q *)&((Cuboid *)(D_L01_001E0180_0039F150 + (*D_L01_001DFCCC_0039F150->recs[pv->unk_414].list20 << 7)))->position;
                for (k1 = 0; k1 < D_L01_001DFCCC_0039F150->recs[pv->unk_414].unk_12; k1++) {
                    u8 *t = D_L01_001E0180_0039F150 + (D_L01_001DFCCC_0039F150->recs[pv->unk_414].list20[k1] << 7);
                    f32 d = vec_distance_xy_us(t + 0x30, &pv->target_x);
                    if ((vec_distance_xy_us(&pv->unk_3E0, &pv->target_x) < d || vec_distance_xy_us((u8 *)&m->position, &pv->unk_3E0) < 2.0f)
                        && vec_distance_xy_us((u8 *)&m->position, t + 0x30) > 2.0f) {
                        *(vu0_q *)&pv->unk_3E0 = ((MechaTyhrranoidUpdateData *)t)->unk_30;
                    }
                }
            } else {
                if (pv->unk_3D0 != -1) {
                    s32 o = pv->unk_3D0 * 0x30;
                    if (((MechaTyhrranoidUpdateDataView2 *)((u8 *)D_L01_001DFCCC_0039F150 + o))->unk_32 != 0) {
                    *(vu0_q *)&pv->unk_3E0 = *(vu0_q *)&((Cuboid *)((u8 *)D_L01_001E0180_0039F150 + (*((MechaTyhrranoidUpdateDataView2 *)((u8 *)D_L01_001DFCCC_0039F150 + o))->unk_40 << 7)))->position;
                    for (k2 = 0; k2 < D_L01_001DFCCC_0039F150->recs[pv->unk_3D0].unk_12; k2++) {
                        u8 *t = D_L01_001E0180_0039F150 + (D_L01_001DFCCC_0039F150->recs[pv->unk_3D0].list20[k2] << 7);
                        f32 d = vec_distance_xy_us(t + 0x30, &pv->target_x);
                        if ((vec_distance_xy_us(&pv->unk_3E0, &pv->target_x) < d || vec_distance_xy_us((u8 *)&m->position, &pv->unk_3E0) < 2.0f)
                            && vec_distance_xy_us((u8 *)&m->position, t + 0x30) > 2.0f) {
                            *(vu0_q *)&pv->unk_3E0 = ((MechaTyhrranoidUpdateData *)t)->unk_30;
                        }
                    }
                    }
                }
            }
            *(vu0_q *)&s9 = *(vu0_q *)&pv->unk_3E0;
            nav_goal_set_point(m, &s9, &pv->goal);
        }
        if (vec_distance_xy_us((u8 *)&m->position, &pv->unk_3E0) < 1.0f) {
        } else {
            goto walk;
        }
    }
    face:
        walker_turn_towards(m, fast_atan2_us(*(f32 *)&pv->target_x - *(f32 *)&m->position, pv->target_y - ((vu0_v4 *) m)[1].y));
        if (angle_between_us(m->rotation_z, fast_atan2_us(*(f32 *)&pv->target_x - *(f32 *)&m->position, pv->target_y - ((vu0_v4 *) m)[1].y)) < DEG_TO_RAD(16.0f)) {
            moby_set_state(m, 0xC, -1);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, rand_int_us(0xA, 0xF));
            }
        }
        break;
    case 8: {
        f32 d;
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.007777777966f, 0.1000000089f, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
        }
        *(vu0_q *)&s9 = 0;
        s9.x = 478.410004f;
        s9.y = 888.0f;
        s9.z = 117.169998f;
        s9.w = 1.0f;
        if (level_current_us == 4 && vec_distance_us(&s9, &m->position) < 20.0f && vec_distance_us(&s9, hero_position_us) < 20.0f) {
            moby_set_state(m, 0xC, -1);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 15);
            }
            break;
        }
        walker_step_facing_point(m, &pv->target_x);
        d = moby_anim_frame_number(m);
        if (d > 15.0f && d < 33.0f && m->prev_seq == 8) {
            ball_damage_pushed_at_joint(m, 0.5f, 1.0f, 1.0f, 0, x, 0, 1, 0);
        }
        if (d > 45.0f && m->prev_seq == 8) {
            ball_damage_pushed_at_joint(m, 0.5f, 1.0f, 1.0f, 1, x, 0, 1, 0);
        }
        if (vec_distance_xy_us(&m->position, &pv->target_x) < 10.0f
            && angle_between_us(m->rotation_z, fast_atan2_us(*(f32 *)&pv->target_x - *(f32 *)&m->position, pv->target_y - ((vu0_v4 *) m)[1].y)) < DEG_TO_RAD(16.0f)) {
            moby_set_state(m, 0xC, -1);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 15);
            }
        }
        if (pv->unk_F0 >= 5) {
            moby_set_state(m, 0xC, -1);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 15);
            }
            break;
        }
        break;
    }
    case 7: {
        f32 d;
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.007777777966f, 0.1000000089f, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
            nav_goal_set_moby(m, pv->target_moby, &pv->goal);
        }
        *(vu0_q *)&s9 = 0;
        s9.x = 478.410004f;
        s9.y = 888.0f;
        s9.z = 117.169998f;
        s9.w = 1.0f;
        if (level_current_us == 4 && vec_distance_us(&s9, &m->position) < 20.0f && vec_distance_us(&s9, hero_position_us) < 20.0f) {
            moby_set_state(m, 0xC, -1);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 15);
            }
            break;
        }
        nav_goal_update_us(m, &pv->goal, 0, 0);
        walker_step_facing_point(m, &pv->goal);
        if (pv->goal_moby != pv->target_moby) {
            nav_goal_set_moby(m, pv->target_moby, &pv->goal);
        }
        d = moby_anim_frame_number(m);
        if (d > 7.0f && d < 12.0f && m->prev_seq == 8) {
            ball_damage_pushed_at_joint(m, 0.5f, 1.0f, 1.0f, 0, x, 0, 1, 0);
        }
        if (d > 15.0f && m->prev_seq == 8) {
            ball_damage_pushed_at_joint(m, 0.5f, 1.0f, 1.0f, 1, x, 0, 1, 0);
        }
        if (vec_distance_xy_us(&m->position, &pv->target_x) < 10.0f
            && angle_between_us(m->rotation_z, fast_atan2_us(*(f32 *)&pv->target_x - *(f32 *)&m->position, pv->target_y - ((vu0_v4 *) m)[1].y)) < DEG_TO_RAD(16.0f)) {
            moby_set_state(m, 0xC, -1);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 10);
            }
        }
        if (pv->unk_F0 >= 5) {
            moby_set_state(m, 0xC, -1);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 15);
            }
        }
    count:
        if (pv->unk_120 < *(f32 *)&pv->collision * 0.8f) {
            pv->unk_470++;
        }
        break;
    }
    case 12: {
        if (moby_state_entered(m) != 0) {
            s32 done;
            if (m->group == 0xFF) {
                done = 1;
            } else {
                done = m->class_byte == 0;
            }
            if (!done) {
                if (m->cur_seq != 0) {
                    moby_anim_blend_us(m, 0, 0, 10);
                }
                moby_set_state(m, 0xD, -1);
            } else if (m->group != 0xFF) {
                alert_group_e81e0(m->group, 1);
            }
        }
        if (m->prev_seq == 3) {
            m->anim_speed = rand_range_us(0.8f, 0.899999976f);
            if (moby_anim_frame_number(m) >= 12.0f) {
                u32 c1 = 0x202080;
                u32 c2 = 0x2040DD;
                s32 k;
                if (pv->variant != 0 && level_current_us == 1) {
                    c1 = 0x208020;
                    c2 = 0x20DD40;
                }
                moby_point_position_us(m, 2, &s9);
                for (k = 0; k < 2; k++) {
                    struct Particle *r;
                    rand_direction_us(&sA, 0.08333333582f, 0.1166666746f);
                    if (sA.z < 0.0f) {
                        sA.z = -sA.z;
                    }
                    r = particle_spawn_sprite_us(&s9, &sA, 10, c1, (s32)rand_range_signed_us(2.0f, 5.0f), 0x7F, 0x7F, rand_range_us(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00405555591f, 6);
                    if (r != 0) {
                        r->texture = *D_L01_00221118_0039F150[0xD4 / 4];
                    }
                    r = particle_spawn_sprite_us(&s9, &sA, 10, c2, (s32)rand_range_signed_us(2.0f, 5.0f), 0x30, 0x30, rand_range_us(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00405555591f, 0);
                    if (r != 0) {
                        r->texture = *D_L01_00221118_0039F150[0xD4 / 4];
                    }
                }
                moby_point_position_us(m, 3, &s9);
                for (k = 0; k < 2; k++) {
                    struct Particle *r;
                    rand_direction_us(&sA, 0.08333333582f, 0.1166666746f);
                    if (sA.z < 0.0f) {
                        sA.z = -sA.z;
                    }
                    r = particle_spawn_sprite_us(&s9, &sA, 10, c1, (s32)rand_range_signed_us(2.0f, 5.0f), 0x7F, 0x7F, rand_range_us(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00405555591f, 6);
                    if (r != 0) {
                        r->texture = *D_L01_00221118_0039F150[0xD4 / 4];
                    }
                    r = particle_spawn_sprite_us(&s9, &sA, 10, c2, (s32)rand_range_signed_us(2.0f, 5.0f), 0x30, 0x30, rand_range_us(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00405555591f, 0);
                    if (r != 0) {
                        r->texture = *D_L01_00221118_0039F150[0xD4 / 4];
                    }
                }
            }
        }
        if (m->anim_flags & 2) {
            m->anim_speed = 1.0f;
            moby_set_state(m, 0xE, -1);
            if (m->cur_seq != 4) {
                moby_anim_blend_us(m, 4, 0, rand_int_us(2, 6));
            }
            pv->unk_3DC = pv->target_moby;
        }
        walker_step_in_place(m);
        break;
    }
    case 13: {
        s32 done;
        if (m->group == 0xFF) {
            done = 1;
        } else {
            done = m->class_byte == 0;
        }
        if (done) {
            moby_set_state(m, 0xC, -1);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 6);
            }
        }
        walker_step_in_place(m);
        break;
    }
    case 14:
        if (m->prev_seq == 4) {
            MechaTyhrranoidUpdateView *tg = (MechaTyhrranoidUpdateView *)pv->unk_3DC;
            f32 a = angle_sub_us(fast_atan2_us(*(f32 *)&tg->position - *(f32 *)&m->position, ((vu0_v4 *) tg)[1].y - ((vu0_v4 *) m)[1].y), m->rotation_z);
            u32 c1;
            u32 c2;
            if (m->mode_flags & 0x8000) {
                a = -a;
            }
            pv->unk_368 = a;
            if (anim_frame_reached_us(m, 31.0f) != 0) {
                if (m->group != 0xFF) {
                    alert_group_e81e0(m->group, 0);
                }
                moby_point_position_us(m, 2, &s9);
                if ((u8 *)pv->unk_3DC == (u8 *)hero_us.body_moby) {
                    vec_sub_ab(&sA, &hero_us.body_center, &s9);
                    if (pv->variant != 0) {
                        sA.z -= 4.0f;
                    }
                } else {
                    struct DamageRecord *o;
                    *(vu0_q *)&sB = ((MechaTyhrranoidUpdateView *)pv->unk_3DC)->position;
                    o = moby_damage_record_us(pv->unk_3DC);
                    if (o != 0) {
                        sB.z += o->aim_height;
                    } else {
                        sB.z += 0.5f;
                    }
                    vec_sub_ab(&sA, &sB, &s9);
                }
                if (sA.z > DEG_TO_RAD(65.0f)) {
                    sA.z = DEG_TO_RAD(65.0f);
                }
                vec_set_length_us(&sA, &sA, 0.8333333731f);
                if (pv->variant != 0) {
                    vec_set_length_us(&sA, &sA, 0.25f);
                }
                muzzle_flash_spawn(m, &s9, &D_L01_001D66B0_0039F150, 1.0f);
                pv->unk_2F0 = mecha_beam_spawn(m, &sA, &s9, pv->variant, (f32)pv->damage);
            }
            c1 = 0x202080;
            c2 = 0x2040DD;
            if (pv->variant != 0 && level_current_us == 1) {
                c1 = 0x208020;
                c2 = 0x20DD40;
            }
            if (moby_anim_frame_number(m) < 31.0f || m->prev_seq != 4) {
                s32 k;
                moby_point_position_us(m, 2, &s9);
                for (k = 0; k < 2; k++) {
                    struct Particle *r;
                    rand_direction_us(&sA, 0.08333333582f, 0.1166666746f);
                    if (sA.z < 0.0f) {
                        sA.z = -sA.z;
                    }
                    r = particle_spawn_sprite_us(&s9, &sA, 10, c1, (s32)rand_range_signed_us(2.0f, 5.0f), 0x7F, 0x7F, rand_range_us(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00405555591f, 6);
                    if (r != 0) {
                        r->texture = *D_L01_00221118_0039F150[0xD4 / 4];
                    }
                    r = particle_spawn_sprite_us(&s9, &sA, 10, c2, (s32)rand_range_signed_us(2.0f, 5.0f), 0x30, 0x30, rand_range_us(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00405555591f, 0);
                    if (r != 0) {
                        r->texture = *D_L01_00221118_0039F150[0xD4 / 4];
                    }
                }
            }
            if (anim_frame_reached_us(m, 1.0f) != 0) {
                moby_point_position_us(m, 3, &s9);
                if ((u8 *)pv->unk_3DC == (u8 *)hero_us.body_moby) {
                    vec_sub_ab(&sA, &hero_us.body_center, &s9);
                    if (pv->variant != 0) {
                        sA.z -= 4.0f;
                    }
                } else {
                    struct DamageRecord *o;
                    *(vu0_q *)&sB = ((MechaTyhrranoidUpdateView *)pv->unk_3DC)->position;
                    o = moby_damage_record_us(pv->unk_3DC);
                    if (o != 0) {
                        sB.z += o->aim_height;
                    } else {
                        sB.z += 0.5f;
                    }
                    vec_sub_ab(&sA, &sB, &s9);
                }
                vec_set_length_us(&sA, &sA, 0.8333333731f);
                if (pv->variant != 0) {
                    vec_set_length_us(&sA, &sA, 0.25f);
                }
                muzzle_flash_spawn(m, &s9, &D_L01_001D66B0_0039F150, 1.0f);
                pv->unk_2F4 = mecha_beam_spawn(m, &sA, &s9, pv->variant, (f32)pv->damage);
            }
            if (m->prev_seq != 4) {
                s32 k;
                moby_point_position_us(m, 3, &s9);
                for (k = 0; k < 2; k++) {
                    struct Particle *r;
                    rand_direction_us(&sA, 0.08333333582f, 0.1166666746f);
                    if (sA.z < 0.0f) {
                        sA.z = -sA.z;
                    }
                    r = particle_spawn_sprite_us(&s9, &sA, 10, 0x202080, (s32)rand_range_signed_us(2.0f, 5.0f), 0x7F, 0x7F, rand_range_us(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00405555591f, 6);
                    if (r != 0) {
                        r->texture = *D_L01_00221118_0039F150[0xD4 / 4];
                    }
                    r = particle_spawn_sprite_us(&s9, &sA, 10, 0x2040DD, (s32)rand_range_signed_us(2.0f, 5.0f), 0x30, 0x30, rand_range_us(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00405555591f, 0);
                    if (r != 0) {
                        r->texture = *D_L01_00221118_0039F150[0xD4 / 4];
                    }
                }
            }
            if (m->anim_flags & 2) {
                if (pv->cuboid_index == -1 || (pv->unk_5F != 0 && level_current_us == 9)) {
                    moby_set_state(m, 8, -1);
                    if (m->cur_seq != 8) {
                        moby_anim_blend_us(m, 8, 0, 10);
                    }
                } else if (vec_distance_xy_us(&m->position, D_L01_001E0180_0039F150 + (pv->cuboid_index << 7) + 0x30) < 0.5f) {
                    walker_turn_towards(m, fast_atan2_us(*(f32 *)&pv->target_x - *(f32 *)&m->position, pv->target_y - ((vu0_v4 *) m)[1].y));
                    if (angle_between_us(m->rotation_z, fast_atan2_us(*(f32 *)&pv->target_x - *(f32 *)&m->position, pv->target_y - ((vu0_v4 *) m)[1].y)) < DEG_TO_RAD(16.0f)) {
                        moby_set_state(m, 0xC, -1);
                        if (m->cur_seq != 3) {
                            moby_anim_blend_us(m, 3, 0, rand_int_us(0x12, 0x17));
                        }
                    }
                } else {
                    moby_set_state(m, 0xA, -1);
                    if (m->cur_seq != 8) {
                        moby_anim_blend_us(m, 8, 0, 10);
                    }
                }
                if (pv->unk_3D0 != -1 && D_L01_001DFCCC_0039F150->recs[pv->unk_3D0].unk_12 != 0
                    && !(pv->unk_5F != 0 && level_current_us == 9)) {
                    if (m->cur_seq != 8) {
                        moby_anim_blend_us(m, 8, 0, 10);
                    }
                    moby_set_state(m, 0xB, -1);
                }
                if (m->unk_95 == 3) {
                    if (m->cur_seq != 8) {
                        moby_anim_blend_us(m, 8, 0, 10);
                    }
                    moby_set_state(m, 0xB, -1);
                }
            }
        }
        walker_step_in_place(m);
        break;
    case 17: {
        MechaTyhrranoidUpdateView *q = (MechaTyhrranoidUpdateView *)m->pvar;
        f32 s;
        f32 scale;
        if (moby_state_entered(m) != 0) {
            q->unk_1B8 = 2.0f;
            q->unk_1BC = 2.0f;
        }
        if (q->unk_3BC < 1.0f) {
            q->unk_3BC += D_L01_001DE2A8_0039F150 * NTSC_FRAME_TIME;
            if (q->unk_3BC > 1.0f) {
                q->unk_3BC = 1.0f;
            }
            m->scale = *(f32 *)&((MechaTyhrranoidUpdateView *)m->pclass)->pclass * q->unk_3BC;
        }
        if (m->opacity < 0x7F) {
            m->opacity += (s32)(D_L01_001DE2B4_0039F150 * NTSC_FRAME_TIME * 127.0f);
            if (*(s8 *)&m->opacity < 0) {
                m->opacity = 0x7F;
            }
            if (m->opacity == 0x7F) {
                m->mode_flags &= 0xF7FF;
            }
        }
        scale = q->unk_120 * D_L01_001DE2AC_0039F150;
        s = q->unk_118;
        q->unk_118 = 0.0f;
        vec_set_length_us(&q->unk_110, &q->unk_110, q->unk_120 = scale);
        q->unk_118 = s;
        q->unk_9C = 0.00555555569f;
        if (D_L01_001DE2B0_0039F150 * NTSC_FRAME_TIME < s) {
            q->unk_9C = 0.001388888923f;
        }
        if (q->unk_3B8 != 0 && ((MechaTyhrranoidUpdateView *)q->unk_3B8)->pclass != 0) {
            ((MechaTyhrranoidUpdateView *)q->unk_3B8)->collision = 0;
        }
        if (walker_jump_step_us(m, D_L01_001DE290_0039F150, D_L01_001DE294_0039F150, D_L01_001DE298_0039F150) != 0) {
            moby_play_sound_us(0xC, 0, m);
            m->anim_speed = 1.0f;
            walker_step_in_place(m);
            q->unk_1BC = 0.75f;
            q->unk_1B8 = 0.2f;
            q->unk_9C = 0.002722222358f;
            moby_set_state(m, 2, 0);
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 0);
            }
            if (q->patrol_path_index != -1) {
                moby_set_state(m, 4, -1);
                if (m->cur_seq != 8) {
                    moby_anim_blend_us(m, 8, 0, 0);
                }
            }
        } else if (D_L01_001DE298_0039F150 < moby_anim_frame_number(m)) {
            q->unk_1BC = 0.75f;
            q->unk_1B8 = 0.2f;
        }
        if (q->unk_3B8 != 0) {
            MechaTyhrranoidUpdateView *c = (MechaTyhrranoidUpdateView *)((MechaTyhrranoidUpdateView *)q->unk_3B8)->pclass;
            if (c != 0) {
                ((MechaTyhrranoidUpdateView *)q->unk_3B8)->collision = *(s32 *)&c->position;
            }
        }
        break;
    }
    case 18:
        break;
    }
    mecha_tyhrranoid_upkeep_us(m);
}
/* localdecomp:end func_L01_0039F150 */
