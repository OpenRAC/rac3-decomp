#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "structs/zeldrin_starport_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/render_types.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* localdecomp:start func_L10_003B4458 */
extern s32 *D_L10_0021D240_003B4458[];
extern f32 D_L10_001DE78C_003B4458;
__asm__(".extern D_L10_001DE78C_003B4458, 4");
extern f32 D_L10_001DE794_003B4458;
__asm__(".extern D_L10_001DE794_003B4458, 4");
extern f32 D_L10_001DE798_003B4458;
__asm__(".extern D_L10_001DE798_003B4458, 4");
extern f32 D_L10_001DE79C_003B4458;
__asm__(".extern D_L10_001DE79C_003B4458, 4");
extern s32 rand_int_us(s32, s32);
extern s32 timer_tick_short_us(void *);
extern f32 vec_distance_us(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_remove_us(void *);
extern void moby_point_position_us(void *, s32, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern void game_spring(void *, f32, void *, f32, f32, f32);
extern void func_L01_00445208_003B4458(void *, void *, void *, f32, f32, f32);
extern void angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void walker_step_facing_point(void *, void *);
extern void walker_step(void *, void *, f32);
extern void walker_step_in_place(void *);
extern void walker_turn_towards(void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void walker_set_path(void *, void *, s32, s32);
extern s32 walker_jump_step_us(void *, f32, f32, f32);
extern void spawn_lobbed_projectile_us(void *, void *, void *, f32);
extern s32 armed_walker_common_update_us(u8 *);
extern void armed_walker_remove_weapon(void *, s32);
extern void armed_walker_tick(u8 *);
extern void armed_walker_anim_blend(void *, s32, s32, s32);
extern s32 armed_walker_has_line_of_fire(void *);
#include "vu0.h"
/* Update for an enemy that carries a separate weapon moby. After the shared health and damage
   pass it runs idle reactions by animation group, then its state machine: aiming and lobbing
   shots at the target, following spline paths, growing in and leaping into place, and walking
   back to its spot. */
void armed_walker_update_us(struct Moby *m) {
    WalkerThrowerUpdateView sp90;
    WalkerThrowerUpdateView spA0;
    f32 ground_z;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 distance;
    f32 temp_f20_2;
    void *temp_16_3;
    s32 *temp_16_6;
    s32 *temp_17_11;
    s32 *temp_17_3;
    s32 *temp_17_4;
    s32 *temp_17_5;
    s32 *temp_17_6;
    s32 temp_2_10;
    s32 temp_2_3;
    s32 temp_2_5;
    s32 temp_2_6;
    s32 temp_3_2;
    s32 temp_3_3;
    s32 temp_5;
    void *angle;
    void *point;
    void *temp_16_11;
    void *temp_16_12;
    void *temp_16_13;
    void *temp_16_14;
    void *temp_16_16;
    void *temp_16_17;
    void *temp_16_18;
    void *temp_16_19;
    void *temp_16_22;
    void *temp_16_2;
    void *temp_16_4;
    void *temp_16_5;
    void *temp_16_7;
    void *temp_16_8;
    void *temp_17_2;
    void *temp_17_7;
    void *temp_17_8;
    void *temp_17_9;
    NinjabotPvarsRecord *pv;
    struct Moby *ratchet;
    struct ArmedWalkerRecord *temp_2_9;
    struct ArmedWalkerRecord *temp_3_4;
    struct ArmedWalkerRecord *temp_4_3;
    struct ArmedWalkerRecord *temp_4_4;
    struct ArmedWalkerRecord *temp_4_5;
    struct ArmedWalkerRecord *temp_4_6;
    struct ArmedWalkerRecord *temp_4_7;
    struct ArmedWalkerRecord *temp_4_8;
    struct Moby *hero_data;
    void *temp_6;
    void *var_21;
    void *var_21_2;

    pv = m->pvar;
    if ((pv->unk_33C != 0) && (m->state == 0x1D)) {
        return;
    }
    if (armed_walker_common_update_us(((u8 *)m)) != 0) {
        return;
    }
    switch (m->behavior) {
    case 0:
        if (moby_substate_entered(m) != 0) {
            pv->react_delay = rand_int_us(0, 0x1E);
        }
        if (pv->target_valid == 1) {
                armed_walker_anim_blend(m, 6, 0, 10);
                moby_set_state(m, 9, 2);
                temp_3_2 = pv->unk_310;
                if (temp_3_2 != -1) {
                    moby_set_state(m, 0xC, 2);
                    armed_walker_anim_blend(m, 6, 0, 10);
                    if (pv->z_speed2 != 0) {
                        moby_anim_blend_us(pv->held_moby, 9, 0, 10);
                        if (m->cur_seq != 6) {
                            moby_anim_blend_us(((u8 *)m), 6, 0, 10);
                        }
                        moby_set_state(m, 0x11, -1);
                    }
                } else if (pv->unk_314 != temp_3_2) {
                    moby_set_state(m, 0xD, 2);
                    armed_walker_anim_blend(m, 6, 0, 10);
                    if (pv->z_speed2 != 0) {
                        moby_anim_blend_us(pv->held_moby, 9, 0, 10);
                        if (m->cur_seq != 6) {
                            moby_anim_blend_us(((u8 *)m), 6, 0, 10);
                        }
                        moby_set_state(m, 0xF, -1);
                    }
                }
                if (pv->unk_328 != 0) {
                    moby_set_state(m, 0xE, -1);
                    armed_walker_anim_blend(m, 0xD, 0, 3);
                    moby_anim_blend_us(pv->held_moby, 2, 0, 10);
                    if (pv->z_speed2 != 0) {
                        moby_anim_blend_us(pv->held_moby, 9, 0, 10);
                        moby_set_state(m, 0x10, -1);
                    }
                    if (pv->unk_310 != -1) {
                        moby_anim_blend_us(pv->held_moby, 2, 0, 10);
                        moby_set_state(m, 0x10, -1);
                    }
                }
        } else if ((pv->alerted != 0) && (timer_tick_short_us(&pv->react_delay) != 0)) {
            pv->alerted = 0;
            if (pv->give_up_timer < 0x12C) {
                pv->give_up_timer = rand_int_us(0x1E0, 0x258);
            }
        }
        break;
    case 1:
        if (pv->target_valid == 1) {
            moby_set_state(m, 9, 2);
        } else if (pv->give_up_timer == 0) {
            moby_set_state(m, 1, 0);
        }
        break;
    case 2:
        if ((pv->target_valid != 1) && (m->state != 0x10) && (m->state != 0xE)) {
            armed_walker_anim_blend(m, 0, 0, 10);
            moby_set_state(m, 2, 1);
            pv->give_up_timer = rand_int_us(0x244, 0x258);
        }
        break;
    case 3:
        {
            s32 r = enemy_knockback_update(m, &pv->reaction.pulse.timer);
            if (pv->damage.health <= 0.0f) {
                armed_walker_remove_weapon(m, 0);
                moby_play_sound_us(4, 0, m);
                explosion_spawn_us(&m->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f, 1, 1, 1, 0, 1, 0, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                moby_remove_us(m);
                return;
            }
            if (r & 2) {
                if (pv->target_valid == 1) {
                    armed_walker_anim_blend(m, 6, 0, 10);
                    moby_set_state(m, 9, 2);
                } else {
                    armed_walker_anim_blend(m, 0, 0, 10);
                    moby_set_state(m, 2, 1);
                    pv->give_up_timer = rand_int_us(0x244, 0x258);
                }
            }
        }
        break;
    case 5:
        break;
    }
                switch (m->state) {                   /* switch 2 */
                case 1:
                    break;
                case 12:                            /* switch 2 */
                    angle_spring(pv->held_moby + 0xF8, m->rotation.z, &pv->timer, (DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(2.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME, 0);
                    if (moby_state_entered(m) != 0) {
                        pv->alerted = 0;
                    }
                    if (walker_follow_path_by_index(m, pv->unk_310) != 0) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    if ((vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) < 10.0f) && ((u16) m->state_time >= 5U) && (((s32 *)pv)[0xD2] == 0)) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    break;
                case 17:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        pv->alerted = 0;
                    }
                    angle = pv->held_moby + 0xF8;
                    { f32 ang = fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y); angle_spring(angle, ang, &pv->timer, (DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(2.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME, 0); }
                    if (walker_follow_path_by_index(m, pv->unk_310) != 0) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    if (vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) < 8.0f) {
                        if ((u16) m->state_time >= 5U) {
                            armed_walker_anim_blend(m, 9, 0, 10);
                            moby_set_state(m, 0x1B, 2);
                        }
                    }
                    if ((m->state_time >= 0x5BU) && (armed_walker_has_line_of_fire(m) != 0)) {
                        moby_anim_blend_us(pv->held_moby, 0xA, 0, 6);
                        moby_set_state(m, 0x13, -1);
                    }
                    break;
                case 19:                            /* switch 2 */
                    temp_16_2 = pv->held_moby + 0xF8;
                    { f32 ang = fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y); angle_spring(temp_16_2, ang, &pv->timer, (DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(2.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME, 0); }
                    if (((struct Moby *)(pv->held_moby))->anim_flags & 2) {
                        moby_set_state(m, 0x11, 2);
                        moby_anim_blend_us(pv->held_moby, 9, 0, 6);
                    }
                    if ((walker_follow_path_by_index(m, pv->unk_310) != 0) && (m->cur_seq != 9)) {
                        moby_anim_blend_us(((u8 *)m), 9, 0, 10);
                    }
                    if (anim_frame_reached_us(pv->held_moby, 0.5f) != 0) {
                        temp_4_3 = pv->held_moby;
                        if (temp_4_3->unk_42 == 0xA) {
                            moby_point_position_us(temp_4_3, 0, &sp90);
                            /* BUG: both branches do the same; 6 times in this function. */
                            if (fabs_asm(m->position.z - pv->unk_228) < 2.0f) {
                                u8 *src = pv->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &spA0;
                                vec_set_length_us(dst, src, (vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) / 1.3f) * NTSC_FRAME_TIME);
                            } else {
                                u8 *src = pv->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &spA0;
                                vec_set_length_us(dst, src, (vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) / 1.3f) * NTSC_FRAME_TIME);
                            }
                            spA0.f[2] = ballistic_launch_vz(&sp90, &pv->unk_220, 0, vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) * NTSC_FRAME_TIME, -0.003055555746f);
                            spawn_lobbed_projectile_us(&sp90, &spA0, m, 5.0f);
                        }
                    }
                    break;
                case 14:                            /* switch 2 */
                    temp_17_2 = &m->position;
                    temp_16_3 = (u8 *)D_L10_0021D240_003B4458[pv->unk_314] + 0x10;
                    func_L01_00445208_003B4458(temp_17_2, temp_16_3, pv->pad_2E8, 0.002222222276f, 0.009999999776f, 0.06666667014f);
                    if (vec_distance_us(temp_17_2, temp_16_3) < 0.25f) {
                        if (pv->cuboid_index == 0) {
                            armed_walker_anim_blend(m, 0xE, 0, 10);
                            moby_set_state(m, 8, -1);
                            pv->unk_334 = 0;
                        } else {
                            moby_anim_blend_us(pv->held_moby, 9, 0, 10);
                            moby_set_state(m, 0x1B, -1);
                        }
                    }
                    break;
                case 16:                            /* switch 2 */
                    temp_16_4 = &m->position;
                    temp_17_3 = D_L10_0021D240_003B4458[pv->unk_310];
                    func_L01_00445208_003B4458(temp_16_4, (u8 *)temp_17_3 + ((pv->unk_334 * 0x10) + 0x10), pv->pad_2E8, 0.002222222276f, 0.009999999776f, 0.06666667014f);
                    if (vec_distance_us(temp_16_4, (u8 *)temp_17_3 + ((pv->unk_334 * 0x10) + 0x10)) < 0.25f) {
                        temp_2_3 = pv->unk_334 + 1;
                        pv->unk_334 = temp_2_3;
                        if (temp_2_3 >= *temp_17_3) {
                            if (pv->cuboid_index == 0) {
                                armed_walker_anim_blend(m, 0xE, 0, 10);
                                moby_set_state(m, 8, -1);
                                pv->unk_334 = 0;
                            } else {
                                moby_anim_blend_us(pv->held_moby, 9, 0, 10);
                                moby_set_state(m, 0x1B, -1);
                            }
                        }
                    }
                    if (((u16) m->state_time >= 0x5BU) && (armed_walker_has_line_of_fire(m) != 0) && (((struct Moby *)(pv->held_moby))->prev_seq == 9)) {
                        moby_set_state(m, 0x14, -1);
                        moby_anim_blend_us(pv->held_moby, 0xA, 0, 4);
                    }
                    break;
                case 20:                            /* switch 2 */
                    temp_16_5 = &m->position;
                    temp_17_4 = D_L10_0021D240_003B4458[pv->unk_310];
                    var_21_2 = temp_16_5;
                    func_L01_00445208_003B4458(temp_16_5, (u8 *)temp_17_4 + ((pv->unk_334 * 0x10) + 0x10), pv->pad_2E8, 0.002222222276f, 0.009999999776f, 0.06666667014f);
                    if (vec_distance_us(temp_16_5, (u8 *)temp_17_4 + ((pv->unk_334 * 0x10) + 0x10)) < 0.25f) {
                        temp_2_10 = pv->unk_334 + 1;
                        pv->unk_334 = temp_2_10;
                        temp_3_3 = *temp_17_4;
                        if (temp_2_10 >= temp_3_3) {
                            pv->unk_334 = (s32) (temp_3_3 - 1);
                        }
                    }
                    if (anim_frame_reached_us(pv->held_moby, 0.5f) != 0) {
                        temp_4_4 = pv->held_moby;
                        if (temp_4_4->unk_42 == 0xA) {
                            moby_point_position_us(temp_4_4, 0, &sp90);
                            if (fabs_asm(m->position.z - pv->unk_228) < 2.0f) {
                                u8 *src = pv->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &spA0;
                                vec_set_length_us(dst, src, (vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) / 1.3f) * NTSC_FRAME_TIME);
                            } else {
                                u8 *src = pv->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &spA0;
                                vec_set_length_us(dst, src, (vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) / 1.3f) * NTSC_FRAME_TIME);
                            }
                            spA0.f[2] = ballistic_launch_vz(&sp90, &pv->unk_220, 0, vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) * NTSC_FRAME_TIME, -0.003055555746f);
                            spawn_lobbed_projectile_us(&sp90, &spA0, m, 5.0f);
                        }
                    }
                    if (((struct Moby *)(pv->held_moby))->anim_flags & 2) {
                        moby_set_state(m, 0x10, 2);
                        moby_anim_blend_us(pv->held_moby, 9, 0, 6);
                    }
                    break;
                case 24:                            /* switch 2 */
                    pv->walker.flags = (s32) (pv->walker.flags | 4);
                    temp_16_6 = D_L10_0021D240_003B4458[pv->unk_314];
                    temp_6 = (u8 *)temp_16_6 + (pv->unk_334 * 0x10);
                    game_spring(&m->position.z, ((struct Hero *)temp_6)->unk_18, pv->pad_2E8, 0.002222222276f, 0.009999999776f, 0.06666667014f);
                    if (walker_follow_path_by_index(m, pv->unk_314) != 0) {
                        temp_2_5 = pv->unk_334 + 1;
                        pv->unk_334 = temp_2_5;
                        if (temp_2_5 >= *temp_16_6) {
                            moby_anim_blend_us(pv->held_moby, 9, 0, 10);
                            moby_set_state(m, 0x1B, -1);
                        }
                    }
                    break;
                case 25:                            /* switch 2 */
                    game_spring(&m->position.z, ((struct Moby *)((u8 *)D_L10_0021D240_003B4458[pv->unk_314] + (pv->unk_334 << 4)))->position.z, pv->pad_2E8, 0.002222222276f, 0.009999999776f, 0.06666667014f);
                    pv->walker.flags = (s32) (pv->walker.flags | 4);
                    if (walker_follow_path_by_index(m, pv->unk_314) != 0) {
                        temp_16_7 = &m->position;
                        temp_17_5 = D_L10_0021D240_003B4458[pv->unk_314];
                        distance = vec_distance_xy_us(temp_16_7, (u8 *)temp_17_5 + 0x10);
                        if (vec_distance_xy_us(temp_16_7, (u8 *)temp_17_5 + (*temp_17_5 * 0x10)) < distance) {
                            walker_set_path(m, D_L10_0021D240_003B4458[pv->unk_314], 0, *temp_17_5 - 1);
                        } else {
                            walker_set_path(m, D_L10_0021D240_003B4458[pv->unk_314], *temp_17_5 - 1, 0);
                        }
                    }
                    if (((u16) m->state_time >= 0x5BU) && (armed_walker_has_line_of_fire(m) != 0)) {
                        moby_set_state(m, 0x1A, -1);
                        moby_anim_blend_us(pv->held_moby, 0xA, 0, 4);
                    }
                    break;
                case 26:                            /* switch 2 */
                    pv->walker.flags = (s32) (pv->walker.flags | 4);
                    temp_17_6 = D_L10_0021D240_003B4458[pv->unk_314];
                    temp_16_8 = &m->position;
                    var_21_2 = temp_16_8;
                    func_L01_00445208_003B4458(temp_16_8, (u8 *)temp_17_6 + ((pv->unk_334 * 0x10) + 0x10), pv->pad_2E8, 0.002222222276f, 0.009999999776f, 0.06666667014f);
                    if (vec_distance_us(temp_16_8, (u8 *)temp_17_6 + ((pv->unk_334 * 0x10) + 0x10)) < 0.25f) {
                        temp_2_6 = pv->unk_334 + 1;
                        pv->unk_334 = temp_2_6;
                        temp_5 = *temp_17_6;
                        if (temp_2_6 >= temp_5) {
                            pv->unk_334 = (s32) (temp_5 - 1);
                        }
                    }
                    if (anim_frame_reached_us(pv->held_moby, 0.5f) != 0) {
                        temp_4_5 = pv->held_moby;
                        if (temp_4_5->unk_42 == 0xA) {
                            moby_point_position_us(temp_4_5, 0, &sp90);
                            if (fabs_asm(m->position.z - pv->unk_228) < 2.0f) {
                                u8 *src = pv->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &spA0;
                                vec_set_length_us(dst, src, (vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) / 1.3f) * NTSC_FRAME_TIME);
                            } else {
                                u8 *src = pv->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &spA0;
                                vec_set_length_us(dst, src, (vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) / 1.3f) * NTSC_FRAME_TIME);
                            }
                            spA0.f[2] = ballistic_launch_vz(&sp90, &pv->unk_220, 0, vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) * NTSC_FRAME_TIME, -0.003055555746f);
                            spawn_lobbed_projectile_us(&sp90, &spA0, m, 5.0f);
                        }
                    }
                    if (((struct Moby *)(pv->held_moby))->anim_flags & 2) {
                        moby_set_state(m, 0x10, 2);
                        moby_anim_blend_us(pv->held_moby, 9, 0, 6);
                    }
                    break;
                case 3:                             /* switch 2 */
                    if (m->anim_flags & 2) {
                        pv->unk_338 = 1;
                        if (pv->unk_314 != -1) {
                            moby_set_state(m, 0x18, -1);
                            armed_walker_anim_blend(m, 0xD, 0, 6);
                            pv->unk_334 = 1;
                        }
                    }
                    break;
                case 8:                             /* switch 2 */
                    if (anim_frame_reached_us(m, 8.0f) != 0) {
                        pv->unk_338 = 0;
                        moby_set_state(m, 0x1B, -1);
                        armed_walker_anim_blend(m, 9, 0, 10);
                    }
                    if (moby_anim_frame_number(m) > 4.0f) {
                        ground_z = raycast_down_height_us((&m->position), 0, 0, 0.5f);
                        sp90.q = *(vu0_q *)&m->position;
                        sp90.f[2] = ground_z;
                        func_L01_00445208_003B4458((&m->position), &sp90, pv->pad_2E8, 0.004999999888f, 0.007222222164f, 0.2333333492f);
                    }
                    break;
                case 13:                            /* switch 2 */
                    angle_spring(pv->held_moby + 0xF8, m->rotation.z, &pv->timer, (DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(2.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME, 0);
                    if (moby_state_entered(m) != 0) {
                        pv->alerted = 0;
                    }
                    temp_17_7 = &m->position;
                    point = (u8 *)D_L10_0021D240_003B4458[pv->unk_314] + 0x10;
                    walker_step_facing_point(m, point);
                    if (vec_distance_xy_us(temp_17_7, point) < 0.5f) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    if ((vec_distance_xy_us(temp_17_7, &((struct Moby *)pv->target_moby)->position) < 10.0f) && ((u16) m->state_time >= 5U)) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    break;
                case 15:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        pv->alerted = 0;
                    }
                    temp_17_8 = &m->position;
                    temp_16_11 = pv->held_moby + 0xF8;
                    { f32 ang = fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y); angle_spring(temp_16_11, ang, &pv->timer, (DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(2.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME, 0); }
                    temp_16_12 = (u8 *)D_L10_0021D240_003B4458[pv->unk_314] + 0x10;
                    walker_step_facing_point(m, temp_16_12);
                    if (vec_distance_xy_us(temp_17_8, temp_16_12) < 0.5f) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    if (vec_distance_xy_us(temp_17_8, &((struct Moby *)pv->target_moby)->position) < 8.0f) {
                        if ((u16) m->state_time >= 5U) {
                            armed_walker_anim_blend(m, 9, 0, 10);
                            moby_set_state(m, 0x1B, 2);
                        }
                    }
                    if ((m->state_time >= 0x5BU) && (armed_walker_has_line_of_fire(m) != 0)) {
                        moby_anim_blend_us(pv->held_moby, 0xA, 0, 6);
                        moby_set_state(m, 0x12, -1);
                    }
                    break;
                case 18:                            /* switch 2 */
                    temp_16_13 = pv->held_moby + 0xF8;
                    { f32 ang = fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y); angle_spring(temp_16_13, ang, &pv->timer, (DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(2.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME, 0); }
                    if (((struct Moby *)(pv->held_moby))->anim_flags & 2) {
                        moby_set_state(m, 0xF, 2);
                        moby_anim_blend_us(pv->held_moby, 9, 0, 6);
                    }
                    temp_17_9 = &m->position;
                    var_21 = temp_17_9;
                    temp_16_14 = (u8 *)D_L10_0021D240_003B4458[pv->unk_314] + 0x10;
                    walker_step_facing_point(m, temp_16_14);
                    if ((vec_distance_xy_us(temp_17_9, temp_16_14) < 0.5f) && (m->cur_seq != 9)) {
                        moby_anim_blend_us(((u8 *)m), 9, 0, 10);
                    }
                    if (anim_frame_reached_us(pv->held_moby, 0.5f) != 0) {
                        temp_4_6 = pv->held_moby;
                        if (temp_4_6->unk_42 == 0xA) {
                            moby_point_position_us(temp_4_6, 0, &sp90);
                            if (fabs_asm(m->position.z - pv->unk_228) < 2.0f) {
                                u8 *src = pv->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &spA0;
                                vec_set_length_us(dst, src, (vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) / 1.3f) * NTSC_FRAME_TIME);
                            } else {
                                u8 *src = pv->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &spA0;
                                vec_set_length_us(dst, src, (vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) / 1.3f) * NTSC_FRAME_TIME);
                            }
                            spA0.f[2] = ballistic_launch_vz(&sp90, &pv->unk_220, 0, vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) * NTSC_FRAME_TIME, -0.003055555746f);
                            spawn_lobbed_projectile_us(&sp90, &spA0, m, 5.0f);
                        }
                    }
                    break;
                case 21:                            /* switch 2 */
                    angle_spring(pv->held_moby + 0xF8, m->rotation.z, &pv->timer, (DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(2.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME, 0);
                    if (moby_state_entered(m) != 0) {
                        pv->alerted = 0;
                    }
                    vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position);
                    if (walker_follow_path_by_index(m, pv->unk_314) != 0) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    break;
                case 22:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        pv->alerted = 0;
                    }
                    temp_16_16 = pv->held_moby + 0xF8;
                    { f32 ang = fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y); angle_spring(temp_16_16, ang, &pv->timer, (DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(2.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME, 0); }
                    if (walker_follow_path_by_index(m, pv->unk_314) != 0) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    if (((u16) m->state_time >= 0x5BU) && (armed_walker_has_line_of_fire(m) != 0)) {
                        moby_anim_blend_us(pv->held_moby, 0xA, 0, 6);
                        moby_set_state(m, 0x17, -1);
                    }
                    break;
                case 23:                            /* switch 2 */
                    temp_16_17 = pv->held_moby + 0xF8;
                    { f32 ang = fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y); angle_spring(temp_16_17, ang, &pv->timer, (DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(2.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME, 0); }
                    if (((struct Moby *)(pv->held_moby))->anim_flags & 2) {
                        moby_set_state(m, 0x16, 2);
                        moby_anim_blend_us(pv->held_moby, 9, 0, 6);
                    }
                    if ((walker_follow_path_by_index(m, pv->unk_314) != 0) && (m->cur_seq != 9)) {
                        moby_anim_blend_us(((u8 *)m), 9, 0, 10);
                    }
                    if (anim_frame_reached_us(pv->held_moby, 0.5f) != 0) {
                        temp_4_7 = pv->held_moby;
                        if (temp_4_7->unk_42 == 0xA) {
                            moby_point_position_us(temp_4_7, 0, &sp90);
                            if (fabs_asm(m->position.z - pv->unk_228) < 2.0f) {
                                u8 *src = pv->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &spA0;
                                vec_set_length_us(dst, src, (vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) / 1.3f) * NTSC_FRAME_TIME);
                            } else {
                                u8 *src = pv->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &spA0;
                                vec_set_length_us(dst, src, (vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) / 1.3f) * NTSC_FRAME_TIME);
                            }
                            spA0.f[2] = ballistic_launch_vz(&sp90, &pv->unk_220, 0, vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) * NTSC_FRAME_TIME, -0.003055555746f);
                            spawn_lobbed_projectile_us(&sp90, &spA0, m, 5.0f);
                        }
                    }
                    break;
                case 27:                            /* switch 2 */
                    temp_16_18 = pv->held_moby + 0xF8;
                    { f32 ang = fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y); angle_spring(temp_16_18, ang, &pv->timer, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, 0); }
                    if (((u16) m->state_time >= 0x5BU) && (armed_walker_has_line_of_fire(m) != 0)) {
                        if (m->prev_seq == 0xD) {
                            moby_anim_blend_us(pv->held_moby, 0xA, 0, 10);
                            moby_set_state(m, 0xA, -1);
                        } else {
                            armed_walker_anim_blend(m, 0xA, 0, 10);
                            moby_set_state(m, 0xA, -1);
                        }
                    }
                    break;
                case 9:                             /* switch 2 */
                    armed_walker_anim_blend(m, 6, 0, 10);
                    angle_spring(pv->held_moby + 0xF8, m->rotation.z, &pv->timer, (DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(2.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME, 0);
                    walker_step_facing_point(m, &pv->unk_220);
                    if (((vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) < 14.0f) || (fabs_asm(m->position.z - pv->unk_228) > 3.0f)) && (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < DEG_TO_RAD(30.0f))) {
                        armed_walker_anim_blend(m, 0xA, 0, 10);
                        moby_set_state(m, 0xA, -1);
                    }
                    break;
                case 10:                            /* switch 2 */
                    temp_16_19 = pv->held_moby + 0xF8;
                    { f32 ang = fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y); angle_spring(temp_16_19, ang, &pv->timer, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, 0); }
                    if (anim_frame_reached_us(pv->held_moby, 5.0f) != 0) {
                        moby_point_position_us(pv->held_moby, 0, &sp90);
                        if (fabs_asm(m->position.z - pv->unk_228) < 2.0f) {
                            u8 *src = pv->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &spA0;
                            vec_set_length_us(dst, src, (vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) / 1.3f) * NTSC_FRAME_TIME);
                        } else {
                            u8 *src = pv->held_moby + 0xC0; WalkerThrowerUpdateView *dst = &spA0;
                            vec_set_length_us(dst, src, (vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) / 1.3f) * NTSC_FRAME_TIME);
                        }
                        spA0.f[2] = ballistic_launch_vz(&sp90, &pv->unk_220, 0, vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) * NTSC_FRAME_TIME, -0.003055555746f);
                        spawn_lobbed_projectile_us(&sp90, &spA0, m, 5.0f);
                    }
                    temp_4_8 = pv->held_moby;
                    if (temp_4_8->unk_60 & 2) {
                        if (pv->cuboid_index == 0) {
                            armed_walker_anim_blend(m, 9, 0, 10);
                            moby_set_state(m, 0x1B, 2);
                        } else {
                            moby_anim_blend_us(temp_4_8, 9, 0, 10);
                            moby_set_state(m, 0x1B, 2);
                        }
                        if (pv->unk_314 != -1) {
                            temp_16_22 = &m->position;
                            moby_set_state(m, 0x15, -1);
                            armed_walker_anim_blend(m, 6, 0, 10);
                            temp_17_11 = D_L10_0021D240_003B4458[pv->unk_314];
                            temp_f20_2 = vec_distance_xy_us(temp_16_22, (u8 *)temp_17_11 + 0x10);
                            if (vec_distance_xy_us(temp_16_22, (u8 *)temp_17_11 + (*temp_17_11 * 0x10)) < temp_f20_2) {
                                walker_set_path(m, D_L10_0021D240_003B4458[pv->unk_314], 0, *temp_17_11 - 1);
                            } else {
                                walker_set_path(m, D_L10_0021D240_003B4458[pv->unk_314], *temp_17_11 - 1, 0);
                            }
                            if (pv->unk_324 != 0) {
                                moby_anim_blend_us(pv->held_moby, 9, 0, 10);
                                moby_set_state(m, 0x16, -1);
                            }
                            if (pv->cuboid_index != 0) {
                                if (pv->unk_338 == 0) {
                                    moby_set_state(m, 3, -1);
                                    armed_walker_anim_blend(m, 0xC, 0, 6);
                                    pv->unk_334 = 1;
                                } else {
                                    moby_set_state(m, 0x18, -1);
                                    armed_walker_anim_blend(m, 0xD, 0, 6);
                                    pv->unk_334 = 1;
                                }
                            }
                        }
                    }
                    break;
                case 30:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        pv->reaction.light_hit_share = 2.0f;
                        pv->reaction.heavy_hit_share = 2.0f;
                    }
                    temp_f1 = pv->unk_2F8;
                    if (temp_f1 < 1.0f) {
                        temp_f0_2 = temp_f1 + D_L10_001DE78C_003B4458;
                        pv->unk_2F8 = temp_f0_2;
                        if (temp_f0_2 > 1.0f) {
                            pv->unk_2F8 = 1.0f;
                        }
                        m->scale = (f32) (((struct Hero *)(*(void **)&m->pclass))->unk_20.y * pv->unk_2F8);
                        temp_3_4 = pv->held_moby;
                        temp_3_4->unk_2C = (f32) (((struct Hero *)(((void **)((struct Hero *)(void *)temp_3_4))[0x9]))->unk_20.y * pv->unk_2F8);
                    }
                    ratchet = *(void **)&pv->path_index;
                    if (ratchet != 0) {
                        ratchet->collision = 0;
                    }
                    if (walker_jump_step_us(m, D_L10_001DE794_003B4458, D_L10_001DE798_003B4458, D_L10_001DE79C_003B4458) != 0) {
                        m->anim_speed = 1.0f;
                        ((struct Moby *)(pv->held_moby))->anim_speed = 1.0f;
                        walker_step_in_place(m);
                        pv->reaction.heavy_hit_share = 0.75f;
                        pv->reaction.light_hit_share = 0.2f;
                        if (pv->unk_2F0 != 0) {
                            moby_set_state(m, 0x1F, 5);
                            armed_walker_anim_blend(m, 4, 0, 10);
                        } else {
                            moby_set_state(m, 1, 0);
                            armed_walker_anim_blend(m, 0, 0, 10);
                        }
                    } else {
                        temp_2_9 = pv->held_moby;
                        if (temp_2_9 != 0) {
                            temp_2_9->anim_speed = (f32) m->anim_speed;
                        }
                    }
                    hero_data = *(void **)&pv->path_index;
                    if (hero_data != 0) {
                        hero_data->collision = hero_data->pclass->collision;
                    }
                    break;
                case 31:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        walker_set_params(m, 0.004444444552f, 0.05000000447f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
                    }
                    if (vec_distance_xy_us(&m->position, (pv->pad_300)) > 0.5f) {
                        walker_step_facing_point(m, (pv->pad_300));
                    } else {
                        walker_step(m, (pv->pad_300), pv->unk_2FC);
                    }
                    if (pv->target_valid == 1) {
                        walker_set_params(m, 0.004444444552f, 0.1000000089f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
                        moby_set_state(m, 2, 1);
                        armed_walker_anim_blend(m, 0, 0, 10);
                        pv->give_up_timer = rand_int_us(0x244, 0x258);
                    } else if (vec_distance_xy_us(&m->position, (pv->pad_300)) <= pv->walker.stop_distance) {
                        if (pv->walker.turn_limit < fabs_asm(angle_between_us(m->rotation.z, pv->unk_2FC))) {
                            walker_turn_towards(m, pv->unk_2FC);
                        } else {
                            walker_set_params(m, 0.004444444552f, 0.1000000089f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
                            moby_set_state(m, 1, 0);
                            armed_walker_anim_blend(m, 0, 0, 10);
                        }
                    }
                    break;
                }
            armed_walker_tick(((u8 *)m));
}
/* localdecomp:end func_L10_003B4458 */
