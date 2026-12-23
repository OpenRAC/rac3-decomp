#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int Q __attribute__((mode(TI)));

/* localdecomp:start func_L08_0039F5E0 */
extern s32 game_mode_current_splitters;
extern s32 level_current;
extern u8 *moby_array;
extern s32 D_L08_001F1FC0[];
extern s32 hero_moby[];
extern u8 hero[];

extern s32 splitter_small_upkeep(u8 *);
extern void moby_sounds_stop(u8 *, s32);
extern s32 moby_substate_entered(u8 *);
extern s32 moby_state_entered(u8 *);
extern s16 rand_int(s32, s32);
extern s32 moby_is_triggered();
extern s32 timer_tick_short(void *);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void splitter_small_die(u8 *);
extern void splitter_small_burst(u8 *);
extern void splitter_small_death_puff(u8 *);
extern void splitter_small_visuals(u8 *);
extern void splitter_small_trail(u8 *);
extern void moby_remove(u8 *);
extern f32 raycast_down_height_front(f32, void *, s32, s32);
extern void approach_eased(void *, f32, f32, f32, f32, void *);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 point_in_shape_group(void *, s32);
extern void walker_set_params(f32, f32, f32, f32, u8 *);
extern void vec_set_length(f32, void *, void *);
extern void walker_frame_move_to(u8 *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void walker_step(f32, u8 *, void *);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern f32 vec_distance_xy(void *, void *);
extern f32 moby_anim_frame_number(u8 *);
extern void walker_move_by(u8 *, void *);
extern void walker_step_facing_point(u8 *, void *);
extern void ball_damage_pushed_at_joint(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern void launch_start(f32, u8 *, void *, s32, s32, s32);
extern s32 launch_step(u8 *, void *);

/* Field access through a struct member, as the original's structs give: gcc 2.95's alias
 * analysis (MEM_IN_STRUCT_P against a fixed scalar) lets the scheduler move global loads
 * above these stores, as retail does. */
#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S32(p, o) (((struct { u8 _p[o]; s32 v; } *)(p))->v)
#define F32(p, o) (((struct { u8 _p[o]; f32 v; } *)(p))->v)

/* Makes a hidden moby visible and solid again, taking its flag 0x1000 and collision from its
   class. */
static inline void restore_flags(u8 *moby) {
    u8 *moby_class = *(u8 **)(moby + 0x24);
    U16(moby, 0x34) &= ~0x41;
    U16(moby, 0x34) |= U16(moby_class, 0x44) & 0x1000;
    S32(moby, 0x98) = S32(moby_class, 0x10);
}

/* Update of the small splitting enemy. The sub-state picks the behavior (waiting, asleep until
   triggered, noticing the player, hit reaction) and the state runs it: idle, wander, chase,
   attack, and death. It can also be flung in an arc when it appears, and is removed if it leaves
   the level bounds; on death it bursts without splitting. */
void splitter_small_update(u8 *moby) {
    vu0_v4 v;
    vu0_v4 offset;
    vu0_v4 step;
    vu0_v4 leap_dir;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *trigger_moby;
    s32 shape_group;
    s32 point_ok;
    f32 angle, radius, frame, launch_yaw, yaw_to_moby;
    u8 *yaw_ptr;
    f32 *goal_z;
    u8 *ratchet;

    if (splitter_small_upkeep(moby) != 0) goto kill;

    if (game_mode_current_splitters == 2) {
        if ((U8(moby, 0x34) ^ 1) & 1) {
            S32(moby, 0x98) = 0;
            U16(moby, 0x34) = (U16(moby, 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
            S32(pvars, 0x250) = 1;
        }
        return;
    }

    if (S32(pvars, 0x250) != 0) {
        restore_flags(moby);
        S32(pvars, 0x250) = 0;
    }

    switch (U8(moby, 0x95)) {
    case 0:
        if (moby_substate_entered(moby) != 0 && S16(pvars, 0x196) == 0) {
            S16(pvars, 0x196) = (rand_int(0, 100) * 5 + 2) / 6;
        }
        if (level_current == 8 && S32(pvars, 0x1C0) != -1) {
            moby_is_triggered(moby_array + (S32(pvars, 0x1C0) << 8));
        }
        if (S32(pvars, 0x1C4) == 1) {
            S32(moby, 0x98) = 0;
            U16(moby, 0x34) = (U16(moby, 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
        }
        if (S16(pvars, 0x174) == 1 && timer_tick_short(pvars + 0x196) != 0 && U8(moby, 0x20) != 1 && U8(moby, 0x20) != 2) {
            if (U8(moby, 0x43) != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 6, 2);
            if (S32(pvars, 0x1C4) == 1) {
                restore_flags(moby);
                if (U8(moby, 0x43) != 5) {
                    moby_anim_blend(moby, 5, 2, 2);
                }
                F32(pvars, 0x1D8) = F32(moby, 0xF8);
                moby_set_state(moby, 9, -1);
            }
        } else if (S32(pvars, 0x198) != 0 && timer_tick_short(pvars + 0x196) != 0) {
            moby_set_state(moby, 5, 1);
            S32(pvars, 0x198) = 0;
            if (S32(pvars, 0x190) < 250) {
                S32(pvars, 0x190) = (rand_int(480, 600) * 5 + 2) / 6;
            }
        }
        break;
    case 4:
        if (S32(pvars, 0x1C0) != -1) {
            trigger_moby = moby_array + (S32(pvars, 0x1C0) << 8);
            if (S32(pvars, 0x1C4) == 0) {
                if (trigger_moby == 0 || U8(trigger_moby, 0x20) == 0xFE || U8(trigger_moby, 0x20) == 0xFD) {
                    restore_flags(moby);
                    if (U8(moby, 0x43) != 2) {
                        moby_anim_blend(moby, 2, 0, 8);
                    }
                    moby_set_state(moby, 1, 2);
                }
            } else if (S32(pvars, 0x1C4) == 1 && moby_is_triggered(trigger_moby) != 0) {
                restore_flags(moby);
                if (U8(moby, 0x43) != 2) {
                    moby_anim_blend(moby, 2, 0, 8);
                }
                moby_set_state(moby, 1, 2);
            }
        } else if (S32(pvars, 0x1C8) != -1) {
            u8 *watched_moby = moby_array + (S32(pvars, 0x1C8) << 8);
            if (watched_moby == 0 || U8(watched_moby, 0x20) == 0xFE || U8(watched_moby, 0x20) == 0xFD) {
                restore_flags(moby);
                if (U8(moby, 0x43) != 2) {
                    moby_anim_blend(moby, 2, 0, 8);
                }
                moby_set_state(moby, 1, 2);
            }
        }
        break;
    case 1:
        if (S16(pvars, 0x174) == 1 && U8(moby, 0x20) != 1 && U8(moby, 0x20) != 2) {
            if (U8(moby, 0x43) != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 6, 2);
        } else if (S32(pvars, 0x190) == 0) {
            moby_set_state(moby, 3, 0);
        }
        break;
    case 2:
        if (S16(pvars, 0x174) != 1 && moby_substate_entered(moby) == 0) {
            moby_set_state(moby, 4, 0);
            if (U8(moby, 0x43) != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            S32(pvars, 0x190) = (rand_int(580, 600) * 5 + 2) / 6;
        }
        break;
    case 3:
        if (F32(pvars, 0x30) <= 0.0f) {
            splitter_small_die(moby);
            splitter_small_burst(moby);
            S32(moby, 0x98) = 0;
            U16(moby, 0x34) |= 0x41;
            moby_set_state(moby, 11, 5);
            return;
        }
        if (U8(moby, 0x43) != 0) {
            moby_anim_blend(moby, 0, 0, 8);
        }
        moby_set_state(moby, 6, 2);
        break;
    }

    switch (U8(moby, 0x20)) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            if (U8(moby, 0x43) != 2) {
                moby_anim_blend(moby, 2, 2, 2);
            }
            S16(pvars, 0x36) = 0x21;
        }
        if (D_L08_001F1FC0[0] != 1) {
            approach_eased(moby + 0x18, raycast_down_height_front(0.5f, moby + 0x10, 0, 0), 0.00392f, 0.00392f, 0.16000001f, pvars + 0x19C);
        }
        if (U8(moby, 0x60) & 2) {
            moby_set_state(moby, 3, -1);
            if (U8(moby, 0x43) != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
        }
    case 3:
        if ((D_L08_001F1FC0[0] != 0 || S32(pvars, 0x1C4) == 0) && (U8(moby, 0x60) & 2)) {
            if (U8(moby, 0x43) != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 4, -1);
        }
        break;
    case 11:
        splitter_small_death_puff(moby);
        if (U16(moby, 0x96) < 26) break;
        goto kill;
    case 4:
        if (moby_state_entered(moby) != 0) {
            do {
                point_ok = 1;
                angle = rand_angle();
                radius = rand_range(4.0f, 8.0f);
                qzero(pvars + 0x1B0);
                F32(pvars, 0x1B0) = fast_cos(angle) * radius;
                F32(pvars, 0x1B4) = fast_sin(angle) * radius;
                vec_add_ab(pvars + 0x1B0, pvars + 0x1B0, pvars + 0x1A0);
                shape_group = S32(pvars, 0x254);
                if ((u32)(shape_group + 1) >= 2 && point_in_shape_group(pvars + 0x1B0, shape_group) == 0) {
                    point_ok = 0;
                }
            } while (point_ok == 0);
            S16(pvars, 0x194) = rand_int(300, 530);
            if (level_current == 0x1C) {
                S32(pvars, 0xA8) |= 4;
                F32(pvars, 0x7C) = F32(pvars, 0x78) = 0.7f;
                U16(moby, 0x34) |= 0x100;
                F32(pvars, 0x80) = 12.566371f;
                S32(pvars, 0xA8) |= 1;
            }
            walker_set_params(0.0032000002f, 0.040000003f, 0.010053097f, 0.25132743f, moby);
        }
        if (level_current == 0x1C) {
            vec_set_length(3.0f, &offset, moby + 0xC0);
            vec_add_ba(&v, moby + 0x10, &offset);
            walker_frame_move_to(moby, &v);
            if (angle_between(F32(moby, 0xF8), fast_atan2(F32(pvars, 0x1B0) - F32(moby, 0x10), F32(pvars, 0x1B4) - F32(moby, 0x14))) > 0.17453292f) {
                vec_rotate_axis(moby + 0xC0, moby + 0xC0, moby + 0xE0, 0.09075713f);
                vec_rotate_axis(moby + 0xD0, moby + 0xD0, moby + 0xE0, 0.09075713f);
                F32(moby, 0xF8) = fast_atan2(F32(moby, 0xC0), F32(moby, 0xC4));
            }
        } else {
            walker_step(F32(moby, 0xF8), moby, pvars + 0x1B0);
            yaw_ptr = moby + 0xF8;
            angle_approach(yaw_ptr, fast_atan2(F32(pvars, 0x1B0) - F32(moby, 0x10), F32(pvars, 0x1B4) - F32(moby, 0x14)), 0.0050265486f, 0.0050265486f, 0.12566371f, pvars + 0x19C, 0);
        }
        if (vec_distance_xy(moby + 0x10, pvars + 0x1B0) < 0.75f) {
            angle = rand_angle();
            radius = rand_range(2.0f, 6.0f);
            qzero(pvars + 0x1B0);
            F32(pvars, 0x1B0) = fast_cos(angle) * radius;
            F32(pvars, 0x1B4) = fast_sin(angle) * radius;
            vec_add_ab(pvars + 0x1B0, pvars + 0x1B0, pvars + 0x1A0);
        }
        if (timer_tick_short(pvars + 0x194) != 0) {
            if (U8(moby, 0x43) != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            moby_set_state(moby, 3, -1);
        }
        splitter_small_trail(moby);
        break;
    case 9:
        yaw_ptr = moby + 0xF8;
        angle_approach(yaw_ptr, fast_atan2(F32(pvars, 0x160) - F32(moby, 0x10), F32(pvars, 0x164) - F32(moby, 0x14)), 0.0053756144f, 0.0018849557f, 0.09424779f, pvars + 0x19C, 0);
        if (moby_state_entered(moby) != 0) {
            S32(pvars, 0x1C4) = 0;
            F32(pvars, 0x1A8) = F32(moby, 0x18);
            F32(pvars, 0x1B8) = F32(moby, 0x18);
            splitter_small_burst(moby);
        }
        frame = moby_anim_frame_number(moby);
        if (U8(moby, 0x42) == 5) {
            F32(moby, 0x48) = 0.7f;
            if (frame > 8.0f && frame < 18.0f) {
                leap_dir.x = fast_cos(F32(pvars, 0x1D8));
                leap_dir.y = fast_sin(F32(pvars, 0x1D8));
                leap_dir.z = 0.0f;
                vec_set_length(0.25f, &step, &leap_dir);
                vec_add_ba(&v, moby + 0x10, &step);
            }
            if (frame > 8.0f && frame < 14.0f) {
                approach_eased(&v.z, F32(pvars, 0x1B8) + 2.0f + 1.0f, 0.8333333f, 1.6666666f, 0.20833333f, pvars + 0x1D4);
            }
            if (frame == 14.0f) {
                S32(pvars, 0x1D4) = 0;
            }
            if (frame > 14.0f && frame < 18.0f) {
                F32(moby, 0x48) = 0.7f;
                goal_z = &v.z;
                approach_eased(goal_z, raycast_down_height_front(0.5f, moby + 0x10, 0, 0), 0.20833333f, 2.5f, 0.125f, pvars + 0x1D4);
            }
            if (frame > 8.0f && frame < 18.0f) {
                vec_sub_ab(&offset, &v, moby + 0x10);
                walker_move_by(moby, &offset);
            }
        }
        if (frame > 24.0f) {
            F32(moby, 0x48) = 1.0f;
            moby_set_state(moby, 6, -1);
            if (U8(moby, 0x43) != 0) {
                moby_anim_blend(moby, 0, 0, 6);
            }
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            if (level_current == 0x1C) {
                S32(pvars, 0xA8) |= 4;
                F32(pvars, 0x7C) = F32(pvars, 0x78) = 0.7f;
                U16(moby, 0x34) |= 0x100;
                F32(pvars, 0x80) = 12.566371f;
                S32(pvars, 0xA8) |= 1;
            }
            walker_set_params(0.0064000003f, 0.080000006f, 0.010053097f, 0.25132743f, moby);
        }
        if (level_current == 0x1C) {
            walker_frame_move_to(moby, pvars + 0x160);
            F32(moby, 0xF8) = fast_atan2(F32(moby, 0xC0), F32(moby, 0xC4));
        } else {
            walker_step_facing_point(moby, pvars + 0x160);
        }
        if (vec_distance_xy(moby + 0x10, pvars + 0x160) < 1.5f
            && angle_between(F32(moby, 0xF8), fast_atan2(F32(pvars, 0x160) - F32(moby, 0x10), F32(pvars, 0x164) - F32(moby, 0x14))) < 0.43633232f) {
            if (U8(moby, 0x43) != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
            moby_set_state(moby, 7, -1);
        }
        splitter_small_trail(moby);
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            if (level_current == 0x1C) {
                S32(pvars, 0xA8) |= 4;
                F32(pvars, 0x7C) = F32(pvars, 0x78) = 0.7f;
                U16(moby, 0x34) |= 0x100;
                F32(pvars, 0x80) = 12.566371f;
                S32(pvars, 0xA8) |= 1;
            }
            walker_set_params(0.051200002f, 0.56000006f, 0.010053097f, 0.25132743f, moby);
        }
        if (U8(moby, 0x60) & 2) {
            moby_set_state(moby, 8, -1);
            if (U8(moby, 0x43) != 3) {
                moby_anim_blend(moby, 3, 7, 5);
            }
        }
        if (moby_anim_frame_number(moby) > 11.0f && moby_anim_frame_number(moby) < 18.0f && U8(moby, 0x42) == 4) {
            ball_damage_pushed_at_joint(moby, 0, 0.75f, S32(pvars, 0x170) == hero_moby[0] ? 1 : 0x10001, (f32)U8(pvars, 0x45), 1.5f, 0, 1, 0);
        }
        break;
    case 2: {
        if (moby_state_entered(moby) != 0) {
            F32(pvars, 0x200) = rand_range(0.012f, 0.016800001f);
            U8(pvars, 0x22D) = 3;
            S32(pvars, 0x210) = 0x200;
            F32(pvars, 0x218) = 0.5f;
            F32(pvars, 0x208) = 0.10000001f;
            F32(pvars, 0x20C) = 0.14000002f;
            S32(pvars, 0x214) = 12;
            F32(pvars, 0x244) = F32(pvars, 0x240) = -1.0f;
            ratchet = hero;
            yaw_to_moby = fast_atan2(F32(moby, 0x10) - F32(ratchet, 0x80), F32(moby, 0x14) - F32(ratchet, 0x84));
            if (S32(pvars, 0x1DC) != 0) {
                launch_yaw = angle_add(yaw_to_moby, 0.17453292f);
            } else {
                launch_yaw = angle_add(yaw_to_moby, -0.17453292f);
            }
            frame = launch_yaw;
            launch_start(frame, moby, pvars + 0x1F0, 6, 2, 0);
        }
        yaw_ptr = moby + 0xF8;
        angle_approach(yaw_ptr, fast_atan2(F32(pvars, 0x160) - F32(moby, 0x10), F32(pvars, 0x164) - F32(moby, 0x14)), 0.0053756144f, 0.0018849557f, 0.09424779f, pvars + 0x19C, 0);
        if (launch_step(moby, pvars + 0x1F0) & 1) {
            moby_set_state(moby, 1, 1);
        }
        if (F32(moby, 0x10) < 2.0f || F32(moby, 0x10) > 1021.0f || F32(moby, 0x14) < 2.0f || F32(moby, 0x14) > 1021.0f
            || F32(moby, 0x18) < 2.0f || F32(moby, 0x18) > 1021.0f) {
        kill:
            moby_remove(moby);
            return;
        }
        break;
    }
    case 8:
        if (U8(moby, 0x60) & 2) {
            moby_set_state(moby, 6, -1);
            if (U8(moby, 0x43) != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        break;
    }
    splitter_small_visuals(moby);
}
/* localdecomp:end func_L08_0039F5E0 */
