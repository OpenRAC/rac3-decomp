#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001dfc4c.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/levels/single/d_l01_00221098.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_enemies.h"
#include "structs/enemies_types.h"
#include "structs/hero_types.h"
#include "structs/cuboid.h"
#include "structs/particle.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_003A0778 */
#include "vu0.h"

extern struct Hero hero;
extern u8 hero_position[];
extern u8 story_flags[];
extern s32 level_current;
extern s32 game_mode_current;
extern s32 zero_vector;
extern struct ShapeGroupTable *shape_group_table;
extern u8 *moby_array;
extern u8 *level_cuboids_l01;
extern s32 *map_path_table[];
extern u8 *particle_type_textures[];
extern f32 mecha_tyhrranoid_launch_takeoff_frame;
__asm__(".extern D_L01_001DE250, 4");
extern f32 mecha_tyhrranoid_launch_apex_frame;
__asm__(".extern D_L01_001DE254, 4");
extern f32 mecha_tyhrranoid_launch_land_frame;
__asm__(".extern D_L01_001DE258, 4");
extern f32 mecha_tyhrranoid_launch_grow_rate;
__asm__(".extern D_L01_001DE268, 4");
extern f32 mecha_tyhrranoid_launch_drag;
__asm__(".extern D_L01_001DE26C, 4");
extern f32 mecha_tyhrranoid_launch_float_speed;
__asm__(".extern D_L01_001DE270, 4");
extern f32 mecha_tyhrranoid_launch_fade_rate;
__asm__(".extern D_L01_001DE274, 4");

extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void rand_direction(void *, f32, f32);
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend(MechaTyhrranoidUpdateView *, s32, s32, s32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 mecha_tyhrranoid_perceive(MechaTyhrranoidUpdateView *);
extern void mecha_tyhrranoid_remove(MechaTyhrranoidUpdateView *, s32);
extern void mecha_tyhrranoid_die(MechaTyhrranoidUpdateView *);
extern void mecha_tyhrranoid_upkeep(MechaTyhrranoidUpdateView *);
extern s32 muzzle_flash_spawn(MechaTyhrranoidUpdateView *, void *, void *, f32);
extern s32 mecha_beam_spawn(MechaTyhrranoidUpdateView *, void *, void *, s32, f32);
extern f32 moby_anim_frame_number(MechaTyhrranoidUpdateView *);
extern f32 rand_range_signed(f32, f32);
extern void moby_set_state(MechaTyhrranoidUpdateView *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern s32 moby_class_change(MechaTyhrranoidUpdateView *, s32, s32);
extern void ball_damage_pushed_at_joint(MechaTyhrranoidUpdateView *, f32, f32, f32, s32, s32, s32, s32, s32);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern s32 anim_frame_reached(MechaTyhrranoidUpdateView *, f32);
extern s32 enemy_knockback_update(MechaTyhrranoidUpdateView *, void *);
extern s32 moby_state_entered(MechaTyhrranoidUpdateView *);
extern s32 moby_substate_entered(MechaTyhrranoidUpdateView *);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);
extern void nav_goal_update(MechaTyhrranoidUpdateView *, void *, s32, s32);
extern void nav_goal_set_moby(MechaTyhrranoidUpdateView *, void *, void *);
extern void nav_goal_set_point(MechaTyhrranoidUpdateView *, void *, void *);
extern void walker_step_facing_point(MechaTyhrranoidUpdateView *, void *);
extern void walker_step(void *, void *, f32);
extern void walker_step_in_place(MechaTyhrranoidUpdateView *);
extern s32 walker_turn_towards(MechaTyhrranoidUpdateView *, f32);
extern void walker_set_params(MechaTyhrranoidUpdateView *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(MechaTyhrranoidUpdateView *, s32);
extern void walker_set_path(MechaTyhrranoidUpdateView *, void *, s32, s32);
extern s32 walker_jump_step(MechaTyhrranoidUpdateView *, f32, f32, f32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void moby_sounds_stop(MechaTyhrranoidUpdateView *, s32);


/* Per-frame update of the Mecha-Tyhrranoid. It handles perception and death, changes the moby to
   class 0x18A2 on the levels that call for it, picks a new behavior state from what it sees,
   then runs that state: idling, walking to points, following paths, meleeing, firing its twin
   beams and arriving after a launch. */
void mecha_tyhrranoid_update(MechaTyhrranoidUpdateView *moby) {
    vu0_v4 point, direction, target_point;
    MechaTyhrranoidUpdateView *pvars;
    s32 damage_flags;

    pvars = (MechaTyhrranoidUpdateView *)moby->pvar;
    if (mecha_tyhrranoid_perceive(moby) != 0) {
        mecha_tyhrranoid_remove(moby, 1);
        return;
    }
    if (level_current == 1 && pvars->unk_42C == 0 && pvars->variant != 0) {
        moby_class_change(moby, 0x1F02, 0x18A2);
        moby->oclass = 0x18A2;
        pvars->unk_42C = 1;
    }
    if (story_flags[0x7C] != 0 && pvars->unk_42C == 0) {
        if (moby_class_change(moby, 0x1F03, 0x18A2) != 0) {
            moby->oclass = 0x18A2;
            pvars->unk_42C = 1;
        }
    } else if ((level_current == 0xD || level_current == 0x10 || level_current == 0x1D || level_current == 0xC || level_current == 0x45)
               && pvars->unk_42C == 0 && story_flags[0x7C] == 0) {
        pvars->unk_42C = 1;
        moby_class_change(moby, 0x1ED9, 0x18A2);
        moby->oclass = 0x18A2;
    }
    if (game_mode_current == 2) {
        if ((*(u8 *)&moby->mode_flags ^ 1) & 1) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
            pvars->unk_428 = 1;
        }
        return;
    }
    if (pvars->unk_428 != 0) {
        MechaTyhrranoidUpdateView *c = (MechaTyhrranoidUpdateView *)moby->pclass;
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= *(u16 *)&c->damage & 0x1000;
        moby->collision = *(s32 *)&c->position;
        pvars->unk_428 = 0;
    }
    damage_flags = 1;
    if (pvars->unk_5F != 0) {
        damage_flags = 0x10001;
    }

    switch (moby->unk_95) {
    case 5:
        if (moby_is_triggered(moby_array + (pvars->moby_index << 8)) != 0) {
            moby_set_state(moby, 2, 0);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            if (pvars->patrol_path_index != -1) {
                moby_set_state(moby, 4, -1);
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 0);
                }
            }
        }
        break;
    case 0: {
        s32 target_dead;

        if (moby_substate_entered(moby) != 0 && pvars->react_delay == 0) {
            pvars->react_delay = (rand_int(0, 0x1E) * 5 + 2) / 6;
        }
        target_dead = 0;
        if (pvars->moby_index2 != -1) {
            struct Moby *watched_moby = moby_array + (pvars->moby_index2 << 8);
            struct DamageRecord *q = moby_damage_record(watched_moby);
            if (watched_moby == 0 || watched_moby->state == 0xFE) {
                target_dead = 1;
            } else if (watched_moby->state == 0xFD) {
                target_dead = 1;
            } else if (q != 0 && q->health <= 0.0f) {
                target_dead = 1;
            }
        }
        if (pvars->moby_group != 0xFF && moby_group_count(pvars->moby_group, -1, 1) != 0) {
            target_dead = 0;
        }
        if ((pvars->target_valid == 1 || target_dead) && timer_tick_short(&pvars->react_delay) != 0) {
            if (moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, (rand_int(6, 0xA) * 5 + 2) / 6);
            }
            moby_set_state(moby, 7, 2);
            if (pvars->path_index != -1) {
                moby_set_state(moby, 9, -1);
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
            } else if (pvars->cuboid_index != -1) {
                moby_set_state(moby, 0xA, -1);
            } else if (pvars->unk_3D0 != -1 && shape_group_table->recs[pvars->unk_3D0].unk_12 != 0) {
                moby_set_state(moby, 0xB, -1);
            }
        } else if (pvars->unk_418 != 0) {
            if (pvars->unk_414 != -1 && shape_group_table->recs[pvars->unk_414].unk_12 != 0) {
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 0xB, 3);
            }
        } else if (pvars->alerted != 0 && timer_tick_short(&pvars->react_delay) != 0) {
            moby_set_state(moby, 5, 1);
            pvars->alerted = 0;
            if (pvars->give_up_timer < 0xFA) {
                pvars->give_up_timer = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    case 1:
        if (pvars->target_valid == 1) {
            if (moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, 8);
            }
            moby_set_state(moby, 7, 2);
            if (pvars->path_index != -1) {
                moby_set_state(moby, 9, -1);
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
            } else if (pvars->cuboid_index != -1) {
                moby_set_state(moby, 0xA, -1);
            } else if (pvars->unk_3D0 != -1 && shape_group_table->recs[pvars->unk_3D0].unk_12 != 0) {
                moby_set_state(moby, 0xB, -1);
            }
        } else if (pvars->unk_418 != 0) {
            if (pvars->unk_414 != -1 && shape_group_table->recs[pvars->unk_414].unk_12 != 0) {
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 0xB, 3);
            }
        } else if (pvars->give_up_timer == 0) {
            moby_set_state(moby, 2, 0);
        }
        break;
    case 2:
        if (pvars->target_valid != 1 && moby_substate_entered(moby) == 0 && moby->state != 0xE && rand_below(0x1E) != 0) {
            if (moby->group != 0xFF) {
                alert_group_e81e0(moby->group, 0);
            }
            moby_set_state(moby, 6, 1);
            if (moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, ((rand_int(6, 0xA) * 5 + 2) / 6 * 5 + 2) / 6);
            }
            pvars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        if (level_current == 0x1D && pvars->unk_418 != 0) {
            if (pvars->unk_414 != -1 && shape_group_table->recs[pvars->unk_414].unk_12 != 0) {
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 0xB, 3);
            }
        }
        break;
    case 3:
        if (moby_substate_entered(moby) != 0 && pvars->unk_3B4 == 0 && pvars->react_delay == 0) {
            if (level_current == 0x1D) {
                pvars->path_index = -1;
            }
            pvars->react_delay = (rand_int(0, 0x28) * 5 + 2) / 6;
        }
        if (pvars->target_valid == 1 && timer_tick_short(&pvars->react_delay) != 0
            && (level_current != 0x1D || pvars->unk_418 == 0)) {
            if (moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, (rand_int(6, 0xA) * 5 + 2) / 6);
            }
            moby_set_state(moby, 7, 2);
            if (pvars->path_index != -1) {
                moby_set_state(moby, 9, -1);
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
            } else if (pvars->cuboid_index != -1) {
                moby_set_state(moby, 0xA, -1);
            } else if (pvars->unk_3D0 != -1 && shape_group_table->recs[pvars->unk_3D0].unk_12 != 0) {
                moby_set_state(moby, 0xB, -1);
            }
        }
        break;
    case 4: {
        s32 r = enemy_knockback_update(moby, &pvars->unk_160);
        if (level_current == 1 && moby->unk_B2 == 0x65 && pvars->unk_1E8 > 0.1f) {
            pvars->unk_1E8 = 0.1f;
        }
        if (pvars->unk_30 <= 0.0f || (r & 1)) {
            if (moby->group != 0xFF) {
                alert_group_e81e0(moby->group, 0);
            }
            mecha_tyhrranoid_die(moby);
            moby_point_position(moby, 4, &point);
            point.z += 1.0f;
            explosion_spawn(&point, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            mecha_tyhrranoid_remove(moby, 1);
            return;
        }
        if (r & 2) {
            if (pvars->target_valid == 1) {
                if (pvars->home_cuboid_index != -1 && point_in_cuboid(&moby->position, pvars->home_cuboid_index, 0) == 0) {
                    pvars->cuboid_index = -1;
                }
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 7, 2);
                if (pvars->cuboid_index != -1) {
                    moby_set_state(moby, 0xA, -1);
                } else if (pvars->unk_3D0 != -1 && shape_group_table->recs[pvars->unk_3D0].unk_12 != 0) {
                    moby_set_state(moby, 0xB, -1);
                }
                if (level_current == 0x1A && pvars->path_index != -1) {
                    moby_set_state(moby, 9, -1);
                    if (moby->cur_seq != 8) {
                        moby_anim_blend(moby, 8, 0, 8);
                    }
                }
            } else {
                moby_set_state(moby, 2, 1);
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 0);
                }
                if (pvars->patrol_path_index != -1) {
                    moby_set_state(moby, 4, -1);
                    if (moby->cur_seq != 8) {
                        moby_anim_blend(moby, 8, 0, 0);
                    }
                }
                pvars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    case 6:
    case 7:
    case 8:
        break;
    }

    switch (moby->state) {
    case 1:
        break;
    case 2:
        if ((moby->anim_flags & 2) && (pvars->unk_3A8 == 0 || pvars->patrol_path_index != -1)) {
            moby_set_state(moby, 3, -1);
            if (moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, 8);
            }
            if (pvars->patrol_path_index != -1) {
                s32 *path = map_path_table[pvars->patrol_path_index];
                f32 d = vec_distance_xy(&moby->position, path + 4);
                if (vec_distance_xy(&moby->position, path + path[0] * 4) < d) {
                    walker_set_path(moby, path, 0, path[0] - 1);
                } else {
                    walker_set_path(moby, path, path[0] - 1, 0);
                }
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
        }
        if (walker_follow_path_by_index(moby, pvars->patrol_path_index) != 0) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 0xC);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 3: {
        if (moby_state_entered(moby) != 0) {
            f32 a = rand_angle();
            f32 r = rand_range(6.0f, 9.0f);
            qzero(&pvars->wander_point);
            *(f32 *)&pvars->wander_point = fast_cos(a) * r;
            pvars->wander_y = fast_sin(a) * r;
            vec_add_ab(&pvars->wander_point, &pvars->wander_point, &pvars->home_position);
            if (pvars->zone != -1 && point_in_shape_group(&pvars->wander_point, pvars->zone) == 0) {
                *(vu0_q *)&pvars->wander_point = *(vu0_q *)&pvars->home_position;
            }
            pvars->unk_3A4 = rand_int(0x190, 0x212);
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
        }
        walker_step(moby, &pvars->wander_point, moby->rotation_z);
        angle_approach(&moby->rotation_z, fast_atan2(*(f32 *)&pvars->wander_point - *(f32 *)&moby->position, pvars->wander_y - ((struct Moby *) moby)->position.y), 0.00418879045f, 0.00251327432f, 0.125663713f, &pvars->unk_3A0, 0);
        if (vec_distance_xy(&moby->position, &pvars->wander_point) < 0.75f) {
            f32 a = rand_angle();
            f32 r = rand_range(6.0f, 9.0f);
            qzero(&pvars->wander_point);
            *(f32 *)&pvars->wander_point = fast_cos(a) * r;
            pvars->wander_y = fast_sin(a) * r;
            vec_add_ab(&pvars->wander_point, &pvars->wander_point, &pvars->home_position);
            if (pvars->zone != -1 && point_in_shape_group(&pvars->wander_point, pvars->zone) == 0) {
                *(vu0_q *)&pvars->wander_point = *(vu0_q *)&pvars->home_position;
            }
        }
        if (timer_tick(&*(u8 *)&pvars->unk_3A4) != 0) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 0xC);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    case 6:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
        }
        walker_step_facing_point(moby, &pvars->home_position);
        if (vec_distance_xy(&moby->position, &pvars->home_position) < 0.75f) {
            moby_set_state(moby, 2, -1);
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
        }
        if (walker_follow_path_by_index(moby, pvars->path_index) != 0
            || (vec_distance_xy(&moby->position, &pvars->target_x) < 8.0f && pvars->unk_3C4 == 0)) {
            if (level_current == 0x1A) {
                pvars->path_index = -1;
            }
            moby_set_state(moby, 7, -1);
            if (pvars->cuboid_index != -1) {
                moby_set_state(moby, 0xA, -1);
            } else if (pvars->unk_3D0 != -1 && shape_group_table->recs[pvars->unk_3D0].unk_12 != 0) {
                moby_set_state(moby, 0xB, -1);
            }
        }
        break;
    case 10: {
        u8 *t = level_cuboids_l01 + (pvars->cuboid_index << 7);
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
            *(vu0_q *)&point = ((MechaTyhrranoidUpdateData *)t)->unk_30;
            nav_goal_set_point(moby, &point, &pvars->goal);
        }
        if (vec_distance_xy(&moby->position, t + 0x30) < 0.5f) {
            goto face;
        }
    walk:
        nav_goal_update(moby, &pvars->goal, 0, 0);
        walker_step_facing_point(moby, &pvars->goal);
        goto count;
    }
    case 11: {
        if (moby_state_entered(moby) != 0) {
            s32 k1;
            s32 k2;
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
            if (moby->unk_95 == 3) {
                *(vu0_q *)&pvars->unk_3E0 = *(vu0_q *)&((Cuboid *)(level_cuboids_l01 + (*shape_group_table->recs[pvars->unk_414].list << 7)))->position;
                for (k1 = 0; k1 < shape_group_table->recs[pvars->unk_414].unk_12; k1++) {
                    u8 *t = level_cuboids_l01 + (shape_group_table->recs[pvars->unk_414].list[k1] << 7);
                    f32 d = vec_distance_xy(t + 0x30, &pvars->target_x);
                    if ((vec_distance_xy(&pvars->unk_3E0, &pvars->target_x) < d || vec_distance_xy((u8 *)&moby->position, &pvars->unk_3E0) < 2.0f)
                        && vec_distance_xy((u8 *)&moby->position, t + 0x30) > 2.0f) {
                        *(vu0_q *)&pvars->unk_3E0 = ((MechaTyhrranoidUpdateData *)t)->unk_30;
                    }
                }
            } else {
                if (pvars->unk_3D0 != -1) {
                    s32 o = pvars->unk_3D0 * 0x30;
                    if (((MechaTyhrranoidUpdateDataView2 *)((u8 *)shape_group_table + o))->unk_32 != 0) {
                    *(vu0_q *)&pvars->unk_3E0 = *(vu0_q *)&((Cuboid *)((u8 *)level_cuboids_l01 + (*((MechaTyhrranoidUpdateDataView2 *)((u8 *)shape_group_table + o))->unk_40 << 7)))->position;
                    for (k2 = 0; k2 < shape_group_table->recs[pvars->unk_3D0].unk_12; k2++) {
                        u8 *t = level_cuboids_l01 + (shape_group_table->recs[pvars->unk_3D0].list[k2] << 7);
                        f32 d = vec_distance_xy(t + 0x30, &pvars->target_x);
                        if ((vec_distance_xy(&pvars->unk_3E0, &pvars->target_x) < d || vec_distance_xy((u8 *)&moby->position, &pvars->unk_3E0) < 2.0f)
                            && vec_distance_xy((u8 *)&moby->position, t + 0x30) > 2.0f) {
                            *(vu0_q *)&pvars->unk_3E0 = ((MechaTyhrranoidUpdateData *)t)->unk_30;
                        }
                    }
                    }
                }
            }
            *(vu0_q *)&point = *(vu0_q *)&pvars->unk_3E0;
            nav_goal_set_point(moby, &point, &pvars->goal);
        }
        if (!(vec_distance_xy((u8 *)&moby->position, &pvars->unk_3E0) < 1.0f)) {
            goto walk;
        }
    }
    face:
        walker_turn_towards(moby, fast_atan2(*(f32 *)&pvars->target_x - *(f32 *)&moby->position, pvars->target_y - ((struct Moby *) moby)->position.y));
        if (angle_between(moby->rotation_z, fast_atan2(*(f32 *)&pvars->target_x - *(f32 *)&moby->position, pvars->target_y - ((struct Moby *) moby)->position.y)) < 0.279252678f) {
            moby_set_state(moby, 0xC, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, (rand_int(0xA, 0xF) * 5 + 2) / 6);
            }
        }
        break;
    case 8: {
        f32 d;
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
        }
        *(vu0_q *)&point = 0;
        point.x = 478.410004f;
        point.y = 888.0f;
        point.z = 117.169998f;
        point.w = 1.0f;
        if (level_current == 4 && vec_distance(&point, &moby->position) < 20.0f && vec_distance(&point, hero_position) < 20.0f) {
            moby_set_state(moby, 0xC, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 0xC);
            }
            break;
        }
        walker_step_facing_point(moby, &pvars->target_x);
        d = moby_anim_frame_number(moby);
        if (d > 15.0f && d < 33.0f && moby->prev_seq == 8) {
            ball_damage_pushed_at_joint(moby, 0.5f, 1.0f, 1.0f, 0, damage_flags, 0, 1, 0);
        }
        if (d > 45.0f && moby->prev_seq == 8) {
            ball_damage_pushed_at_joint(moby, 0.5f, 1.0f, 1.0f, 1, damage_flags, 0, 1, 0);
        }
        if (vec_distance_xy(&moby->position, &pvars->target_x) < 10.0f
            && angle_between(moby->rotation_z, fast_atan2(*(f32 *)&pvars->target_x - *(f32 *)&moby->position, pvars->target_y - ((struct Moby *) moby)->position.y)) < 0.279252678f) {
            moby_set_state(moby, 0xC, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 0xC);
            }
        }
        if (pvars->unk_F0 >= 4) {
            moby_set_state(moby, 0xC, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 0xC);
            }
            break;
        }
        break;
    }
    case 7: {
        f32 d;
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
            nav_goal_set_moby(moby, pvars->target_moby, &pvars->goal);
        }
        *(vu0_q *)&point = 0;
        point.x = 478.410004f;
        point.y = 888.0f;
        point.z = 117.169998f;
        point.w = 1.0f;
        if (level_current == 4 && vec_distance(&point, &moby->position) < 20.0f && vec_distance(&point, hero_position) < 20.0f) {
            moby_set_state(moby, 0xC, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 0xC);
            }
            break;
        }
        nav_goal_update(moby, &pvars->goal, 0, 0);
        walker_step_facing_point(moby, &pvars->goal);
        if (pvars->goal_moby != pvars->target_moby) {
            nav_goal_set_moby(moby, pvars->target_moby, &pvars->goal);
        }
        d = moby_anim_frame_number(moby);
        if (d > 7.0f && d < 12.0f && moby->prev_seq == 8) {
            ball_damage_pushed_at_joint(moby, 0.5f, 1.0f, 1.0f, 0, damage_flags, 0, 1, 0);
        }
        if (d > 15.0f && moby->prev_seq == 8) {
            ball_damage_pushed_at_joint(moby, 0.5f, 1.0f, 1.0f, 1, damage_flags, 0, 1, 0);
        }
        if (vec_distance_xy(&moby->position, &pvars->target_x) < 10.0f
            && angle_between(moby->rotation_z, fast_atan2(*(f32 *)&pvars->target_x - *(f32 *)&moby->position, pvars->target_y - ((struct Moby *) moby)->position.y)) < 0.279252678f) {
            moby_set_state(moby, 0xC, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        }
        if (pvars->unk_F0 >= 4) {
            moby_set_state(moby, 0xC, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 0xC);
            }
        }
    count:
        if (pvars->unk_120 < *(f32 *)&pvars->collision * 0.8f) {
            pvars->unk_470++;
        }
        break;
    }
    case 12: {
        if (moby_state_entered(moby) != 0) {
            s32 done;
            if (moby->group == 0xFF) {
                done = 1;
            } else {
                done = moby->class_byte == 0;
            }
            if (!done) {
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 0xD, -1);
            } else if (moby->group != 0xFF) {
                alert_group_e81e0(moby->group, 1);
            }
        }
        if (moby->prev_seq == 3) {
            moby->anim_speed = rand_range(0.8f, 0.899999976f);
            if (moby_anim_frame_number(moby) >= 12.0f) {
                u32 colour_1 = 0x202080;
                u32 colour_2 = 0x2040DD;
                s32 k;
                if (pvars->variant != 0 && level_current == 1) {
                    colour_1 = 0x208020;
                    colour_2 = 0x20DD40;
                }
                moby_point_position(moby, 2, &point);
                for (k = 0; k < 2; k++) {
                    struct Particle *r;
                    rand_direction(&direction, 0.100000009f, 0.140000015f);
                    if (direction.z < 0.0f) {
                        direction.z = -direction.z;
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, colour_1, (s32)rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F, rand_range(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00584000023f, 6);
                    if (r != 0) {
                        r->texture = *particle_type_textures[0xD4 / 4];
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, colour_2, (s32)rand_range_signed(2.0f, 5.0f), 0x30, 0x30, rand_range(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00584000023f, 0);
                    if (r != 0) {
                        r->texture = *particle_type_textures[0xD4 / 4];
                    }
                }
                moby_point_position(moby, 3, &point);
                for (k = 0; k < 2; k++) {
                    struct Particle *r;
                    rand_direction(&direction, 0.100000009f, 0.140000015f);
                    if (direction.z < 0.0f) {
                        direction.z = -direction.z;
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, colour_1, (s32)rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F, rand_range(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00584000023f, 6);
                    if (r != 0) {
                        r->texture = *particle_type_textures[0xD4 / 4];
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, colour_2, (s32)rand_range_signed(2.0f, 5.0f), 0x30, 0x30, rand_range(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00584000023f, 0);
                    if (r != 0) {
                        r->texture = *particle_type_textures[0xD4 / 4];
                    }
                }
            }
        }
        if (moby->anim_flags & 2) {
            moby->anim_speed = 1.0f;
            moby_set_state(moby, 0xE, -1);
            if (moby->cur_seq != 4) {
                moby_anim_blend(moby, 4, 0, ((rand_int(2, 6) * 5 + 2) / 6 * 5 + 2) / 6);
            }
            pvars->unk_3DC = pvars->target_moby;
        }
        walker_step_in_place(moby);
        break;
    }
    case 13: {
        s32 done;
        if (moby->group == 0xFF) {
            done = 1;
        } else {
            done = moby->class_byte == 0;
        }
        if (done) {
            moby_set_state(moby, 0xC, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 5);
            }
        }
        walker_step_in_place(moby);
        break;
    }
    case 14:
        if (moby->prev_seq == 4) {
            MechaTyhrranoidUpdateView *target = (MechaTyhrranoidUpdateView *)pvars->unk_3DC;
            f32 a = angle_sub(fast_atan2(*(f32 *)&target->position - *(f32 *)&moby->position, ((vu0_v4 *) target)[1].y - ((struct Moby *) moby)->position.y), moby->rotation_z);
            u32 colour_1;
            u32 colour_2;
            if (moby->mode_flags & 0x8000) {
                a = -a;
            }
            pvars->unk_368 = a;
            if (anim_frame_reached(moby, 31.0f) != 0) {
                if (moby->group != 0xFF) {
                    alert_group_e81e0(moby->group, 0);
                }
                moby_point_position(moby, 2, &point);
                if ((u8 *)pvars->unk_3DC == (u8 *)hero.body_moby) {
                    vec_sub_ab(&direction, &hero.body_center, &point);
                    if (pvars->variant != 0) {
                        direction.z -= 4.0f;
                    }
                } else {
                    struct DamageRecord *o;
                    *(vu0_q *)&target_point = ((MechaTyhrranoidUpdateView *)pvars->unk_3DC)->position;
                    o = moby_damage_record(pvars->unk_3DC);
                    if (o != 0) {
                        target_point.z += o->aim_height;
                    } else {
                        target_point.z += 0.5f;
                    }
                    vec_sub_ab(&direction, &target_point, &point);
                }
                if (direction.z > 1.13446403f) {
                    direction.z = 1.13446403f;
                }
                vec_set_length(&direction, &direction, 1.00000012f);
                if (pvars->variant != 0) {
                    vec_set_length(&direction, &direction, 0.3f);
                }
                muzzle_flash_spawn(moby, &point, &zero_vector, 1.0f);
                pvars->unk_2F0 = mecha_beam_spawn(moby, &direction, &point, pvars->variant, (f32)pvars->damage);
            }
            colour_1 = 0x202080;
            colour_2 = 0x2040DD;
            if (pvars->variant != 0 && level_current == 1) {
                colour_1 = 0x208020;
                colour_2 = 0x20DD40;
            }
            if (moby_anim_frame_number(moby) < 31.0f || moby->prev_seq != 4) {
                s32 k;
                moby_point_position(moby, 2, &point);
                for (k = 0; k < 2; k++) {
                    struct Particle *r;
                    rand_direction(&direction, 0.100000009f, 0.140000015f);
                    if (direction.z < 0.0f) {
                        direction.z = -direction.z;
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, colour_1, (s32)rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F, rand_range(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00584000023f, 6);
                    if (r != 0) {
                        r->texture = *particle_type_textures[0xD4 / 4];
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, colour_2, (s32)rand_range_signed(2.0f, 5.0f), 0x30, 0x30, rand_range(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00584000023f, 0);
                    if (r != 0) {
                        r->texture = *particle_type_textures[0xD4 / 4];
                    }
                }
            }
            if (anim_frame_reached(moby, 1.0f) != 0) {
                moby_point_position(moby, 3, &point);
                if ((u8 *)pvars->unk_3DC == (u8 *)hero.body_moby) {
                    vec_sub_ab(&direction, &hero.body_center, &point);
                    if (pvars->variant != 0) {
                        direction.z -= 4.0f;
                    }
                } else {
                    struct DamageRecord *o;
                    *(vu0_q *)&target_point = ((MechaTyhrranoidUpdateView *)pvars->unk_3DC)->position;
                    o = moby_damage_record(pvars->unk_3DC);
                    if (o != 0) {
                        target_point.z += o->aim_height;
                    } else {
                        target_point.z += 0.5f;
                    }
                    vec_sub_ab(&direction, &target_point, &point);
                }
                vec_set_length(&direction, &direction, 1.00000012f);
                if (pvars->variant != 0) {
                    vec_set_length(&direction, &direction, 0.3f);
                }
                muzzle_flash_spawn(moby, &point, &zero_vector, 1.0f);
                pvars->unk_2F4 = mecha_beam_spawn(moby, &direction, &point, pvars->variant, (f32)pvars->damage);
            }
            if (moby->prev_seq != 4) {
                s32 k;
                moby_point_position(moby, 3, &point);
                for (k = 0; k < 2; k++) {
                    struct Particle *r;
                    rand_direction(&direction, 0.100000009f, 0.140000015f);
                    if (direction.z < 0.0f) {
                        direction.z = -direction.z;
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, 0x202080, (s32)rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F, rand_range(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00584000023f, 6);
                    if (r != 0) {
                        r->texture = *particle_type_textures[0xD4 / 4];
                    }
                    r = particle_spawn_sprite(&point, &direction, 8, 0x2040DD, (s32)rand_range_signed(2.0f, 5.0f), 0x30, 0x30, rand_range(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00584000023f, 0);
                    if (r != 0) {
                        r->texture = *particle_type_textures[0xD4 / 4];
                    }
                }
            }
            if (moby->anim_flags & 2) {
                if (pvars->cuboid_index == -1 || (pvars->unk_5F != 0 && level_current == 9)) {
                    moby_set_state(moby, 8, -1);
                    if (moby->cur_seq != 8) {
                        moby_anim_blend(moby, 8, 0, 8);
                    }
                } else if (vec_distance_xy(&moby->position, level_cuboids_l01 + (pvars->cuboid_index << 7) + 0x30) < 0.5f) {
                    walker_turn_towards(moby, fast_atan2(*(f32 *)&pvars->target_x - *(f32 *)&moby->position, pvars->target_y - ((struct Moby *) moby)->position.y));
                    if (angle_between(moby->rotation_z, fast_atan2(*(f32 *)&pvars->target_x - *(f32 *)&moby->position, pvars->target_y - ((struct Moby *) moby)->position.y)) < 0.279252678f) {
                        moby_set_state(moby, 0xC, -1);
                        if (moby->cur_seq != 3) {
                            moby_anim_blend(moby, 3, 0, (rand_int(0x12, 0x17) * 5 + 2) / 6);
                        }
                    }
                } else {
                    moby_set_state(moby, 0xA, -1);
                    if (moby->cur_seq != 8) {
                        moby_anim_blend(moby, 8, 0, 8);
                    }
                }
                if (pvars->unk_3D0 != -1 && shape_group_table->recs[pvars->unk_3D0].unk_12 != 0
                    && !(pvars->unk_5F != 0 && level_current == 9)) {
                    if (moby->cur_seq != 8) {
                        moby_anim_blend(moby, 8, 0, 8);
                    }
                    moby_set_state(moby, 0xB, -1);
                }
                if (moby->unk_95 == 3) {
                    if (moby->cur_seq != 8) {
                        moby_anim_blend(moby, 8, 0, 8);
                    }
                    moby_set_state(moby, 0xB, -1);
                }
            }
        }
        walker_step_in_place(moby);
        break;
    case 17: {
        MechaTyhrranoidUpdateView *q = (MechaTyhrranoidUpdateView *)moby->pvar;
        f32 s;
        if (moby_state_entered(moby) != 0) {
            q->unk_1B8 = 2.0f;
            q->unk_1BC = 2.0f;
        }
        if (q->unk_3BC < 1.0f) {
            q->unk_3BC += mecha_tyhrranoid_launch_grow_rate * 0.020000001f;
            if (q->unk_3BC > 1.0f) {
                q->unk_3BC = 1.0f;
            }
            moby->scale = *(f32 *)&((MechaTyhrranoidUpdateView *)moby->pclass)->pclass * q->unk_3BC;
        }
        if (moby->opacity < 0x7F) {
            moby->opacity += (s32)(mecha_tyhrranoid_launch_fade_rate * 0.020000001f * 127.0f);
            if (*(s8 *)&moby->opacity < 0) {
                moby->opacity = 0x7F;
            }
            if (moby->opacity == 0x7F) {
                moby->mode_flags &= 0xF7FF;
            }
        }
        s = q->unk_118;
        q->unk_118 = 0.0f;
        q->unk_120 *= (mecha_tyhrranoid_launch_drag - 1.0f) * 1.2f + 1.0f;
        vec_set_length(&q->unk_110, &q->unk_110, q->unk_120);
        q->unk_118 = s;
        q->unk_9C = 0.008f;
        if (mecha_tyhrranoid_launch_float_speed * 0.020000001f < s) {
            q->unk_9C = 0.002f;
        }
        if (q->unk_3B8 != 0 && ((MechaTyhrranoidUpdateView *)q->unk_3B8)->pclass != 0) {
            ((MechaTyhrranoidUpdateView *)q->unk_3B8)->collision = 0;
        }
        if (walker_jump_step(moby, mecha_tyhrranoid_launch_takeoff_frame, mecha_tyhrranoid_launch_apex_frame, mecha_tyhrranoid_launch_land_frame) != 0) {
            moby_play_sound(0xC, 0, moby);
            moby->anim_speed = 1.0f;
            walker_step_in_place(moby);
            q->unk_1BC = 0.75f;
            q->unk_1B8 = 0.2f;
            q->unk_9C = 0.00392f;
            moby_set_state(moby, 2, 0);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            if (q->patrol_path_index != -1) {
                moby_set_state(moby, 4, -1);
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 0);
                }
            }
        } else if (mecha_tyhrranoid_launch_land_frame < moby_anim_frame_number(moby)) {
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
    mecha_tyhrranoid_upkeep(moby);
}
/* localdecomp:end func_L01_003A0778 */
