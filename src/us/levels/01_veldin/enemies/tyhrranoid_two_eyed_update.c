#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00353EA0 (src/levels/01_veldin/L01_00353EA0.c). */
#include "common.h"

/* localdecomp:start func_L01_00353358 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2A00]; s16 h[0x1500]; u16 uh[0x1500]; s32 i[0xA80]; u32 u[0xA80]; f32 f[0xA80]; u8 *ptr[0xA80]; u128_t q[0x2A0]; } TwoEyedHeroView;
typedef union { u8 b[0x600]; s8 c[0x600]; s16 h[0x300]; u16 uh[0x300]; s32 i[0x180]; u32 u[0x180]; f32 f[0x180]; u8 *ptr[0x180]; u128_t q[0x60]; } TwoEyedMobyView;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_353EA0;

extern TwoEyedHeroView hero_us;
extern s32 level_current_us;
extern u8 *moby_array_base_veldin_us;
extern f32 tyhrranoid_two_eyed_jump_takeoff_frame_us;
__asm__(".extern D_L01_001DD5F4, 4");
extern f32 tyhrranoid_two_eyed_jump_apex_frame_us;
__asm__(".extern D_L01_001DD5F8, 4");
extern f32 tyhrranoid_two_eyed_jump_land_frame_us;
__asm__(".extern D_L01_001DD5FC, 4");
extern f32 tyhrranoid_two_eyed_grow_step_us;
__asm__(".extern D_L01_001DD614, 4");
extern f32 tyhrranoid_two_eyed_jump_drag_us;
__asm__(".extern D_L01_001DD61C, 4");
extern f32 tyhrranoid_two_eyed_shot_speed_us;
__asm__(".extern D_L01_001DD620, 4");
extern f32 tyhrranoid_two_eyed_ready_anim_rate_us;
__asm__(".extern D_L01_001DD624, 4");
extern s32 tyhrranoid_two_eyed_burst_shots_us;
__asm__(".extern D_L01_001DD628, 4");
extern void tyhrranoid_two_eyed_death_callback(void *);

extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E2A8(void);
extern s32 func_00388398(void *);
extern s32 func_003883C8(void *);
extern f32 func_00388770(void *);
extern f32 func_00388800(void *, void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00389468(f32, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern void *func_003BCFB0(s32, s32);
extern void func_003BDA38(void *, s32, void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern void func_003BEC60(void *, f32, f32, f32, f32, void *);
extern void death_list_add(TwoEyedMobyView *, s32, void *);
extern s32 tyhrranoid_two_eyed_perceive(u8 *);
extern void tyhrranoid_two_eyed_die(void *);
extern void tyhrranoid_two_eyed_remove(u8 *, s32);
extern void tyhrranoid_two_eyed_post_update(TwoEyedMobyView *);
extern void tyhrranoid_two_eyed_drop_in(TwoEyedMobyView *, void *, f32);
extern s32 arc_shot_spawn_us(void *, void *, void *, s32, s32, f32);
extern f32 moby_anim_frame_number(TwoEyedMobyView *);
extern f32 rand_range_signed(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 ball_damage_pushed_at_joint(TwoEyedMobyView *, f32, f32, f32, s32, s32, s32, s32, s32);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern s32 anim_frame_reached_us(TwoEyedMobyView *, f32);
extern s32 enemy_knockback_update(TwoEyedMobyView *, void *);
extern void moby_follow_parent(void *, void *);
extern s32 moby_state_entered(TwoEyedMobyView *);
extern s32 moby_substate_entered(TwoEyedMobyView *);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);
extern void nav_goal_update_us(TwoEyedMobyView *, void *, s32, s32);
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

void tyhrranoid_two_eyed_update_us(TwoEyedMobyView *m) {
    V4_353EA0 s0, s10, s20, s30;
    TwoEyedMobyView *pv;

    pv = (TwoEyedMobyView *)m->ptr[0x68 / 4];
    if (tyhrranoid_two_eyed_perceive((u8 *)m) != 0) {
        tyhrranoid_two_eyed_remove((u8 *)m, 1);
        return;
    }
    *(u128_t *)&s0 = m->q[1];
    switch (m->b[0x95]) {
    case 0: {
        u8 *e = moby_array_base_veldin_us + (pv->i[0x344 / 4] << 8);
        if (pv->i[0x2F8 / 4] != 0) {
            if ((level_current_us == 1 || level_current_us == 0x60) && pv->i[0x360 / 4] == 0) {
                pv->ptr[0x360 / 4] = func_003BCFB0(0x1AA2, 0x80);
                moby_follow_parent(pv->ptr[0x360 / 4], m);
                pv->i[0x240 / 4] = pv->i[0x360 / 4];
            }
            m->i[0x98 / 4] = ((TwoEyedMobyView *)m->ptr[0x24 / 4])->i[0x10 / 4];
            tyhrranoid_two_eyed_drop_in(m, &m->q[1], pv->f[0x35C / 4]);
        } else if (moby_is_triggered(e) != 0) {
            moby_set_state(m, 7, 1);
            if (m->b[0x43] != 0x12) {
                func_003BE4F0(m, 0x12, func_0037E208(0, 0xA), 0);
            }
        }
        break;
    }
    case 1:
        if (moby_substate_entered(m) != 0 && pv->i[0x350 / 4] == 0) {
            pv->h[0x2F6 / 2] = func_0037E208(0, 0x28);
        }
        if (pv->h[0x234 / 2] == 1 && func_003883C8(&pv->h[0x2F6 / 2]) != 0) {
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 10);
            }
            moby_set_state(m, 0xB, 3);
            if (pv->i[0x348 / 4] != -1) {
                moby_set_state(m, 0xA, -1);
            }
        } else if (pv->i[0x2F8 / 4] != 0 && func_003883C8(&pv->h[0x2F6 / 2]) != 0) {
            moby_set_state(m, m->b[0x20], 2);
            pv->i[0x2F8 / 4] = 0;
            if (pv->i[0x2F0 / 4] < 300) {
                pv->i[0x2F0 / 4] = func_0037E208(0x1E0, 0x258);
            }
        }
        break;
    case 2:
        if (pv->h[0x234 / 2] == 1) {
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 10);
            }
            moby_set_state(m, 0xB, 3);
        } else if (pv->i[0x2F0 / 4] == 0) {
            moby_set_state(m, m->b[0x20], 1);
        }
        break;
    case 3:
        if (pv->h[0x234 / 2] != 1 && moby_substate_entered(m) == 0 && m->b[0x20] != 1) {
            moby_set_state(m, 7, 2);
            if (m->b[0x43] != 0x12) {
                func_003BE4F0(m, 0x12, func_0037E208(0, 0xA), 10);
            }
            pv->i[0x2F0 / 4] = func_0037E208(0x30C, 0x384);
        }
        break;
    case 7: {
        s32 r = enemy_knockback_update(m, &pv->b[0x160]);
        if ((r & 1) || (m->uh[0x96 / 2] >= 121 && pv->f[0x30 / 4] <= 0.0f)) {
            tyhrranoid_two_eyed_die(m);
            death_list_add(m, 0, tyhrranoid_two_eyed_death_callback);
            return;
        }
        if (r & 2) {
            if (pv->h[0x234 / 2] == 1) {
                if (m->b[0x43] != 0x13) {
                    func_003BE4F0(m, 0x13, 0, 10);
                }
                moby_set_state(m, 0xB, 3);
            } else {
                moby_set_state(m, 9, 2);
                pv->i[0x2F0 / 4] = func_0037E208(0x244, 0x258);
            }
        }
        break;
    }
    }

    switch (m->b[0x20]) {
    case 6:
        if (m->b[0x60] & 2) {
            moby_set_state(m, 7, -1);
            if (m->b[0x43] != 0x12) {
                func_003BE4F0(m, 0x12, 0, 10);
            }
        }
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            f32 a = func_0037E2A8();
            f32 r = func_0037E250(2.0f, 6.0f);
            qzero(&pv->b[0x330]);
            pv->f[0x330 / 4] = func_00388960(a) * r;
            pv->f[0x334 / 4] = func_00388978(a) * r;
            vec_add_ab(&pv->b[0x330], &pv->b[0x330], &pv->b[0x320]);
            if (pv->i[0x34C / 4] != -1 && point_in_shape_group(&pv->b[0x330], pv->i[0x34C / 4]) == 0) {
                pv->q[0x330 / 16] = pv->q[0x320 / 16];
            }
            pv->i[0x340 / 4] = func_0037E208(0x12C, 0x212);
            walker_set_params(m, 0.00249999994f, 0.0250000022f, 0.00126051565f, 0.104719765f);
        }
        walker_step(m, &pv->b[0x330], m->f[0xF8 / 4]);
        angle_approach(&m->f[0xF8 / 4], func_00388A28(pv->f[0x330 / 4] - m->f[0x10 / 4], pv->f[0x334 / 4] - m->f[0x14 / 4]),
                          0.00126051565f, 0.00126051565f, 0.0290888231f, &pv->b[0x31C], 0);
        if (func_00388800(&m->q[1], &pv->b[0x330]) < 0.75f) {
            f32 a = func_0037E2A8();
            f32 r = func_0037E250(2.0f, 6.0f);
            qzero(&pv->b[0x330]);
            pv->f[0x330 / 4] = func_00388960(a) * r;
            pv->f[0x334 / 4] = func_00388978(a) * r;
            vec_add_ab(&pv->b[0x330], &pv->b[0x330], &pv->b[0x320]);
            if (pv->i[0x34C / 4] != -1 && point_in_shape_group(&pv->b[0x330], pv->i[0x34C / 4]) == 0) {
                pv->q[0x330 / 16] = pv->q[0x320 / 16];
            }
        }
        if (func_00388398(&pv->b[0x340]) != 0) {
            if (m->b[0x43] != 0xB) {
                func_003BE4F0(m, 0xB, 0, 10);
            }
            moby_set_state(m, 6, -1);
        }
        break;
    case 4:
        if (moby_substate_entered(m) != 0) {
            pv->f[0x308 / 4] = m->f[0x18 / 4];
        }
        if (m->b[0x42] == 3) {
            f32 t = moby_anim_frame_number(m);
            if (t > 2.0f && t < 10.0f) {
                func_00388830(&s30, &m->b[0xC0], 0.0f);
                vec_add_ba(&s10, &m->q[1], &s30);
            }
            if (t > 2.0f) {
                func_003BEC60(&s10.z, pv->f[0x308 / 4] + 1.0f, 0.09375f, 0.15625f, 0.0625f, &pv->b[0x310]);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&s20, &s10, &m->q[1]);
                walker_move_by(m, &s20);
                walker_turn_towards(m, func_00388A28(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4]));
            }
        }
        if (m->b[0x60] & 2) {
            pv->i[0x310 / 4] = 0;
            moby_set_state(m, 5, -1);
            if (m->b[0x43] != 8) {
                func_003BE4F0(m, 8, 0, 0);
            }
        }
        break;
    case 5: {
        f32 t = moby_anim_frame_number(m);
        if (t < 22.0f) {
            func_00388830(&s30, &m->b[0xC0], 0.0f);
            vec_add_ba(&s10, &m->q[1], &s30);
        }
        if (t < 15.0f) {
            walker_turn_towards(m, func_00388A28(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4]));
            func_003BEC60(&s10.z, func_003BE7F0(&m->q[1], 0, 0, 0.5f), 0.050000004f, 0.4166667f, 0.050000004f, &pv->b[0x310]);
        }
        if (t < 22.0f) {
            vec_sub_ab(&s20, &s10, &m->q[1]);
            walker_move_by(m, &s20);
        }
        if (m->b[0x60] & 2) {
            pv->i[0x310 / 4] = 0;
            moby_set_state(m, 0xB, -1);
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 8);
            }
        }
        break;
    }
    case 8:
        if (moby_state_entered(m) != 0) {
            f32 a = func_00389380(m->f[0xF8 / 4], rand_range_signed(60.0f, 80.0f) * 0.017453292f);
            f32 r = func_0037E250(3.0f, 4.0f);
            qzero(&pv->b[0x300]);
            pv->f[0x300 / 4] = func_00388960(a) * r;
            pv->f[0x304 / 4] = func_00388978(a) * r;
            vec_add_ab(&pv->b[0x300], &m->q[1], &pv->b[0x300]);
            walker_set_params(m, 0.00249999994f, 0.0250000022f, 0.00126051565f, 0.104719765f);
        }
        walker_step(m, &pv->b[0x300], m->f[0xF8 / 4]);
        angle_approach(&m->f[0xF8 / 4], func_00388A28(pv->f[0x300 / 4] - m->f[0x10 / 4], pv->f[0x304 / 4] - m->f[0x14 / 4]),
                          0.00126051565f, 0.00126051565f, 0.0290888231f, &pv->b[0x31C], 0);
        if (func_00388800(&m->q[1], &pv->b[0x300]) < 0.75f) {
            f32 a = func_00389380(m->f[0xF8 / 4], rand_range_signed(60.0f, 80.0f) * 0.017453292f);
            f32 r = func_0037E250(3.0f, 4.0f);
            qzero(&pv->b[0x300]);
            pv->f[0x300 / 4] = func_00388960(a) * r;
            pv->f[0x304 / 4] = func_00388978(a) * r;
            vec_add_ab(&pv->b[0x300], &m->q[1], &pv->b[0x300]);
        }
        if (func_00389468(m->f[0xF8 / 4], func_00388A28(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4])) < 1.9198622f
            || hero_us.f[0x174 / 4] > 0.0250000022f) {
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 6);
            }
            moby_set_state(m, 0xB, -1);
        }
        break;
    case 11: {
        f32 d;
        if (moby_state_entered(m) != 0) {
            nav_goal_set_moby(m, pv->ptr[0x230 / 4], &pv->b[0x370]);
            walker_set_params(m, 0.00222222228f, 0.0833333358f, 0.00698131742f, 0.209439531f);
        }
        d = fabs_asm(m->f[0x18 / 4] - pv->f[0x228 / 4]);
        if (pv->i[0x368 / 4] != 0) {
            walker_turn_towards(m, func_00388A28(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4]));
        } else {
            nav_goal_update_us(m, &pv->b[0x370], 0, 0);
            walker_step_weaving(m, &pv->b[0x370], pv->f[0x318 / 4]);
        }
        if (func_00388800(&m->q[1], &pv->b[0x220]) < 2.5f) {
            if (func_00389468(m->f[0xF8 / 4], func_00388A28(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4])) < 0.34906584f) {
                moby_set_state(m, 0x10, -1);
                if (m->b[0x43] != 3) {
                    func_003BE4F0(m, 3, 0, 10);
                }
            }
        }
        if (pv->i[0x360 / 4] != 0) {
            if (func_00388800(&m->q[1], &pv->b[0x220]) < 7.0f) {
                if (func_00389468(m->f[0xF8 / 4], func_00388A28(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4])) < 0.34906584f) {
                    pv->i[0x364 / 4] = 0;
                    moby_set_state(m, 0xC, -1);
                    if (m->b[0x43] != 0xF) {
                        func_003BE4F0(m, 0xF, 0, 10);
                    }
                }
            }
            if (pv->i[0x368 / 4] != 0) {
                if (func_00389468(m->f[0xF8 / 4], func_00388A28(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4])) < 0.34906584f) {
                    pv->i[0x364 / 4] = 0;
                    moby_set_state(m, 0xC, -1);
                    if (m->b[0x43] != 0xF) {
                        func_003BE4F0(m, 0xF, 0, 10);
                    }
                }
            }
        }
        if (d > 5.0f) {
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 10);
            }
            moby_set_state(m, 0x17, -1);
        }
        break;
    }
    case 23:
        if (moby_state_entered(m) != 0) {
            u8 *n;
            pv->i[0x458 / 4] = 0;
            pv->i[0x454 / 4] = 0;
            n = path_node_nearest(m, &pv->b[0x3F0], pv->i[0x36C / 4], &pv->b[0x420]);
            pv->ptr[0x450 / 4] = n;
            *(u128_t *)&s10 = *(u128_t *)(n + 0x10);
            nav_goal_set_point(m, &s10, &pv->b[0x370]);
            walker_set_params(m, 0.00222222228f, 0.0833333358f, 0.00698131742f, 0.209439531f);
        }
        if (pv->i[0x458 / 4] == 0) {
            nav_goal_update_us(m, &pv->b[0x370], 0, 0);
            walker_step_weaving(m, &pv->b[0x370], pv->f[0x318 / 4]);
        } else {
            walker_step_weaving(m, pv->ptr[0x450 / 4] + 0x10, pv->f[0x318 / 4]);
        }
        if (func_00388800(&m->q[1], pv->ptr[0x450 / 4] + 0x10) <= 1.0f) {
            pv->i[0x458 / 4] = 1;
            *(u128_t *)&s10 = pv->q[0x220 / 16];
            pv->ptr[0x450 / 4] = path_node_next(m, pv->ptr[0x450 / 4], &pv->b[0x420], &pv->b[0x454], &s10);
            if (pv->ptr[0x450 / 4] == 0) {
                moby_set_state(m, 0xB, -1);
                if (m->b[0x43] != 0x13) {
                    func_003BE4F0(m, 0x13, 0, 10);
                }
            }
        }
        break;
    case 12:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.138888896f, 0.0250000022f, 0.00126051565f, 0.104719765f);
            m->f[0x48 / 4] = tyhrranoid_two_eyed_ready_anim_rate_us;
        }
        if (m->b[0x60] & 2) {
            moby_set_state(m, 0xD, -1);
            if (m->b[0x43] != 0x10) {
                func_003BE4F0(m, 0x10, 0, 4);
            }
        }
        walker_step_in_place_yaw(m, func_00388A28(((TwoEyedMobyView *)pv->ptr[0x230 / 4])->f[0x10 / 4] - m->f[0x10 / 4],
                                         ((TwoEyedMobyView *)pv->ptr[0x230 / 4])->f[0x14 / 4] - m->f[0x14 / 4]));
        break;
    case 13:
        if ((m->b[0x60] & 2) && tyhrranoid_two_eyed_burst_shots_us < pv->i[0x364 / 4]) {
            moby_set_state(m, 0xE, -1);
            if (m->b[0x43] != 0x11) {
                func_003BE4F0(m, 0x11, 0, 10);
            }
        }
        if (anim_frame_reached_us(m, 1.0f) != 0 && m->b[0x42] == 0x10) {
            m->f[0x48 / 4] = 0.5f;
            pv->i[0x364 / 4] = pv->i[0x364 / 4] + 1;
            func_003BDA38(pv->ptr[0x360 / 4], 0, &s10);
            if (pv->ptr[0x230 / 4] != hero_us.ptr[0x25C0 / 4]) {
                vec_sub_ab(&s20, &pv->b[0x220], &s10);
            } else {
                vec_sub_ab(&s20, &hero_us.b[0xD0], &s10);
                func_00388830(&s20, &s20, tyhrranoid_two_eyed_shot_speed_us);
            }
            func_0039FE80(8, 0, m);
            arc_shot_spawn_us(pv->ptr[0x360 / 4], &s10, &s20, 0, -1, (f32)pv->b[0x44]);
        }
        walker_step_in_place(m);
        break;
    case 14:
        if (m->b[0x60] & 2) {
            moby_set_state(m, 0xB, -1);
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 10);
            }
        }
        break;
    case 10:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00222222228f, 0.0833333358f, 0.00698131742f, 0.209439531f);
        }
        if (func_00388800(&m->q[1], &pv->b[0x220]) < 5.0f) {
            moby_set_state(m, 0xC, -1);
            if (m->b[0x43] != 0xF) {
                func_003BE4F0(m, 0xF, 0, 10);
            }
        }
        if (walker_follow_path_by_index(m, pv->i[0x348 / 4]) != 0) {
            if (func_00388800(&m->q[1], &pv->b[0x220]) < 5.0f) {
                moby_set_state(m, 0xC, -1);
                if (m->b[0x43] != 0xF) {
                    func_003BE4F0(m, 0xF, 0, 10);
                }
            } else {
                moby_set_state(m, 0xB, -1);
                if (m->b[0x43] != 0x13) {
                    func_003BE4F0(m, 0x13, 0, 10);
                }
            }
        }
        break;
    case 16:
        if (moby_substate_entered(m) != 0) {
            pv->f[0x308 / 4] = m->f[0x18 / 4];
        }
        if (m->b[0x42] == 3) {
            f32 t = moby_anim_frame_number(m);
            if (t > 2.0f && t < 10.0f) {
                func_00388830(&s30, &m->b[0xC0], 0.125f);
                vec_add_ba(&s10, &m->q[1], &s30);
            }
            if (t > 2.0f) {
                *(u128_t *)&s30 = m->q[1];
                if (pv->b[0x5F] != 0) {
                    ball_damage_pushed_at_joint(m, 0.75f, 1.0f, 0.75f, 0, 0x10000, 0, 1, 0);
                } else {
                    ball_damage_pushed_at_joint(m, 0.75f, 1.0f, 0.75f, 0, 1, 0, 1, 0);
                }
                func_003BEC60(&s10.z, pv->f[0x308 / 4] + 0.5f, 0.09375f, 0.15625f, 0.0625f, &pv->b[0x310]);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&s20, &s10, &m->q[1]);
                walker_move_by(m, &s20);
            } else {
                walker_step_in_place_yaw(m, m->f[0xF8 / 4]);
            }
        } else {
            walker_step_in_place_yaw(m, m->f[0xF8 / 4]);
        }
        if (m->b[0x60] & 2) {
            pv->i[0x310 / 4] = 0;
            moby_set_state(m, 0x12, -1);
            if (m->b[0x43] != 4) {
                func_003BE4F0(m, 4, 0, 0);
            }
        }
        break;
    case 17: {
        f32 t;
        if (moby_state_entered(m) != 0) {
            pv->f[0x314 / 4] = 0.083333336f;
        }
        t = moby_anim_frame_number(m);
        if (t > 15.0f) {
            pv->f[0x314 / 4] = pv->f[0x314 / 4] - 0.004f;
        }
        if (t < 22.0f) {
            func_00388830(&s30, &m->b[0xC0], pv->f[0x314 / 4]);
            vec_add_ba(&s10, &m->q[1], &s30);
        }
        if (t < 15.0f) {
            func_003BEC60(&s10.z, func_003BE7F0(&m->q[1], 0, 0, 0.5f), 0.050000004f, 0.4166667f, 0.050000004f, &pv->b[0x310]);
        }
        if (t < 22.0f) {
            vec_sub_ab(&s20, &s10, &m->q[1]);
            walker_move_by(m, &s20);
        } else {
            walker_step_in_place_yaw(m, m->f[0xF8 / 4]);
        }
        if (m->b[0x60] & 2) {
            pv->i[0x310 / 4] = 0;
            moby_set_state(m, 0x13, -1);
            if (m->b[0x43] != 0xB) {
                func_003BE4F0(m, 0xB, 8, 8);
            }
        }
        break;
    }
    case 18: {
        f32 t = moby_anim_frame_number(m);
        if (t < 7.0f) {
            func_00388830(&s30, &m->b[0xC0], -0.14285715f);
            vec_add_ba(&s10, &m->q[1], &s30);
        }
        if (t < 7.0f) {
            func_003BEC60(&s10.z, func_003BE7F0(&m->q[1], 0, 0, 0.5f), 0.023809524f, 0.17857143f, 0.04761905f, &pv->b[0x310]);
        }
        if (t < 7.0f) {
            vec_sub_ab(&s20, &s10, &m->q[1]);
            walker_move_by(m, &s20);
        } else {
            walker_step_in_place_yaw(m, m->f[0xF8 / 4]);
        }
        if (anim_frame_reached_us(m, 10.0f) != 0) {
            pv->i[0x310 / 4] = 0;
            moby_set_state(m, 0x14, -1);
            if (m->b[0x43] != 6) {
                func_003BE4F0(m, 6, 1, 4);
            }
        }
        break;
    }
    case 20:
        if (moby_state_entered(m) != 0) {
            pv->f[0x308 / 4] = m->f[0x18 / 4];
        }
        if (m->b[0x42] == 6) {
            f32 t = moby_anim_frame_number(m);
            if (t > 4.0f && t < 18.0f) {
                func_00388830(&s30, &m->b[0xC0], -0.071428575f);
                vec_add_ba(&s10, &m->q[1], &s30);
            }
            if (t > 4.0f && t < 12.0f) {
                func_003BEC60(&s10.z, pv->f[0x308 / 4] + 0.75f, 0.09375f, 0.1875f, 0.09375f, &pv->b[0x310]);
            }
            if (t == 12.0f) {
                pv->i[0x310 / 4] = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                func_003BEC60(&s10.z, func_003BE7F0(&m->q[1], 0, 0, 0.5f), 0.020833334f, 0.25f, 0.1875f, &pv->b[0x310]);
            }
            if (t > 4.0f && t < 18.0f) {
                vec_sub_ab(&s20, &s10, &m->q[1]);
                walker_move_by(m, &s20);
            } else {
                walker_step_in_place_yaw(m, m->f[0xF8 / 4]);
            }
            if (m->b[0x60] & 2) {
                moby_set_state(m, 0xB, -1);
                if (m->b[0x43] != 0x13) {
                    func_003BE4F0(m, 0x13, 0, 6);
                }
            }
        }
        break;
    case 1:
        if (moby_state_entered(m) != 0) {
            pv->f[0x308 / 4] = m->f[0x18 / 4];
        }
        if (m->b[0x42] == 6) {
            f32 t = moby_anim_frame_number(m);
            if (t > 4.0f && t < 18.0f) {
                func_00388830(&s30, &m->b[0xC0], -0.071428575f);
                vec_add_ba(&s10, &m->q[1], &s30);
            }
            if (t > 4.0f && t < 12.0f) {
                func_003BEC60(&s10.z, pv->f[0x308 / 4] + 0.75f, 0.09375f, 0.1875f, 0.09375f, &pv->b[0x310]);
            }
            if (t == 12.0f) {
                pv->i[0x310 / 4] = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                m->f[0x48 / 4] = 0.5f;
                func_003BEC60(&s10.z, func_003BE7F0(&m->q[1], 0, 0, 0.5f), 0.0625f, 0.625f, 0.5625f, &pv->b[0x310]);
            }
            if (t > 4.0f && t < 18.0f) {
                vec_sub_ab(&s20, &s10, &m->q[1]);
                walker_move_by(m, &s20);
            } else {
                walker_step_in_place_yaw(m, m->f[0xF8 / 4]);
            }
            if (m->b[0x60] & 2) {
                m->f[0x48 / 4] = 1.0f;
                moby_set_state(m, 0xB, -1);
                if (m->b[0x43] != 0x13) {
                    func_003BE4F0(m, 0x13, 0, 6);
                }
            }
        }
        break;
    case 21:
        walker_step_in_place_yaw(m, m->f[0xF8 / 4]);
        if (m->b[0x60] & 2) {
            moby_set_state(m, 0xB, -1);
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 6);
            }
        }
        break;
    case 19:
        if (moby_state_entered(m) != 0) {
            pv->h[0x2F6 / 2] = 0;
        }
        walker_step_in_place_yaw(m, m->f[0xF8 / 4]);
        if (m->b[0x60] & 2) {
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 6);
            }
            moby_set_state(m, 0xB, -1);
        }
        /* falls through */
    case 22:
        if (moby_state_entered(m) != 0) {
            pv->h[0x2F6 / 2] = 0;
        }
        walker_step_in_place_yaw(m, m->f[0xF8 / 4]);
        if (m->b[0x60] & 2) {
            if (m->b[0x43] != 0x12) {
                func_003BE4F0(m, 0x12, 0, 4);
            }
            moby_set_state(m, 8, -1);
        }
        break;
    case 25: {
        TwoEyedMobyView *o;
        f32 t;
        if (moby_state_entered(m) != 0) {
            pv->f[0x1B8 / 4] = 2.0f;
            pv->f[0x1BC / 4] = 2.0f;
        }
        if (pv->f[0x358 / 4] < 1.0f) {
            pv->f[0x358 / 4] = pv->f[0x358 / 4] + tyhrranoid_two_eyed_grow_step_us;
            if (pv->f[0x358 / 4] > 1.0f) {
                pv->f[0x358 / 4] = 1.0f;
            }
            m->f[0x2C / 4] = ((TwoEyedMobyView *)m->ptr[0x24 / 4])->f[0x24 / 4] * pv->f[0x358 / 4];
        }
        pv->f[0x120 / 4] = pv->f[0x120 / 4] * tyhrranoid_two_eyed_jump_drag_us;
        t = pv->f[0x118 / 4];
        pv->i[0x118 / 4] = 0;
        func_00388830(&pv->b[0x110], &pv->b[0x110], pv->f[0x120 / 4]);
        pv->f[0x118 / 4] = t;
        pv->f[0x9C / 4] = 0.00272222236f;
        if (0.0f < t) {
            pv->f[0x9C / 4] = 0.00136111118f;
        }
        if (pv->ptr[0x354 / 4] != 0) {
            ((TwoEyedMobyView *)pv->ptr[0x354 / 4])->i[0x98 / 4] = 0;
        }
        if (walker_jump_step(m, tyhrranoid_two_eyed_jump_takeoff_frame_us, tyhrranoid_two_eyed_jump_apex_frame_us, tyhrranoid_two_eyed_jump_land_frame_us) != 0) {
            m->f[0x48 / 4] = 1.0f;
            walker_step_in_place(m);
            pv->f[0x9C / 4] = 0.00272222236f;
            pv->f[0x1BC / 4] = 0.75f;
            pv->f[0x1B8 / 4] = 0.2f;
            moby_set_state(m, 0xB, 3);
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, func_0037E208(0, 0x14), 0);
            }
        }
        if ((o = (TwoEyedMobyView *)pv->ptr[0x354 / 4]) != 0) {
            o->i[0x98 / 4] = ((TwoEyedMobyView *)o->ptr[0x24 / 4])->i[0x10 / 4];
        }
        break;
    }
    }
    vec_sub_ab(&s10, &s0, &m->q[1]);
    if (func_00388770(&s10) < pv->f[0x98 / 4] * 0.5f) {
        pv->i[0x3B0 / 4]++;
    }
    tyhrranoid_two_eyed_post_update(m);
}
/* localdecomp:end func_L01_00353358 */
