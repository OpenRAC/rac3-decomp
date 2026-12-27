#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "names/variants/levels/shared/render/soldier_bot_draw_thruster_glows.h"
#include "pvars/shared_render.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_render_records.h"
#include "structs/sound.h"
#include "structs/render_types.h"
#include "pvars/soldier_bot.h"

extern u8 camera_position[];
extern void timer_tick_short(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void draw_callback2_add(void *, struct Moby *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(struct Moby *);
extern void joint_layer_target_scale_by_flag(void *a, void *b, s32 c, s32 d, f32 e);

/* localdecomp:start func_L05_0035B308 */
extern void moby_point_position(s32, s32, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern void fx_billboard_draw(void *, s32, f32, f32);
__asm__(".extern D_L05_001DD6F0, 8");
extern u8 soldier_bot_thruster_glow_offsets[8];
__asm__(".extern D_L05_001DD710, 8");
extern s32 soldier_bot_thruster_glow_colors[2];
__asm__(".extern D_L05_001DD6E0, 8");
extern f32 soldier_bot_thruster_glow_scales[2];
__asm__(".extern D_L05_001DD6D8, 8");
extern f32 soldier_bot_thruster_glow_camera_pulls[2];

/* Draw callback for the two glows at the offsets from the torso's point 2, the ones the thruster
   particles come from. */
void soldier_bot_draw_thruster_glows(struct Moby *moby)
{
    struct SoldierBotVars *pvars;
    s32 i;
    vu0_v4 position;
    u8 joint_matrix[0x40];
    vu0_v4 offset;

    pvars = moby->pvar;
    for (i = 0; i < 2; i++) {
        moby_point_position(*(s32 *)&pvars->torso, 2, &position);
        moby_joint_matrix((void *)*(s32 *)&pvars->torso, 2, joint_matrix);
        vec4_transform(&offset, soldier_bot_thruster_glow_offsets + i * 0x10, joint_matrix);
        vec_add_ab(&position, &position, &offset);
        fx_billboard_draw(&position, soldier_bot_thruster_glow_colors[i], soldier_bot_thruster_glow_scales[i], soldier_bot_thruster_glow_camera_pulls[i]);
    }
}
/* localdecomp:end func_L05_0035B308 */

/* localdecomp:start func_L05_0035B3F0 */
extern u8 *coll_hit_moby[];
extern u8 *cuboids;
extern u8 *map_path_table[];
extern u8 triple_beam_aim_offset_from[8];
__asm__(".extern D_L05_001D66B0, 16");
extern f32 sharpshooter_melee_top_speed;
__asm__(".extern D_L05_001DD720, 4");
extern f32 sharpshooter_melee_acceleration;
__asm__(".extern D_L05_001DD724, 4");
extern f32 triple_beam_aim_ramp_frames;
__asm__(".extern D_L05_001DD728, 4");
extern f32 triple_beam_aim_delay_frames;
__asm__(".extern D_L05_001DD72C, 4");
extern f32 triple_beam_anim_speed;
__asm__(".extern D_L05_001DD730, 4");
extern f32 triple_beam_aim_jitter;
__asm__(".extern D_L05_001DD734, 4");
extern f32 triple_beam_aim_drop;
__asm__(".extern D_L05_001DD738, 4");
extern f32 sharpshooter_melee_push;
__asm__(".extern D_L05_001DD73C, 4");
extern s32 sharpshooter_melee_turn_end_frame;
__asm__(".extern D_L05_001DD744, 4");
extern s32 sharpshooter_melee_step_end_frame;
__asm__(".extern D_L05_001DD748, 4");
extern f32 sharpshooter_muzzle_offset;
__asm__(".extern D_L05_001DD7A0, 4");
extern s32 sharpshooter_update_common(struct Moby *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern void triple_beam_pick_far_cuboid(void *);
extern s32 enemy_knockback_update(void *, void *);
extern void sharpshooter_remove(struct Moby *);
extern void death_list_add(void *, s32, s32);
extern void moby_remove(struct Moby *);
extern s32 rand_int(s32, s32);
extern s32 moby_state_entered(void *);
extern f32 moby_anim_frame_number(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern void walker_turn_towards(void *, f32);
extern void approach_eased(void *, void *, f32, f32, f32, f32);
extern void walker_move_by(void *, void *);
extern void walker_set_params_0035B3F0(void *, f32, f32, f32, f32);
extern s32 walker_follow_path(void *, void *);
extern void walker_set_path(void *, void *, s32, s32);
extern void find_open_move_point(void *, f32);
extern void triple_beam_accept_clear_goal(void *);
extern void walker_step_facing_point(void *, void *);
extern s32 probe_ledge_ahead(void *);
extern s32 triple_beam_target_visible(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void walker_step_in_place_yaw(void *, f32);
extern s32 anim_frame_reached(void *, f32);
extern void sharpshooter_fire(void *, void *, void *, f32);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern s32 rand_below(s32);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern u8 *spawn_lobbed_projectile(void *, void *, void *, f32);
extern void ball_damage_pushed_at_joint(void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 vec_length_xy(void *);
extern void sharpshooter_frame_end(struct Moby *);
extern void timer_tick(void *);
extern s32 timer_tick_0035B3F0(void *);
extern s32 timer_tick_short_0035B3F0(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_v4 point;
} SoldierBotDrawThrusterGlowsData;


/* Per-frame update of the Sharpshooter: reacts to alerts and hits, then runs its states (patrol
   a path, move to a cuboid or the target, leap a gap, fire, lob a projectile) and finishes the
   frame. */
void sharpshooter_update(struct Moby *moby) {
    struct SharpshooterVars2 *pvars = moby->pvar;
    vu0_v4 previous_position;
    vu0_v4 point;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 joint_matrix[4];
    f32 fr;
    s32 result;
    s32 i;
    u8 *e;
    u8 *position;

    if (sharpshooter_update_common(moby) != 0) {
        return;
    }
    position = &moby->position;
    previous_position = *(vu0_v4 *)position;
    /* Sub-state: alert posture, run alongside the state below. */
    switch (moby->behavior) {
    case 0:
        if (pvars->target_info.valid == 1) {
            if (moby->cur_seq != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
            moby_set_state(moby, 6, 2);
            if (pvars->unk_3C0 != -1) {
                triple_beam_pick_far_cuboid(moby);
                moby_set_state(moby, 0xC, -1);
            }
        } else if (pvars->alerted != 0) {
            if (timer_tick_short_0035B3F0(&pvars->unk_2D4[2]) != 0) {
                moby_set_state(moby, 4, 1);
            }
        }
        break;
    case 1:
        if (pvars->target_info.valid == 1) {
            moby_set_state(moby, 8, 2);
        } else if (pvars->give_up_timer == 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2:
        if (pvars->target_info.valid != 1) {
            moby_set_state(moby, 4, 1);
        }
        break;
    case 3:
        result = enemy_knockback_update(moby, &pvars->unk_A8[184]);
        if (result & 1) {
            sharpshooter_remove(moby);
            death_list_add(moby, 0, 0);
            moby_remove(moby);
            return;
        }
        if (result & 2) {
            if (pvars->target_info.valid == 1) {
                moby_set_state(moby, 8, 2);
                if (vec_distance_xy(&moby->position, ((u8 *)pvars->target_info.target) + 0x10) < 2.0f) {
                    if (moby->cur_seq != 9) {
                        moby_anim_blend(moby, 9, 5, 2);
                    }
                    moby_set_state(moby, 0xB, -1);
                }
            } else {
                moby_set_state(moby, 4, 1);
                pvars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }

    /* Main state. */
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 8);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            pvars->alerted = 0;
            if (pvars->give_up_timer < 250) {
                pvars->give_up_timer = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            pvars->position_z = moby->position.z;
        }
        if (moby->prev_seq == 2) {
            f32 fr = moby_anim_frame_number(moby);
            if (7.0f < fr && fr < 19.0f) {
                vec_set_length(&b, moby->matrix, 0.125f);
                vec_add_ba(&point, &moby->position, &b);
                walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x,
                                                   pvars->target_info.position.y - moby->position.y));
            }
            if (7.0f < fr && fr < 13.0f) {
                if (pvars->target < pvars->position_z &&
                    1.0f < fabs_asm(pvars->target - pvars->position_z)) {
                    approach_eased(&point.z, &pvars->vel, pvars->target + 3.0f + 1.0f, 0.05f, 0.23809525f, 0.5f);
                } else {
                    approach_eased(&point.z, &pvars->vel, pvars->target + 3.0f, 0.05f, 0.23809525f, 0.5f);
                }
            }
            if (fr == 13.0f) {
                pvars->vel = 0;
            }
            if (13.0f < fr && fr < 19.0f) {
                if (pvars->target < pvars->position_z &&
                    1.0f < fabs_asm(pvars->target - pvars->position_z)) {
                    approach_eased(&point.z, &pvars->vel, pvars->target, 0.071428575f, 0.25f, 0.6f);
                } else {
                    approach_eased(&point.z, &pvars->vel, pvars->target, 0.05f, 0.25f, 0.5f);
                }
            }
            if (7.0f < fr && fr < 19.0f) {
                vec_sub_ab(&a, &point, &moby->position);
                walker_move_by(moby, &a);
            }
            if (moby->anim_flags & 2) {
                if (moby->cur_seq != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
                moby_set_state(moby, 6, 2);
            }
        }
        break;
    case 2:
        walker_set_params_0035B3F0(moby, 0.0042000003f, 0.060000002f, 0.010053097f, 0.25132743f);
        if (walker_follow_path(moby, map_path_table[pvars->map_path_index]) != 0) {
            moby_set_state(moby, 3, -1);
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 0x11);
            }
        }
        break;
    case 3:
        if (moby->anim_flags & 2) {
            u8 *path = map_path_table[pvars->map_path_index];
            fr = vec_distance_xy(&moby->position, path + 0x10);
            if (vec_distance_xy(&moby->position, path + *(s32 *)path * 16) < fr) {
                walker_set_path(moby, map_path_table[pvars->map_path_index], 0, *(s32 *)path - 1);
            } else {
                walker_set_path(moby, map_path_table[pvars->map_path_index], *(s32 *)path - 1, 0);
            }
            moby_set_state(moby, 2, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 0x11);
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            walker_set_params_0035B3F0(moby, 0.0096f, 0.15f, 0.010053097f, 0.25132743f);
            pvars->point3 = ((SharpshooterPointListsPts *)((SharpshooterPointLists *)pvars)->pts[0])->point;
            for (i = 0; i < pvars->unk_380; i++) {
                fr = vec_distance_xy(&moby->position, ((SharpshooterPointLists *)pvars)->pts[i] + 0x10);
                if (fr < vec_distance_xy(&moby->position, &pvars->point3)) {
                    pvars->point3 = ((SharpshooterPointListsPts *)((SharpshooterPointLists *)pvars)->pts[i])->point;
                }
            }
            pvars->point5 = pvars->point2 = pvars->point4 = pvars->point3;
            find_open_move_point(moby, 4.0f);
        }
        triple_beam_accept_clear_goal(moby);
        point = pvars->point3;
        if (1.0f < vec_distance_xy(&pvars->point5, &point)) {
            pvars->point5 = pvars->point2 = pvars->point3;
            find_open_move_point(moby, 4.0f);
            pvars->counter = 0;
        }
        pvars->point4 = pvars->point3;
        if (pvars->counter >= 5 || vec_distance_xy(&moby->position, &pvars->point2) <= pvars->stop_distance) {
            pvars->point5 = pvars->point2 = pvars->point3;
            find_open_move_point(moby, 4.0f);
            pvars->counter = 0;
        }
        walker_step_facing_point(moby, &pvars->point2);
        if (vec_distance_xy(&moby->position, &pvars->point3) <= pvars->stop_distance) {
            if (pvars->unk_3D2 != 0) {
                pvars->unk_384 = 1;
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 8);
                }
                moby_set_state(moby, 7, -1);
            } else {
                pvars->unk_384 = 1;
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 9, -1);
            }
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_384 = 0;
            walker_set_params_0035B3F0(moby, 0.0096f, 0.15f, 0.010053097f, 0.25132743f);
            pvars->point5 = pvars->point2 = pvars->point4 = pvars->target_info.position;
            find_open_move_point(moby, 15.0f);
        }
        triple_beam_accept_clear_goal(moby);
        point = pvars->target_info.position;
        if (1.0f < vec_distance_xy(&pvars->point5, &point)) {
            pvars->point5 = pvars->point2 = pvars->target_info.position;
            find_open_move_point(moby, 15.0f);
            pvars->counter = 0;
        }
        pvars->point4 = pvars->target_info.position;
        if (pvars->counter >= 3) {
            result = probe_ledge_ahead(moby);
            if (result == 1) {
                moby_set_state(moby, 0xE, -1);
                if (moby->cur_seq != 2) {
                    moby_anim_blend(moby, 2, 0, 4);
                }
            } else if (result != 2) {
                pvars->point5 = pvars->point2 = pvars->target_info.position;
                find_open_move_point(moby, 15.0f);
                pvars->counter = 0;
            }
        }
        walker_step_facing_point(moby, &pvars->point2);
        if (vec_distance_xy(&moby->position, ((u8 *)pvars->target_info.target) + 0x10) < 8.0f && triple_beam_target_visible(moby) != 0 &&
            pvars->unk_3D0 == 0) {
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
            moby_set_state(moby, 7, -1);
            a = moby->position;
            b = pvars->target_info.position;
            a.z += pvars->step_up;
            if (coll_line(&a, &b, 0, moby, 0) != 0 && coll_hit_moby[0] != pvars->target_info.target &&
                pvars->unk_3D2 == 0) {
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 9, -1);
            }
        }
        if (vec_distance_xy(&moby->position, ((u8 *)pvars->target_info.target) + 0x10) < 2.0f) {
            if (moby->cur_seq != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
            moby_set_state(moby, 0xB, -1);
        }
        break;
    case 12:
        e = cuboids + ((SharpshooterPointLists *)pvars)->ids[pvars->id_index] * 0x80;
        if (moby_state_entered(moby) != 0) {
            pvars->unk_384 = 0;
            walker_set_params_0035B3F0(moby, 0.0096f, 0.15f, 0.010053097f, 0.25132743f);
            pvars->point4 = ((SoldierBotDrawThrusterGlowsData *)e)->point;
            pvars->point2 = ((SoldierBotDrawThrusterGlowsData *)e)->point;
            pvars->point5 = ((SoldierBotDrawThrusterGlowsData *)e)->point;
            find_open_move_point(moby, 15.0f);
        }
        triple_beam_accept_clear_goal(moby);
        point = pvars->target_info.position;
        if (1.0f < vec_distance_xy(&pvars->point5, &point)) {
            pvars->point2 = ((SoldierBotDrawThrusterGlowsData *)e)->point;
            pvars->point5 = ((SoldierBotDrawThrusterGlowsData *)e)->point;
            find_open_move_point(moby, 15.0f);
            pvars->counter = 0;
        }
        pvars->point4 = ((SoldierBotDrawThrusterGlowsData *)e)->point;
        if (pvars->counter >= 3) {
            result = probe_ledge_ahead(moby);
            if (result == 1) {
                moby_set_state(moby, 0xE, -1);
                if (moby->cur_seq != 2) {
                    moby_anim_blend(moby, 2, 0, 4);
                }
            } else if (result != 2) {
                pvars->point2 = ((SoldierBotDrawThrusterGlowsData *)e)->point;
                pvars->point5 = ((SoldierBotDrawThrusterGlowsData *)e)->point;
                find_open_move_point(moby, 15.0f);
                pvars->counter = 0;
            }
        }
        walker_step_facing_point(moby, &pvars->point2);
        if (vec_distance_xy(&moby->position, e + 0x30) < 0.5f) {
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
            moby_set_state(moby, 7, -1);
            a = moby->position;
            b = pvars->target_info.position;
            a.z += pvars->step_up;
            if (coll_line(&a, &b, 0, moby, 0) != 0 && coll_hit_moby[0] != pvars->target_info.target &&
                pvars->unk_3D2 == 0) {
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 9, -1);
            }
        }
        if (vec_distance_xy(&moby->position, ((u8 *)pvars->target_info.target) + 0x10) < 2.0f) {
            if (moby->cur_seq != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
            moby_set_state(moby, 0xB, -1);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            f32 n;
            f32 w;
            vec_random_direction_length(&pvars->unk_320[16], -triple_beam_aim_jitter, triple_beam_aim_jitter);
            n = (triple_beam_aim_ramp_frames + triple_beam_aim_delay_frames) * 5.0f + 2.0f;
            w = triple_beam_anim_speed;
            pvars->vertical = -triple_beam_aim_drop;
            pvars->duration = n / 6.0f;
            moby->anim_speed = w;
        }
        walker_step_in_place_yaw(moby, fast_atan2(((struct SharpshooterRecord *)pvars->target_info.target)->unk_10 - moby->position.x,
                                           ((struct SharpshooterRecord *)pvars->target_info.target)->unk_14 - moby->position.y));
        if (vec_distance_xy(&moby->position, ((u8 *)pvars->target_info.target) + 0x10) < 3.0f) {
            if (moby->cur_seq != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
            moby_set_state(moby, 0xB, -1);
        }
        if (pvars->unk_3DC == pvars->target_info.target) {
            f32 q = (triple_beam_aim_delay_frames * 5.0f + 2.0f) / 6.0f;
            if (q < (f32)pvars->duration) {
                pvars->duration = q;
            }
        }
        if (timer_tick_0035B3F0(&pvars->duration) != 0) {
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 3);
            }
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        if (anim_frame_reached(moby, 2.5f) != 0) {
            f32 k;
            moby_joint_matrix(moby, 0, joint_matrix);
            vec4_transform(&point, &sharpshooter_muzzle_offset, joint_matrix);
            vec_add_ba(&point, &joint_matrix[3], &point);
            vec_sub_ba(&a, &pvars->target_info.position, &point);
            sharpshooter_fire(moby, &point, &a, (f32)pvars->damage_record.damage);
            k = rand_range(8.0f, 10.0f);
            particle_spawn_sparkle(&point, 0x19, k * 0.3f, k, 0xAF40DF20, 0, 10, triple_beam_aim_offset_from, 0.0f, 0);
            particle_spawn_sparkle(&point, 0x19, k * 0.04f, k * 0.4f, 0x20FFFFFF, 1, -10, triple_beam_aim_offset_from, 0.0f, 0);
        }
        if (moby->anim_flags & 2) {
            moby_point_position((s32)moby, 6, &point);
            if (coll_line(&point, &pvars->target_info.position, 0, moby, 0) != 0 && coll_hit_moby[0] != pvars->target_info.target &&
                pvars->unk_3D2 == 0) {
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 9, -1);
            } else if (vec_distance_xy(&moby->position, ((u8 *)pvars->target_info.target) + 0x10) < 13.0f && triple_beam_target_visible(moby) != 0) {
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 8);
                }
                moby_set_state(moby, 7, -1);
                a = moby->position;
                b = pvars->target_info.position;
                a.z += pvars->step_up;
                if (coll_line(&a, &b, 0, moby, 0) != 0 && coll_hit_moby[0] != pvars->target_info.target &&
                    pvars->unk_340 != 0) {
                    if (moby->cur_seq != 4) {
                        moby_anim_blend(moby, 4, 0, 8);
                    }
                    moby_set_state(moby, 5, -1);
                }
            } else if (pvars->unk_3C0 == -1) {
                if (moby->cur_seq != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
                moby_set_state(moby, 6, -1);
            }
            if (pvars->unk_3C0 != -1) {
                if (vec_distance_xy(&moby->position, &pvars->target_info.position) < 13.0f) {
                    triple_beam_pick_far_cuboid(moby);
                    if (moby->cur_seq != 4) {
                        moby_anim_blend(moby, 4, 0, 8);
                    }
                    moby_set_state(moby, 0xC, -1);
                } else {
                    moby_set_state(moby, 7, -1);
                    if (moby->cur_seq != 5) {
                        moby_anim_blend(moby, 5, 0, 8);
                    }
                }
            }
            if (rand_below(3) != 0 || pvars->unk_3D2 != 0) {
                if (moby->cur_seq != 7) {
                    moby_anim_blend(moby, 7, 0, 5);
                }
                pvars->give_up_timer = rand_below(200) + 200;
                moby_set_state(moby, 0xA, -1);
            }
            if (vec_distance_xy(&moby->position, ((u8 *)pvars->target_info.target) + 0x10) < 2.0f) {
                if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 0, 8);
                }
                moby_set_state(moby, 0xB, -1);
            }
        }
        break;
    case 11: {
        f32 fr;
        if (moby_state_entered(moby) != 0) {
            walker_set_params_0035B3F0(moby, sharpshooter_melee_acceleration * 0.00040000002f, sharpshooter_melee_top_speed * 0.020000001f, 0.010053097f,
                              0.25132743f);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 6, -1);
            if (moby->cur_seq != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
        }
        fr = moby_anim_frame_number(moby);
        if (fr < (f32)sharpshooter_melee_turn_end_frame) {
            walker_step_in_place_yaw(moby, fast_atan2(pvars->target_info.position.x - moby->position.x,
                                               pvars->target_info.position.y - moby->position.y));
        } else if (fr < (f32)sharpshooter_melee_step_end_frame) {
            point = moby->matrix[0];
            vec_add_ba(&point, &point, &moby->position);
            walker_step_facing_point(moby, &point);
        }
        if (16.0f < fr && fr < 22.0f) {
            ball_damage_pushed_at_joint(moby, 7, pvars->damage_record.infected ? 0x10001 : 1, 0, 1, 0, 0.6f, (f32)pvars->damage_record.damage2, sharpshooter_melee_push);
        }
        break;
    }
    case 9:
        walker_step_in_place_yaw(moby, fast_atan2(((struct SharpshooterRecord *)pvars->target_info.target)->unk_10 - moby->position.x,
                                           ((struct SharpshooterRecord *)pvars->target_info.target)->unk_14 - moby->position.y));
        if (anim_frame_reached(moby, 16.0f) != 0) {
            struct Moby *q;
            moby_point_position((s32)moby, 5, &point);
            vec_set_length(&a, moby->matrix, vec_distance_xy(&moby->position, ((u8 *)pvars->target_info.target) + 0x10) / 1.3f * 0.020000001f);
            a.z = ballistic_launch_vz(&point, &pvars->target_info.position, 0,
                                    vec_distance_xy(&moby->position, ((u8 *)pvars->target_info.target) + 0x10) * 0.020000001f, -0.0044f);
            q = spawn_lobbed_projectile(&point, &a, moby, (f32)pvars->damage_record.damage3);
            q->scale = q->scale * 1.5f;
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 7, -1);
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
        }
        break;
    case 10:
        if (moby->prev_seq == 0 || anim_frame_reached(moby, 35.0f) != 0) {
            if (pvars->unk_3D2 == 0 || pvars->give_up_timer < moby->state_time) {
                moby_point_position((s32)moby, 6, &point);
                if (coll_line(&point, &pvars->target_info.position, 0, moby, 0) != 0 && coll_hit_moby[0] != pvars->target_info.target) {
                    if (vec_distance_xy(&moby->position, &pvars->target_info.position) < 13.0f && pvars->unk_3D2 != 0) {
                        if (moby->cur_seq != 8) {
                            moby_anim_blend(moby, 8, 0, 5);
                        }
                        moby_set_state(moby, 9, -1);
                    } else if (pvars->unk_3C0 != -1) {
                        triple_beam_pick_far_cuboid(moby);
                        if (moby->cur_seq != 4) {
                            moby_anim_blend(moby, 4, 0, 8);
                        }
                        moby_set_state(moby, 0xC, -1);
                    }
                } else if ((pvars->unk_3D2 != 0 ||
                            vec_distance_xy(&moby->position, ((u8 *)pvars->target_info.target) + 0x10) < 8.0f) &&
                           triple_beam_target_visible(moby) != 0 && pvars->unk_3D0 == 0) {
                    if (moby->cur_seq != 5) {
                        moby_anim_blend(moby, 5, 0, 8);
                    }
                    moby_set_state(moby, 7, -1);
                    a = moby->position;
                    b = pvars->target_info.position;
                    a.z += pvars->step_up;
                    if (coll_line(&a, &b, 0, moby, 0) != 0 && coll_hit_moby[0] != pvars->target_info.target &&
                        pvars->unk_340 != 0) {
                        if (moby->cur_seq != 4) {
                            moby_anim_blend(moby, 4, 0, 8);
                        }
                        moby_set_state(moby, 5, -1);
                    }
                } else if (pvars->unk_3C0 == -1) {
                    if (moby->cur_seq != 4) {
                        moby_anim_blend(moby, 4, 0, 8);
                    }
                    moby_set_state(moby, 6, -1);
                }
            }
            if (moby->state == 10 && moby->prev_seq == 7 && moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        break;
    }

    vec_sub_ba(&point, &moby->position, &previous_position);
    if (vec_length_xy(&point) < 0.060000002f && (u8)(moby->state - 5) < 2) {
        (pvars->counter)++;
    } else {
        timer_tick(&pvars->counter);
    }
    sharpshooter_frame_end(moby);
}
/* localdecomp:end func_L05_0035B3F0 */

