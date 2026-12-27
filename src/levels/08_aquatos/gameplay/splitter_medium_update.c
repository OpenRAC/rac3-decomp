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


/* localdecomp:start func_L08_0039D188 */
extern s32 game_mode_current_splitters;
extern s32 level_current;
extern u8 *moby_array;
extern s32 D_L08_001F1FC0[];
extern s32 hero_moby[];
extern struct Hero hero;

extern s32 splitter_medium_upkeep(struct Moby *);
extern void moby_sounds_stop(struct Moby *, s32);
extern s32 moby_substate_entered(struct Moby *);
extern s32 moby_state_entered(struct Moby *);
extern s16 rand_int(s32, s32);
extern s32 moby_is_triggered();
extern s32 timer_tick_short(void *);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void splitter_medium_split(struct Moby *);
extern void splitter_medium_burst(struct Moby *);
extern void splitter_medium_death_puff(struct Moby *);
extern void splitter_medium_visuals(struct Moby *);
extern void splitter_medium_trail(struct Moby *);
extern void moby_remove(struct Moby *);
extern f32 raycast_down_height_front(void *, f32, s32, s32);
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
extern f32 angle_add(f32, f32);
extern void launch_start(f32, struct Moby *, void *, s32, s32, s32);
extern s32 launch_step(struct Moby *, void *);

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

/* Update of the medium splitting enemy. The sub-state picks the behavior (waiting, asleep until
   triggered, noticing the player, hit reaction) and the state runs it: idle, wander, chase,
   attack, and death. On death it splits in two and bursts. */
