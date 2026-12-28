#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/obani_moons_records.h"
#include "structs/enemies_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L11_003A81C8 */
#include "vu0.h"

extern s32 hero_state_us[];
extern u8 *D_L11_0021CB80_003A81C8[];
extern u8 *D_L11_001DEA4C_003A81C8;
extern u8 *D_L11_001DEF00_003A81C8;
extern u8 D_L11_001E84C0_003A81C8[];
extern u8 *D_L11_0021E6C8_003A81C8[];
extern u8 D_L11_001D66B0_003A81C8[8];

extern s32 obani_trooper_common_update(struct Moby *);
extern void moby_remove_us(struct Moby *);
extern void moby_sounds_stop(struct Moby *, s32);
extern s32 moby_substate_entered(struct Moby *);
extern s32 rand_int_us(s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 timer_tick_short_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_killed_default(void *);
extern s32 enemy_knockback_update(struct Moby *, void *);
extern void death_list_add(struct Moby *, s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern void walker_set_path(struct Moby *, void *, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_random_direction_length(void *, f32, f32);
extern s32 point_in_shape_group(void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_gravity_move_to(struct Moby *, void *);
extern f32 vec_distance_us(void *, void *);
extern s32 timer_tick_us(void *);
extern s32 walker_l11_follow_path(struct Moby *, void *);
extern f32 moby_relative_yaw_abs(struct Moby *, void *, s32);
extern s32 walker_gravity_step(struct Moby *, void *, void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 moby_is_class_500_to_540_us(s32);
extern void rand_direction_us(void *, f32, f32);
extern void particle_spawn_ray_us(void *, void *, s32, f32);
extern s32 rand_below_us(s32);
extern f32 rand_range_signed_us(f32, f32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern f32 moby_anim_frame_number(struct Moby *);
extern void moby_point_position_us(struct Moby *, s32, void *);
extern s32 anim_frame_reached_us(struct Moby *, f32);
extern void moby_vec_set_vertical(struct Moby *, void *, void *, s32, f32);
extern void obani_trooper_fire_us(void *, struct Moby *, void *);
extern void obani_trooper_post_update(struct Moby *);


/* Update of the Obani Trooper. It runs its alert states, wanders, follows paths, and chases its
   target; to attack it charges a glow at its gun, checks the line of fire, then fires on
   animation frame 3. It is hidden while the hero is in state 0x31. */
void obani_trooper_update_us(struct Moby *a0)
{
    struct ObaniTrooperVars *v = a0->pvar;
    vu0_v4 d;
    vu0_v4 m[4];
    vu0_v4 d2;
    vu0_v4 d3;
    vu0_v4 d4;
    f32 f20;
    f32 f21;
    f32 f22;
    struct Particle *ret;

    if (obani_trooper_common_update(a0) != 0) {
        moby_remove_us(a0);
        return;
    }
    if (hero_state_us[0] == 0x31) {
        a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
        a0->collision = 0;
        moby_sounds_stop(a0, 1);
        return;
    }
    {
        struct MobyClass *ent = a0->pclass;

        a0->mode_flags &= 0xFFBE;
        a0->mode_flags |= ent->mode_flags & 0x1000;
        a0->collision = ent->collision;
    }

    switch (a0->behavior) {
    case 0:
        if (moby_substate_entered(a0) != 0) {
            v->timer_2D6 = rand_int_us(0, 0x1E);
        }
        {
            s32 one = 1;
            s32 t;

            if (v->group != -1) {
                t = (moby_group_count(v->group, -1, 1) == 0) ? one : 0;
            } else {
                t = 0;
            }
            if ((v->target_info.valid == 1 || t != 0) && timer_tick_short_us(&v->timer_2D6) != 0) {
                if (a0->cur_seq != 3) {
                    moby_anim_blend_us(a0, 3, 0, 10);
                }
                moby_set_state(a0, 4, 2);
                {
                    s32 n = -1;

                    if (v->map_path_index != n) {
                        moby_set_state(a0, 8, -1);
                    }
                    if (v->unk_2DC != n) {
                        u8 *p = (u8 *)D_L11_001DEA4C_003A81C8 + v->unk_2DC * 0x30;

                        if (((ObaniTrooperUpdateData *)p)->unk_32 != 0) {
                            moby_set_state(a0, 7, -1);
                        }
                    }
                }
            } else if (v->unk_2D8 != 0) {
                if (timer_tick_short_us(&v->timer_2D6) != 0) {
                    moby_set_state(a0, 3, 1);
                    v->unk_2D8 = 0;
                    if (v->timer_2D0 < 300) {
                        v->timer_2D0 = rand_int_us(0x1E0, 0x258);
                    }
                }
            }
        }
        break;
    case 1:
        if (v->target_info.valid == 1) {
            if (a0->cur_seq != 3) {
                moby_anim_blend_us(a0, 3, 0, 10);
            }
            moby_set_state(a0, 4, 2);
            if (v->unk_2DC != -1) {
                u8 *p = (u8 *)D_L11_001DEA4C_003A81C8 + v->unk_2DC * 0x30;

                if (((ObaniTrooperUpdateData *)p)->unk_32 != 0) {
                    moby_set_state(a0, 7, -1);
                }
            }
        } else if (v->timer_2D0 == 0) {
            moby_set_state(a0, 2, 0);
        }
        break;
    case 2:
        if (v->target_info.valid != 1) {
            if (moby_substate_entered(a0) == 0) {
                moby_set_state(a0, 3, 1);
                v->timer_2D0 = rand_int_us(0x244, 0x258);
            }
        }
        break;
    case 3:
        if (v->damage.health <= 0.0f) {
            v->reaction.probe_range = 1.25f;
            v->reaction.probe_offset = 1.25f;
        }
        {
        s32 r = enemy_knockback_update(a0, &v->reaction);

        if (r & 1) {
            moby_killed_default(a0);
            death_list_add(a0, 0, 0);
            return;
        }
        if (r & 2) {
            if (v->target_info.valid == 1) {
                if (a0->cur_seq != 3) {
                    moby_anim_blend_us(a0, 3, 0, 10);
                }
                moby_set_state(a0, 4, 2);
                if (v->unk_2DC != -1) {
                    u8 *p = (u8 *)D_L11_001DEA4C_003A81C8 + v->unk_2DC * 0x30;

                    if (((ObaniTrooperUpdateData *)p)->unk_32 != 0) {
                        moby_set_state(a0, 7, -1);
                    }
                }
            } else {
                moby_set_state(a0, 3, 1);
                v->timer_2D0 = rand_int_us(0x244, 0x258);
            }
        }
        }
        break;
    }

    switch (a0->state) {
    case 1:
        if ((a0->anim_flags & 2) != 0) {
            if (a0->cur_seq != 2) {
                moby_anim_blend_us(a0, 2, 0, 10);
            }
            if (v->map_path_index2 != -1) {
                u8 *e = D_L11_0021CB80_003A81C8[v->map_path_index2];

                f20 = vec_distance_xy_us(&a0->position, e + 0x10);
                if (vec_distance_xy_us(&a0->position, e + *(s32 *)e * 0x10) < f20) {
                    walker_set_path(a0, e, 0, *(s32 *)e - 1);
                } else {
                    walker_set_path(a0, e, *(s32 *)e - 1, 0);
                }
                moby_set_state(a0, 9, -1);
            } else {
                moby_set_state(a0, 10, -1);
            }
        }
        break;
    case 10:
        if (moby_state_entered(a0) != 0) {
            f20 = rand_angle_us();
            f21 = rand_range_us(6.0f, 9.0f);
            qzero(&v->goal_310);
            v->goal_310.x = fast_cos_us(f20) * f21;
            v->goal_310.y = fast_sin_us(f20) * f21;
            vec_random_direction_length(&v->goal_310, 5.0f, 8.0f);
            vec_add_ab(&v->goal_310, &v->goal_310, &v->position);
            if (v->zone_320 != -1) {
                if (point_in_shape_group(&v->goal_310, v->zone_320) == 0) {
                    v->goal_310 = v->position;
                }
            }
            v->timer_324 = rand_int_us(0x190, 0x212);
            walker_set_params(a0, 0.002222222276f, 0.03333333507f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(480.0f) * NTSC_FRAME_TIME);
        }
        walker_gravity_move_to(a0, &v->goal_310);
        if (vec_distance_us(&a0->position, &v->goal_310) < 2.0f) {
            f20 = rand_angle_us();
            f21 = rand_range_us(6.0f, 9.0f);
            qzero(&v->goal_310);
            v->goal_310.x = fast_cos_us(f20) * f21;
            v->goal_310.y = fast_sin_us(f20) * f21;
            vec_add_ab(&v->goal_310, &v->goal_310, &v->position);
            if (v->zone_320 != -1 && point_in_shape_group(&v->goal_310, v->zone_320) == 0) {
                v->goal_310 = v->position;
            }
        }
        if (timer_tick_us(&v->timer_324) != 0) {
            if (a0->cur_seq != 1) {
                moby_anim_blend_us(a0, 1, 0, 0xF);
            }
            moby_set_state(a0, 1, -1);
        }
        break;
    case 9:
        if (moby_state_entered(a0) != 0) {
            walker_set_params(a0, 0.002222222276f, 0.03333333507f, (DEG_TO_RAD(1600.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME);
        }
        if (walker_l11_follow_path(a0, D_L11_0021CB80_003A81C8[v->map_path_index2]) != 0) {
            moby_set_state(a0, 1, -1);
            if (a0->cur_seq != 1) {
                moby_anim_blend_us(a0, 1, 0, 10);
            }
        }
        break;
    case 8:
        if (moby_state_entered(a0) != 0) {
            walker_set_params(a0, 0.004444444552f, 0.1000000089f, (DEG_TO_RAD(1600.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME);
        }
        if (walker_l11_follow_path(a0, D_L11_0021CB80_003A81C8[v->map_path_index]) != 0) {
            moby_set_state(a0, 4, -1);
            if (v->unk_2DC != -1) {
                u8 *p = (u8 *)D_L11_001DEA4C_003A81C8 + v->unk_2DC * 0x30;

                if (((ObaniTrooperUpdateData *)p)->unk_32 != 0) {
                    moby_set_state(a0, 7, -1);
                }
            }
        }
        break;
    case 4:
        if (moby_state_entered(a0) != 0) {
            walker_set_params(a0, 0.004444444552f, 0.1000000089f, (DEG_TO_RAD(1600.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME);
        }
        walker_gravity_move_to(a0, &v->target_info.position);
        vec_sub_ba(&d, &v->target_info.position, &a0->position);
        f20 = moby_relative_yaw_abs(a0, &d, 0);
        if (vec_distance_xy_us(&a0->position, &v->target_info.position) < 8.0f) {
            if (f20 < DEG_TO_RAD(25.0f)) {
                if (a0->cur_seq != 0x17) {
                    moby_anim_blend_us(a0, 0x17, 0, 10);
                }
                moby_set_state(a0, 5, -1);
            }
        }
        break;
    case 7:
        if (moby_state_entered(a0) != 0) {
            walker_set_params(a0, 0.004444444552f, 0.1000000089f, (DEG_TO_RAD(1600.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME);
            {
                ObaniTrooperUpdateEntry *entry = (u8 *)D_L11_001DEA4C_003A81C8 + v->unk_2DC * 0x30;
                u8 *arr = entry->arr;
                struct CollResult *q = (struct CollResult *)((u8 *)D_L11_001DEF00_003A81C8 + *(s32 *)arr * 0x80);
                *(vu0_q *)&v->goal_2F0 = *(vu0_q *)&q->corrected;
            }
            {
            s32 i;
            for (i = 0; i < ((ObaniAreaTable *)D_L11_001DEA4C_003A81C8)->e[v->unk_2DC].unk_02; i++) {
                u8 *arr = ((ObaniTrooperUpdateLevelAreas *)((u8 *)D_L11_001DEA4C_003A81C8 + v->unk_2DC * 0x30))->arr;
                struct CollResult *q = (struct CollResult *)((u8 *)D_L11_001DEF00_003A81C8 + ((s32 *)arr)[i] * 0x80);
                f20 = vec_distance_us(&q->corrected, &v->target_info.position);
                if (vec_distance_us(&v->goal_2F0, &v->target_info.position) < f20 ||
                    vec_distance_us(&a0->position, &v->goal_2F0) < 2.0f) {
                    if (vec_distance_us(&a0->position, &q->corrected) > 2.0f) {
                        v->goal_2F0 = q->corrected;
                    }
                }
            }
            }
        }
        if (vec_distance_us(&a0->position, &v->goal_2F0) < 1.0f) {
            vec_sub_ba(&d, &v->target_info.position, &a0->position);
            walker_gravity_step(a0, &a0->position, &d);
            if (moby_relative_yaw_abs(a0, &d, 0) < DEG_TO_RAD(10.0f)) {
                moby_set_state(a0, 5, -1);
                if (a0->cur_seq != 0x17) {
                    moby_anim_blend_us(a0, 0x17, 0, rand_int_us(10, 15));
                }
            }
        } else {
            walker_gravity_move_to(a0, &v->goal_2F0);
        }
        break;
    case 5:
        if (moby_state_entered(a0) != 0) {
            moby_play_sound_us(0, 0, a0);
            *(s32 *)&v->unk_330 = 0;
        }
        moby_joint_matrix_us(a0, 0, m);
        vec_set_length_us(&d, &m[1], -0.5f);
        vec_add_ba(&d, &m[3], &d);
        vec_sub_ba(&d2, &v->target_info.position, &a0->position);
        walker_gravity_step(a0, &a0->position, &d2);
        if (a0->state_time >= 0x3C) {
            s32 flag = 0;
            if (coll_line_us(&d, &v->target_info.position, 2, a0, 0) == 0) {
                flag = 1;
            } else {
                struct CollResult *q = (struct CollResult *)D_L11_001E84C0_003A81C8;

                if (*(s32 *)&q->moby != 0) {
                    if (moby_is_class_500_to_540_us(*(s32 *)&q->moby) != 0) {
                        flag = 1;
                    } else {
                        s32 x = v->target_info.target;

                        *(s32 *)&q->moby = x;
                        flag = x != 0;
                    }
                }
            }
            if (flag != 0) {
                if (a0->cur_seq != 0x18) {
                    moby_anim_blend_us(a0, 0x18, 0, 10);
                }
                moby_set_state(a0, 6, -1);
            }
        }
        rand_direction_us(&d3, 0.0250000004f, 0.150000006f);
        vec_add_ba(&d3, &d3, &d);
        vec_sub_ab(&d4, &d, &d3);
        vec_set_length_us(&d4, &d4, v->unk_330 * 0.01250000112f);
        particle_spawn_ray_us(&d3, &d4, 0xF, 1.0f);
        f22 = v->unk_330 * 157500.0f;
        if (rand_below_us(2) != 0) {
            ret = particle_spawn_ember_us(&d, D_L11_001D66B0_003A81C8, 0xF, 6, 0x904020,
                                    (s32)rand_range_signed_us(1.0f, -1.0f),
                                    f22 * 3.0f, 500.0f, 1.0f, 0.0f, 0.0f);
            if (ret != 0) {
                ret->texture = *((u8 *)D_L11_0021E6C8_003A81C8[0] + 1);
            }
        }
        f21 = 0.0f;
        f20 = 0.039999999f;
        d.x = d.x + rand_range_signed_us(f21, f20);
        d.y = d.y + rand_range_signed_us(f21, f20);
        d.z = d.z + rand_range_signed_us(f21, f20);
        if (rand_below_us(2) != 0) {
            f20 = 1.0f;
            ret = particle_spawn_ember_us(&d, D_L11_001D66B0_003A81C8, 0xF, 0x5F, 0x804020,
                                    (s32)rand_range_signed_us(1.0f, -1.0f),
                                    f22 * 2.4000001f, 500.0f, 1.0f, 0.0f, 0.0f);
            if (ret != 0) {
                ret->blend = rand_below_us(2) != 0 ? 0x48 : 0x44;
                ret->texture = *(u8 *)D_L11_0021E6C8_003A81C8[0];
            }
        }
        v->unk_330 = v->unk_330 + NTSC_FRAME_TIME;
        if (v->unk_330 > 1.0f) {
            v->unk_330 = 1.0f;
        }
        break;
    case 6:
        if (moby_anim_frame_number(a0) < 3.0f || a0->prev_seq != 0x18) {
            v->unk_330 = v->unk_330 + 0.03333333507f;
            moby_point_position_us(a0, 0, &d);
            rand_direction_us(&m[0], 0.0250000004f, 0.150000006f);
            vec_add_ba(&m[0], &m[0], &d);
            vec_sub_ab(&m[1], &d, &m[0]);
            vec_set_length_us(&m[1], &m[1], v->unk_330 * 0.01250000112f);
            particle_spawn_ray_us(&m[0], &m[1], 0xF, 1.0f);
            f22 = v->unk_330 * 157500.0f;
            if (rand_below_us(2) != 0) {
                ret = particle_spawn_ember_us(&d, D_L11_001D66B0_003A81C8, 0xF, 6, 0x904020,
                                        (s32)rand_range_signed_us(1.0f, -1.0f),
                                        f22 * 3.0f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (ret != 0) {
                    ret->texture = *((u8 *)D_L11_0021E6C8_003A81C8[0] + 1);
                }
            }
            f21 = 0.0f;
            f20 = 0.039999999f;
            d.x = d.x + rand_range_signed_us(f21, f20);
            d.y = d.y + rand_range_signed_us(f21, f20);
            d.z = d.z + rand_range_signed_us(f21, f20);
            if (rand_below_us(2) != 0) {
                f20 = 1.0f;
                ret = particle_spawn_ember_us(&d, D_L11_001D66B0_003A81C8, 0xF, 0x5F, 0x804020,
                                        (s32)rand_range_signed_us(1.0f, -1.0f),
                                        f22 * 2.4000001f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (ret != 0) {
                    ret->blend = rand_below_us(2) != 0 ? 0x48 : 0x44;
                    ret->texture = *(u8 *)D_L11_0021E6C8_003A81C8[0];
                }
            }
        }
        if (anim_frame_reached_us(a0, 3.0f) != 0) {
            if (a0->prev_seq == 0x18) {
                moby_point_position_us(a0, 0, &d);
                vec_sub_ba(&m[0], &v->target_info.position, &d);
                moby_vec_set_vertical(a0, &m[0], &m[0], 0, 0.0f);
                vec_set_length_us(&m[0], &m[0], 0.2833333611f);
                obani_trooper_fire_us(&d, a0, &m[0]);
            }
        }
        if ((a0->anim_flags & 2) != 0) {
            v->unk_32C = 0;
            moby_set_state(a0, 4, -1);
            if (a0->cur_seq != 3) {
                moby_anim_blend_us(a0, 3, 0, 10);
            }
            if (v->unk_2DC != -1) {
                u8 *p = (u8 *)D_L11_001DEA4C_003A81C8 + v->unk_2DC * 0x30;

                if (((ObaniTrooperUpdateData *)p)->unk_32 != 0) {
                    moby_set_state(a0, 7, -1);
                }
            }
        }
        break;
    case 2:
    case 3:
        break;
    }

    obani_trooper_post_update(a0);
}
/* localdecomp:end func_L11_003A81C8 */