/* localdecomp:start func_L05_0035CE98 */
extern s32 sharpshooter_init(struct Moby *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void tyhrranoid_saucer_alert_group(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* Common part of the Sharpshooter update: first-frame setup, removal on death, hit reaction,
   infection, team listing and target search. Returns 1 when the caller should stop. */
s32 sharpshooter_update_common(struct Moby *moby) {
    struct SharpshooterVars *pvars = moby->pvar;
    if (moby->state == 0) {
        if (sharpshooter_init(moby) != 0) return 1;
    }
    if (pvars->damage.swallowed != 0) {
        sharpshooter_remove(moby);
        moby_remove(moby);
        return 1;
    }
    if (pvars->damage.life_state == 2) {
        sharpshooter_remove(moby);
        return 1;
    }
    if (enemy_take_hit(moby, pvars->unk_160, 0, 0, 0) != 0) tyhrranoid_saucer_alert_group(moby);
    enemy_infection_update(moby, &pvars->damage, 0);
    if (pvars->damage.infected != 0) {
        enemy_roster_add(moby, 5);
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, pvars->position_2C4, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, pvars->position_2CC, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        enemy_roster_add(moby, 3);
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, pvars->position_2C4, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, pvars->position_2CC, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L05_0035CE98 */

/* localdecomp:start func_L05_0035D078 */
extern float sharpshooter_scale_factor;
__asm__(".extern D_L05_001DD7B0, 4");
extern void walker_set_params(void *, f32, f32, f32, f32);
/* First-frame setup of the Sharpshooter: fills its pvars, scales the moby and picks state 1, or
   state 2 when a path is set (pvars +0x3A0). Always returns 0. */
s32 sharpshooter_init(struct Moby *moby) {
 float half_time=0.5f;
 float long_time=0.4000000059604645f;
 float short_time=0.20000000298023224f;
 struct SharpshooterVars *pvars=moby->pvar;
 pvars->state=13;
 pvars->light_hit_sequence=10;
 pvars->heavy_hit_sequence=11;
 pvars->behavior=3;
 pvars->death_sequence=12;
 pvars->hit_speed=0.32000002f;
 pvars->hit_up_speed=0.120000005f;
 pvars->hit_acceleration=0.0088f;
 pvars->half_time_190=half_time;
 pvars->hit_fall_acceleration=0.014800001f;
 pvars->long_time_19C=long_time;
 pvars->damping=0.016f;
 pvars->unk_1CC=6;
 pvars->unk_1CD=12;
 pvars->half_time_194=half_time;
 pvars->unk_1CE=6;
 pvars->death_stop_frame=8;
 pvars->death_end_frame=15;
 pvars->unk_1CF=12;
 pvars->death_key=2;
 pvars->no_flinch=0;
 pvars->finish_frame=17;
 pvars->flags=0;
 pvars->light_hit_key=3;
 pvars->long_time_1BC=long_time;
 pvars->checks_ground=1;
 pvars->walker.radius=0.699999988079071f;
 pvars->short_time_1B8=short_time;
 pvars->heavy_hit_key=3;
 pvars->walker.clearance=short_time;
 pvars->walker.step_up=0.75f;

 pvars->walker.step_down=1.0f;
 pvars->walker.max_slope=1.483529806137085f;
 pvars->walker.turn_limit=0.3490658402442932f;
 pvars->walker.gravity=0.00392f;
 walker_set_params(moby,0.0096f,0.15f,0.010053097f,0.25132743f);
 pvars->damage.look_distance=20; pvars->damage.look_height=14;
 pvars->position=moby->position;
 if(pvars->damage.max_health==0) { pvars->damage.max_health=8; pvars->damage.health=8.0f; }
 pvars->damage.hit_sound=1; pvars->damage.life_state=1; pvars->damage.suckable=0; pvars->damage.aim_height=1.0f;
 moby->scale*=sharpshooter_scale_factor;
 moby_set_state(moby,1,0);
 if(moby->cur_seq) moby_anim_blend(moby,0,0,0);
 if(pvars->unk_3A0!=-1) {
  moby_set_state(moby,2,-1);
  if(moby->cur_seq!=3) moby_anim_blend(moby,3,0,0);
 }
 return 0;
}
/* localdecomp:end func_L05_0035D078 */

/* localdecomp:start func_L05_0035D300 */
extern u8 sound_slots_base[];
extern void sound_stop(s32);
extern void moby_killed(struct Moby *, s32, s32);

/* Removes the Sharpshooter: stops its looping sound if the slot is still its own, counts the
   kill and frees the moby. */
void sharpshooter_remove(struct Moby *moby)
{
    struct SharpshooterVars *pvars;
    s32 sound_slot;
    struct SoundSlot *slot;

    pvars = moby->pvar;
    sound_slot = pvars->sound_slot;
    if (sound_slot != -1) {
        slot = sound_slots_base + (sound_slot << 7);
        if (slot->owner == moby && slot->state != 0) {
            sound_stop(sound_slot);
        }
    }
    pvars->sound_slot = -1;
    moby_killed(moby, 0, 3);
    moby_remove(moby);
}
/* localdecomp:end func_L05_0035D300 */

/* localdecomp:start func_L05_0035D388 */
extern void triple_beam_glows_draw(s32);
extern void triple_beam_update(u8 *);

/* End of the Sharpshooter's frame: ticks timers, aims the joint layer, probes the ground when
   near, restarts its looping sound if the slot was lost and queues its glow and beam draws. */
void sharpshooter_frame_end(struct Moby *moby)
{
    struct SharpshooterVars *pvars = moby->pvar;
    s32 sound_slot;
    struct SoundSlot *slot;

    timer_tick(&pvars->timer_2D0);
    timer_tick_short(pvars->unk_2D4);
    if (moby->state_time < 0xFFFF) {
        (moby->state_time)++;
    }
    joint_layer_target_scale_by_flag(moby, pvars->layer, 6, 1, 2.5f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_position, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    sound_slot = pvars->sound_slot;
    if (sound_slot == -1 || (slot = sound_slots_base + (sound_slot << 7), slot->owner != moby) || slot->state == 0) {
        pvars->sound_slot = moby_play_sound(1, 4, moby);
    }
    draw_callback2_add(triple_beam_glows_draw, moby);
    draw_callback2_add(triple_beam_update, moby);
}
/* localdecomp:end func_L05_0035D388 */