void splitter_medium_update(struct Moby *moby) {
    vu0_v4 v;
    vu0_v4 offset;
    vu0_v4 step;
    vu0_v4 leap_dir;
    struct SplitterMediumVars *pvars = moby->pvar;
    struct Moby *trigger_moby;
    s32 t;
    s32 ok;
    f32 angle, radius, frame, launch_yaw, yaw_to_moby;
    u8 *yaw_ptr;
    u8 *yaw_ptr3;
    f32 *goal_z;
    struct Hero *ratchet;

    if (splitter_medium_upkeep(moby) != 0) goto kill;

    if (game_mode_current_splitters == 2) {
        if (((u8)moby->mode_flags ^ 1) & 1) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
            pvars->unk_250 = 1;
        }
        return;
    }

    if (pvars->unk_250 != 0) {
        restore_flags(moby);
        pvars->unk_250 = 0;
    }

    switch (moby->behavior) {
    case 0:
        if (moby_substate_entered(moby) != 0 && pvars->timer_196 == 0) {
            pvars->timer_196 = (rand_int(0, 100) * 5 + 2) / 6;
        }
        if (pvars->unk_1C4 == 1) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
        }
        if (pvars->target_info.valid == 1 && moby->state != 1 && moby->state != 2 && timer_tick_short(&pvars->timer_196) != 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 7, 2);
            if (pvars->unk_1C4 == 1) {
                restore_flags(moby);
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 2, 2);
                }
                pvars->unk_1D8 = moby->rotation.z;
                moby_set_state(moby, 6, -1);
            }
        } else if (pvars->unk_198 != 0) {
            moby_set_state(moby, 5, 1);
            pvars->unk_198 = 0;
            if (pvars->timer_190 < 250) {
                pvars->timer_190 = (rand_int(480, 600) * 5 + 2) / 6;
            }
        }
        break;
    case 4:
        if (pvars->moby_index != -1) {
            trigger_moby = moby_array + (pvars->moby_index << 8);
            if (pvars->unk_1C4 == 0) {
                if (trigger_moby == 0 || trigger_moby->state == 0xFE || trigger_moby->state == 0xFD) {
                    restore_flags(moby);
                    if (moby->cur_seq != 2) {
                        moby_anim_blend(moby, 2, 0, 8);
                    }
                    moby_set_state(moby, 1, 2);
                }
            } else if (pvars->unk_1C4 == 1 && moby_is_triggered(trigger_moby) != 0) {
                restore_flags(moby);
                if (moby->cur_seq != 2) {
                    moby_anim_blend(moby, 2, 0, 8);
                }
                moby_set_state(moby, 1, 2);
            }
        } else if (pvars->moby_index2 != -1) {
            struct Moby *watched_moby = moby_array + (pvars->moby_index2 << 8);
            if (watched_moby == 0 || watched_moby->state == 0xFE || watched_moby->state == 0xFD) {
                restore_flags(moby);
                if (moby->cur_seq != 2) {
                    moby_anim_blend(moby, 2, 0, 8);
                }
                moby_set_state(moby, 1, 2);
            }
        }
        break;
    case 1:
        if (pvars->target_info.valid == 1 && moby->state != 1 && moby->state != 2) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 7, 2);
        } else if (pvars->timer_190 == 0) {
            moby_set_state(moby, 3, 0);
        }
        break;
    case 2:
        if (pvars->target_info.valid != 1 && moby_substate_entered(moby) == 0) {
            moby_set_state(moby, 4, 0);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            pvars->timer_190 = (rand_int(580, 600) * 5 + 2) / 6;
        }
        break;
    case 3:
        if (pvars->damage.health <= 0.0f) {
            splitter_medium_split(moby);
            splitter_medium_burst(moby);
            moby->collision = 0;
            moby->mode_flags |= 0x41;
            moby_set_state(moby, 11, 5);
            return;
        }
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 8);
        }
        moby_set_state(moby, 7, 2);
        break;
    }

    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 2, 2);
            }
            pvars->damage.hit_delay = 0x21;
                if (level_current == 0x1C) {
                    pvars->walker.flags |= 4;
                    pvars->walker.step_down = pvars->walker.step_up = 0.7f;
                    moby->mode_flags |= 0x100;
                    pvars->walker.max_slope = 12.566371f;
                    pvars->walker.flags |= 1;
                }
        }
        if (D_L08_001F1FC0[0] != 1) {
            approach_eased(&moby->position.z, raycast_down_height_front(&moby->position, 0.5f, 0, 0), 0.00392f, 0.00392f, 0.16000001f, pvars->top);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 3, -1);
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
        }
    case 3:
        if ((D_L08_001F1FC0[0] != 0 || pvars->unk_1C4 == 0) && (moby->anim_flags & 2)) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 4, -1);
        }
        break;
    case 11:
        splitter_medium_death_puff(moby);
        if (moby->state_time < 26) break;
        goto kill;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (level_current == 0x1C) {
                pvars->walker.flags |= 4;
                pvars->walker.step_down = pvars->walker.step_up = 0.7f;
                moby->mode_flags |= 0x100;
                pvars->walker.max_slope = 12.566371f;
                pvars->walker.flags |= 1;
            }
            angle = rand_angle();
            radius = rand_range(4.0f, 8.0f);
            qzero(&pvars->yaw);
            pvars->yaw.x = fast_cos(angle) * radius;
            pvars->yaw.y = fast_sin(angle) * radius;
            vec_add_ab(&pvars->yaw, &pvars->yaw, &pvars->unk_1A0);
            pvars->timer_194 = rand_int(300, 530);
            walker_set_params(0.0032000002f, 0.040000003f, 0.010053097f, 0.25132743f, moby);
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
            vec_add_ab(&pvars->yaw, &pvars->yaw, &pvars->unk_1A0);
        }
        if (timer_tick_short(&pvars->timer_194) != 0) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            moby_set_state(moby, 3, -1);
        }
        splitter_medium_trail(moby);
        break;
    case 6:
        yaw_ptr = &moby->rotation.z;
        angle_approach(yaw_ptr, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y), 0.004886922f, 0.0018849557f, 0.06981318f, pvars->top, 0);
        if (moby_state_entered(moby) != 0) {
            pvars->unk_1C4 = 0;
            splitter_medium_burst(moby);
            pvars->unk_1A0.z = moby->position.z;
            pvars->yaw.z = moby->position.z;
        }
        frame = moby_anim_frame_number(moby);
        if (moby->prev_seq == 5) {
            moby->anim_speed = 0.7f;
            if (frame > 6.0f && frame < 18.0f) {
                leap_dir.x = fast_cos(pvars->unk_1D8);
                leap_dir.y = fast_sin(pvars->unk_1D8);
                leap_dir.z = 0.0f;
                vec_set_length(0.125f, &step, &leap_dir);
                vec_add_ba(&v, &moby->position, &step);
            }
            if (frame > 6.0f && frame < 14.0f) {
                approach_eased(&v.z, pvars->yaw.z + 1.5f + 1.0f, 0.5625f, 1.125f, 0.140625f, &pvars->max_speed);
            }
            if (frame == 14.0f) {
                pvars->max_speed = 0;
            }
            if (frame > 14.0f && frame < 18.0f) {
                moby->anim_speed = 0.7f;
                goal_z = &v.z;
                approach_eased(goal_z, raycast_down_height_front(&moby->position, 0.5f, 0, 0), 0.1875f, 2.25f, 0.1125f, &pvars->max_speed);
            }
            if (frame > 6.0f && frame < 18.0f) {
                vec_sub_ab(&offset, &v, &moby->position);
                walker_move_by(moby, &offset);
            }
        }
        if (frame > 21.0f) {
            moby->anim_speed = 1.0f;
            moby_set_state(moby, 7, -1);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 6);
            }
        }
        break;
    case 7:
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
            if (moby->cur_seq != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
            moby_set_state(moby, 8, -1);
        }
        splitter_medium_trail(moby);
        break;
    case 8:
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
        if (moby->prev_seq == 4 && anim_frame_reached(30.0f, moby) != 0) {
            moby_set_state(moby, 9, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 1, 5);
            }
        }
        if (moby_anim_frame_number(moby) > 11.0f && moby_anim_frame_number(moby) < 18.0f && moby->prev_seq == 4) {
            ball_damage_pushed_at_joint(moby, 0, 0.75f, pvars->target_info.target == hero_moby[0] ? 1 : 0x10001, (f32)pvars->damage.damage2, 1.5f, 0, 1, 0);
        }
        break;
    case 2: {
        if (moby_state_entered(moby) != 0) {
            pvars->unk_200 = rand_range(0.012f, 0.016800001f);
            pvars->unk_22D = 3;
            pvars->unk_210 = 0x2CC;
            pvars->unk_218 = 0.7f;
            pvars->unk_208 = 0.10000001f;
            pvars->unk_20C = 0.14000002f;
            pvars->unk_214 = 12;
            pvars->unk_244 = pvars->unk_240 = -1.0f;
            ratchet = &hero;
            yaw_to_moby = fast_atan2(moby->position.x - ratchet->pos.x, moby->position.y - ratchet->pos.y);
            if (pvars->unk_1DC != 0) {
                launch_yaw = angle_add(yaw_to_moby, 0.17453292f);
            } else {
                launch_yaw = angle_add(yaw_to_moby, -0.17453292f);
            }
            frame = launch_yaw;
            launch_start(frame, moby, pvars->animation, 6, 2, 0);
        }
        yaw_ptr3 = &moby->rotation.z;
        angle_approach(yaw_ptr3, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y), 0.0053756144f, 0.0018849557f, 0.09424779f, pvars->top, 0);
        if (launch_step(moby, pvars->animation) & 1) {
            moby_set_state(moby, 1, 1);
        }
        if (moby->position.x < 2.0f || moby->position.x > 1021.0f || moby->position.y < 2.0f || moby->position.y > 1021.0f
            || moby->position.z < 2.0f || moby->position.z > 1021.0f) {
        kill:
            moby_remove(moby);
            return;
        }
        break;
    }
    case 9:
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 7, -1);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        break;
    }
    splitter_medium_visuals(moby);
}
/* localdecomp:end func_L08_0039D188 */
