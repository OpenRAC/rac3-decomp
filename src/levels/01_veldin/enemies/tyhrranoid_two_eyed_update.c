#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/01_veldin/enemies/tyhrranoid_two_eyed_update.h"

/* localdecomp:start func_L01_00353EA0 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2A00]; s16 h[0x1500]; u16 uh[0x1500]; s32 i[0xA80]; u32 u[0xA80]; f32 f[0xA80]; u8 *ptr[0xA80]; u128_t q[0x2A0]; } TwoEyedHeroView;
typedef union { u8 b[0x600]; s8 c[0x600]; s16 h[0x300]; u16 uh[0x300]; s32 i[0x180]; u32 u[0x180]; f32 f[0x180]; u8 *ptr[0x180]; u128_t q[0x60]; } TwoEyedMobyView;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_353EA0;

extern TwoEyedHeroView hero;
extern s32 level_current;
extern u8 *moby_array;
extern f32 tyhrranoid_two_eyed_jump_takeoff_frame;
__asm__(".extern D_L01_001DD5B4, 4");
extern f32 tyhrranoid_two_eyed_jump_apex_frame;
__asm__(".extern D_L01_001DD5B8, 4");
extern f32 tyhrranoid_two_eyed_jump_land_frame;
__asm__(".extern D_L01_001DD5BC, 4");
extern f32 tyhrranoid_two_eyed_grow_step;
__asm__(".extern D_L01_001DD5D4, 4");
extern f32 tyhrranoid_two_eyed_jump_drag;
__asm__(".extern D_L01_001DD5DC, 4");
extern f32 tyhrranoid_two_eyed_shot_speed;
__asm__(".extern D_L01_001DD5E0, 4");
extern f32 tyhrranoid_two_eyed_ready_anim_rate;
__asm__(".extern D_L01_001DD5E4, 4");
extern s32 tyhrranoid_two_eyed_burst_shots;
__asm__(".extern D_L01_001DD5E8, 4");
extern void tyhrranoid_two_eyed_death_callback(void *);

extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern f32 vec_length(void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void *moby_spawn(s32, s32);
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void approach_eased(void *, f32, f32, f32, f32, void *);
extern void death_list_add(TwoEyedMobyView *, s32, void *);
extern s32 tyhrranoid_two_eyed_perceive(u8 *);
extern void tyhrranoid_two_eyed_die(void *);
extern void tyhrranoid_two_eyed_remove(u8 *, s32);
extern void tyhrranoid_two_eyed_post_update(TwoEyedMobyView *);
extern void tyhrranoid_two_eyed_drop_in(TwoEyedMobyView *, void *, f32);
extern s32 arc_shot_spawn(void *, void *, void *, s32, s32, f32);
extern f32 moby_anim_frame_number(TwoEyedMobyView *);
extern f32 rand_range_signed(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 ball_damage_pushed_at_joint(TwoEyedMobyView *, f32, f32, f32, s32, s32, s32, s32, s32);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern s32 anim_frame_reached(TwoEyedMobyView *, f32);
extern s32 enemy_knockback_update(TwoEyedMobyView *, void *);
extern void moby_follow_parent(void *, void *);
extern s32 moby_state_entered(TwoEyedMobyView *);
extern s32 moby_substate_entered(TwoEyedMobyView *);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);
extern void nav_goal_update(TwoEyedMobyView *, void *, s32, s32);
extern void nav_goal_set_moby(TwoEyedMobyView *, void *, void *);
extern void nav_goal_set_point(TwoEyedMobyView *, void *, void *);
extern u8 *path_node_nearest(TwoEyedMobyView *, void *, s32, void *);
extern u8 *path_node_next(TwoEyedMobyView *, void *, void *, void *, void *);
extern void walker_step_weaving(TwoEyedMobyView *, void *, f32);
extern void walker_step(TwoEyedMobyView *, void *, f32);
extern s32 walker_step_in_place(TwoEyedMobyView *);
extern s32 walker_step_in_place_yaw(TwoEyedMobyView *, f32);
extern s32 walker_move_by(TwoEyedMobyView *, void *);
extern void walker_turn_towards(TwoEyedMobyView *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(TwoEyedMobyView *, s32);
extern s32 walker_jump_step(TwoEyedMobyView *, f32, f32, f32);

/* Update for the Two-Eyed Tyhrranoid. After perception it runs two switches: the sub-state
   (+0x95) decides when to wake, drop in or change tactics, and the state (+0x20) carries out the
   current action, such as wandering, chasing, path following, shooting and jumping. */
