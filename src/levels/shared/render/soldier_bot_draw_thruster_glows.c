#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "names/variants/levels/shared/render/soldier_bot_draw_thruster_glows.h"
#include "vu0.h"

extern u8 camera_position[];
extern void timer_tick_short(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void draw_callback2_add(void *, u8 *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(u8 *);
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
void soldier_bot_draw_thruster_glows(u8 *moby)
{
    u8 *pvars;
    s32 i;
    vu0_v4 position;
    u8 joint_matrix[0x40];
    vu0_v4 offset;

    pvars = *(u8 **)(moby + 0x68);
    for (i = 0; i < 2; i++) {
        moby_point_position(*(s32 *)(pvars + 0x3EC), 2, &position);
        moby_joint_matrix(*(void **)(pvars + 0x3EC), 2, joint_matrix);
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
extern s32 sharpshooter_update_common(u8 *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern void triple_beam_pick_far_cuboid(void *);
extern s32 enemy_knockback_update(void *, void *);
extern void sharpshooter_remove(u8 *);
extern void death_list_add(void *, s32, s32);
extern void moby_remove(u8 *);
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
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern void sharpshooter_fire(void *, void *, void *, f32);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void moby_point_position(s32, s32, void *);
extern s32 rand_below(s32);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern u8 *spawn_lobbed_projectile(void *, void *, void *, f32);
extern void ball_damage_pushed_at_joint(void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 vec_length_xy(void *);
extern void sharpshooter_frame_end(u8 *);
extern void timer_tick(void *);
extern s32 timer_tick_0035B3F0(void *);
extern s32 timer_tick_short_0035B3F0(void *);

typedef struct {
    u8 pad0[0x340];
    u8 *pts[16]; /* 0x340: the points state 5 picks the nearest of; their count is at 0x380 */
    u8 pad380[0x40];
    s32 ids[5]; /* 0x3C0: indexed by the s32 at 0x3D4 in state 12 */
} SharpshooterPointLists;

/* Per-frame update of the Sharpshooter: reacts to alerts and hits, then runs its states (patrol
   a path, move to a cuboid or the target, leap a gap, fire, lob a projectile) and finishes the
   frame. */
void sharpshooter_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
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
    position = moby + 0x10;
    previous_position = *(vu0_v4 *)position;
    /* Sub-state: alert posture, run alongside the state below. */
    switch (moby[0x95]) {
    case 0:
        if (*(s16 *)(pvars + 0x234) == 1) {
            if (moby[0x43] != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
            moby_set_state(moby, 6, 2);
            if (*(s32 *)(pvars + 0x3C0) != -1) {
                triple_beam_pick_far_cuboid(moby);
                moby_set_state(moby, 0xC, -1);
            }
        } else if (*(s32 *)(pvars + 0x2D8) != 0) {
            if (timer_tick_short_0035B3F0(pvars + 0x2D6) != 0) {
                moby_set_state(moby, 4, 1);
            }
        }
        break;
    case 1:
        if (*(s16 *)(pvars + 0x234) == 1) {
            moby_set_state(moby, 8, 2);
        } else if (*(s32 *)(pvars + 0x2D0) == 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2:
        if (*(s16 *)(pvars + 0x234) != 1) {
            moby_set_state(moby, 4, 1);
        }
        break;
    case 3:
        result = enemy_knockback_update(moby, pvars + 0x160);
        if (result & 1) {
            sharpshooter_remove(moby);
            death_list_add(moby, 0, 0);
            moby_remove(moby);
            return;
        }
        if (result & 2) {
            if (*(s16 *)(pvars + 0x234) == 1) {
                moby_set_state(moby, 8, 2);
                if (vec_distance_xy(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 2.0f) {
                    if (moby[0x43] != 9) {
                        moby_anim_blend(moby, 9, 5, 2);
                    }
                    moby_set_state(moby, 0xB, -1);
                }
            } else {
                moby_set_state(moby, 4, 1);
                *(s32 *)(pvars + 0x2D0) = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }

    /* Main state. */
    switch (moby[0x20]) {
    case 1:
        if (moby_state_entered(moby) != 0 && moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 8);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            *(s32 *)(pvars + 0x2D8) = 0;
            if (*(s32 *)(pvars + 0x2D0) < 250) {
                *(s32 *)(pvars + 0x2D0) = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            *(f32 *)(pvars + 0x3B8) = *(f32 *)(moby + 0x18);
        }
        if (moby[0x42] == 2) {
            f32 fr = moby_anim_frame_number(moby);
            if (7.0f < fr && fr < 19.0f) {
                vec_set_length(&b, moby + 0xC0, 0.125f);
                vec_add_ba(&point, moby + 0x10, &b);
                walker_turn_towards(moby, fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                   *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
            }
            if (7.0f < fr && fr < 13.0f) {
                if (*(f32 *)(pvars + 0x3AC) < *(f32 *)(pvars + 0x3B8) &&
                    1.0f < fabs_asm(*(f32 *)(pvars + 0x3AC) - *(f32 *)(pvars + 0x3B8))) {
                    approach_eased(&point.z, pvars + 0x3A8, *(f32 *)(pvars + 0x3AC) + 3.0f + 1.0f, 0.05f, 0.23809525f, 0.5f);
                } else {
                    approach_eased(&point.z, pvars + 0x3A8, *(f32 *)(pvars + 0x3AC) + 3.0f, 0.05f, 0.23809525f, 0.5f);
                }
            }
            if (fr == 13.0f) {
                *(s32 *)(pvars + 0x3A8) = 0;
            }
            if (13.0f < fr && fr < 19.0f) {
                if (*(f32 *)(pvars + 0x3AC) < *(f32 *)(pvars + 0x3B8) &&
                    1.0f < fabs_asm(*(f32 *)(pvars + 0x3AC) - *(f32 *)(pvars + 0x3B8))) {
                    approach_eased(&point.z, pvars + 0x3A8, *(f32 *)(pvars + 0x3AC), 0.071428575f, 0.25f, 0.6f);
                } else {
                    approach_eased(&point.z, pvars + 0x3A8, *(f32 *)(pvars + 0x3AC), 0.05f, 0.25f, 0.5f);
                }
            }
            if (7.0f < fr && fr < 19.0f) {
                vec_sub_ab(&a, &point, moby + 0x10);
                walker_move_by(moby, &a);
            }
            if (moby[0x60] & 2) {
                if (moby[0x43] != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
                moby_set_state(moby, 6, 2);
            }
        }
        break;
    case 2:
        walker_set_params_0035B3F0(moby, 0.0042000003f, 0.060000002f, 0.010053097f, 0.25132743f);
        if (walker_follow_path(moby, map_path_table[*(s32 *)(pvars + 0x3A0)]) != 0) {
            moby_set_state(moby, 3, -1);
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 0x11);
            }
        }
        break;
    case 3:
        if (moby[0x60] & 2) {
            u8 *path = map_path_table[*(s32 *)(pvars + 0x3A0)];
            fr = vec_distance_xy(moby + 0x10, path + 0x10);
            if (vec_distance_xy(moby + 0x10, path + *(s32 *)path * 16) < fr) {
                walker_set_path(moby, map_path_table[*(s32 *)(pvars + 0x3A0)], 0, *(s32 *)path - 1);
            } else {
                walker_set_path(moby, map_path_table[*(s32 *)(pvars + 0x3A0)], *(s32 *)path - 1, 0);
            }
            moby_set_state(moby, 2, -1);
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 0x11);
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            walker_set_params_0035B3F0(moby, 0.0096f, 0.15f, 0.010053097f, 0.25132743f);
            *(vu0_v4 *)(pvars + 0x390) = *(vu0_v4 *)(((SharpshooterPointLists *)pvars)->pts[0] + 0x10);
            for (i = 0; i < *(s32 *)(pvars + 0x380); i++) {
                fr = vec_distance_xy(moby + 0x10, ((SharpshooterPointLists *)pvars)->pts[i] + 0x10);
                if (fr < vec_distance_xy(moby + 0x10, pvars + 0x390)) {
                    *(vu0_v4 *)(pvars + 0x390) = *(vu0_v4 *)(((SharpshooterPointLists *)pvars)->pts[i] + 0x10);
                }
            }
            *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(pvars + 0x300) = *(vu0_v4 *)(pvars + 0x390);
            find_open_move_point(moby, 4.0f);
        }
        triple_beam_accept_clear_goal(moby);
        point = *(vu0_v4 *)(pvars + 0x390);
        if (1.0f < vec_distance_xy(pvars + 0x310, &point)) {
            *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(pvars + 0x390);
            find_open_move_point(moby, 4.0f);
            *(s32 *)(pvars + 0x2E4) = 0;
        }
        *(vu0_v4 *)(pvars + 0x300) = *(vu0_v4 *)(pvars + 0x390);
        if (*(s32 *)(pvars + 0x2E4) >= 5 || vec_distance_xy(moby + 0x10, pvars + 0x2F0) <= *(f32 *)(pvars + 0xA4)) {
            *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(pvars + 0x390);
            find_open_move_point(moby, 4.0f);
            *(s32 *)(pvars + 0x2E4) = 0;
        }
        walker_step_facing_point(moby, pvars + 0x2F0);
        if (vec_distance_xy(moby + 0x10, pvars + 0x390) <= *(f32 *)(pvars + 0xA4)) {
            if (*(s16 *)(pvars + 0x3D2) != 0) {
                *(s32 *)(pvars + 0x384) = 1;
                if (moby[0x43] != 5) {
                    moby_anim_blend(moby, 5, 0, 8);
                }
                moby_set_state(moby, 7, -1);
            } else {
                *(s32 *)(pvars + 0x384) = 1;
                if (moby[0x43] != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 9, -1);
            }
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(pvars + 0x384) = 0;
            walker_set_params_0035B3F0(moby, 0.0096f, 0.15f, 0.010053097f, 0.25132743f);
            *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(pvars + 0x300) = *(vu0_v4 *)(pvars + 0x220);
            find_open_move_point(moby, 15.0f);
        }
        triple_beam_accept_clear_goal(moby);
        point = *(vu0_v4 *)(pvars + 0x220);
        if (1.0f < vec_distance_xy(pvars + 0x310, &point)) {
            *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(pvars + 0x220);
            find_open_move_point(moby, 15.0f);
            *(s32 *)(pvars + 0x2E4) = 0;
        }
        *(vu0_v4 *)(pvars + 0x300) = *(vu0_v4 *)(pvars + 0x220);
        if (*(s32 *)(pvars + 0x2E4) >= 3) {
            result = probe_ledge_ahead(moby);
            if (result == 1) {
                moby_set_state(moby, 0xE, -1);
                if (moby[0x43] != 2) {
                    moby_anim_blend(moby, 2, 0, 4);
                }
            } else if (result != 2) {
                *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(pvars + 0x220);
                find_open_move_point(moby, 15.0f);
                *(s32 *)(pvars + 0x2E4) = 0;
            }
        }
        walker_step_facing_point(moby, pvars + 0x2F0);
        if (vec_distance_xy(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 8.0f && triple_beam_target_visible(moby) != 0 &&
            *(s16 *)(pvars + 0x3D0) == 0) {
            if (moby[0x43] != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
            moby_set_state(moby, 7, -1);
            a = *(vu0_v4 *)(moby + 0x10);
            b = *(vu0_v4 *)(pvars + 0x220);
            a.z += *(f32 *)(pvars + 0x78);
            if (coll_line(&a, &b, 0, moby, 0) != 0 && coll_hit_moby[0] != *(u8 **)(pvars + 0x230) &&
                *(s16 *)(pvars + 0x3D2) == 0) {
                if (moby[0x43] != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 9, -1);
            }
        }
        if (vec_distance_xy(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 2.0f) {
            if (moby[0x43] != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
            moby_set_state(moby, 0xB, -1);
        }
        break;
    case 12:
        e = cuboids + ((SharpshooterPointLists *)pvars)->ids[*(s32 *)(pvars + 0x3D4)] * 0x80;
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(pvars + 0x384) = 0;
            walker_set_params_0035B3F0(moby, 0.0096f, 0.15f, 0.010053097f, 0.25132743f);
            *(vu0_v4 *)(pvars + 0x300) = *(vu0_v4 *)(e + 0x30);
            *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(e + 0x30);
            *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(e + 0x30);
            find_open_move_point(moby, 15.0f);
        }
        triple_beam_accept_clear_goal(moby);
        point = *(vu0_v4 *)(pvars + 0x220);
        if (1.0f < vec_distance_xy(pvars + 0x310, &point)) {
            *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(e + 0x30);
            *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(e + 0x30);
            find_open_move_point(moby, 15.0f);
            *(s32 *)(pvars + 0x2E4) = 0;
        }
        *(vu0_v4 *)(pvars + 0x300) = *(vu0_v4 *)(e + 0x30);
        if (*(s32 *)(pvars + 0x2E4) >= 3) {
            result = probe_ledge_ahead(moby);
            if (result == 1) {
                moby_set_state(moby, 0xE, -1);
                if (moby[0x43] != 2) {
                    moby_anim_blend(moby, 2, 0, 4);
                }
            } else if (result != 2) {
                *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(e + 0x30);
                *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(e + 0x30);
                find_open_move_point(moby, 15.0f);
                *(s32 *)(pvars + 0x2E4) = 0;
            }
        }
        walker_step_facing_point(moby, pvars + 0x2F0);
        if (vec_distance_xy(moby + 0x10, e + 0x30) < 0.5f) {
            if (moby[0x43] != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
            moby_set_state(moby, 7, -1);
            a = *(vu0_v4 *)(moby + 0x10);
            b = *(vu0_v4 *)(pvars + 0x220);
            a.z += *(f32 *)(pvars + 0x78);
            if (coll_line(&a, &b, 0, moby, 0) != 0 && coll_hit_moby[0] != *(u8 **)(pvars + 0x230) &&
                *(s16 *)(pvars + 0x3D2) == 0) {
                if (moby[0x43] != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 9, -1);
            }
        }
        if (vec_distance_xy(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 2.0f) {
            if (moby[0x43] != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
            moby_set_state(moby, 0xB, -1);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            f32 n;
            f32 w;
            vec_random_direction_length(pvars + 0x330, -triple_beam_aim_jitter, triple_beam_aim_jitter);
            n = (triple_beam_aim_ramp_frames + triple_beam_aim_delay_frames) * 5.0f + 2.0f;
            w = triple_beam_anim_speed;
            *(f32 *)(pvars + 0x338) = -triple_beam_aim_drop;
            *(s32 *)(pvars + 0x2E0) = n / 6.0f;
            *(f32 *)(moby + 0x48) = w;
        }
        walker_step_in_place_yaw(moby, fast_atan2(*(f32 *)(*(u8 **)(pvars + 0x230) + 0x10) - *(f32 *)(moby + 0x10),
                                           *(f32 *)(*(u8 **)(pvars + 0x230) + 0x14) - *(f32 *)(moby + 0x14)));
        if (vec_distance_xy(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 3.0f) {
            if (moby[0x43] != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
            moby_set_state(moby, 0xB, -1);
        }
        if (*(s32 *)(pvars + 0x3DC) == *(s32 *)(pvars + 0x230)) {
            f32 q = (triple_beam_aim_delay_frames * 5.0f + 2.0f) / 6.0f;
            if (q < (f32)*(s32 *)(pvars + 0x2E0)) {
                *(s32 *)(pvars + 0x2E0) = q;
            }
        }
        if (timer_tick_0035B3F0(pvars + 0x2E0) != 0) {
            if (moby[0x43] != 6) {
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
            vec_sub_ba(&a, pvars + 0x220, &point);
            sharpshooter_fire(moby, &point, &a, (f32)pvars[0x44]);
            k = rand_range(8.0f, 10.0f);
            particle_spawn_sparkle(&point, 0x19, k * 0.3f, k, 0xAF40DF20, 0, 10, triple_beam_aim_offset_from, 0.0f, 0);
            particle_spawn_sparkle(&point, 0x19, k * 0.04f, k * 0.4f, 0x20FFFFFF, 1, -10, triple_beam_aim_offset_from, 0.0f, 0);
        }
        if (moby[0x60] & 2) {
            moby_point_position((s32)moby, 6, &point);
            if (coll_line(&point, pvars + 0x220, 0, moby, 0) != 0 && coll_hit_moby[0] != *(u8 **)(pvars + 0x230) &&
                *(s16 *)(pvars + 0x3D2) == 0) {
                if (moby[0x43] != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 9, -1);
            } else if (vec_distance_xy(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 13.0f && triple_beam_target_visible(moby) != 0) {
                if (moby[0x43] != 5) {
                    moby_anim_blend(moby, 5, 0, 8);
                }
                moby_set_state(moby, 7, -1);
                a = *(vu0_v4 *)(moby + 0x10);
                b = *(vu0_v4 *)(pvars + 0x220);
                a.z += *(f32 *)(pvars + 0x78);
                if (coll_line(&a, &b, 0, moby, 0) != 0 && coll_hit_moby[0] != *(u8 **)(pvars + 0x230) &&
                    *(s32 *)(pvars + 0x340) != 0) {
                    if (moby[0x43] != 4) {
                        moby_anim_blend(moby, 4, 0, 8);
                    }
                    moby_set_state(moby, 5, -1);
                }
            } else if (*(s32 *)(pvars + 0x3C0) == -1) {
                if (moby[0x43] != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
                moby_set_state(moby, 6, -1);
            }
            if (*(s32 *)(pvars + 0x3C0) != -1) {
                if (vec_distance_xy(moby + 0x10, pvars + 0x220) < 13.0f) {
                    triple_beam_pick_far_cuboid(moby);
                    if (moby[0x43] != 4) {
                        moby_anim_blend(moby, 4, 0, 8);
                    }
                    moby_set_state(moby, 0xC, -1);
                } else {
                    moby_set_state(moby, 7, -1);
                    if (moby[0x43] != 5) {
                        moby_anim_blend(moby, 5, 0, 8);
                    }
                }
            }
            if (rand_below(3) != 0 || *(s16 *)(pvars + 0x3D2) != 0) {
                if (moby[0x43] != 7) {
                    moby_anim_blend(moby, 7, 0, 5);
                }
                *(s32 *)(pvars + 0x2D0) = rand_below(200) + 200;
                moby_set_state(moby, 0xA, -1);
            }
            if (vec_distance_xy(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 2.0f) {
                if (moby[0x43] != 9) {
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
        if (moby[0x60] & 2) {
            moby_set_state(moby, 6, -1);
            if (moby[0x43] != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
        }
        fr = moby_anim_frame_number(moby);
        if (fr < (f32)sharpshooter_melee_turn_end_frame) {
            walker_step_in_place_yaw(moby, fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                               *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
        } else if (fr < (f32)sharpshooter_melee_step_end_frame) {
            point = *(vu0_v4 *)(moby + 0xC0);
            vec_add_ba(&point, &point, moby + 0x10);
            walker_step_facing_point(moby, &point);
        }
        if (16.0f < fr && fr < 22.0f) {
            ball_damage_pushed_at_joint(moby, 7, pvars[0x5F] ? 0x10001 : 1, 0, 1, 0, 0.6f, (f32)pvars[0x45], sharpshooter_melee_push);
        }
        break;
    }
    case 9:
        walker_step_in_place_yaw(moby, fast_atan2(*(f32 *)(*(u8 **)(pvars + 0x230) + 0x10) - *(f32 *)(moby + 0x10),
                                           *(f32 *)(*(u8 **)(pvars + 0x230) + 0x14) - *(f32 *)(moby + 0x14)));
        if (anim_frame_reached(moby, 16.0f) != 0) {
            u8 *q;
            moby_point_position((s32)moby, 5, &point);
            vec_set_length(&a, moby + 0xC0, vec_distance_xy(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) / 1.3f * 0.020000001f);
            a.z = ballistic_launch_vz(&point, pvars + 0x220, 0,
                                    vec_distance_xy(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) * 0.020000001f, -0.0044f);
            q = spawn_lobbed_projectile(&point, &a, moby, (f32)pvars[0x46]);
            *(f32 *)(q + 0x2C) = *(f32 *)(q + 0x2C) * 1.5f;
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 7, -1);
            if (moby[0x43] != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
        }
        break;
    case 10:
        if (moby[0x42] == 0 || anim_frame_reached(moby, 35.0f) != 0) {
            if (*(s16 *)(pvars + 0x3D2) == 0 || *(s32 *)(pvars + 0x2D0) < *(u16 *)(moby + 0x96)) {
                moby_point_position((s32)moby, 6, &point);
                if (coll_line(&point, pvars + 0x220, 0, moby, 0) != 0 && coll_hit_moby[0] != *(u8 **)(pvars + 0x230)) {
                    if (vec_distance_xy(moby + 0x10, pvars + 0x220) < 13.0f && *(s16 *)(pvars + 0x3D2) != 0) {
                        if (moby[0x43] != 8) {
                            moby_anim_blend(moby, 8, 0, 5);
                        }
                        moby_set_state(moby, 9, -1);
                    } else if (*(s32 *)(pvars + 0x3C0) != -1) {
                        triple_beam_pick_far_cuboid(moby);
                        if (moby[0x43] != 4) {
                            moby_anim_blend(moby, 4, 0, 8);
                        }
                        moby_set_state(moby, 0xC, -1);
                    }
                } else if ((*(s16 *)(pvars + 0x3D2) != 0 ||
                            vec_distance_xy(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 8.0f) &&
                           triple_beam_target_visible(moby) != 0 && *(s16 *)(pvars + 0x3D0) == 0) {
                    if (moby[0x43] != 5) {
                        moby_anim_blend(moby, 5, 0, 8);
                    }
                    moby_set_state(moby, 7, -1);
                    a = *(vu0_v4 *)(moby + 0x10);
                    b = *(vu0_v4 *)(pvars + 0x220);
                    a.z += *(f32 *)(pvars + 0x78);
                    if (coll_line(&a, &b, 0, moby, 0) != 0 && coll_hit_moby[0] != *(u8 **)(pvars + 0x230) &&
                        *(s32 *)(pvars + 0x340) != 0) {
                        if (moby[0x43] != 4) {
                            moby_anim_blend(moby, 4, 0, 8);
                        }
                        moby_set_state(moby, 5, -1);
                    }
                } else if (*(s32 *)(pvars + 0x3C0) == -1) {
                    if (moby[0x43] != 4) {
                        moby_anim_blend(moby, 4, 0, 8);
                    }
                    moby_set_state(moby, 6, -1);
                }
            }
            if (moby[0x20] == 10 && moby[0x42] == 7 && moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        break;
    }

    vec_sub_ba(&point, moby + 0x10, &previous_position);
    if (vec_length_xy(&point) < 0.060000002f && (u8)(moby[0x20] - 5) < 2) {
        (*(s32 *)(pvars + 0x2E4))++;
    } else {
        timer_tick(pvars + 0x2E4);
    }
    sharpshooter_frame_end(moby);
}
/* localdecomp:end func_L05_0035B3F0 */

/* localdecomp:start func_L05_0035CE98 */
extern s32 sharpshooter_init(u8 *);
extern void sharpshooter_remove(u8 *);
extern void moby_remove(u8 *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void tyhrranoid_saucer_alert_group(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* Common part of the Sharpshooter update: first-frame setup, removal on death, hit reaction,
   infection, team listing and target search. Returns 1 when the caller should stop. */
s32 sharpshooter_update_common(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        if (sharpshooter_init(moby) != 0) return 1;
    }
    if (pvars[0x5E] != 0) {
        sharpshooter_remove(moby);
        moby_remove(moby);
        return 1;
    }
    if (pvars[0x3E] == 2) {
        sharpshooter_remove(moby);
        return 1;
    }
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) tyhrranoid_saucer_alert_group(moby);
    enemy_infection_update(moby, pvars + 0x30, 0);
    if (pvars[0x5F] != 0) {
        enemy_roster_add(moby, 5);
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), *(f32 *)(pvars + 0x2C4), 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), *(f32 *)(pvars + 0x2CC), 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        enemy_roster_add(moby, 3);
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), *(f32 *)(pvars + 0x2C4), 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), *(f32 *)(pvars + 0x2CC), 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L05_0035CE98 */

/* localdecomp:start func_L05_0035D078 */
typedef int Q_35D078 __attribute__((mode(TI)));
typedef struct {
 u8 pad000[0x30];
 float f030;
 s16 f034;
 u8 pad036[0x3];
 u8 f039;
 u8 pad03a[0x4];
 u8 f03e;
 u8 f03f;
 float f040;
 u8 pad044[0x14];
 u8 f058;
 u8 pad059[0x1];
 u8 f05a;
 u8 pad05b[0x15];
 float f070;
 float f074;
 float f078;
 float f07c;
 float f080;
 u8 pad084[0x18];
 float f09c;
 float f0a0;
 u8 pad0a4[0xcc];
 u8 f170;
 u8 f171;
 u8 f172;
 u8 pad173[0x3];
 u8 f176;
 u8 pad177[0x5];
 float f17c;
 float f180;
 float f184;
 float f188;
 float f18c;
 float f190;
 float f194;
 s16 f198;
 u8 pad19a[0x2];
 float f19c;
 u8 pad1a0[0x8];
 u8 f1a8;
 u8 f1a9;
 u8 pad1aa[0xe];
 float f1b8;
 float f1bc;
 u8 pad1c0[0xc];
 u8 f1cc;
 u8 f1cd;
 u8 f1ce;
 u8 f1cf;
 u8 pad1d0[0x2];
 u8 f1d2;
 u8 f1d3;
 u8 pad1d4[0x3];
 u8 f1d7;
 u8 f1d8;
 u8 f1d9;
 u8 f1da;
 u8 f1db;
 u8 pad1dc[0x1c4];
 s32 f3a0;
 u8 pad3a4[0xc];
 Q_35D078 f3b0;
} SharpshooterVars;
extern float sharpshooter_scale_factor;
__asm__(".extern D_L05_001DD7B0, 4");
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
/* First-frame setup of the Sharpshooter: fills its pvars, scales the moby and picks state 1, or
   state 2 when a path is set (pvars +0x3A0). Always returns 0. */
s32 sharpshooter_init(u8 *moby) {
 float half_time=0.5f;
 float long_time=0.4000000059604645f;
 float short_time=0.20000000298023224f;
 SharpshooterVars *pvars=*(SharpshooterVars **)(moby+0x68);
 pvars->f170=13;
 pvars->f171=10;
 pvars->f172=11;
 pvars->f1a8=3;
 pvars->f176=12;
 pvars->f17c=0.32000002f;
 pvars->f180=0.120000005f;
 pvars->f184=0.0088f;
 pvars->f190=half_time;
 pvars->f188=0.014800001f;
 pvars->f19c=long_time;
 pvars->f18c=0.016f;
 pvars->f1cc=6;
 pvars->f1cd=12;
 pvars->f194=half_time;
 pvars->f1ce=6;
 pvars->f1d2=8;
 pvars->f1d3=15;
 pvars->f1cf=12;
 pvars->f1da=2;
 pvars->f1d7=0;
 pvars->f1db=17;
 pvars->f198=0;
 pvars->f1d8=3;
 pvars->f1bc=long_time;
 pvars->f1a9=1;
 pvars->f070=0.699999988079071f;
 pvars->f1b8=short_time;
 pvars->f1d9=3;
 pvars->f074=short_time;
 pvars->f078=0.75f;

 pvars->f07c=1.0f;
 pvars->f080=1.483529806137085f;
 pvars->f0a0=0.3490658402442932f;
 pvars->f09c=0.00392f;
 walker_set_params(moby,0.0096f,0.15f,0.010053097f,0.25132743f);
 pvars->f058=20; pvars->f05a=14;
 pvars->f3b0=*(Q_35D078 *)(moby+0x10);
 if(pvars->f034==0) { pvars->f034=8; pvars->f030=8.0f; }
 pvars->f039=1; pvars->f03e=1; pvars->f03f=0; pvars->f040=1.0f;
 *(float *)(moby+0x2c)*=sharpshooter_scale_factor;
 moby_set_state(moby,1,0);
 if(moby[0x43]) moby_anim_blend(moby,0,0,0);
 if(pvars->f3a0!=-1) {
  moby_set_state(moby,2,-1);
  if(moby[0x43]!=3) moby_anim_blend(moby,3,0,0);
 }
 return 0;
}
/* localdecomp:end func_L05_0035D078 */

/* localdecomp:start func_L05_0035D300 */
extern u8 sound_slots_base[];
extern void sound_stop(s32);
extern void moby_killed(u8 *, s32, s32);
extern void moby_remove(u8 *);

/* Removes the Sharpshooter: stops its looping sound if the slot is still its own, counts the
   kill and frees the moby. */
void sharpshooter_remove(u8 *moby)
{
    u8 *pvars;
    s32 sound_slot;
    u8 *slot;

    pvars = *(u8 **)(moby + 104);
    sound_slot = *(s32 *)(pvars + 748);
    if (sound_slot != -1) {
        slot = sound_slots_base + (sound_slot << 7);
        if (*(u8 **)(slot + 220) == moby && slot[208] != 0) {
            sound_stop(sound_slot);
        }
    }
    *(s32 *)(pvars + 748) = -1;
    moby_killed(moby, 0, 3);
    moby_remove(moby);
}
/* localdecomp:end func_L05_0035D300 */

/* localdecomp:start func_L05_0035D388 */
extern u8 sound_slots_base[];
extern void triple_beam_glows_draw(s32);
extern void triple_beam_update(u8 *);

/* End of the Sharpshooter's frame: ticks timers, aims the joint layer, probes the ground when
   near, restarts its looping sound if the slot was lost and queues its glow and beam draws. */
void sharpshooter_frame_end(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 sound_slot;
    u8 *slot;

    timer_tick(pvars + 0x2D0);
    timer_tick_short(pvars + 0x2D4);
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        (*(u16 *)(moby + 0x96))++;
    }
    joint_layer_target_scale_by_flag(moby, pvars + 0x240, 6, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_position, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
    sound_slot = *(s32 *)(pvars + 0x2EC);
    if (sound_slot == -1 || (slot = sound_slots_base + (sound_slot << 7), *(u8 **)(slot + 0xDC) != moby) || slot[0xD0] == 0) {
        *(s32 *)(pvars + 0x2EC) = moby_play_sound(1, 4, moby);
    }
    draw_callback2_add(triple_beam_glows_draw, moby);
    draw_callback2_add(triple_beam_update, moby);
}
/* localdecomp:end func_L05_0035D388 */
