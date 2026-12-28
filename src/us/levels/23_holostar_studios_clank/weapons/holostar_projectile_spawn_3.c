#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/holostar_studios_clank_records.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/weapons_types.h"
#include "structs/cuboid.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `holostar_boss_update` in
 * src/levels/23_holostar_studios_clank/weapons/holostar_projectile_spawn.c: with regional timing.
 */

extern struct Hero hero_us;
extern Cuboid *cuboid_array_holostar_us; __asm__(".extern D_L23_001DF2C0, 16");
extern u8 camera_transform_holostar_us[];
extern s32 moby_state_entered(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 dist2_xy(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 moby_anim_frame_number(void *);
extern void moby_point_position_us(void *, s32, void *);
extern void walker_move_by(void *, void *);
extern Cuboid *cuboid_array_holostar_us;
__asm__(".extern D_L23_001DF2C0, 16");
extern s32 frame_counter_holostar;

/* localdecomp:start func_L23_003AFB88 */
extern f32 holostar_boss_shot_speed_us; __asm__(".extern D_L23_001DE384, 4");
extern f32 holostar_boss_beam_particle_speed; __asm__(".extern D_L23_001DE394, 4");
extern f32 holostar_boss_beam_particle_spread; __asm__(".extern D_L23_001DE398, 4");
extern s32 D_L23_001DE314; __asm__(".extern D_L23_001DE314, 4");
extern s32 holostar_boss_shot_count_us; __asm__(".extern D_L23_001DE39C, 4");
extern s32 holostar_boss_shot_count_late_us; __asm__(".extern D_L23_001DE3A0, 4");
extern s32 holostar_boss_shot_count_mode3_us; __asm__(".extern D_L23_001DE3A4, 4");
extern s32 holostar_boss_shot_count_mode3_late_us; __asm__(".extern D_L23_001DE3A8, 4");
extern f32 D_L23_001DE3E0; __asm__(".extern D_L23_001DE3E0, 4");
extern f32 holostar_boss_radius_us; __asm__(".extern D_L23_001DE368, 4");
extern f32 holostar_boss_knockback_step_us; __asm__(".extern D_L23_001DE37C, 4");
extern f32 holostar_boss_retreat_damage_us; __asm__(".extern D_L23_001DE380, 4");
extern f32 holostar_boss_shot_scale_us; __asm__(".extern D_L23_001DE388, 4");
extern s32 holostar_boss_shot_hit_flags_us; __asm__(".extern D_L23_001DE38C, 4");
extern f32 holostar_boss_shot_damage_us; __asm__(".extern D_L23_001DE390, 4");
extern f32 holostar_boss_melee_radius_us; __asm__(".extern D_L23_001DE3AC, 4");
extern s32 D_L23_001DE3B0_003AFB88; __asm__(".extern D_L23_001DE3B0_003AFB88, 4");
extern f32 holostar_boss_melee_damage_us; __asm__(".extern D_L23_001DE3B4, 4");
extern f32 holostar_boss_melee_lunge_speed_us; __asm__(".extern D_L23_001DE3B8, 4");
extern f32 holostar_boss_beam_length_us; __asm__(".extern D_L23_001DE3BC, 4");
extern f32 holostar_boss_beam_end_radius_us; __asm__(".extern D_L23_001DE3C0, 4");
extern s32 holostar_boss_beam_hit_flags_us; __asm__(".extern D_L23_001DE3C4, 4");
extern f32 holostar_boss_beam_damage_us; __asm__(".extern D_L23_001DE3C8, 4");
extern s32 holostar_boss_beam_cooldown_us; __asm__(".extern D_L23_001DE3CC, 4");
extern s32 holostar_boss_beam_frames_us; __asm__(".extern D_L23_001DE3D0, 4");
extern f32 holostar_boss_beam_particle_speed_us; __asm__(".extern D_L23_001DE3D4, 4");
extern f32 holostar_boss_beam_particle_spread_us; __asm__(".extern D_L23_001DE3D8, 4");
extern s32 holostar_boss_beam_particle_count_us; __asm__(".extern D_L23_001DE3DC, 4");
extern u8 *D_001A73E8[];
extern f32 vec_length_xy_us(void *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void rand_direction_us(void *, f32, f32);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern void *particle_spawn_phased_spin_holostar(vu0_v4 *, vu0_v4 *, f32, s32, s32, s32);
extern void *glow_l23_shot_spawn_us(s32 arg0, vu0_q *pos, vu0_q *arg2, f32 scale, s32 arg3, f32 arg5);
extern void hidden_marker_6431_update(u8 *obj);
extern void holostar_boss_tick(void *arg0);
extern void holostar_boss_upkeep(u8 *self);
extern void holostar_boss_move_us(void *m, vu0_v4 *target, f32 speed, s32 mode);
extern void holostar_boss_pick_point_off_hero(vu0_v4 *out, u8 *self, s32 idx, vu0_v4 from, f32 r1, f32 r2);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 vec_length_us(void *);
extern f32 lerp_us(f32, f32, f32);
extern f32 rand_range_signed_us(f32, f32);

/*
 * Main update of a multi-stage enemy, probably the level's boss: reacts to the hero, then runs its
 * state machine (moby state) covering approach, circling, attack choice, the individual attacks,
 * knockback and death.
 */
void holostar_boss_update_us(struct Moby *m) {
    HolostarBossUpdateVars *v;
    vu0_v4 w[6];

    v = *(HolostarBossUpdateVars **)&m->pvar;
    holostar_boss_upkeep((u8 *)m);
    switch (m->behavior) {
    case 1:
        break;
    case 2:
        if (v->mode != 3) {
            moby_set_state(m, 3, -1);
        }
        break;
    case 3:
        if (v->unk_30C == 3) {
            if (v->mode == 3) {
                f32 d;
                vu0_v4 *p = &v->target_info.position;
                *p = *(vu0_v4 *)&hero_us.pos;
                moby_point_position_us(m, (v->shots_left & 1) ^ 1, &w[0]);
                d = vec_distance_xy_us(&w[0], p);
                v->unk_344 = -fast_atan2_us(d, v->target_info.position.z - w[0].z);
            } else {
                f32 t = vec_distance_xy_us(&hero_us.pos, &m->position) / holostar_boss_shot_speed_us;
                t *= v->late_phase ? holostar_boss_beam_particle_spread : holostar_boss_beam_particle_speed;
                vec_scale_us(&w[0], &hero_us.vel, t);
                vec_add_ba(&v->target_info.position, &w[0], &hero_us.pickup_point);
            }
        }
        break;
    }
    switch (m->state) {
    case 1: {
        f32 a;
        u8 b;
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 10);
            }
            v->unk_31C = 0;
            v->aim_yaw = m->rotation.z;
            v->target = m->position;
            v->mode = 0;
        } else if (v->unk_31C == 10) {
            if (m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, 0, 10);
            }
            v->mode = 0;
        } else if ((b = m->cur_seq) == 1 && anim_frame_reached_us(m, 100.0f) != 0) {
            v->target.x = fast_cos_us(fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y)) * 10.0f;
            v->target.y = fast_sin_us(fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y)) * 10.0f;
            v->target.z = 0.0f;
            vec_add_ab(&v->target, &v->target, &m->position);
            v->aim_yaw = fast_atan2_us(hero_us.pos.x - v->target.x, hero_us.pos.y - v->target.y);
            v->mode = b;
            if (m->cur_seq != 13) {
                moby_anim_blend_us(m, 13, 0, 20);
            }
        } else if (v->unk_31C == 0x12C) {
            v->target = m->position;
            v->aim_yaw = fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y);
            v->mode = 0;
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 10);
            }
        } else if (m->cur_seq == 2 && anim_frame_reached_us(m, 78.0f) != 0) {
            v->mode = 0;
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 10);
            }
        }
        holostar_boss_move_us(m, &v->target, v->aim_yaw, v->mode);
        break;
    }
    case 2: {
        f32 d1, d2, a, b, c, s;
        Cuboid *n;
        if (moby_state_entered(m) != 0 && m->cur_seq != 4) {
            moby_anim_blend_us(m, 4, 0, 6);
        }
        d1 = dist2_xy(&v->target, &hero_us.pos);
        d2 = dist2_xy(&m->position, &hero_us.pos);
        if (d1 < 6400.0f) {
            vec_sub_ab(&w[0], &hero_us.pos, &cuboid_array_holostar_us[v->cuboid_index].position);
            a = fast_atan2_us(w[0].x, w[0].y);
            vec_sub_ab(&w[1], &m->position, &cuboid_array_holostar_us[v->cuboid_index].position);
            if (angle_between_us(fast_atan2_us(w[1].x, w[1].y), a) < 0.0f) {
                c = angle_sub_us(a, DEG_TO_RAD(120.0f));
            } else {
                c = angle_add_us(a, DEG_TO_RAD(120.0f));
            }
            v->target.x = fast_cos_us(c) * (100.0f - vec_length_us(&w[0]));
            v->target.y = fast_sin_us(c) * (100.0f - vec_length_us(&w[0]));
            v->target.z = 0.0f;
            vec_add_ba(&v->target, &v->target, &cuboid_array_holostar_us[v->cuboid_index].position);
        }
        if (d2 < 900.0f) {
            if (m->cur_seq != 6) {
                moby_anim_blend_us(m, 6, 0, 30);
            }
            v->aim_yaw = fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y);
        } else if (v->walker.goal_distance > v->walker.stop_distance) {
            if (m->cur_seq != 5) {
                moby_anim_blend_us(m, 5, 0, 30);
            }
            v->aim_yaw = fast_atan2_us(v->target.x - m->position.x, v->target.y - m->position.y);
        } else {
            if (m->cur_seq != 4) {
                moby_anim_blend_us(m, 4, 0, 10);
            }
            v->aim_yaw = fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y);
        }
        holostar_boss_move_us(m, &v->target, v->aim_yaw, 3);
        break;
    }
    case 3:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 10);
            }
            v->mode = 0;
            v->unk_328 = 0.0f;
            v->shots_left = 0;
            v->unk_30C = 0;
            v->damage_taken = 0;
            v->unk_334 = 0;
        }
        if (anim_frame_reached_us(m, 8.0f) != 0) {
            v->mode = 3;
            v->unk_324 = D_L23_001DE3E0;
        }
        if (m->prev_seq == m->cur_seq && (m->anim_flags & 2)) {
            if (m->cur_seq != 4) {
                moby_anim_blend_us(m, 4, 0, 6);
            }
            if (m->prev_state == 6) {
                moby_set_state(m, 6, -1);
            } else if (m->prev_state == 5) {
                moby_set_state(m, 5, -1);
            } else {
                switch (m->behavior) {
                case 1: moby_set_state(m, 1, -1); break;
                case 2: moby_set_state(m, 2, -1); break;
                case 3: moby_set_state(m, 7, -1); break;
                default: moby_set_state(m, 1, 1); break;
                }
            }
        }
        holostar_boss_move_us(m, &m->position, m->rotation.z, v->mode);
        break;
    case 4: {
        f32 a;
        if (m->state_time >= 0xB5 || moby_state_entered(m) != 0) {
            w[0] = m->position;
            holostar_boss_pick_point_off_hero(&v->target, (u8 *)m, v->path_index, w[0], 30.0f, 50.0f);
            m->state_time = 0;
            v->damage_taken = 0;
            v->unk_334 = 0;
        }
        a = fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y);
        v->aim_yaw = a;
        if (m->cur_seq != 26) {
            if (dist2_xy(&m->position, &v->target) < v->walker.stop_distance * v->walker.stop_distance) {
                if (m->cur_seq != 26) {
                    moby_anim_blend_us(m, 26, 0, 6);
                }
            } else {
                v->mode = 3;
                if (DEG_TO_RAD(90.0f) < fabs_asm(angle_between_us(fast_atan2_us(v->target.x - m->position.x, v->target.y - m->position.y), v->aim_yaw))) {
                    if (m->cur_seq != 6) {
                        moby_anim_blend_us(m, 6, 0, 10);
                    }
                } else if (m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 10);
                }
            }
            holostar_boss_move_us(m, &v->target, v->aim_yaw, 3);
        } else if (m->prev_seq == m->cur_seq) {
            f32 f = moby_anim_frame_number(m);
            if (f <= 5.0f) {
                v->unk_328 = lerp_us(0.0f, v->unk_39C, 1.0f - (f / 5.0f) * (f / 5.0f));
                w[0] = m->position;
                w[0].z = v->unk_370.z + v->unk_328;
                vec_sub_ba(&w[0], &w[0], &m->position);
                walker_move_by(m, &w[0]);
            } else {
                holostar_boss_move_us(m, &m->position, m->rotation.z, 0);
            }
            if (anim_frame_reached_us(m, 5.0f) != 0) {
                struct CameraTransformHolostar *q = camera_transform_holostar_us;
                q->unk_20 = 0.3f;
                q->unk_28 = 0x28;
                q->unk_2C = 0;
            }
            if (m->anim_flags & 2) {
                if (m->cur_seq != 0) {
                    moby_anim_blend_us(m, 0, 0, 6);
                }
                switch (m->behavior) {
                case 1: moby_set_state(m, 1, -1); break;
                case 2: moby_set_state(m, 2, -1); break;
                case 3: moby_set_state(m, 7, -1); break;
                default: moby_set_state(m, 1, 1); break;
                }
            }
        } else {
            holostar_boss_move_us(m, &v->target, a, 3);
        }
        break;
    }
    case 5:
        v->target = *(vu0_v4 *)&hero_us.pos;
        v->aim_yaw = fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y);
        if (v->mode == 3) {
            if (DEG_TO_RAD(90.0f) < fabs_asm(angle_between_us(fast_atan2_us(v->target.x - m->position.x, v->target.y - m->position.y), v->aim_yaw))) {
                if (m->cur_seq != 6) {
                    moby_anim_blend_us(m, 6, 0, 10);
                }
            } else if (m->cur_seq != 5) {
                moby_anim_blend_us(m, 5, 0, 10);
            }
        } else if (v->target_info.valid == 0 && m->state_time >= 0x3D) {
            moby_set_state(m, 3, -1);
        } else {
            v->mode = 2;
            if (m->cur_seq != 20) {
                moby_anim_blend_us(m, 20, 0, 10);
            }
        }
        holostar_boss_move_us(m, &v->target, v->aim_yaw, v->mode);
        if (dist2_xy(&m->position, &hero_us.pos) <= v->unk_32C * v->unk_32C) {
            moby_set_state(m, 7, -1);
        }
        break;
    case 6:
        if (v->mode != 3) {
            moby_set_state(m, 3, -1);
            break;
        }
        if (moby_state_entered(m) != 0) {
            f32 r, c;
            if (m->cur_seq != 6) {
                moby_anim_blend_us(m, 6, 0, 10);
            }
            v->target.x = fast_cos_us(angle_add_us(rand_range_signed_us(0.0f, DEG_TO_RAD(60.0f)), fast_atan2_us(m->position.x - hero_us.pos.x, m->position.y - hero_us.pos.y))) * v->unk_32C;
            v->target.y = fast_sin_us(angle_add_us(rand_range_signed_us(0.0f, DEG_TO_RAD(60.0f)), fast_atan2_us(m->position.x - hero_us.pos.x, m->position.y - hero_us.pos.y))) * v->unk_32C;
            v->target.z = 0.0f;
            vec_add_ab(&v->target, &v->target, &hero_us.pos);
            v->aim_yaw = fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y);
        }
        holostar_boss_move_us(m, &v->target, v->aim_yaw, 3);
        if (dist2_xy(&m->position, &v->target) <= v->walker.stop_distance * v->walker.stop_distance || m->state_time >= 0x12D) {
            moby_set_state(m, 7, -1);
        }
        break;
    case 7: {
        f32 d;
        if (v->shots_left == 0 && moby_state_entered(m) != 0) {
            if (v->mode == 3) {
                if (v->unk_334 != 0) {
                    if (m->cur_seq != 8) moby_anim_blend_us(m, 8, 0, 6);
                } else {
                    if (m->cur_seq != 4) moby_anim_blend_us(m, 4, 0, 6);
                }
            } else if (v->unk_334 != 0) {
                if (m->cur_seq != 15) moby_anim_blend_us(m, 15, 0, 6);
            } else {
                if (m->cur_seq != 0) moby_anim_blend_us(m, 0, 0, 6);
            }
        }
        holostar_boss_move_us(m, &m->position, fast_atan2_us(v->target_info.position.x - m->position.x, v->target_info.position.y - m->position.y), v->mode == 3 ? 3 : 0);
        d = dist2_xy(&m->position, &hero_us.pos);
        if (v->unk_30C == 3 && d < 196.0f) {
            v->shots_left = 0;
        }
        if (100.0f < d) {
            v->counter = 0;
        }
        if (v->unk_30C == 1 && v->counter >= 3) {
            v->shots_left = 0;
            v->unk_32C = 30.0f;
            moby_set_state(m, 6, -1);
            break;
        }
        if (v->shots_left <= 0) {
            if (D_L23_001DE314 < 0) {
                if (v->mode == 3) {
                    if (v->unk_30C == 0) {
                        v->shots_left = v->late_phase ? holostar_boss_shot_count_mode3_late_us : holostar_boss_shot_count_mode3_us;
                        v->unk_30C = 3;
                    } else {
                        moby_set_state(m, 4, -1);
                        v->unk_30C = 0;
                    }
                    break;
                } else if (d < 100.0f && v->unk_30C != 1) {
                    v->shots_left = v->late_phase ? rand_int_us(2, 4) : 2;
                    v->unk_30C = 1;
                } else if (196.0f <= d && v->unk_30C != 3) {
                    v->shots_left = v->late_phase ? holostar_boss_shot_count_late_us : holostar_boss_shot_count_us;
                    v->unk_30C = 3;
                } else if (v->beam_frames > 0) {
                    v->shots_left = 2;
                    v->unk_30C = 1;
                } else if (v->late_phase != 0) {
                    v->shots_left = 1;
                    v->unk_30C = 2;
                } else {
                    v->shots_left = 2;
                    v->unk_30C = 1;
            }
            } else {
                v->unk_30C = D_L23_001DE314;
            }
        }
        if (v->unk_30C == 3) {
            if (d < 196.0f) {
                v->unk_32C = 30.0f;
                if (v->unk_334 != 0) {
                    moby_set_state(m, 9, -1);
                } else {
                    moby_set_state(m, 6, -1);
                }
            } else if (2500.0f < d) {
                v->unk_32C = 30.0f;
                if (v->unk_334 != 0) {
                    moby_set_state(m, 9, -1);
                } else {
                    moby_set_state(m, 5, -1);
                }
            } else if (v->unk_334 == 0) {
                moby_set_state(m, 8, -1);
            } else {
                moby_set_state(m, 10, -1);
            }
        } else if (v->unk_30C == 2) {
            if (v->unk_334 != 0) {
                moby_set_state(m, 9, -1);
            } else if (d < 100.0f) {
                v->unk_32C = 16.0f;
                moby_set_state(m, 6, -1);
            } else if (324.0f < d) {
                v->unk_32C = 16.0f;
                moby_set_state(m, 5, -1);
            } else if (v->mode == 3) {
                moby_set_state(m, 4, -1);
            } else {
                moby_set_state(m, 12, -1);
            }
        } else if (v->unk_30C == 1) {
            if (v->unk_334 != 0) {
                moby_set_state(m, 9, -1);
            } else if (100.0f < d) {
                v->unk_32C = 9.0f;
                moby_set_state(m, 5, -1);
            } else if (v->mode == 3) {
                moby_set_state(m, 4, -1);
            } else {
                moby_set_state(m, 11, -1);
            }
        }
        break;
    }
    case 8:
        if (moby_state_entered(m) != 0) {
            if (v->mode == 3) {
                if (m->cur_seq != 7) moby_anim_blend_us(m, 7, 0, 6);
            } else {
                if (m->cur_seq != 14) moby_anim_blend_us(m, 14, 0, 6);
            }
        }
        if (m->prev_seq == m->cur_seq && (m->anim_flags & 2)) {
            if (v->mode == 3) {
                if (m->cur_seq != 8) moby_anim_blend_us(m, 8, 0, 6);
            } else {
                if (m->cur_seq != 15) moby_anim_blend_us(m, 15, 0, 6);
            }
            v->unk_334 = 1;
            moby_set_state(m, 7, -1);
        }
        holostar_boss_move_us(m, &m->position, fast_atan2_us(v->target_info.position.x - m->position.x, v->target_info.position.y - m->position.y), v->mode == 3 ? 3 : 0);
        break;
    case 9:
        if (moby_state_entered(m) != 0) {
            if (v->mode == 3) {
                if (m->cur_seq != 11) moby_anim_blend_us(m, 11, 0, 6);
            } else {
                if (m->cur_seq != 18) moby_anim_blend_us(m, 18, 0, 6);
            }
        }
        if (m->prev_seq == m->cur_seq && (m->anim_flags & 2)) {
            if (v->mode == 3) {
                if (m->cur_seq != 4) moby_anim_blend_us(m, 4, 0, 6);
            } else {
                if (m->cur_seq != 0) moby_anim_blend_us(m, 0, 0, 6);
            }
            v->unk_334 = 0;
            moby_set_state(m, 7, -1);
        }
        holostar_boss_move_us(m, &m->position, fast_atan2_us(v->target_info.position.x - m->position.x, v->target_info.position.y - m->position.y), v->mode == 3 ? 3 : 0);
        break;
    case 10:
        if (moby_state_entered(m) != 0) {
            if (v->mode == 3) {
                if (v->shots_left & 1) {
                    if (m->cur_seq != 10) moby_anim_blend_us(m, 10, 0, 6);
                } else {
                    if (m->cur_seq != 9) moby_anim_blend_us(m, 9, 0, 6);
                }
            } else if (v->shots_left & 1) {
                if (m->cur_seq != 17) moby_anim_blend_us(m, 17, 0, 6);
            } else {
                if (m->cur_seq != 16) moby_anim_blend_us(m, 16, 0, 6);
            }
            m->anim_speed = v->late_phase ? 2.0f : 1.5f;
        }
        {
            f32 f = moby_anim_frame_number(m);
            if (f < 47.0f || 52.0f < f) {
                holostar_boss_move_us(m, &m->position, fast_atan2_us(v->target_info.position.x - m->position.x, v->target_info.position.y - m->position.y), v->mode == 3 ? 3 : 0);
            } else {
                holostar_boss_move_us(m, &m->position, m->rotation.z, v->mode == 3 ? 3 : 0);
            }
        }
        if (anim_frame_reached_us(m, 47.0f) != 0) {
            moby_joint_matrix_us(m, (v->shots_left & 1) ^ 1, &w[2]);
            w[0] = w[5];
            if (v->mode == 3) {
                f32 l;
                vec_sub_ba(&w[1], &v->target_info.position, &w[0]);
                l = vec_length_xy_us(&w[1]);
                w[1].x = fast_cos_us(m->rotation.z) * l;
                w[1].y = fast_sin_us(m->rotation.z) * l;
                vec_set_length_us(&w[1], &w[1], holostar_boss_shot_speed_us);
            } else {
                w[1].x = fast_cos_us(m->rotation.z) * holostar_boss_shot_speed_us;
                w[1].y = fast_sin_us(m->rotation.z) * holostar_boss_shot_speed_us;
                w[1].z = 0.0f;
            }
            glow_l23_shot_spawn_us((s32)m, (vu0_q *)&w[0], (vu0_q *)&w[1], holostar_boss_shot_scale_us, holostar_boss_shot_hit_flags_us, holostar_boss_shot_damage_us);
            v->damage_taken = 0.0f;
        }
        if (anim_frame_reached_us(m, 64.0f) != 0) {
            v->shots_left = v->shots_left - 1;
            moby_set_state(m, 7, -1);
        }
        break;
    case 11: {
        f32 f;
        struct Hero *hero;
        if (moby_state_entered(m) != 0) {
            if (v->shots_left & 1) {
                if (m->cur_seq != 21) moby_anim_blend_us(m, 21, 0, 6);
            } else {
                if (m->cur_seq != 22) moby_anim_blend_us(m, 22, 0, 6);
            }
            m->anim_speed = v->late_phase ? 2.0f : 1.5f;
        }
        f = moby_anim_frame_number(m);
        if (23.0f <= f && f <= 26.0f) {
            if (v->shots_left & 1) {
                ball_damage_pushed_at_joint((u8 *)m, 4, holostar_boss_melee_radius_us, D_L23_001DE3B0_003AFB88, holostar_boss_melee_damage_us, 1.0f, 0, 1, 0);
            } else {
                ball_damage_pushed_at_joint((u8 *)m, 3, holostar_boss_melee_radius_us, D_L23_001DE3B0_003AFB88, holostar_boss_melee_damage_us, 1.0f, 0, 1, 0);
            }
        }
        hero = (struct Hero *)&hero_us;
        if ((struct Moby *)hero->attacker == m) {
            v->counter++;
            hero->attacker = 0;
            if (v->counter >= 3) {
                v->shots_left = 1;
            }
        }
        if (23.0f <= f && f <= 25.0f) {
            v->walker.velocity.x = fast_cos_us(m->rotation.z) * (holostar_boss_melee_lunge_speed_us * (f - 23.0f) * 0.5f);
            v->walker.velocity.y = fast_sin_us(m->rotation.z) * (holostar_boss_melee_lunge_speed_us * (f - 23.0f) * 0.5f);
            v->walker.velocity.z = 0.0f;
        }
        if (anim_frame_reached_us(m, 43.0f) != 0) {
            m->anim_speed = 1.0f;
            v->shots_left = v->shots_left - 1;
            moby_set_state(m, 7, -1);
            v->damage_taken = 0.0f;
        }
        if (v->late_phase != 0) {
            holostar_boss_move_us(m, &m->position, fast_atan2_us(v->target_info.position.x - m->position.x, v->target_info.position.y - m->position.y), 0);
        } else {
            holostar_boss_move_us(m, &m->position, m->rotation.z, 0);
        }
        break;
    }
    case 12: {
        s32 i, j;
        struct Hero *hero;
        if (moby_state_entered(m) != 0) {
            m->class_byte = 1;
            if (m->cur_seq != 23) moby_anim_blend_us(m, 23, 0, 6);
            D_001A73E8[0] = 0;
            v->unk_348 = 0;
        }
        if (m->prev_seq == m->cur_seq && (m->anim_flags & 2) && m->class_byte == 1) {
            v->beam_frames = holostar_boss_beam_frames_us;
            m->class_byte = 2;
            if (m->cur_seq != 24) moby_anim_blend_us(m, 24, 0, 0);
        }
        if (m->class_byte == 2) {
            moby_joint_matrix_us(m, 2, &w[0]);
            hero = (struct Hero *)&hero_us;
            for (i = 0; i < 4; i++) {
                f32 t = (f32)(holostar_boss_beam_frames_us - v->beam_frames) / 60.0f;
                f32 r = (f32)((frame_counter_holostar + i * 4) % 16);
                f32 s, g;
                s = (1.0f < t ? r : t * r) / 15.0f;
                vec_scale_us(&w[4], &w[0], holostar_boss_beam_length_us - holostar_boss_beam_end_radius_us);
                w[4].z = 0.0f;
                vec_add_ab(&w[4], &w[4], &w[3]);
                w[5] = w[3];
                math_lerp_vec4_us(&w[4], &w[5], &w[4], s);
                g = lerp_us(1.0f, holostar_boss_beam_end_radius_us, s);
                if (v->unk_348 == 0 &&
                    ball_damage_pushed((u8 *)m, (u8 *)&w[4], holostar_boss_beam_hit_flags_us, 5, 1, 0, g, holostar_boss_beam_damage_us, 0.0f) != 0 &&
                    (struct Moby *)hero->attacker == m) {
                    v->unk_348 = 1;
                    v->beam_frames -= 60;
                }
            }
            for (j = 0; j < holostar_boss_beam_particle_count_us; j++) {
                f32 t, a;
                w[4] = w[3];
                a = rand_range_us(0.0f, 1.0f < ((f32)(holostar_boss_beam_frames_us - v->beam_frames) / 20.0f) ? 1.0f : ((f32)(holostar_boss_beam_frames_us - v->beam_frames) / 20.0f));
                rand_direction_us(&w[5], 0.0f, holostar_boss_beam_particle_spread_us);
                w[5].x += w[0].x;
                w[5].y += w[0].y;
                vec_set_length_us(&w[5], &w[5], holostar_boss_beam_particle_speed_us);
                particle_spawn_phased_spin_holostar(&w[4], &w[5], (a * 0.5f + 0.5f) * 4.0f, (s32)(a * 50.0f), rand_int_us(20, 30), rand_int_us(20, 30));
            }
            if (v->beam_frames <= 0) {
                m->class_byte = 3;
                if (m->cur_seq != 25) moby_anim_blend_us(m, 25, 0, 6);
            }
        }
        if (m->prev_seq == m->cur_seq && (m->anim_flags & 2) && m->class_byte == 3) {
            if (m->cur_seq != 0) moby_anim_blend_us(m, 0, 0, 6);
            v->shots_left = v->shots_left - 1;
            v->beam_frames = holostar_boss_beam_cooldown_us;
            moby_set_state(m, 7, -1);
            v->damage_taken = 0.0f;
        }
        holostar_boss_move_us(m, &m->position, m->rotation.z, 0);
        break;
    }
    case 13: {
        f32 f, c;
        if (moby_state_entered(m) != 0) {
            if (v->mode == 3) {
                if (m->cur_seq != 12) moby_anim_blend_us(m, 12, 0, 4);
            } else {
                if (m->cur_seq != 19) moby_anim_blend_us(m, 19, 0, 4);
                m->anim_speed = 2.0f;
            }
            v->damage_taken += v->last_health - v->damage.health;
            v->last_health = v->damage.health;
            v->unk_30C = -1;
            v->shots_left = 0;
            if (m->prev_state == 12) {
                v->beam_frames = holostar_boss_beam_cooldown_us;
            }
        }
        c = v->unk_380 < holostar_boss_knockback_step_us ? v->unk_380 : holostar_boss_knockback_step_us;
        v->unk_380 -= c;
        w[0].x = fast_cos_us(v->angle) * c;
        w[0].y = fast_sin_us(v->angle) * c;
        w[0].z = 0.0f;
        walker_move_by(m, &w[0]);
        w[1].x = fast_cos_us(v->angle) * holostar_boss_radius_us;
        w[1].y = fast_sin_us(v->angle) * holostar_boss_radius_us;
        w[1].z = 0.0f;
        vec_add_ba(&w[1], &w[1], &m->position);
        w[1].z += holostar_boss_radius_us;
        ball_damage_pushed((u8 *)m, (u8 *)&w[1], D_L23_001DE3B0_003AFB88, 0, 1, 0, holostar_boss_radius_us, 100.0f, 1.0f);
        v->unk_33C = frame_counter_holostar + 2;
        if ((m->cur_seq == 19 && anim_frame_reached_us(m, 18.0f) != 0) || (m->anim_flags & 2)) {
            m->anim_speed = 1.0f;
            switch (m->behavior) {
            case 1: moby_set_state(m, 1, -1); break;
            case 2: moby_set_state(m, 2, -1); break;
            case 3:
                if (v->mode == 3) {
                    moby_set_state(m, 7, -1);
                } else if (v->damage_taken >= holostar_boss_retreat_damage_us) {
                    v->unk_32C = 30.0f;
                    moby_set_state(m, 6, -1);
                } else {
                    moby_set_state(m, m->prev_state, -1);
                }
                break;
            }
        }
        holostar_boss_move_us(m, &m->position, m->rotation.z, v->mode == 3 ? 3 : 0);
        break;
    }
    case 14:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 27) moby_anim_blend_us(m, 27, 0, 10);
        } else if (anim_frame_reached_us(m, 84.0f) != 0) {
            m->anim_speed = 0.0f;
            hidden_marker_6431_update((u8 *)m);
        }
        break;
    }
    holostar_boss_tick(m);
}
/* localdecomp:end func_L23_003AFB88 */