void tyhrranoid_two_eyed_update(TwoEyedMobyView *moby) {
    V4_353EA0 previous_pos, point, delta, step;
    TwoEyedMobyView *pvars;

    pvars = (TwoEyedMobyView *)moby->ptr[0x68 / 4];
    if (tyhrranoid_two_eyed_perceive((u8 *)moby) != 0) {
        tyhrranoid_two_eyed_remove((u8 *)moby, 1);
        return;
    }
    *(u128_t *)&previous_pos = moby->q[1];
    switch (moby->b[0x95]) {
    case 0: {
        u8 *linked_moby = moby_array + (pvars->i[0x344 / 4] << 8);
        if (pvars->i[0x2F8 / 4] != 0) {
            if ((level_current == 1 || level_current == 0x60) && pvars->i[0x360 / 4] == 0) {
                pvars->ptr[0x360 / 4] = moby_spawn(0x1AA2, 0x80);
                moby_follow_parent(pvars->ptr[0x360 / 4], moby);
                pvars->i[0x240 / 4] = pvars->i[0x360 / 4];
            }
            moby->i[0x98 / 4] = ((TwoEyedMobyView *)moby->ptr[0x24 / 4])->i[0x10 / 4];
            tyhrranoid_two_eyed_drop_in(moby, &moby->q[1], pvars->f[0x35C / 4]);
        } else if (moby_is_triggered(linked_moby) != 0) {
            moby_set_state(moby, 7, 1);
            if (moby->b[0x43] != 0x12) {
                moby_anim_blend(moby, 0x12, rand_int(0, 0xA), 0);
            }
        }
        break;
    }
    case 1:
        if (moby_substate_entered(moby) != 0 && pvars->i[0x350 / 4] == 0) {
            pvars->h[0x2F6 / 2] = (rand_int(0, 0x28) * 5 + 2) / 6;
        }
        if (pvars->h[0x234 / 2] == 1 && timer_tick_short(&pvars->h[0x2F6 / 2]) != 0) {
            if (moby->b[0x43] != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 8);
            }
            moby_set_state(moby, 0xB, 3);
            if (pvars->i[0x348 / 4] != -1) {
                moby_set_state(moby, 0xA, -1);
            }
        } else if (pvars->i[0x2F8 / 4] != 0 && timer_tick_short(&pvars->h[0x2F6 / 2]) != 0) {
            moby_set_state(moby, moby->b[0x20], 2);
            pvars->i[0x2F8 / 4] = 0;
            if (pvars->i[0x2F0 / 4] < 0xFA) {
                pvars->i[0x2F0 / 4] = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 2:
        if (pvars->h[0x234 / 2] == 1) {
            if (moby->b[0x43] != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 8);
            }
            moby_set_state(moby, 0xB, 3);
        } else if (pvars->i[0x2F0 / 4] == 0) {
            moby_set_state(moby, moby->b[0x20], 1);
        }
        break;
    case 3:
        if (pvars->h[0x234 / 2] != 1 && moby_substate_entered(moby) == 0 && moby->b[0x20] != 1) {
            moby_set_state(moby, 7, 2);
            if (moby->b[0x43] != 0x12) {
                moby_anim_blend(moby, 0x12, rand_int(0, 0xA), 8);
            }
            pvars->i[0x2F0 / 4] = (rand_int(0x30C, 0x384) * 5 + 2) / 6;
        }
        break;
    case 7: {
        s32 r = enemy_knockback_update(moby, &pvars->b[0x160]);
        if ((r & 1) || (moby->uh[0x96 / 2] >= 0x65 && pvars->f[0x30 / 4] <= 0.0f)) {
            tyhrranoid_two_eyed_die(moby);
            death_list_add(moby, 0, tyhrranoid_two_eyed_death_callback);
            return;
        }
        if (r & 2) {
            if (pvars->h[0x234 / 2] == 1) {
                if (moby->b[0x43] != 0x13) {
                    moby_anim_blend(moby, 0x13, 0, 8);
                }
                moby_set_state(moby, 0xB, 3);
            } else {
                moby_set_state(moby, 9, 2);
                pvars->i[0x2F0 / 4] = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    }

    /* The action for the current state. */
    switch (moby->b[0x20]) {
    case 6:
        if (moby->b[0x60] & 2) {
            moby_set_state(moby, 7, -1);
            if (moby->b[0x43] != 0x12) {
                moby_anim_blend(moby, 0x12, 0, 8);
            }
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            f32 angle = rand_angle();
            f32 r = rand_range(2.0f, 6.0f);
            qzero(&pvars->b[0x330]);
            pvars->f[0x330 / 4] = fast_cos(angle) * r;
            pvars->f[0x334 / 4] = fast_sin(angle) * r;
            vec_add_ab(&pvars->b[0x330], &pvars->b[0x330], &pvars->b[0x320]);
            if (pvars->i[0x34C / 4] != -1 && point_in_shape_group(&pvars->b[0x330], pvars->i[0x34C / 4]) == 0) {
                pvars->q[0x330 / 16] = pvars->q[0x320 / 16];
            }
            pvars->i[0x340 / 4] = rand_int(0x12C, 0x212);
            walker_set_params(moby, 0.0036000002f, 0.030000001f, 0.0018151426f, 0.12566371f);
        }
        walker_step(moby, &pvars->b[0x330], moby->f[0xF8 / 4]);
        angle_approach(&moby->f[0xF8 / 4], fast_atan2(pvars->f[0x330 / 4] - moby->f[0x10 / 4], pvars->f[0x334 / 4] - moby->f[0x14 / 4]),
                          0.0018151426f, 0.0018151426f, 0.03490659f, &pvars->b[0x31C], 0);
        if (vec_distance_xy(&moby->q[1], &pvars->b[0x330]) < 0.75f) {
            f32 angle = rand_angle();
            f32 r = rand_range(2.0f, 6.0f);
            qzero(&pvars->b[0x330]);
            pvars->f[0x330 / 4] = fast_cos(angle) * r;
            pvars->f[0x334 / 4] = fast_sin(angle) * r;
            vec_add_ab(&pvars->b[0x330], &pvars->b[0x330], &pvars->b[0x320]);
            if (pvars->i[0x34C / 4] != -1 && point_in_shape_group(&pvars->b[0x330], pvars->i[0x34C / 4]) == 0) {
                pvars->q[0x330 / 16] = pvars->q[0x320 / 16];
            }
        }
        if (timer_tick(&pvars->b[0x340]) != 0) {
            if (moby->b[0x43] != 0xB) {
                moby_anim_blend(moby, 0xB, 0, 8);
            }
            moby_set_state(moby, 6, -1);
        }
        break;
    case 4:
        if (moby_substate_entered(moby) != 0) {
            pvars->f[0x308 / 4] = moby->f[0x18 / 4];
        }
        if (moby->b[0x42] == 3) {
            f32 t = moby_anim_frame_number(moby);
            if (t > 2.0f && t < 10.0f) {
                vec_set_length(&step, &moby->b[0xC0], 0.0f);
                vec_add_ba(&point, &moby->q[1], &step);
            }
            if (t > 2.0f) {
                approach_eased(&point.z, pvars->f[0x308 / 4] + 1.0f, 0.09375f, 0.15625f, 0.0625f, &pvars->b[0x310]);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&delta, &point, &moby->q[1]);
                walker_move_by(moby, &delta);
                walker_turn_towards(moby, fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4]));
            }
        }
        if (moby->b[0x60] & 2) {
            pvars->i[0x310 / 4] = 0;
            moby_set_state(moby, 5, -1);
            if (moby->b[0x43] != 8) {
                moby_anim_blend(moby, 8, 0, 0);
            }
        }
        break;
    case 5: {
        f32 t = moby_anim_frame_number(moby);
        if (t < 22.0f) {
            vec_set_length(&step, &moby->b[0xC0], 0.0f);
            vec_add_ba(&point, &moby->q[1], &step);
        }
        if (t < 15.0f) {
            walker_turn_towards(moby, fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4]));
            approach_eased(&point.z, raycast_down_height_front(&moby->q[1], 0, 0, 0.5f), 0.050000004f, 0.4166667f, 0.050000004f, &pvars->b[0x310]);
        }
        if (t < 22.0f) {
            vec_sub_ab(&delta, &point, &moby->q[1]);
            walker_move_by(moby, &delta);
        }
        if (moby->b[0x60] & 2) {
            pvars->i[0x310 / 4] = 0;
            moby_set_state(moby, 0xB, -1);
            if (moby->b[0x43] != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 7);
            }
        }
        break;
    }
    case 8:
        if (moby_state_entered(moby) != 0) {
            f32 angle = angle_add(moby->f[0xF8 / 4], rand_range_signed(60.0f, 80.0f) * 0.017453292f);
            f32 r = rand_range(3.0f, 4.0f);
            qzero(&pvars->b[0x300]);
            pvars->f[0x300 / 4] = fast_cos(angle) * r;
            pvars->f[0x304 / 4] = fast_sin(angle) * r;
            vec_add_ab(&pvars->b[0x300], &moby->q[1], &pvars->b[0x300]);
            walker_set_params(moby, 0.0036000002f, 0.030000001f, 0.0018151426f, 0.12566371f);
        }
        walker_step(moby, &pvars->b[0x300], moby->f[0xF8 / 4]);
        angle_approach(&moby->f[0xF8 / 4], fast_atan2(pvars->f[0x300 / 4] - moby->f[0x10 / 4], pvars->f[0x304 / 4] - moby->f[0x14 / 4]),
                          0.0018151426f, 0.0018151426f, 0.03490659f, &pvars->b[0x31C], 0);
        if (vec_distance_xy(&moby->q[1], &pvars->b[0x300]) < 0.75f) {
            f32 angle = angle_add(moby->f[0xF8 / 4], rand_range_signed(60.0f, 80.0f) * 0.017453292f);
            f32 r = rand_range(3.0f, 4.0f);
            qzero(&pvars->b[0x300]);
            pvars->f[0x300 / 4] = fast_cos(angle) * r;
            pvars->f[0x304 / 4] = fast_sin(angle) * r;
            vec_add_ab(&pvars->b[0x300], &moby->q[1], &pvars->b[0x300]);
        }
        if (angle_between(moby->f[0xF8 / 4], fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 1.9198622f
            || hero.f[0x174 / 4] > 0.030000001f) {
            if (moby->b[0x43] != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 5);
            }
            moby_set_state(moby, 0xB, -1);
        }
        break;
    /* Close on the target; switch to aiming once near enough and facing it. */
    case 11: {
        f32 height_gap;
        if (moby_state_entered(moby) != 0) {
            nav_goal_set_moby(moby, pvars->ptr[0x230 / 4], &pvars->b[0x370]);
            walker_set_params(moby, 0.0032000002f, 0.10000001f, 0.010053097f, 0.25132743f);
        }
        height_gap = fabs_asm(moby->f[0x18 / 4] - pvars->f[0x228 / 4]);
        if (pvars->i[0x368 / 4] != 0) {
            walker_turn_towards(moby, fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4]));
        } else {
            nav_goal_update(moby, &pvars->b[0x370], 0, 0);
            walker_step_weaving(moby, &pvars->b[0x370], pvars->f[0x318 / 4]);
        }
        if (vec_distance_xy(&moby->q[1], &pvars->b[0x220]) < 2.5f) {
            if (angle_between(moby->f[0xF8 / 4], fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.34906584f) {
                moby_set_state(moby, 0x10, -1);
                if (moby->b[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, 8);
                }
            }
        }
        if (pvars->i[0x360 / 4] != 0) {
            if (vec_distance_xy(&moby->q[1], &pvars->b[0x220]) < 7.0f) {
                if (angle_between(moby->f[0xF8 / 4], fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.34906584f) {
                    pvars->i[0x364 / 4] = 0;
                    moby_set_state(moby, 0xC, -1);
                    if (moby->b[0x43] != 0xF) {
                        moby_anim_blend(moby, 0xF, 0, 8);
                    }
                }
            }
            if (pvars->i[0x368 / 4] != 0) {
                if (angle_between(moby->f[0xF8 / 4], fast_atan2(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.34906584f) {
                    pvars->i[0x364 / 4] = 0;
                    moby_set_state(moby, 0xC, -1);
                    if (moby->b[0x43] != 0xF) {
                        moby_anim_blend(moby, 0xF, 0, 8);
                    }
                }
            }
        }
        if (height_gap > 5.0f) {
            if (moby->b[0x43] != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 8);
            }
            moby_set_state(moby, 0x17, -1);
        }
        break;
    }
    /* Follow path nodes towards the target. */
    case 23:
        if (moby_state_entered(moby) != 0) {
            u8 *node;
            pvars->i[0x458 / 4] = 0;
            pvars->i[0x454 / 4] = 0;
            node = path_node_nearest(moby, &pvars->b[0x3F0], pvars->i[0x36C / 4], &pvars->b[0x420]);
            pvars->ptr[0x450 / 4] = node;
            *(u128_t *)&point = *(u128_t *)(node + 0x10);
            nav_goal_set_point(moby, &point, &pvars->b[0x370]);
            walker_set_params(moby, 0.0032000002f, 0.10000001f, 0.010053097f, 0.25132743f);
        }
        if (pvars->i[0x458 / 4] == 0) {
            nav_goal_update(moby, &pvars->b[0x370], 0, 0);
            walker_step_weaving(moby, &pvars->b[0x370], pvars->f[0x318 / 4]);
        } else {
            walker_step_weaving(moby, pvars->ptr[0x450 / 4] + 0x10, pvars->f[0x318 / 4]);
        }
        if (vec_distance_xy(&moby->q[1], pvars->ptr[0x450 / 4] + 0x10) <= 1.0f) {
            pvars->i[0x458 / 4] = 1;
            *(u128_t *)&point = pvars->q[0x220 / 16];
            pvars->ptr[0x450 / 4] = path_node_next(moby, pvars->ptr[0x450 / 4], &pvars->b[0x420], &pvars->b[0x454], &point);
            if (pvars->ptr[0x450 / 4] == 0) {
                moby_set_state(moby, 0xB, -1);
                if (moby->b[0x43] != 0x13) {
                    moby_anim_blend(moby, 0x13, 0, 8);
                }
            }
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.2f, 0.030000001f, 0.0018151426f, 0.12566371f);
            moby->f[0x48 / 4] = tyhrranoid_two_eyed_ready_anim_rate;
        }
        if (moby->b[0x60] & 2) {
            moby_set_state(moby, 0xD, -1);
            if (moby->b[0x43] != 0x10) {
                moby_anim_blend(moby, 0x10, 0, 3);
            }
        }
        walker_step_in_place_yaw(moby, fast_atan2(((TwoEyedMobyView *)pvars->ptr[0x230 / 4])->f[0x10 / 4] - moby->f[0x10 / 4],
                                         ((TwoEyedMobyView *)pvars->ptr[0x230 / 4])->f[0x14 / 4] - moby->f[0x14 / 4]));
        break;
    case 13:
        if ((moby->b[0x60] & 2) && tyhrranoid_two_eyed_burst_shots < pvars->i[0x364 / 4]) {
            moby_set_state(moby, 0xE, -1);
            if (moby->b[0x43] != 0x11) {
                moby_anim_blend(moby, 0x11, 0, 8);
            }
        }
        if (anim_frame_reached(moby, 1.0f) != 0 && moby->b[0x42] == 0x10) {
            moby->f[0x48 / 4] = 0.5f;
            pvars->i[0x364 / 4] = pvars->i[0x364 / 4] + 1;
            moby_point_position(pvars->ptr[0x360 / 4], 0, &point);
            if (pvars->ptr[0x230 / 4] != hero.ptr[0x25C0 / 4]) {
                vec_sub_ab(&delta, &pvars->b[0x220], &point);
            } else {
                vec_sub_ab(&delta, &hero.b[0xD0], &point);
                vec_set_length(&delta, &delta, tyhrranoid_two_eyed_shot_speed);
            }
            moby_play_sound(8, 0, moby);
            arc_shot_spawn(pvars->ptr[0x360 / 4], &point, &delta, 0, -1, (f32)pvars->b[0x44]);
        }
        walker_step_in_place(moby);
        break;
    case 14:
        if (moby->b[0x60] & 2) {
            moby_set_state(moby, 0xB, -1);
            if (moby->b[0x43] != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 8);
            }
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0032000002f, 0.10000001f, 0.010053097f, 0.25132743f);
        }
        if (vec_distance_xy(&moby->q[1], &pvars->b[0x220]) < 5.0f) {
            moby_set_state(moby, 0xC, -1);
            if (moby->b[0x43] != 0xF) {
                moby_anim_blend(moby, 0xF, 0, 8);
            }
        }
        if (walker_follow_path_by_index(moby, pvars->i[0x348 / 4]) != 0) {
            if (vec_distance_xy(&moby->q[1], &pvars->b[0x220]) < 5.0f) {
                moby_set_state(moby, 0xC, -1);
                if (moby->b[0x43] != 0xF) {
                    moby_anim_blend(moby, 0xF, 0, 8);
                }
            } else {
                moby_set_state(moby, 0xB, -1);
                if (moby->b[0x43] != 0x13) {
                    moby_anim_blend(moby, 0x13, 0, 8);
                }
            }
        }
        break;
    case 16:
        if (moby_substate_entered(moby) != 0) {
            pvars->f[0x308 / 4] = moby->f[0x18 / 4];
        }
        if (moby->b[0x42] == 3) {
            f32 t = moby_anim_frame_number(moby);
            if (t > 2.0f && t < 10.0f) {
                vec_set_length(&step, &moby->b[0xC0], 0.125f);
                vec_add_ba(&point, &moby->q[1], &step);
            }
            if (t > 2.0f) {
                *(u128_t *)&step = moby->q[1];
                if (pvars->b[0x5F] != 0) {
                    ball_damage_pushed_at_joint(moby, 0.75f, 1.0f, 0.75f, 0, 0x10000, 0, 1, 0);
                } else {
                    ball_damage_pushed_at_joint(moby, 0.75f, 1.0f, 0.75f, 0, 1, 0, 1, 0);
                }
                approach_eased(&point.z, pvars->f[0x308 / 4] + 0.5f, 0.09375f, 0.15625f, 0.0625f, &pvars->b[0x310]);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&delta, &point, &moby->q[1]);
                walker_move_by(moby, &delta);
            } else {
                walker_step_in_place_yaw(moby, moby->f[0xF8 / 4]);
            }
        } else {
            walker_step_in_place_yaw(moby, moby->f[0xF8 / 4]);
        }
        if (moby->b[0x60] & 2) {
            pvars->i[0x310 / 4] = 0;
            moby_set_state(moby, 0x12, -1);
            if (moby->b[0x43] != 4) {
                moby_anim_blend(moby, 4, 0, 0);
            }
        }
        break;
    case 17: {
        f32 t;
        if (moby_state_entered(moby) != 0) {
            pvars->f[0x314 / 4] = 0.083333336f;
        }
        t = moby_anim_frame_number(moby);
        if (t > 15.0f) {
            pvars->f[0x314 / 4] = pvars->f[0x314 / 4] - 0.004f;
        }
        if (t < 22.0f) {
            vec_set_length(&step, &moby->b[0xC0], pvars->f[0x314 / 4]);
            vec_add_ba(&point, &moby->q[1], &step);
        }
        if (t < 15.0f) {
            approach_eased(&point.z, raycast_down_height_front(&moby->q[1], 0, 0, 0.5f), 0.050000004f, 0.4166667f, 0.050000004f, &pvars->b[0x310]);
        }
        if (t < 22.0f) {
            vec_sub_ab(&delta, &point, &moby->q[1]);
            walker_move_by(moby, &delta);
        } else {
            walker_step_in_place_yaw(moby, moby->f[0xF8 / 4]);
        }
        if (moby->b[0x60] & 2) {
            pvars->i[0x310 / 4] = 0;
            moby_set_state(moby, 0x13, -1);
            if (moby->b[0x43] != 0xB) {
                moby_anim_blend(moby, 0xB, 8, 7);
            }
        }
        break;
    }
    case 18: {
        f32 t = moby_anim_frame_number(moby);
        if (t < 7.0f) {
            vec_set_length(&step, &moby->b[0xC0], -0.14285715f);
            vec_add_ba(&point, &moby->q[1], &step);
        }
        if (t < 7.0f) {
            approach_eased(&point.z, raycast_down_height_front(&moby->q[1], 0, 0, 0.5f), 0.023809524f, 0.17857143f, 0.04761905f, &pvars->b[0x310]);
        }
        if (t < 7.0f) {
            vec_sub_ab(&delta, &point, &moby->q[1]);
            walker_move_by(moby, &delta);
        } else {
            walker_step_in_place_yaw(moby, moby->f[0xF8 / 4]);
        }
        if (anim_frame_reached(moby, 10.0f) != 0) {
            pvars->i[0x310 / 4] = 0;
            moby_set_state(moby, 0x14, -1);
            if (moby->b[0x43] != 6) {
                moby_anim_blend(moby, 6, 1, 3);
            }
        }
        break;
    }
    case 20:
        if (moby_state_entered(moby) != 0) {
            pvars->f[0x308 / 4] = moby->f[0x18 / 4];
        }
        if (moby->b[0x42] == 6) {
            f32 t = moby_anim_frame_number(moby);
            if (t > 4.0f && t < 18.0f) {
                vec_set_length(&step, &moby->b[0xC0], -0.071428575f);
                vec_add_ba(&point, &moby->q[1], &step);
            }
            if (t > 4.0f && t < 12.0f) {
                approach_eased(&point.z, pvars->f[0x308 / 4] + 0.75f, 0.09375f, 0.1875f, 0.09375f, &pvars->b[0x310]);
            }
            if (t == 12.0f) {
                pvars->i[0x310 / 4] = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                approach_eased(&point.z, raycast_down_height_front(&moby->q[1], 0, 0, 0.5f), 0.020833334f, 0.25f, 0.1875f, &pvars->b[0x310]);
            }
            if (t > 4.0f && t < 18.0f) {
                vec_sub_ab(&delta, &point, &moby->q[1]);
                walker_move_by(moby, &delta);
            } else {
                walker_step_in_place_yaw(moby, moby->f[0xF8 / 4]);
            }
            if (moby->b[0x60] & 2) {
                moby_set_state(moby, 0xB, -1);
                if (moby->b[0x43] != 0x13) {
                    moby_anim_blend(moby, 0x13, 0, 5);
                }
            }
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            pvars->f[0x308 / 4] = moby->f[0x18 / 4];
        }
        if (moby->b[0x42] == 6) {
            f32 t = moby_anim_frame_number(moby);
            if (t > 4.0f && t < 18.0f) {
                vec_set_length(&step, &moby->b[0xC0], -0.071428575f);
                vec_add_ba(&point, &moby->q[1], &step);
            }
            if (t > 4.0f && t < 12.0f) {
                approach_eased(&point.z, pvars->f[0x308 / 4] + 0.75f, 0.09375f, 0.1875f, 0.09375f, &pvars->b[0x310]);
            }
            if (t == 12.0f) {
                pvars->i[0x310 / 4] = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                moby->f[0x48 / 4] = 0.5f;
                approach_eased(&point.z, raycast_down_height_front(&moby->q[1], 0, 0, 0.5f), 0.0625f, 0.625f, 0.5625f, &pvars->b[0x310]);
            }
            if (t > 4.0f && t < 18.0f) {
                vec_sub_ab(&delta, &point, &moby->q[1]);
                walker_move_by(moby, &delta);
            } else {
                walker_step_in_place_yaw(moby, moby->f[0xF8 / 4]);
            }
            if (moby->b[0x60] & 2) {
                moby->f[0x48 / 4] = 1.0f;
                moby_set_state(moby, 0xB, -1);
                if (moby->b[0x43] != 0x13) {
                    moby_anim_blend(moby, 0x13, 0, 5);
                }
            }
        }
        break;
    case 21:
        walker_step_in_place_yaw(moby, moby->f[0xF8 / 4]);
        if (moby->b[0x60] & 2) {
            moby_set_state(moby, 0xB, -1);
            if (moby->b[0x43] != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 5);
            }
        }
        break;
    case 19:
        if (moby_state_entered(moby) != 0) {
            pvars->h[0x2F6 / 2] = 0;
        }
        walker_step_in_place_yaw(moby, moby->f[0xF8 / 4]);
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 5);
            }
            moby_set_state(moby, 0xB, -1);
        }
        /* falls through */
    case 22:
        if (moby_state_entered(moby) != 0) {
            pvars->h[0x2F6 / 2] = 0;
        }
        walker_step_in_place_yaw(moby, moby->f[0xF8 / 4]);
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 0x12) {
                moby_anim_blend(moby, 0x12, 0, 3);
            }
            moby_set_state(moby, 8, -1);
        }
        break;
    /* In the air after jumping in; restores the collision of what it jumped from. */
    case 25: {
        TwoEyedMobyView *launched_from;
        f32 t;
        if (moby_state_entered(moby) != 0) {
            pvars->f[0x1B8 / 4] = 2.0f;
            pvars->f[0x1BC / 4] = 2.0f;
        }
        if (pvars->f[0x358 / 4] < 1.0f) {
            pvars->f[0x358 / 4] = pvars->f[0x358 / 4] + tyhrranoid_two_eyed_grow_step;
            if (pvars->f[0x358 / 4] > 1.0f) {
                pvars->f[0x358 / 4] = 1.0f;
            }
            moby->f[0x2C / 4] = ((TwoEyedMobyView *)moby->ptr[0x24 / 4])->f[0x24 / 4] * pvars->f[0x358 / 4];
        }
        pvars->f[0x120 / 4] = pvars->f[0x120 / 4] * tyhrranoid_two_eyed_jump_drag;
        t = pvars->f[0x118 / 4];
        pvars->i[0x118 / 4] = 0;
        vec_set_length(&pvars->b[0x110], &pvars->b[0x110], pvars->f[0x120 / 4]);
        pvars->f[0x118 / 4] = t;
        pvars->f[0x9C / 4] = 0.00392f;
        if (0.0f < t) {
            pvars->f[0x9C / 4] = 0.00196f;
        }
        if (pvars->ptr[0x354 / 4] != 0) {
            ((TwoEyedMobyView *)pvars->ptr[0x354 / 4])->i[0x98 / 4] = 0;
        }
        if (walker_jump_step(moby, tyhrranoid_two_eyed_jump_takeoff_frame, tyhrranoid_two_eyed_jump_apex_frame, tyhrranoid_two_eyed_jump_land_frame) != 0) {
            moby->f[0x48 / 4] = 1.0f;
            walker_step_in_place(moby);
            pvars->f[0x9C / 4] = 0.00392f;
            pvars->f[0x1BC / 4] = 0.75f;
            pvars->f[0x1B8 / 4] = 0.2f;
            moby_set_state(moby, 0xB, 3);
            if (moby->b[0x43] != 0x13) {
                moby_anim_blend(moby, 0x13, rand_int(0, 0x14), 0);
            }
        }
        if ((launched_from = (TwoEyedMobyView *)pvars->ptr[0x354 / 4]) != 0) {
            launched_from->i[0x98 / 4] = ((TwoEyedMobyView *)launched_from->ptr[0x24 / 4])->i[0x10 / 4];
        }
        break;
    }
    }
    /* Count frames in which the moby barely moved. */
    vec_sub_ab(&point, &previous_pos, &moby->q[1]);
    if (vec_length(&point) < pvars->f[0x98 / 4] * 0.5f) {
        pvars->i[0x3B0 / 4]++;
    }
    tyhrranoid_two_eyed_post_update(moby);
}
/* localdecomp:end func_L01_00353EA0 */

