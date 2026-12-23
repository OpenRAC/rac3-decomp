#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L11_003A9E60 */
#include "vu0.h"

extern s32 hero_state[];
extern u8 *map_path_table[];
extern u8 *level_areas;
extern u8 *cuboids;
extern u8 coll_hit_result[];
extern u8 *D_L11_0021E6C8[];
extern u8 zero_vector[8];

extern s32 obani_trooper_common_update(u8 *);
extern void moby_remove(u8 *);
extern void moby_sounds_stop(u8 *, s32);
extern s32 moby_substate_entered(u8 *);
extern s32 rand_int(s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 timer_tick_short(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_killed_default(void *);
extern s32 enemy_knockback_update(u8 *, void *);
extern void death_list_add(u8 *, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern void walker_set_path(u8 *, void *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_random_direction_length(void *, f32, f32);
extern s32 point_in_shape_group(void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_gravity_move_to(u8 *, void *);
extern f32 vec_distance(void *, void *);
extern s32 timer_tick(void *);
extern s32 walker_l11_follow_path(u8 *, void *);
extern f32 moby_relative_yaw_abs(u8 *, void *, s32);
extern s32 walker_gravity_step(u8 *, void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 moby_is_class_500_to_540(s32);
extern void rand_direction(void *, f32, f32);
extern void particle_spawn_ray(void *, void *, s32, f32);
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern f32 moby_anim_frame_number(u8 *);
extern void moby_point_position(u8 *, s32, void *);
extern s32 anim_frame_reached(u8 *, f32);
extern void moby_vec_set_vertical(u8 *, void *, void *, s32, f32);
extern void obani_trooper_fire(void *, u8 *, void *);
extern void obani_trooper_post_update(u8 *);

typedef struct { s16 f0; s16 f2; u8 pad4[0xC]; u8 *f10; u8 pad14[0x1C]; } ObaniArea;
typedef struct { u8 hdr[0x30]; ObaniArea e[1]; } ObaniAreaTable;

/* Update of the Obani Trooper. It runs its alert states, wanders, follows paths, and chases its
   target; to attack it charges a glow at its gun, checks the line of fire, then fires on
   animation frame 3. It is hidden while the hero is in state 0x31. */
void obani_trooper_update(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 d;
    vu0_v4 m[4];
    vu0_v4 d2;
    vu0_v4 d3;
    vu0_v4 d4;
    f32 f20;
    f32 f21;
    f32 f22;
    u8 *ret;

    if (obani_trooper_common_update(moby) != 0) {
        moby_remove(moby);
        return;
    }
    if (hero_state[0] == 0x31) {
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
        return;
    }
    {
        u8 *ent = *(u8 **)(moby + 0x24);

        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(ent + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(ent + 0x10);
    }

    switch (moby[0x95]) {
    case 0:
        if (moby_substate_entered(moby) != 0) {
            *(s16 *)(pvars + 0x2D6) = (rand_int(0, 0x1E) * 5 + 2) / 6;
        }
        {
            s32 one = 1;
            s32 t;

            if (*(s32 *)(pvars + 0x2E4) != -1) {
                t = (moby_group_count(*(s32 *)(pvars + 0x2E4), -1, 1) == 0) ? one : 0;
            } else {
                t = 0;
            }
            if ((*(s16 *)(pvars + 0x234) == 1 || t != 0) && timer_tick_short(pvars + 0x2D6) != 0) {
                if (moby[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, 8);
                }
                moby_set_state(moby, 4, 2);
                {
                    s32 n = -1;

                    if (*(s32 *)(pvars + 0x2E0) != n) {
                        moby_set_state(moby, 8, -1);
                    }
                    if (*(s32 *)(pvars + 0x2DC) != n) {
                        u8 *p = (u8 *)level_areas + *(s32 *)(pvars + 0x2DC) * 0x30;

                        if (*(s16 *)(p + 0x32) != 0) {
                            moby_set_state(moby, 7, -1);
                        }
                    }
                }
            } else if (*(s32 *)(pvars + 0x2D8) != 0) {
                if (timer_tick_short(pvars + 0x2D6) != 0) {
                    moby_set_state(moby, 3, 1);
                    *(s32 *)(pvars + 0x2D8) = 0;
                    if (*(s32 *)(pvars + 0x2D0) < 250) {
                        *(s32 *)(pvars + 0x2D0) = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
                    }
                }
            }
        }
        break;
    case 1:
        if (*(s16 *)(pvars + 0x234) == 1) {
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
            moby_set_state(moby, 4, 2);
            if (*(s32 *)(pvars + 0x2DC) != -1) {
                u8 *p = (u8 *)level_areas + *(s32 *)(pvars + 0x2DC) * 0x30;

                if (*(s16 *)(p + 0x32) != 0) {
                    moby_set_state(moby, 7, -1);
                }
            }
        } else if (*(s32 *)(pvars + 0x2D0) == 0) {
            moby_set_state(moby, 2, 0);
        }
        break;
    case 2:
        if (*(s16 *)(pvars + 0x234) != 1) {
            if (moby_substate_entered(moby) == 0) {
                moby_set_state(moby, 3, 1);
                *(s32 *)(pvars + 0x2D0) = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 3:
        if (*(f32 *)(pvars + 0x30) <= 0.0f) {
            *(f32 *)(pvars + 0x190) = 1.25f;
            *(f32 *)(pvars + 0x194) = 1.25f;
        }
        {
        s32 r = enemy_knockback_update(moby, pvars + 0x160);

        if (r & 1) {
            moby_killed_default(moby);
            death_list_add(moby, 0, 0);
            return;
        }
        if (r & 2) {
            if (*(s16 *)(pvars + 0x234) == 1) {
                if (moby[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, 8);
                }
                moby_set_state(moby, 4, 2);
                if (*(s32 *)(pvars + 0x2DC) != -1) {
                    u8 *p = (u8 *)level_areas + *(s32 *)(pvars + 0x2DC) * 0x30;

                    if (*(s16 *)(p + 0x32) != 0) {
                        moby_set_state(moby, 7, -1);
                    }
                }
            } else {
                moby_set_state(moby, 3, 1);
                *(s32 *)(pvars + 0x2D0) = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        }
        break;
    }

    switch (moby[0x20]) {
    case 1:
        if ((moby[0x60] & 2) != 0) {
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
            if (*(s32 *)(pvars + 0x2E8) != -1) {
                u8 *e = map_path_table[*(s32 *)(pvars + 0x2E8)];

                f20 = vec_distance_xy(moby + 0x10, e + 0x10);
                if (vec_distance_xy(moby + 0x10, e + *(s32 *)e * 0x10) < f20) {
                    walker_set_path(moby, e, 0, *(s32 *)e - 1);
                } else {
                    walker_set_path(moby, e, *(s32 *)e - 1, 0);
                }
                moby_set_state(moby, 9, -1);
            } else {
                moby_set_state(moby, 10, -1);
            }
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            f20 = rand_angle();
            f21 = rand_range(6.0f, 9.0f);
            qzero(pvars + 0x310);
            *(f32 *)(pvars + 0x310) = fast_cos(f20) * f21;
            *(f32 *)(pvars + 0x314) = fast_sin(f20) * f21;
            vec_random_direction_length(pvars + 0x310, 5.0f, 8.0f);
            vec_add_ab(pvars + 0x310, pvars + 0x310, pvars + 0x300);
            if (*(s32 *)(pvars + 0x320) != -1) {
                if (point_in_shape_group(pvars + 0x310, *(s32 *)(pvars + 0x320)) == 0) {
                    *(vu0_q *)(pvars + 0x310) = *(vu0_q *)(pvars + 0x300);
                }
            }
            *(s32 *)(pvars + 0x324) = rand_int(0x190, 0x212);
            walker_set_params(moby, 0.0032000002f, 0.040000003f, 0.010053097f, 0.16755162f);
        }
        walker_gravity_move_to(moby, pvars + 0x310);
        if (vec_distance(moby + 0x10, pvars + 0x310) < 2.0f) {
            f20 = rand_angle();
            f21 = rand_range(6.0f, 9.0f);
            qzero(pvars + 0x310);
            *(f32 *)(pvars + 0x310) = fast_cos(f20) * f21;
            *(f32 *)(pvars + 0x314) = fast_sin(f20) * f21;
            vec_add_ab(pvars + 0x310, pvars + 0x310, pvars + 0x300);
            if (*(s32 *)(pvars + 0x320) != -1 && point_in_shape_group(pvars + 0x310, *(s32 *)(pvars + 0x320)) == 0) {
                *(vu0_q *)(pvars + 0x310) = *(vu0_q *)(pvars + 0x300);
            }
        }
        if (timer_tick(pvars + 0x324) != 0) {
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 0xC);
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0032000002f, 0.040000003f, 0.011170108f, 0.31415927f);
        }
        if (walker_l11_follow_path(moby, map_path_table[*(s32 *)(pvars + 0x2E8)]) != 0) {
            moby_set_state(moby, 1, -1);
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.011170108f, 0.31415927f);
        }
        if (walker_l11_follow_path(moby, map_path_table[*(s32 *)(pvars + 0x2E0)]) != 0) {
            moby_set_state(moby, 4, -1);
            if (*(s32 *)(pvars + 0x2DC) != -1) {
                u8 *p = (u8 *)level_areas + *(s32 *)(pvars + 0x2DC) * 0x30;

                if (*(s16 *)(p + 0x32) != 0) {
                    moby_set_state(moby, 7, -1);
                }
            }
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.011170108f, 0.31415927f);
        }
        walker_gravity_move_to(moby, pvars + 0x220);
        vec_sub_ba(&d, pvars + 0x220, moby + 0x10);
        f20 = moby_relative_yaw_abs(moby, &d, 0);
        if (vec_distance_xy(moby + 0x10, pvars + 0x220) < 8.0f) {
            if (f20 < 0.43633232f) {
                if (moby[0x43] != 0x17) {
                    moby_anim_blend(moby, 0x17, 0, 8);
                }
                moby_set_state(moby, 5, -1);
            }
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.011170108f, 0.31415927f);
            {
                u8 *entry = (u8 *)level_areas + *(s32 *)(pvars + 0x2DC) * 0x30;
                u8 *arr = *(u8 **)(entry + 0x40);
                u8 *q = (u8 *)cuboids + *(s32 *)arr * 0x80;
                *(vu0_q *)(pvars + 0x2F0) = *(vu0_q *)(q + 0x30);
            }
            {
            s32 i;
            for (i = 0; i < ((ObaniAreaTable *)level_areas)->e[*(s32 *)(pvars + 0x2DC)].f2; i++) {
                u8 *arr = *(u8 **)((u8 *)level_areas + *(s32 *)(pvars + 0x2DC) * 0x30 + 0x40);
                u8 *q = (u8 *)cuboids + ((s32 *)arr)[i] * 0x80;
                f20 = vec_distance(q + 0x30, pvars + 0x220);
                if (vec_distance(pvars + 0x2F0, pvars + 0x220) < f20 ||
                    vec_distance(moby + 0x10, pvars + 0x2F0) < 2.0f) {
                    if (vec_distance(moby + 0x10, q + 0x30) > 2.0f) {
                        *(vu0_q *)(pvars + 0x2F0) = *(vu0_q *)(q + 0x30);
                    }
                }
            }
            }
        }
        if (vec_distance(moby + 0x10, pvars + 0x2F0) < 1.0f) {
            vec_sub_ba(&d, pvars + 0x220, moby + 0x10);
            walker_gravity_step(moby, moby + 0x10, &d);
            if (moby_relative_yaw_abs(moby, &d, 0) < 0.17453292f) {
                moby_set_state(moby, 5, -1);
                if (moby[0x43] != 0x17) {
                    moby_anim_blend(moby, 0x17, 0, (rand_int(10, 15) * 5 + 2) / 6);
                }
            }
        } else {
            walker_gravity_move_to(moby, pvars + 0x2F0);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            moby_play_sound(0, 0, moby);
            *(s32 *)(pvars + 0x330) = 0;
        }
        moby_joint_matrix(moby, 0, m);
        vec_set_length(&d, &m[1], -0.5f);
        vec_add_ba(&d, &m[3], &d);
        vec_sub_ba(&d2, pvars + 0x220, moby + 0x10);
        walker_gravity_step(moby, moby + 0x10, &d2);
        if (*(u16 *)(moby + 0x96) >= 0x32) {
            s32 flag = 0;
            if (coll_line(&d, pvars + 0x220, 2, moby, 0) == 0) {
                flag = 1;
            } else {
                u8 *q = coll_hit_result;

                if (*(s32 *)(q + 0x18) != 0) {
                    if (moby_is_class_500_to_540(*(s32 *)(q + 0x18)) != 0) {
                        flag = 1;
                    } else {
                        s32 x = *(s32 *)(pvars + 0x230);

                        *(s32 *)(q + 0x18) = x;
                        flag = x != 0;
                    }
                }
            }
            if (flag != 0) {
                if (moby[0x43] != 0x18) {
                    moby_anim_blend(moby, 0x18, 0, 8);
                }
                moby_set_state(moby, 6, -1);
            }
        }
        rand_direction(&d3, 0.0250000004f, 0.150000006f);
        vec_add_ba(&d3, &d3, &d);
        vec_sub_ab(&d4, &d, &d3);
        vec_set_length(&d4, &d4, *(f32 *)(pvars + 0x330) * 0.0150000006f);
        particle_spawn_ray(&d3, &d4, 0xC, 1.0f);
        f22 = *(f32 *)(pvars + 0x330) * 157500.0f;
        if (rand_below(2) != 0) {
            ret = particle_spawn_ember(&d, zero_vector, 0xC, 6, 0x904020,
                                    (s32)rand_range_signed(1.0f, -1.0f),
                                    f22 * 3.0f, 500.0f, 1.0f, 0.0f, 0.0f);
            if (ret != 0) {
                ret[2] = *((u8 *)D_L11_0021E6C8[0] + 1);
            }
        }
        f21 = 0.0f;
        f20 = 0.039999999f;
        *(f32 *)((u8 *)&d + 0x00) = *(f32 *)((u8 *)&d + 0x00) + rand_range_signed(f21, f20);
        *(f32 *)((u8 *)&d + 0x04) = *(f32 *)((u8 *)&d + 0x04) + rand_range_signed(f21, f20);
        *(f32 *)((u8 *)&d + 0x08) = *(f32 *)((u8 *)&d + 0x08) + rand_range_signed(f21, f20);
        if (rand_below(2) != 0) {
            f20 = 1.0f;
            ret = particle_spawn_ember(&d, zero_vector, 0xC, 0x5F, 0x804020,
                                    (s32)rand_range_signed(1.0f, -1.0f),
                                    f22 * 2.4000001f, 500.0f, 1.0f, 0.0f, 0.0f);
            if (ret != 0) {
                ret[3] = rand_below(2) != 0 ? 0x48 : 0x44;
                ret[2] = *(u8 *)D_L11_0021E6C8[0];
            }
        }
        *(f32 *)(pvars + 0x330) = *(f32 *)(pvars + 0x330) + 0.020000001f;
        if (*(f32 *)(pvars + 0x330) > 1.0f) {
            *(f32 *)(pvars + 0x330) = 1.0f;
        }
        break;
    case 6:
        if (moby_anim_frame_number(moby) < 3.0f || moby[0x42] != 0x18) {
            *(f32 *)(pvars + 0x330) = *(f32 *)(pvars + 0x330) + 0.040000003f;
            moby_point_position(moby, 0, &d);
            rand_direction(&m[0], 0.0250000004f, 0.150000006f);
            vec_add_ba(&m[0], &m[0], &d);
            vec_sub_ab(&m[1], &d, &m[0]);
            vec_set_length(&m[1], &m[1], *(f32 *)(pvars + 0x330) * 0.0150000006f);
            particle_spawn_ray(&m[0], &m[1], 0xC, 1.0f);
            f22 = *(f32 *)(pvars + 0x330) * 157500.0f;
            if (rand_below(2) != 0) {
                ret = particle_spawn_ember(&d, zero_vector, 0xC, 6, 0x904020,
                                        (s32)rand_range_signed(1.0f, -1.0f),
                                        f22 * 3.0f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (ret != 0) {
                    ret[2] = *((u8 *)D_L11_0021E6C8[0] + 1);
                }
            }
            f21 = 0.0f;
            f20 = 0.039999999f;
            *(f32 *)((u8 *)&d + 0x00) = *(f32 *)((u8 *)&d + 0x00) + rand_range_signed(f21, f20);
            *(f32 *)((u8 *)&d + 0x04) = *(f32 *)((u8 *)&d + 0x04) + rand_range_signed(f21, f20);
            *(f32 *)((u8 *)&d + 0x08) = *(f32 *)((u8 *)&d + 0x08) + rand_range_signed(f21, f20);
            if (rand_below(2) != 0) {
                f20 = 1.0f;
                ret = particle_spawn_ember(&d, zero_vector, 0xC, 0x5F, 0x804020,
                                        (s32)rand_range_signed(1.0f, -1.0f),
                                        f22 * 2.4000001f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (ret != 0) {
                    ret[3] = rand_below(2) != 0 ? 0x48 : 0x44;
                    ret[2] = *(u8 *)D_L11_0021E6C8[0];
                }
            }
        }
        if (anim_frame_reached(moby, 3.0f) != 0) {
            if (moby[0x42] == 0x18) {
                moby_point_position(moby, 0, &d);
                vec_sub_ba(&m[0], pvars + 0x220, &d);
                moby_vec_set_vertical(moby, &m[0], &m[0], 0, 0.0f);
                vec_set_length(&m[0], &m[0], 0.34000003f);
                obani_trooper_fire(&d, moby, &m[0]);
            }
        }
        if ((moby[0x60] & 2) != 0) {
            *(s32 *)(pvars + 0x32C) = 0;
            moby_set_state(moby, 4, -1);
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
            if (*(s32 *)(pvars + 0x2DC) != -1) {
                u8 *p = (u8 *)level_areas + *(s32 *)(pvars + 0x2DC) * 0x30;

                if (*(s16 *)(p + 0x32) != 0) {
                    moby_set_state(moby, 7, -1);
                }
            }
        }
        break;
    case 2:
    case 3:
        break;
    }

    obani_trooper_post_update(moby);
}
/* localdecomp:end func_L11_003A9E60 */

/* localdecomp:start func_L11_003AB080 */
extern s32 obani_trooper_init(u8 *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_group_alert_class(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void moby_killed_default(void *);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame housekeeping of the Obani Trooper: setup on the first frame, takes hits and
   infection, and registers it as an enemy looking for a target. Returns 1 when it has died and
   should be removed. */
s32 obani_trooper_common_update(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (moby[0x20] == 0 && obani_trooper_init(moby) != 0) {
        return 1;
    }
    if (pvars[0x3E] == 2) {
        goto die;
    }
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) {
        moby_play_sound(3, 0, moby);
        moby_group_alert_class(moby);
    }
    enemy_infection_update(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
die:
        moby_killed_default(moby);
        return 1;
    }
    if (pvars[0x5F] != 0) {
        enemy_roster_add(moby, 5);
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(moby, 3);
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L11_003AB080 */

/* localdecomp:start func_L11_003AB258 */
extern vu0_v4 coll_hit_point_obani;
extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Sets up the Obani Trooper: stands it up along gravity on the ground, saves that as its home,
   fills its walker settings (10 health) and picks its first state from whether it has a path.
   Always returns 0. */
s32 obani_trooper_init(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 m[4];
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 m2[4];
    vu0_q qp, qa, qb;

    gravity_direction(moby + 0x10, m, 0);
    matrix_align_to_down(moby + 0xC0, &m[0], &m[1]);
    *(s16 *)(moby + 0x7C) = 0xFF;
    vec_set_length(&a, moby + 0xE0, 0.5f);
    vec_set_length(&b, moby + 0xE0, -4.0f);
    /* a + pos and b + pos with one load of the position (VU0) */
    __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)(moby + 0x10)));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qp));
    __asm__("sqc2 %1, %0" : "=m"(a) : "j"(qa));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qp));
    __asm__("sqc2 %1, %0" : "=m"(b) : "j"(qb));
    if (coll_line(&a, &b, 2, moby, 0) != 0) {
        *(vu0_v4 *)(moby + 0x10) = coll_hit_point_obani;
        gravity_direction(moby + 0x10, m2, 0);
        matrix_align_to_down(moby + 0xC0, &m2[0], &m2[1]);
    }
    *(vu0_v4 *)(pvars + 0x300) = *(vu0_v4 *)(moby + 0x10);
    pvars[0x170] = 0xB;
    pvars[0x1DB] = 0xFF;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.1f;
    pvars[0x1D7] = 1;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1DA] = 0;
    pvars[0x1A8] = 3;
    *(u16 *)(moby + 0x34) |= 0x100;
    *(f32 *)(pvars + 0x70) = 0.5f;
    *(f32 *)(pvars + 0x74) = 0.1f;
    *(f32 *)(pvars + 0x78) = 0.75f;
    *(f32 *)(pvars + 0x7C) = 1.25f;
    *(f32 *)(pvars + 0x80) = 1.553343f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 10;
        *(f32 *)(pvars + 0x30) = 10.0f;
    }
    pvars[0x39] = 1;
    pvars[0x3E] = 1;
    pvars[0x3F] = 0;
    *(f32 *)(pvars + 0x40) = 1.0f;
    moby_set_state(moby, 2, 0);
    if (moby[0x43] != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    if (*(s32 *)(pvars + 0x2E8) != -1) {
        moby_set_state(moby, 9, -1);
        if (moby[0x43] != 2) {
            moby_anim_blend(moby, 2, 0, 8);
        }
    } else if (*(s32 *)(pvars + 0x2EC) == 0) {
        moby_set_state(moby, 10, -1);
        if (moby[0x43] != 2) {
            moby_anim_blend(moby, 2, 0, 8);
        }
    }
    return 0;
}
/* localdecomp:end func_L11_003AB258 */
