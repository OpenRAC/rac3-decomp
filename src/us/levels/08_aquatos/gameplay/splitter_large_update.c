#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/aquatos_records.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/hero.h"

/* KEPT: these accesses go through a type of their own; the named field moves instructions. */
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)

/* localdecomp:start func_L08_00399688 */
extern s32 game_mode_current_aquatos_us;
extern s32 level_current_us;
extern u8 *D_L08_001DF21C_00399688;
extern s32 hero_moby[];

extern s32 splitter_large_upkeep(struct Moby *);
extern void moby_sounds_stop(struct Moby *, s32);
extern s32 moby_substate_entered(struct Moby *);
extern s32 moby_state_entered(struct Moby *);
extern s16 rand_int_us(s32, s32);
extern s32 moby_is_triggered();
extern s32 timer_tick_short_us(void *);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void splitter_large_split_us(struct Moby *);
extern void splitter_large_burst_us(struct Moby *);
extern void splitter_large_death_puff(struct Moby *);
extern void splitter_large_visuals_us(void *);
extern void func_L08_0039AF00_00399688(struct Moby *);
extern void moby_remove_us(struct Moby *);
extern f32 raycast_down_height_us(f32, void *, s32, s32);
extern void approach_eased_us(void *, f32, f32, f32, f32, void *);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void walker_set_params(f32, f32, f32, f32, struct Moby *);
extern void vec_set_length_us(f32, void *, void *);
extern void walker_frame_move_to(struct Moby *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void walker_step(f32, struct Moby *, void *);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 moby_anim_frame_number(struct Moby *);
extern s32 anim_frame_reached_us(f32, struct Moby *);
extern void walker_move_by(struct Moby *, void *);
extern void walker_step_facing_point(struct Moby *, void *);
extern void ball_damage_pushed_at_joint(struct Moby *, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 enemy_knockback_update(struct Moby *, void *);

/* Field access through a struct member, as the original's structs give: gcc 2.95's alias
 * analysis (MEM_IN_STRUCT_P against a fixed scalar) lets the scheduler move global loads
 * above these stores, as retail does. */

static inline void restore_flags(struct RestoreFlagsRecord *a) {
    struct MobyClass *m = a->unk_24;
    (a->unk_34) &= ~0x41;
    (a->unk_34) |= m->mode_flags & 0x1000;
    (a->collision) = m->collision;
}

/* Per-frame update of a walker moby: dies when `splitter_large_upkeep` says so, freezes with its flags
 * cleared while `game_mode_current_aquatos_us` is 2, and otherwise runs a switch on its mode byte (0x95) with
 * chase, turn and animation logic. */
void splitter_large_update_us(struct Moby *a) {
    vu0_v4 v;
    vu0_v4 d;
    vu0_v4 s;
    vu0_v4 dir;
    struct SplitterLargeVars *st = a->pvar;
    struct Moby *m;
    s32 t;
    s32 ok;
    f32 ang, r, f;
    u8 *rot;
    u8 *rot3;
    f32 *pz;

    if (splitter_large_upkeep(a) != 0) goto kill;

    if (game_mode_current_aquatos_us == 2) {
        if ((((u8)a->mode_flags) ^ 1) & 1) {
            (a->collision) = 0;
            (a->mode_flags) = ((a->mode_flags) | 0x41) & ~0x1000;
            moby_sounds_stop(a, 1);
            (st->unk_328) = 1;
        }
        return;
    }

    if ((st->unk_328) != 0) {
        restore_flags(a);
        (st->unk_328) = 0;
    }

    switch ((a->behavior)) {
    case 0:
        if (moby_substate_entered(a) != 0 && (st->timer_2D6) == 0) {
            (st->timer_2D6) = rand_int_us(0, 100);
        }
        if (level_current_us != 8) {
            ok = 1;
        } else if ((st->moby_index) == -1) {
            ok = 1;
        } else {
            ok = moby_is_triggered(D_L08_001DF21C_00399688 + ((st->moby_index) << 8)) != 0;
        }
        if ((st->unk_314) != 0) {
            (a->collision) = 0;
            (a->mode_flags) = ((a->mode_flags) | 0x41) & ~0x1000;
            moby_sounds_stop(a, 1);
        }
        if ((st->target_info.valid) == 1 && timer_tick_short_us(&st->timer_2D6) != 0 && ok) {
            if ((a->cur_seq) != 0) {
                moby_anim_blend_us(a, 0, 0, 10);
            }
            moby_set_state(a, 5, 2);
            if ((st->unk_314) != 0) {
                restore_flags(a);
                if ((a->cur_seq) != 9) {
                    moby_anim_blend_us(a, 9, 1, 3);
                }
                (st->unk_324) = (a->rotation.z);
                moby_set_state(a, 3, -1);
            }
        } else if ((st->unk_2D8) != 0 && timer_tick_short_us(&st->timer_2D6) != 0) {
            moby_set_state(a, 4, 1);
            (st->unk_2D8) = 0;
            if ((st->timer_2D0) < 300) {
                (st->timer_2D0) = rand_int_us(480, 600);
            }
        }
        break;
    case 4:
        if ((st->moby_index) != -1) {
            m = D_L08_001DF21C_00399688 + ((st->moby_index) << 8);
            if ((st->unk_304) == 0) {
                if (m == 0 || m->state == 0xFE || m->state == 0xFD) {
                    restore_flags(a);
                    if ((a->cur_seq) != 0) {
                        moby_anim_blend_us(a, 0, 0, 10);
                    }
                    moby_set_state(a, 5, 2);
                }
            } else if ((st->unk_304) == 1 && moby_is_triggered(m) != 0) {
                restore_flags(a);
                if ((a->cur_seq) != 0) {
                    moby_anim_blend_us(a, 0, 0, 10);
                }
                moby_set_state(a, 5, 2);
            }
        } else if ((st->moby_index2) != -1) {
            struct Moby *o = D_L08_001DF21C_00399688 + ((st->moby_index2) << 8);
            if (o == 0 || o->state == 0xFE || o->state == 0xFD) {
                restore_flags(a);
                if ((a->cur_seq) != 0) {
                    moby_anim_blend_us(a, 0, 0, 10);
                }
                moby_set_state(a, 5, 2);
            }
        }
        break;
    case 1:
        if ((st->target_info.valid) == 1) {
            if ((a->cur_seq) != 0) {
                moby_anim_blend_us(a, 0, 0, 10);
            }
            moby_set_state(a, 5, 2);
        } else if ((st->timer_2D0) == 0) {
            moby_set_state(a, 1, 0);
        }
        break;
    case 2:
        if ((st->target_info.valid) != 1 && moby_substate_entered(a) == 0) {
            moby_set_state(a, 1, 0);
            if ((a->cur_seq) != 3) {
                moby_anim_blend_us(a, 3, 0, 10);
            }
            (st->timer_2D0) = rand_int_us(580, 600);
        }
        break;
    case 3:
        t = enemy_knockback_update(a, &st->reaction);
        if ((t & 1) || (st->damage.health) <= 0.0f) {
            splitter_large_split_us(a);
            splitter_large_burst_us(a);
            (a->collision) = 0;
            (a->mode_flags) |= 0x41;
            moby_set_state(a, 10, 5);
            return;
        }
        if ((t & 2) || moby_anim_frame_number(a) > 17.0f) {
            if ((st->target_info.valid) == 1) {
                if ((a->cur_seq) != 0) {
                    moby_anim_blend_us(a, 0, 0, 7);
                }
                moby_set_state(a, 5, 2);
            } else {
                moby_set_state(a, 4, 1);
                (st->timer_2D0) = rand_int_us(580, 600);
            }
        }
        break;
    }

    switch ((a->state)) {
    case 1:
        if (((a->anim_flags) & 2) && FLD(st, long, 0x310) == 0) {
            if ((a->cur_seq) != 0) {
                moby_anim_blend_us(a, 0, 0, 10);
            }
            moby_set_state(a, 2, -1);
        }
        break;
    case 10:
        splitter_large_death_puff(a);
        if ((a->state_time) < 41) break;
    kill:
        moby_remove_us(a);
        return;
    case 2:
        if (moby_state_entered(a) != 0) {
            ang = rand_angle_us();
            r = rand_range_us(4.0f, 8.0f);
            qzero(&st->yaw);
            (st->yaw.x) = fast_cos_us(ang) * r;
            (st->yaw.y) = fast_sin_us(ang) * r;
            vec_add_ab(&st->yaw, &st->yaw, &st->unk_2E0);
            (st->timer_2D4) = rand_int_us(300, 530);
            if (level_current_us == 0x1C) {
                (st->walker.flags) |= 4;
                (st->walker.step_down) = (st->walker.step_up) = 0.7f;
                (a->mode_flags) |= 0x100;
                (st->walker.max_slope) = DEG_TO_RAD(720.0f);
                (st->walker.flags) |= 1;
            }
            walker_set_params(0.004444444552063942f, 0.06666667014360428f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, a);
        }
        if (level_current_us == 0x1C) {
            vec_set_length_us(3.0f, &d, a->matrix);
            vec_add_ba(&v, &a->position, &d);
            walker_frame_move_to(a, &v);
            if (angle_between_us((a->rotation.z), fast_atan2_us((st->yaw.x) - (a->position.x), (st->yaw.y) - (a->position.y))) > DEG_TO_RAD(10.0f)) {
                vec_rotate_axis_us(a->matrix, a->matrix, &a->matrix[2], DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME);
                vec_rotate_axis_us(&a->matrix[1], &a->matrix[1], &a->matrix[2], DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME);
                (a->rotation.z) = fast_atan2_us((a->matrix[0].x), (a->matrix[0].y));
            }
        } else {
            u8 *rot2;
            walker_step((a->rotation.z), a, &st->yaw);
            rot2 = &a->rotation.z;
            angle_approach(rot2, fast_atan2_us((st->yaw.x) - (a->position.x), (st->yaw.y) - (a->position.y)), DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME, st->top, 0);
        }
        if (vec_distance_xy_us(&a->position, &st->yaw) < 0.75f) {
            ang = rand_angle_us();
            r = rand_range_us(2.0f, 6.0f);
            qzero(&st->yaw);
            (st->yaw.x) = fast_cos_us(ang) * r;
            (st->yaw.y) = fast_sin_us(ang) * r;
            vec_add_ab(&st->yaw, &st->yaw, &st->unk_2E0);
        }
        if (timer_tick_short_us(&st->timer_2D4) != 0) {
            if ((a->cur_seq) != 4) {
                moby_anim_blend_us(a, 4, 0, 10);
            }
            moby_set_state(a, 1, -1);
        }
        func_L08_0039AF00_00399688(a);
        break;
    case 3:
        rot = &a->rotation.z;
        angle_approach(rot, fast_atan2_us((st->target_info.position.x) - (a->position.x), (st->target_info.position.y) - (a->position.y)), (DEG_TO_RAD(700.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(0.075f), DEG_TO_RAD(200.0f) * NTSC_FRAME_TIME, st->top, 0);
        if (moby_state_entered(a) != 0) {
            (st->unk_314) = 0;
            (st->unk_2E0.z) = (a->position.z);
            (st->yaw.z) = (a->position.z);
        }
        if ((a->prev_seq) == 9) {
            f = moby_anim_frame_number(a);
            if (f > 8.0f && f < 19.0f) {
                dir.x = fast_cos_us((st->unk_324));
                dir.y = fast_sin_us((st->unk_324));
                dir.z = 0.0f;
                vec_set_length_us(0.13636364f, &s, &dir);
                vec_add_ba(&v, &a->position, &s);
            }
            if (f > 8.0f && f < 14.0f) {
                approach_eased_us(&v.z, (st->yaw.z) + 1.5f + 1.0f, 0.75f, 1.5f, 0.1875f, &st->max_speed);
            }
            if (f == 14.0f) {
                (st->max_speed) = 0;
            }
            if (f > 14.0f && f < 19.0f) {
                (a->anim_speed) = 0.7f;
                pz = &v.z;
                approach_eased_us(pz, raycast_down_height_us(0.5f, &a->position, 0, 0), (0.9f / 6.0f), (54.0f / 30.0f), (0.63f / 7.0f), &st->max_speed);
            }
            if (f > 8.0f && f < 19.0f) {
                vec_sub_ab(&d, &v, &a->position);
                walker_move_by(a, &d);
            }
        }
        if ((a->anim_flags) & 2) {
            (a->anim_speed) = 1.0f;
            moby_set_state(a, 5, -1);
            if ((a->cur_seq) != 0) {
                moby_anim_blend_us(a, 0, 0, 6);
            }
        }
        break;
    case 5:
        if (moby_state_entered(a) != 0) {
            if (level_current_us == 0x1C) {
                (st->walker.flags) |= 4;
                (st->walker.step_down) = (st->walker.step_up) = 0.7f;
                (a->mode_flags) |= 0x100;
                (st->walker.max_slope) = DEG_TO_RAD(720.0f);
                (st->walker.flags) |= 1;
            }
            walker_set_params(0.004444444552063942f, 0.06666667014360428f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, a);
        }
        if (level_current_us == 0x1C) {
            walker_frame_move_to(a, &st->target_info.position);
            (a->rotation.z) = fast_atan2_us((a->matrix[0].x), (a->matrix[0].y));
        } else {
            walker_step_facing_point(a, &st->target_info.position);
        }
        if (vec_distance_xy_us(&a->position, &st->target_info.position) < 1.5f
            && angle_between_us((a->rotation.z), fast_atan2_us((st->target_info.position.x) - (a->position.x), (st->target_info.position.y) - (a->position.y))) < DEG_TO_RAD(25.0f)) {
            if ((a->cur_seq) != 1) {
                moby_anim_blend_us(a, 1, 0, 10);
            }
            moby_set_state(a, 6, -1);
        }
        func_L08_0039AF00_00399688(a);
        break;
    case 6:
        if (moby_state_entered(a) != 0) {
            if (level_current_us == 0x1C) {
                (st->walker.flags) |= 4;
                (st->walker.step_down) = (st->walker.step_up) = 0.7f;
                (a->mode_flags) |= 0x100;
                (st->walker.max_slope) = DEG_TO_RAD(720.0f);
                (st->walker.flags) |= 1;
            }
            walker_set_params(0.035555556416511536f, 0.46666669845581055f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, a);
        }
        if ((a->prev_seq) == 1 && anim_frame_reached_us(30.0f, a) != 0) {
            moby_set_state(a, 7, -1);
            if ((a->cur_seq) != 7) {
                moby_anim_blend_us(a, 7, 0, 6);
            }
        }
        if (moby_anim_frame_number(a) > 11.0f && moby_anim_frame_number(a) < 18.0f && (a->prev_seq) == 1) {
            ball_damage_pushed_at_joint(a, 0, (st->target_info.target) == hero_moby[0] ? 1 : 0x10001, 0, 1, 0, 0.75f, (f32)(st->damage.damage2), 1.5f);
        }
        break;
    case 7:
        if ((a->anim_flags) & 2) {
            moby_set_state(a, 5, -1);
            if ((a->cur_seq) != 0) {
                moby_anim_blend_us(a, 0, 0, 10);
            }
        }
        break;
    }
    splitter_large_visuals_us(a);
}
/* localdecomp:end func_L08_00399688 */