/* localdecomp:start func_L01_00355D88 */
extern s32 tyhrranoid_two_eyed_init(void *);
extern void tyhrranoid_two_eyed_die(void *);
extern void tyhrranoid_group_alert(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern void enemy_infection_update(void *, void *, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 camera_transform[];
extern s32 D_001DD61C_sda;
__asm__(".extern D_001DD61C_sda, 4");
/* Perception and damage for the Two-Eyed Tyhrranoid, run first in its update: initializes it in
   state 0, takes hits, alerts its group, joins the team roster and searches for a target (team
   depends on whether it is infected). Returns 1 when the update should stop, on initialisation
   failure or death. */
s32 tyhrranoid_two_eyed_perceive(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        if (tyhrranoid_two_eyed_init(moby) != 0) return 1;
    }
    if (pvars[0x3e] == 2) goto L68;
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_transform, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6f] = 0x16;
        }
    }
    if (*(s32 *)(pvars + 0x360) != 0) moby_attach_to_joint(moby, *(s32 *)(pvars + 0x360), 1, D_001DD61C_sda);
    enemy_infection_update(moby, pvars + 0x30, 0);
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) tyhrranoid_group_alert(moby);
    if (pvars[0x5e] != 0) {
L68:
        tyhrranoid_two_eyed_die(moby);
        return 1;
    }
    if (pvars[0x5f] != 0) {
        if ((*(unsigned long *)(moby + 0x30) & 0x104100000000ul) != 0x4100000000ul || *(s32 *)(moby + 0x98) != 0) {
            if (0.0f < *(f32 *)(pvars + 0x30)) enemy_roster_add(moby, 5);
        }
        if (moby[0x95] == 1) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2E0), *(f32 *)(pvars + 0x2E4), pvars + 0x320, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2E8), *(f32 *)(pvars + 0x2EC), pvars + 0x320, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        if ((*(unsigned long *)(moby + 0x30) & 0x104100000000ul) != 0x4100000000ul || *(s32 *)(moby + 0x98) != 0) {
            if (0.0f < *(f32 *)(pvars + 0x30)) enemy_roster_add(moby, 3);
        }
        if (moby[0x95] == 1 || moby[0x95] == 4) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2E0), *(f32 *)(pvars + 0x2E4), pvars + 0x320, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2E8), *(f32 *)(pvars + 0x2EC), pvars + 0x320, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00355D88 */

