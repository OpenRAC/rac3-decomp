#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L08_0039B088 */
extern s32 game_mode_current_splitters;
extern s32 level_current;
extern u8 *moby_array;
extern s32 hero_moby[];

extern s32 splitter_large_upkeep(struct Moby *);
extern void moby_sounds_stop(struct Moby *, s32);
extern s32 moby_substate_entered(struct Moby *);
extern s32 moby_state_entered(struct Moby *);
extern s16 rand_int(s32, s32);
extern s32 moby_is_triggered();
extern s32 timer_tick_short(void *);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void splitter_large_split(struct Moby *);
extern void splitter_large_burst(struct Moby *);
extern void splitter_large_death_puff(struct Moby *);
extern void splitter_large_visuals(void *);
extern void splitter_large_trail(struct Moby *);
extern void moby_remove(struct Moby *);
extern f32 raycast_down_height_front(f32, void *, s32, s32);
extern void approach_eased(void *, f32, f32, f32, f32, void *);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void walker_set_params(f32, f32, f32, f32, struct Moby *);
extern void vec_set_length(f32, void *, void *);
extern void walker_frame_move_to(struct Moby *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void walker_step(f32, struct Moby *, void *);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern f32 vec_distance_xy(void *, void *);
extern f32 moby_anim_frame_number(struct Moby *);
extern s32 anim_frame_reached(f32, struct Moby *);
extern void walker_move_by(struct Moby *, void *);
extern void walker_step_facing_point(struct Moby *, void *);
extern void ball_damage_pushed_at_joint(struct Moby *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 enemy_knockback_update(struct Moby *, void *);

/* Field access through a struct member, as the original's structs give: gcc 2.95's alias
 * analysis (MEM_IN_STRUCT_P against a fixed scalar) lets the scheduler move global loads
 * above these stores, as retail does. */

/* Makes a hidden moby visible and solid again, taking its flag 0x1000 and collision from its
   class. */
static inline void restore_flags(struct Moby *moby) {
    struct MobyClass *moby_class = moby->pclass;
    moby->mode_flags &= ~0x41;
    moby->mode_flags |= moby_class->mode_flags & 0x1000;
    moby->collision = moby_class->collision;
}

/* Update of the large splitting enemy. The sub-state picks the behavior (waiting, asleep until
   triggered, noticing the player, hit reaction) and the state runs it: idle, wander, chase,
   attack, and death. It is hidden during cutscenes, and on death it splits in two and bursts. */
void splitter_large_update(struct Moby *moby) {
    vu0_v4 v;
    vu0_v4 offset;
    vu0_v4 step;
    vu0_v4 leap_dir;
    struct SplitterLargeVars *pvars = moby->pvar;
    struct Moby *trigger_moby;
    s32 hit_result;
    s32 trigger_ready;
    f32 angle, radius, frame;
    u8 *yaw_ptr;
    u8 *yaw_ptr3;
    f32 *goal_z;

    if (splitter_large_upkeep(moby) != 0) goto kill;

    if (game_mode_current_splitters == 2) {
        if (((u8)moby->mode_flags ^ 1) & 1) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
            pvars->unk_328 = 1;
        }
        return;
    }

    if (pvars->unk_328 != 0) {
        restore_flags(moby);
        pvars->unk_328 = 0;
    }

    switch (moby->behavior) {
    case 0:
        if (moby_substate_entered(moby) != 0 && pvars->timer_2D6 == 0) {
            pvars->timer_2D6 = (rand_int(0, 100) * 5 + 2) / 6;
        }
        if (level_current != 8) {
            trigger_ready = 1;
        } else if (pvars->moby_index == -1) {
            trigger_ready = 1;
        } else {
            trigger_ready = moby_is_triggered(moby_array + (pvars->moby_index << 8)) != 0;
        }
        if (pvars->unk_314 != 0) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
        }
        if (pvars->target_info.valid == 1 && timer_tick_short(&pvars->timer_2D6) != 0 && trigger_ready) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 5, 2);
            if (pvars->unk_314 != 0) {
                restore_flags(moby);
                if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 1, 2);
                }
                pvars->unk_324 = moby->rotation.z;
                moby_set_state(moby, 3, -1);
            }
        } else if (pvars->unk_2D8 != 0 && timer_tick_short(&pvars->timer_2D6) != 0) {
            moby_set_state(moby, 4, 1);
            pvars->unk_2D8 = 0;
            if (pvars->timer_2D0 < 250) {
                pvars->timer_2D0 = (rand_int(480, 600) * 5 + 2) / 6;
            }
        }
        break;
    case 4:
        if (pvars->moby_index != -1) {
            trigger_moby = moby_array + (pvars->moby_index << 8);
            if (pvars->unk_304 == 0) {
                if (trigger_moby == 0 || trigger_moby->state == 0xFE || trigger_moby->state == 0xFD) {
                    restore_flags(moby);
                    if (moby->cur_seq != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                    moby_set_state(moby, 5, 2);
                }
            } else if (pvars->unk_304 == 1 && moby_is_triggered(trigger_moby) != 0) {
                restore_flags(moby);
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 5, 2);
            }
        } else if (pvars->moby_index2 != -1) {
            struct Moby *watched_moby = moby_array + (pvars->moby_index2 << 8);
            if (watched_moby == 0 || watched_moby->state == 0xFE || watched_moby->state == 0xFD) {
                restore_flags(moby);
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 5, 2);
            }
        }
        break;
    case 1:
        if (pvars->target_info.valid == 1) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 5, 2);
        } else if (pvars->timer_2D0 == 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2:
        if (pvars->target_info.valid != 1 && moby_substate_entered(moby) == 0) {
            moby_set_state(moby, 1, 0);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
            pvars->timer_2D0 = (rand_int(580, 600) * 5 + 2) / 6;
        }
        break;
    case 3:
        hit_result = enemy_knockback_update(moby, &pvars->reaction);
        if ((hit_result & 1) || pvars->damage.health <= 0.0f) {
            splitter_large_split(moby);
            splitter_large_burst(moby);
            moby->collision = 0;
            moby->mode_flags |= 0x41;
            moby_set_state(moby, 10, 5);
            return;
        }
        if ((hit_result & 2) || moby_anim_frame_number(moby) > 17.0f) {
            if (pvars->target_info.valid == 1) {
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 6);
                }
                moby_set_state(moby, 5, 2);
            } else {
                moby_set_state(moby, 4, 1);
                pvars->timer_2D0 = (rand_int(580, 600) * 5 + 2) / 6;
            }
        }
        break;
    }

    switch (moby->state) {
    case 1:
        if ((moby->anim_flags & 2) && *(long *)&pvars->unk_30C[4] == 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 10:
        splitter_large_death_puff(moby);
        if (moby->state_time < 34) break;
    kill:
        moby_remove(moby);
        return;
    case 2:
        if (moby_state_entered(moby) != 0) {
            angle = rand_angle();
            radius = rand_range(4.0f, 8.0f);
            qzero(&pvars->yaw);
            pvars->yaw.x = fast_cos(angle) * radius;
            pvars->yaw.y = fast_sin(angle) * radius;
            vec_add_ab(&pvars->yaw, &pvars->yaw, &pvars->unk_2E0);
            pvars->timer_2D4 = rand_int(300, 530);
            if (level_current == 0x1C) {
                pvars->walker.flags |= 4;
                pvars->walker.step_down = pvars->walker.step_up = 0.7f;
                moby->mode_flags |= 0x100;
                pvars->walker.max_slope = 12.566371f;
                pvars->walker.flags |= 1;
            }
            walker_set_params(0.0064000003f, 0.080000006f, 0.010053097f, 0.25132743f, moby);
        }
        if (level_current == 0x1C) {
            vec_set_length(3.0f, &offset, moby->matrix);
            vec_add_ba(&v, &moby->position, &offset);
            walker_frame_move_to(moby, &v);
            if (angle_between(moby->rotation.z, fast_atan2(pvars->yaw.x - moby->position.x, pvars->yaw.y - moby->position.y)) > 0.17453292f) {
                vec_rotate_axis(moby->matrix, moby->matrix, &moby->matrix[2], 0.09075713f);
                vec_rotate_axis(&moby->matrix[1], &moby->matrix[1], &moby->matrix[2], 0.09075713f);
                moby->rotation.z = fast_atan2(moby->matrix[0].x, moby->matrix[0].y);
            }
        } else {
            u8 *yaw_ptr2;
            walker_step(moby->rotation.z, moby, &pvars->yaw);
            yaw_ptr2 = &moby->rotation.z;
            angle_approach(yaw_ptr2, fast_atan2(pvars->yaw.x - moby->position.x, pvars->yaw.y - moby->position.y), 0.0050265486f, 0.0050265486f, 0.12566371f, pvars->top, 0);
        }
        if (vec_distance_xy(&moby->position, &pvars->yaw) < 0.75f) {
            angle = rand_angle();
            radius = rand_range(2.0f, 6.0f);
            qzero(&pvars->yaw);
            pvars->yaw.x = fast_cos(angle) * radius;
            pvars->yaw.y = fast_sin(angle) * radius;
            vec_add_ab(&pvars->yaw, &pvars->yaw, &pvars->unk_2E0);
        }
        if (timer_tick_short(&pvars->timer_2D4) != 0) {
            if (moby->cur_seq != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
            moby_set_state(moby, 1, -1);
        }
        splitter_large_trail(moby);
        break;
    case 3:
        yaw_ptr = &moby->rotation.z;
        angle_approach(yaw_ptr, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y), 0.004886922f, 0.0018849557f, 0.06981318f, pvars->top, 0);
        if (moby_state_entered(moby) != 0) {
            pvars->unk_314 = 0;
            pvars->unk_2E0.z = moby->position.z;
            pvars->yaw.z = moby->position.z;
        }
        if (moby->prev_seq == 9) {
            frame = moby_anim_frame_number(moby);
            if (frame > 8.0f && frame < 19.0f) {
                leap_dir.x = fast_cos(pvars->unk_324);
                leap_dir.y = fast_sin(pvars->unk_324);
                leap_dir.z = 0.0f;
                vec_set_length(0.13636364f, &step, &leap_dir);
                vec_add_ba(&v, &moby->position, &step);
            }
            if (frame > 8.0f && frame < 14.0f) {
                approach_eased(&v.z, pvars->yaw.z + 1.5f + 1.0f, 0.75f, 1.5f, 0.1875f, &pvars->max_speed);
            }
            if (frame == 14.0f) {
                pvars->max_speed = 0;
            }
            if (frame > 14.0f && frame < 19.0f) {
                moby->anim_speed = 0.7f;
                goal_z = &v.z;
                approach_eased(goal_z, raycast_down_height_front(0.5f, &moby->position, 0, 0), 0.14999999f, 1.8f, 0.089999996f, &pvars->max_speed);
            }
            if (frame > 8.0f && frame < 19.0f) {
                vec_sub_ab(&offset, &v, &moby->position);
                walker_move_by(moby, &offset);
            }
        }
        if (moby->anim_flags & 2) {
            moby->anim_speed = 1.0f;
            moby_set_state(moby, 5, -1);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 5);
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            if (level_current == 0x1C) {
                pvars->walker.flags |= 4;
                pvars->walker.step_down = pvars->walker.step_up = 0.7f;
                moby->mode_flags |= 0x100;
                pvars->walker.max_slope = 12.566371f;
                pvars->walker.flags |= 1;
            }
            walker_set_params(0.0064000003f, 0.080000006f, 0.010053097f, 0.25132743f, moby);
        }
        if (level_current == 0x1C) {
            walker_frame_move_to(moby, &pvars->target_info.position);
            moby->rotation.z = fast_atan2(moby->matrix[0].x, moby->matrix[0].y);
        } else {
            walker_step_facing_point(moby, &pvars->target_info.position);
        }
        if (vec_distance_xy(&moby->position, &pvars->target_info.position) < 1.5f
            && angle_between(moby->rotation.z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.43633232f) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            moby_set_state(moby, 6, -1);
        }
        splitter_large_trail(moby);
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            if (level_current == 0x1C) {
                pvars->walker.flags |= 4;
                pvars->walker.step_down = pvars->walker.step_up = 0.7f;
                moby->mode_flags |= 0x100;
                pvars->walker.max_slope = 12.566371f;
                pvars->walker.flags |= 1;
            }
            walker_set_params(0.051200002f, 0.56000006f, 0.010053097f, 0.25132743f, moby);
        }
        if (moby->prev_seq == 1 && anim_frame_reached(30.0f, moby) != 0) {
            moby_set_state(moby, 7, -1);
            if (moby->cur_seq != 7) {
                moby_anim_blend(moby, 7, 0, 5);
            }
        }
        if (moby_anim_frame_number(moby) > 11.0f && moby_anim_frame_number(moby) < 18.0f && moby->prev_seq == 1) {
            ball_damage_pushed_at_joint(moby, 0, 0.75f, pvars->target_info.target == hero_moby[0] ? 1 : 0x10001, (f32)pvars->damage.damage2, 1.5f, 0, 1, 0);
        }
        break;
    case 7:
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 5, -1);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        break;
    }
    splitter_large_visuals(moby);
}
/* localdecomp:end func_L08_0039B088 */
