#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L05_003C0EA8 (src/levels/shared/L05_003C0EA8.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003BEE80 */
extern s32 zapper_common_update(u8 *);
extern void func_003BD360(void *);
extern void zapper_respawn(u8 *);
extern void zapper_effects_update(u8 *);
extern void zapper_die(u8 *);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
extern f32 rand_range_signed(f32, f32);
extern s32 func_003883C8(void *);
extern void func_L05_003C0E30_003BEE80(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern void alert_group_e81e0(s32, s32);
extern void func_003BDA38(void *, s32, void *);
extern s32 func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);
extern f32 func_00388800(void *, void *);
extern f32 func_00388770(void *);
extern void func_003886E8(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern void func_00389158(void *, void *, void *, f32);
extern void func_00388BD0(void *, void *);
extern void func_00388EB8(void *, void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_frame_move_to(void *, void *);
extern void walker_step(void *, void *, f32);
extern void walker_step_facing_point(void *, void *);
extern f32 angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern s32 walker_l04_follow_path(void *, s32);
extern s32 walker_follow_path(void *, s32);
extern s32 walker_turn_towards(void *, f32);
extern f32 moby_relative_yaw(void *, void *, s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void func_0039FE80(s32, s32, void *);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern void scoutbot_zap_us(void *, void *, void *, void *, s32, s32);

extern s32 level_current_us;
__asm__(".extern D_001D545C, 4");
/* D_001D545C_003BEE80 (with `.extern ..., 16`) is a per-function alias: retail reads 0x1D545C
 * with lui twice and through $gp once in this function, so one name cannot serve all three. */
extern s32 D_001D545C_003BEE80;
__asm__(".extern D_001D545C_003BEE80, 16");
extern s32 zapper_explosion_color_us;
__asm__(".extern D_L05_001DEB40, 4");
extern s32 zapper_sparkle_color_us;
__asm__(".extern D_L05_001DEB44, 4");
extern s32 map_path_table_daxx_us[];
extern u8 D_L05_001D66B0;
extern s16 zap_path_rebuild_timers_us[][4];

/* A new target at a random angle, lo to hi from the home point p+0x310. */
static __inline__ void target_003C0EA8(u8 *p, f32 lo, f32 hi) {
    f32 a = func_0037E2A8();
    f32 r = func_0037E250(lo, hi);

    qzero(p + 0x2E0);
    *(f32 *)(p + 0x2E0) = func_00388960(a) * r;
    *(f32 *)(p + 0x2E4) = func_00388978(a) * r;
    vec_add_ab(p + 0x2E0, p + 0x2E0, p + 0x310);
}

static __inline__ void fly_003C0EA8(u8 *m, u8 *p) {
    *(s32 *)(p + 0xA8) |= 4;
    *(f32 *)(p + 0x78) = 0.7f;
    *(f32 *)(p + 0x7C) = 0.7f;
    *(u16 *)(m + 0x34) |= 0x100;
    *(f32 *)(p + 0x80) = 12.566371f;
    *(s32 *)(p + 0xA8) |= 1;
}

void zapper_enemy_update(u8 *m) {
    u8 *p = *(u8 **)(m + 0x68);
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 mB0[3];
    f32 fE0;
    s32 r;
    f32 d;
    f32 lim;

    if (zapper_common_update(m) != 0) {
        func_003BD360(m);
        return;
    }

    switch (m[0x95]) {
    case 0:
        if (moby_substate_entered(m) != 0 && *(s16 *)(p + 0x2D6) == 0) {
            *(s16 *)(p + 0x2D6) = func_0037E208(0, 30);
        }
        if (*(s16 *)(p + 0x234) == 1 && func_003883C8(p + 0x2D6) != 0) {
            func_L05_003C0E30_003BEE80(m);
            if (m[0x43] != 3) {
                func_003BE4F0(m, 3, 0, 6);
            }
            moby_set_state(m, 7, 2);
            if (*(s32 *)(p + 0x2F0) != -1) {
                moby_set_state(m, 5, -1);
            }
        } else if (*(s32 *)(p + 0x2D8) != 0 && *(s16 *)(p + 0x2D6) == 0) {
            if (*(s16 *)(p + 0x234) == 1) {
                func_L05_003C0E30_003BEE80(m);
                if (m[0x43] != 3) {
                    func_003BE4F0(m, 3, 0, 6);
                }
                moby_set_state(m, 7, 2);
                if (*(s32 *)(p + 0x2F0) != -1) {
                    moby_set_state(m, 5, -1);
                }
            } else {
                moby_set_state(m, 2, 1);
            }
            *(s32 *)(p + 0x2D8) = 0;
            if (*(s32 *)(p + 0x2D0) < 300) {
                *(s32 *)(p + 0x2D0) = func_0037E208(480, 600);
            }
        }
        if (*(s32 *)(p + 0x2D8) != 0 && *(s16 *)(p + 0x234) != 1) {
            func_003883C8(p + 0x2D6);
        }
        break;
    case 1:
        if (*(s16 *)(p + 0x234) == 1) {
            if (m[0x43] != 3) {
                func_003BE4F0(m, 3, 0, 6);
            }
            moby_set_state(m, 7, 2);
        } else if (*(s32 *)(p + 0x2D0) == 0) {
            moby_set_state(m, 2, 0);
        }
        break;
    case 2:
        if (*(s16 *)(p + 0x234) == 1 || moby_substate_entered(m) != 0) {
            break;
        }
        goto wake;
    case 3:
        r = enemy_knockback_update(m, p + 0x160);
        if (*(f32 *)(p + 0x30) <= 0.0f) {
            if (m[0x21] != 0xFF) {
                alert_group_e81e0(m[0x21], 0);
            }
            zapper_die(m);
            func_003BDA38(m, 1, &v90);
            func_L01_0032FE90(&v90, 0, 9, 9, 12, 12, 22, 0, 0.23f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0,
                              0x10000, 0, zapper_explosion_color_us, zapper_explosion_color_us, zapper_explosion_color_us, zapper_explosion_color_us,
                              zapper_explosion_color_us,
                              zapper_explosion_color_us, zapper_explosion_color_us, zapper_explosion_color_us, zapper_explosion_color_us, 0);
            if (*(s32 *)(p + 0x324) == 0) {
                func_003BD360(m);
            } else {
                zapper_respawn(m);
            }
            return;
        }
        if (r & 2) {
            if (*(s16 *)(p + 0x234) == 1) {
                moby_set_state(m, 7, 2);
            } else {
            wake:
                moby_set_state(m, 4, 1);
                *(s32 *)(p + 0x2D0) = func_0037E208(580, 600);
            }
        }
        break;
    }

    switch (m[0x20]) {
    case 2:
        if (m[0x60] & 2) {
            if (m[0x43] != 3) {
                func_003BE4F0(m, 3, 0, 10);
            }
            moby_set_state(m, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(m) != 0) {
            target_003C0EA8(p, 4.0f, 8.0f);
            *(s16 *)(p + 0x2D4) = func_0037E208(300, 530);
            if (*(s32 *)(p + 0x2F4) != 0) {
                fly_003C0EA8(m, p);
            }
            walker_set_params(m, 0.00222222228f, 0.0416666679f, 0.00698131742f, 0.209439531f);
        }
        if (*(s32 *)(p + 0x2F4) != 0) {
            func_00388830(&vA0, m + 0xC0, 3.0f);
            vec_add_ba(&v90, m + 0x10, &vA0);
            walker_frame_move_to(m, &v90);
            if (func_00389468(*(f32 *)(m + 0xF8),
                              func_00388A28(*(f32 *)(p + 0x2E0) - *(f32 *)(m + 0x10),
                                            *(f32 *)(p + 0x2E4) - *(f32 *)(m + 0x14))) > 0.17453292f) {
                f32 turn = 0.0756309405f;

                func_00389158(m + 0xC0, m + 0xC0, m + 0xE0, turn);
                func_00389158(m + 0xD0, m + 0xD0, m + 0xE0, turn);
                *(f32 *)(m + 0xF8) = func_00388A28(*(f32 *)(m + 0xC0), *(f32 *)(m + 0xC4));
            }
        } else {
            f32 *rz;
            f32 ang;

            walker_step(m, p + 0x2E0, *(f32 *)(m + 0xF8));
            rz = (f32 *)(m + 0xF8);
            ang = func_00388A28(*(f32 *)(p + 0x2E0) - *(f32 *)(m + 0x10),
                                *(f32 *)(p + 0x2E4) - *(f32 *)(m + 0x14));
            angle_approach(rz, p + 0x2FC, ang, 0.00126051565f, 0.00126051565f, 0.0174532942f, 0);
        }
        if (func_00388800(m + 0x10, p + 0x2E0) < 0.75f) {
            target_003C0EA8(p, 2.0f, 6.0f);
        }
        if (func_003883C8(p + 0x2D4) != 0) {
            if (m[0x43] != 1) {
                func_003BE4F0(m, 1, 0, 10);
            }
            moby_set_state(m, 2, -1);
        }
        break;
    case 5:
        if (*(s32 *)(p + 0x2F4) != 0) {
            if (walker_l04_follow_path(m, map_path_table_daxx_us[*(s32 *)(p + 0x2F0)]) != 0 ||
                func_00388800(m + 0x10, p + 0x220) < 5.0f) {
                moby_set_state(m, 7, -1);
            }
            break;
        }
        *(s32 *)(p + 0xA8) |= 0x400;
        if (walker_follow_path(m, map_path_table_daxx_us[*(s32 *)(p + 0x2F0)]) == 0) {
            if (D_001D545C_003BEE80 != 6) {
                break;
            }
            if (!(func_00388800(m + 0x10, p + 0x220) < 5.0f)) {
                break;
            }
        }
        *(vu0_q *)(p + 0x310) = *(vu0_q *)(m + 0x10);
        *(s32 *)(p + 0xA8) &= ~0x400;
        moby_set_state(m, 7, -1);
        if (D_001D545C_003BEE80 == 6) {
            fly_003C0EA8(m, p);
        }
        if (*(s32 *)(p + 0x2C0) != -1) {
            if (level_current_us != 6) {
                *(s32 *)(p + 0x2F4) = 1;
            }
            fly_003C0EA8(m, p);
        }
        break;
    case 6:
        if (moby_state_entered(m) != 0) {
            target_003C0EA8(p, 4.0f, 8.0f);
            *(s16 *)(p + 0x2D4) = func_0037E208(300, 530);
            if (*(s32 *)(p + 0x2F4) != 0) {
                fly_003C0EA8(m, p);
            }
            walker_set_params(m, 0.00222222228f, 0.0416666679f, 0.00698131742f, 0.209439531f);
        }
        if (*(s32 *)(p + 0x2F4) != 0) {
            func_00388830(&vA0, m + 0xC0, 3.0f);
            vec_add_ba(&v90, m + 0x10, &vA0);
            walker_frame_move_to(m, &v90);
            if (func_00389468(*(f32 *)(m + 0xF8),
                              func_00388A28(*(f32 *)(p + 0x2E0) - *(f32 *)(m + 0x10),
                                            *(f32 *)(p + 0x2E4) - *(f32 *)(m + 0x14))) > 0.17453292f) {
                f32 turn = 0.0756309405f;

                func_00389158(m + 0xC0, m + 0xC0, m + 0xE0, turn);
                func_00389158(m + 0xD0, m + 0xD0, m + 0xE0, turn);
                *(f32 *)(m + 0xF8) = func_00388A28(*(f32 *)(m + 0xC0), *(f32 *)(m + 0xC4));
            }
        } else {
            f32 *rz;
            f32 ang;

            walker_step(m, p + 0x2E0, *(f32 *)(m + 0xF8));
            rz = (f32 *)(m + 0xF8);
            ang = func_00388A28(*(f32 *)(p + 0x2E0) - *(f32 *)(m + 0x10),
                                *(f32 *)(p + 0x2E4) - *(f32 *)(m + 0x14));
            angle_approach(rz, p + 0x2FC, ang, 0.00126051565f, 0.00126051565f, 0.0174532942f, 0);
        }
        if (func_00388800(m + 0x10, p + 0x2E0) < 0.75f) {
            target_003C0EA8(p, 2.0f, 6.0f);
        }
        if (m[0xBC] == 0) {
            moby_set_state(m, 7, -1);
            if (m[0x43] != 3) {
                func_003BE4F0(m, 3, 0, 10);
            }
        }
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00444444455f, 0.0833333358f, 0.00698131742f, 0.209439531f);
            if (m[0xBC] == 0) {
                if (m[0x21] != 0xFF) {
                    alert_group_e81e0(m[0x21], 1);
                }
            } else {
                moby_set_state(m, 6, -1);
                if (m[0x43] != 0) {
                    func_003BE4F0(m, 0, 0, 10);
                }
            }
        }
        if (*(s32 *)(p + 0x2F4) != 0) {
            walker_frame_move_to(m, p + 0x220);
            vec_sub_ba(&v90, m + 0x10, p + 0x220);
            d = func_00388800(m + 0x10, p + 0x220);
            lim = 1.8f;
        } else {
            walker_step_facing_point(m, p + 0x220);
            if (!(func_00388800(m + 0x10, p + 0x220) < 1.8f)) {
                break;
            }
            d = func_00389468(*(f32 *)(m + 0xF8),
                              func_00388A28(*(f32 *)(p + 0x220) - *(f32 *)(m + 0x10),
                                            *(f32 *)(p + 0x224) - *(f32 *)(m + 0x14)));
            lim = 0.2617994f;
        }
        if (d < lim) {
            moby_set_state(m, 8, -1);
            if (m[0x43] != 0) {
                func_003BE4F0(m, 0, 0, 10);
            }
        }
        break;
    case 10:
        if (moby_state_entered(m) != 0) {
            vec_random_direction_length(&v90, 0.0f, 0.5f);
            vec_add_ab(p + 0x300, &v90, p + 0x310);
        }
        if (*(s32 *)(p + 0x2F4) != 0) {
            walker_frame_move_to(m, p + 0x300);
            vec_sub_ba(&v90, m + 0x10, p + 0x300);
        } else {
            walker_step_facing_point(m, p + 0x300);
        }
        if (func_00388800(m + 0x10, p + 0x300) < 0.5f) {
            moby_set_state(m, 7, -1);
        }
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            *(f32 *)(p + 0x2F8) = 0.0f;
        }
        walker_turn_towards(m, func_00388A28(*(f32 *)(p + 0x220) - *(f32 *)(m + 0x10),
                                           *(f32 *)(p + 0x224) - *(f32 *)(m + 0x14)));
        if (*(s32 *)(p + 0x2F4) != 0 &&
            func_00389468(*(f32 *)(m + 0xF8),
                          func_00388A28(*(f32 *)(p + 0x2E0) - *(f32 *)(m + 0x10),
                                        *(f32 *)(p + 0x2E4) - *(f32 *)(m + 0x14))) > 0.17453292f) {
            vec_sub_ba(&v90, p + 0x220, m + 0x10);
            d = moby_relative_yaw(m, &v90, 0);
            fE0 = 0.0f;
            angle_approach(&fE0, p + 0x2FC, d, 0.00698131742f, 0.00698131742f, 3.1415927f, 0);
            qzero(&vA0);
            vA0.z = *(f32 *)(p + 0x2FC);
            func_00388BD0(mB0, &vA0);
            func_00388EB8(m + 0xC0, m + 0xC0, mB0);
        }
        if (moby_state_entered(m) != 0) {
            *(f32 *)(p + 0x2F8) = 0.0f;
            *(f32 *)(m + 0xF8) = func_00388A28(*(f32 *)(m + 0xC0), *(f32 *)(m + 0xC4));
            func_0039FE80(6, 0, m);
        }
        {
            f32 s0 = 0.75f, s1 = 1.2f, n0 = 1.0f, n1 = 4.0f, z = 0.0f, t0 = 0.3f, t1 = 0.65f;

            {
                f32 a;
                f32 b;
                f32 c;

                func_003BDA38(m, 3, &v90);
                c = func_0037E250(s0, s1) * *(f32 *)(p + 0x2F8);
                particle_spawn_sparkle(&v90, 3, *(f32 *)(p + 0x2F8), c, zapper_sparkle_color_us, 0, (s32)rand_range_signed(n0, n1), &D_L05_001D66B0, z, 0);
                a = *(f32 *)(p + 0x2F8) * t0;
                b = func_0037E250(t0, t1) * *(f32 *)(p + 0x2F8);
                particle_spawn_sparkle(&v90, 3, a, b, 0x7F7F7F7F, 0, (s32)rand_range_signed(n0, n1), &D_L05_001D66B0, z, 0);
            }
            {
                f32 a;
                f32 b;
                f32 c;

                func_003BDA38(m, 4, &v90);
                c = func_0037E250(s0, s1) * *(f32 *)(p + 0x2F8);
                particle_spawn_sparkle(&v90, 3, *(f32 *)(p + 0x2F8), c, zapper_sparkle_color_us, 0, (s32)rand_range_signed(n0, n1), &D_L05_001D66B0, z, 0);
                a = *(f32 *)(p + 0x2F8) * t0;
                b = func_0037E250(t0, t1) * *(f32 *)(p + 0x2F8);
                particle_spawn_sparkle(&v90, 3, a, b, 0x7F7F7F7F, 0, (s32)rand_range_signed(n0, n1), &D_L05_001D66B0, z, 0);
            }
        }
        if (*(u16 *)(m + 0x96) >= 41) {
            if (m[0x43] != 4) {
                func_003BE4F0(m, 4, 0, 10);
            }
            moby_set_state(m, 9, -1);
        }
        *(f32 *)(p + 0x2F8) += 0.0216666665f;
        break;
    case 9:
        if (anim_frame_reached_us(m, 4.0f) != 0) {
            *(vu0_q *)(p + 0x2E0) = *(vu0_q *)(p + 0x220);
        }
        if (moby_anim_frame_number(m) < 6.0f || m[0x42] != 4) {
            f32 s0 = 0.75f, s1 = 1.2f, n0 = 1.0f, n1 = 4.0f, z = 0.0f, t0 = 0.3f, t1 = 0.65f;

            {
                f32 a;
                f32 b;
                f32 c;

                func_003BDA38(m, 3, &v90);
                c = func_0037E250(s0, s1) * *(f32 *)(p + 0x2F8);
                particle_spawn_sparkle(&v90, 3, *(f32 *)(p + 0x2F8), c, zapper_sparkle_color_us, 0, (s32)rand_range_signed(n0, n1), &D_L05_001D66B0, z, 0);
                a = *(f32 *)(p + 0x2F8) * t0;
                b = func_0037E250(t0, t1) * *(f32 *)(p + 0x2F8);
                particle_spawn_sparkle(&v90, 3, a, b, 0x7F7F7F7F, 0, (s32)rand_range_signed(n0, n1), &D_L05_001D66B0, z, 0);
            }
            {
                f32 a;
                f32 b;
                f32 c;

                func_003BDA38(m, 4, &v90);
                c = func_0037E250(s0, s1) * *(f32 *)(p + 0x2F8);
                particle_spawn_sparkle(&v90, 3, *(f32 *)(p + 0x2F8), c, zapper_sparkle_color_us, 0, (s32)rand_range_signed(n0, n1), &D_L05_001D66B0, z, 0);
                a = *(f32 *)(p + 0x2F8) * t0;
                b = func_0037E250(t0, t1) * *(f32 *)(p + 0x2F8);
                particle_spawn_sparkle(&v90, 3, a, b, 0x7F7F7F7F, 0, (s32)rand_range_signed(n0, n1), &D_L05_001D66B0, z, 0);
            }
            *(f32 *)(p + 0x2F8) += 0.0216666665f;
        }
        if (anim_frame_reached_us(m, 8.0f) != 0) {
            s32 i;
            s32 slot;

            func_0039FE80(1, 0, m);
            func_003BDA38(m, 3, &v90);
            vec_sub_ba(&vA0, p + 0x2E0, &v90);
            func_003886E8(&vA0, &vA0, 1.5f);
            if (func_00388770(&vA0) > 2.75f) {
                func_00388830(&vA0, &vA0, 2.75f);
            }
            vec_add_ab(&vA0, &vA0, &v90);
            slot = 0;
            for (i = 0; i < 10; i++) {
                if (zap_path_rebuild_timers_us[i][0] == 0) {
                    slot = i;
                    break;
                }
            }
            scoutbot_zap_us(&v90, m, *(void **)(p + 0x230), &vA0, 3, slot);
            func_003BDA38(m, 4, &v90);
            vec_sub_ba(&vA0, p + 0x2E0, &v90);
            func_003886E8(&vA0, &vA0, 1.5f);
            if (func_00388770(&vA0) > 2.75f) {
                func_00388830(&vA0, &vA0, 2.75f);
            }
            vec_add_ab(&vA0, &vA0, &v90);
            slot = 0;
            for (i = 0; i < 10; i++) {
                if (zap_path_rebuild_timers_us[i][0] == 0) {
                    slot = i;
                    break;
                }
            }
            scoutbot_zap_us(&v90, m, *(void **)(p + 0x230), &vA0, 4, slot);
        }
        if (m[0x60] & 2) {
            if (m[0x21] != 0xFF) {
                alert_group_e81e0(m[0x21], 0);
            }
            moby_set_state(m, 10, -1);
            if (m[0x43] != 3) {
                func_003BE4F0(m, 3, 0, 10);
            }
        }
        break;
    }
    zapper_effects_update(m);
}
/* localdecomp:end func_L05_003BEE80 */