/* localdecomp:start func_L01_00356050 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_356050;
typedef struct { void (*fn0)(void *); } Vt_356050;
extern s32 func_00443948(s32);
extern s32 func_00443978(s32, s32);
extern f32 rand_range_signed(f32, f32);
extern void path_node_collect(void *, void *, s32, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void *class_vtable_get_kind0(s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);

extern s32 level_current;
extern u8 *moby_array_sda;
__asm__(".extern D_001E001C_sda, 4");

/* Initializes a Two-Eyed Tyhrranoid: walker, hit reaction and health settings, then its starting
   state (dropped by a class interface, hidden, tied to a linked moby or idle), and on levels 1
   and 0x60 spawns its gun. Returns 0. */
s32 tyhrranoid_two_eyed_init(void *arg) {
    u8 *moby = arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 one;
    s32 skip_gun;
    s32 level;
    f32 full, half;
    Vt_356050 *iface;
    if (func_00443948(2)) *(u16 *)(moby + 0x34) |= 0x8000;
    one = 1;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    *(V4_356050 *)(pvars + 0x300) = *(V4_356050 *)(moby + 0x10);
    *(V4_356050 *)(pvars + 0x320) = *(V4_356050 *)(moby + 0x10);
    *(f32 *)(pvars + 0x318) = rand_range_signed(0.0f, 20.0f) * 0.01745329238474369f;
    path_node_collect(moby, pvars + 0x3F0, 12, pvars + 0x36C);
    pvars[0x1D7] = one;
    pvars[0x170] = 0x1B;
    pvars[0x1A8] = 7;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x19C) = 0.15000000596046448f;
    if (func_00443948(2)) {
        pvars[0x1D3] = 0x11;
        pvars[0x1D2] = 0xB;
        pvars[0x176] = 0;
    } else {
        pvars[0x176] = one;
        pvars[0x1D3] = 0x13;
        pvars[0x1D2] = 0xA;
    }
    *(f32 *)(pvars + 0x17C) = 0.30000001192092896f;
    *(f32 *)(pvars + 0x180) = 0.020000001415610313f;
    *(f32 *)(pvars + 0x184) = 0.010000000707805157f;
    *(f32 *)(pvars + 0x188) = 0.014000000432133675f;
    *(f32 *)(pvars + 0x18C) = 0.000800000037997961f;
    pvars[0x1DB] = 0xFF;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    pvars[0x1DA] = 0;
    full = 1.0f;
    half = 0.5f;
    *(f32 *)(pvars + 0x1A0) = *(f32 *)(moby + 0x18) - 10.0f;
    *(f32 *)(pvars + 0x70) = 0.44999998807907104f;
    *(f32 *)(pvars + 0x74) = 0.25f;
    *(f32 *)(pvars + 0x80) = 1.3089969158172607f;
    *(f32 *)(pvars + 0xA0) = 0.3490658402442932f;
    *(f32 *)(pvars + 0x9C) = 0.0020000000949949026f;
    *(f32 *)(pvars + 0x78) = half;
    *(f32 *)(pvars + 0x7C) = full;
    *(f32 *)(pvars + 0x210) = full;
    walker_set_params(moby, 0.003200000151991844f, 0.10000000894069672f, 0.005026548635214567f, 0.12566371262073517f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(f32 *)(pvars + 0x30) = full;
        *(s16 *)(pvars + 0x34) = 1;
    }
    *(f32 *)(pvars + 0x40) = half;
    skip_gun = 0;
    pvars[0x38] = 0;
    pvars[0x39] = 1;
    pvars[0x3E] = 1;
    pvars[0x5E] = 0;
    pvars[0x5F] = 0;
    *(s32 *)(pvars + 0x2F0) = 0;
    *(s16 *)(pvars + 0x2F4) = 0;
    *(s32 *)(pvars + 0x2F8) = 0;
    *(s32 *)(pvars + 0x340) = 0;
    *(s32 *)(pvars + 0x35C) = 0;
    if (*(s32 *)(pvars + 0x250) > 0) {
        iface = class_vtable_get_kind0(0x19E1, 0x6C);
        *(s32 *)(pvars + 0x250) = -1;
        skip_gun = 1;
        if (moby[0x43] != 5) moby_anim_blend(moby, 5, 0, 0);
        pvars[0x25E] = 0x1A;
        pvars[0x25F] = 6;
        iface->fn0(moby);
    } else if (*(s32 *)(pvars + 0x350) != 0) {
        moby_set_state(moby, 0x18, 5);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
        if (*(u8 **)(pvars + 0x360) != 0) {
            *(u16 *)(*(u8 **)(pvars + 0x360) + 0x34) |= 0x41;
            *(u16 *)(*(u8 **)(pvars + 0x360) + 0x34) &= 0xEFFF;
            *(s32 *)(*(u8 **)(pvars + 0x360) + 0x98) = 0;
            moby_sounds_stop(*(u8 **)(pvars + 0x360), 1);
        } else {
        }
    } else {
        s32 linked_index = *(s32 *)(pvars + 0x344);
        if (linked_index != -1) {
            s32 linked_class = *(s16 *)(moby_array_sda + (linked_index << 8) + 0xAA);
            if (linked_class == 0x19B1 || linked_class == 0x1AB4) skip_gun = 1;
            moby_set_state(moby, 3, 0);
            if (moby[0x43] != 5) {
                moby_anim_blend(moby, 5, func_00443978(0, 5), 0);
            } else {
            }
        } else {
            moby_set_state(moby, 7, 1);
            if (moby[0x43] != 0x12) {
                moby_anim_blend(moby, 0x12, func_00443978(0, 10), 0);
            }
        }
    }
    level = level_current;
    if ((level == 1 || level == 0x60) && skip_gun == 0) {
        void *gun = moby_spawn(0x1AA2, 0x80);
        *(void **)(pvars + 0x360) = gun;
        moby_follow_parent(gun, moby);
        *(void **)(pvars + 0x240) = *(void **)(pvars + 0x360);
    }
    return 0;
}
/* localdecomp:end func_L01_00356050 */

/* localdecomp:start func_L01_003564D0 */
typedef struct {
    void (*fn0)(void *);
    void (*fn1)(void *);
} Vt_003564D0;

extern void *class_vtable_get_kind0(s32, s32);
extern void moby_remove(void *);

/* Removes the Tyhrranoid and its gun. When pvars +0x250 is set it goes through the class 0x19E1
   interface instead of removing the moby directly, and a non-zero second argument calls that
   interface's second hook too. */
void tyhrranoid_two_eyed_remove(u8 *moby, s32 a1) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (*(void **)(pvars + 0x360) != 0) {
        moby_remove(*(void **)(pvars + 0x360));
        *(void **)(pvars + 0x360) = 0;
        *(s32 *)(pvars + 0x240) = 0;
    }
    if (*(s32 *)(pvars + 0x250) != 0) {
        Vt_003564D0 *iface = class_vtable_get_kind0(6625, 108);
        iface->fn0(moby);
        if (a1 != 0) {
            iface->fn1(moby);
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003564D0 */
