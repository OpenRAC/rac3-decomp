#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int s128_0039AA50 __attribute__((mode(TI)));

/* localdecomp:start func_L08_0039B088 */
extern s32 game_mode_current_splitters;
extern s32 level_current;
extern u8 *moby_array;
extern s32 D_L08_001F1FC0[];
extern s32 hero_moby[];
extern u8 hero[];

extern s32 splitter_large_upkeep(u8 *);
extern void moby_sounds_stop(u8 *, s32);
extern s32 moby_substate_entered(u8 *);
extern s32 moby_state_entered(u8 *);
extern s16 rand_int(s32, s32);
extern s32 moby_is_triggered();
extern s32 timer_tick_short(void *);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void splitter_large_split(u8 *);
extern void splitter_large_burst(u8 *);
extern void splitter_large_death_puff(u8 *);
extern void splitter_large_visuals(void *);
extern void splitter_large_trail(u8 *);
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
extern s32 anim_frame_reached(f32, u8 *);
extern void walker_move_by(u8 *, void *);
extern void walker_step_facing_point(u8 *, void *);
extern void ball_damage_pushed_at_joint(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern void launch_start(f32, u8 *, void *, s32, s32, s32);
extern s32 launch_step(u8 *, void *);
extern s32 enemy_knockback_update(u8 *, void *);

/* Field access through a struct member, as the original's structs give: gcc 2.95's alias
 * analysis (MEM_IN_STRUCT_P against a fixed scalar) lets the scheduler move global loads
 * above these stores, as retail does. */
#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S64(p, o) (((struct { u8 _p[o]; long v; } *)(p))->v)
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

/* Update of the large splitting enemy. The sub-state picks the behavior (waiting, asleep until
   triggered, noticing the player, hit reaction) and the state runs it: idle, wander, chase,
   attack, and death. It is hidden during cutscenes, and on death it splits in two and bursts. */
void splitter_large_update(u8 *moby) {
    vu0_v4 v;
    vu0_v4 offset;
    vu0_v4 step;
    vu0_v4 leap_dir;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *trigger_moby;
    s32 hit_result;
    s32 trigger_ready;
    f32 angle, radius, frame;
    u8 *yaw_ptr;
    u8 *yaw_ptr3;
    f32 *goal_z;

    if (splitter_large_upkeep(moby) != 0) goto kill;

    if (game_mode_current_splitters == 2) {
        if ((U8(moby, 0x34) ^ 1) & 1) {
            S32(moby, 0x98) = 0;
            U16(moby, 0x34) = (U16(moby, 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
            S32(pvars, 0x328) = 1;
        }
        return;
    }

    if (S32(pvars, 0x328) != 0) {
        restore_flags(moby);
        S32(pvars, 0x328) = 0;
    }

    switch (U8(moby, 0x95)) {
    case 0:
        if (moby_substate_entered(moby) != 0 && S16(pvars, 0x2D6) == 0) {
            S16(pvars, 0x2D6) = (rand_int(0, 100) * 5 + 2) / 6;
        }
        if (level_current != 8) {
            trigger_ready = 1;
        } else if (S32(pvars, 0x300) == -1) {
            trigger_ready = 1;
        } else {
            trigger_ready = moby_is_triggered(moby_array + (S32(pvars, 0x300) << 8)) != 0;
        }
        if (S32(pvars, 0x314) != 0) {
            S32(moby, 0x98) = 0;
            U16(moby, 0x34) = (U16(moby, 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
        }
        if (S16(pvars, 0x234) == 1 && timer_tick_short(pvars + 0x2D6) != 0 && trigger_ready) {
            if (U8(moby, 0x43) != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 5, 2);
            if (S32(pvars, 0x314) != 0) {
                restore_flags(moby);
                if (U8(moby, 0x43) != 9) {
                    moby_anim_blend(moby, 9, 1, 2);
                }
                F32(pvars, 0x324) = F32(moby, 0xF8);
                moby_set_state(moby, 3, -1);
            }
        } else if (S32(pvars, 0x2D8) != 0 && timer_tick_short(pvars + 0x2D6) != 0) {
            moby_set_state(moby, 4, 1);
            S32(pvars, 0x2D8) = 0;
            if (S32(pvars, 0x2D0) < 250) {
                S32(pvars, 0x2D0) = (rand_int(480, 600) * 5 + 2) / 6;
            }
        }
        break;
    case 4:
        if (S32(pvars, 0x300) != -1) {
            trigger_moby = moby_array + (S32(pvars, 0x300) << 8);
            if (S32(pvars, 0x304) == 0) {
                if (trigger_moby == 0 || U8(trigger_moby, 0x20) == 0xFE || U8(trigger_moby, 0x20) == 0xFD) {
                    restore_flags(moby);
                    if (U8(moby, 0x43) != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                    moby_set_state(moby, 5, 2);
                }
            } else if (S32(pvars, 0x304) == 1 && moby_is_triggered(trigger_moby) != 0) {
                restore_flags(moby);
                if (U8(moby, 0x43) != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 5, 2);
            }
        } else if (S32(pvars, 0x308) != -1) {
            u8 *watched_moby = moby_array + (S32(pvars, 0x308) << 8);
            if (watched_moby == 0 || U8(watched_moby, 0x20) == 0xFE || U8(watched_moby, 0x20) == 0xFD) {
                restore_flags(moby);
                if (U8(moby, 0x43) != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 5, 2);
            }
        }
        break;
    case 1:
        if (S16(pvars, 0x234) == 1) {
            if (U8(moby, 0x43) != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 5, 2);
        } else if (S32(pvars, 0x2D0) == 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2:
        if (S16(pvars, 0x234) != 1 && moby_substate_entered(moby) == 0) {
            moby_set_state(moby, 1, 0);
            if (U8(moby, 0x43) != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
            S32(pvars, 0x2D0) = (rand_int(580, 600) * 5 + 2) / 6;
        }
        break;
    case 3:
        hit_result = enemy_knockback_update(moby, pvars + 0x160);
        if ((hit_result & 1) || F32(pvars, 0x30) <= 0.0f) {
            splitter_large_split(moby);
            splitter_large_burst(moby);
            S32(moby, 0x98) = 0;
            U16(moby, 0x34) |= 0x41;
            moby_set_state(moby, 10, 5);
            return;
        }
        if ((hit_result & 2) || moby_anim_frame_number(moby) > 17.0f) {
            if (S16(pvars, 0x234) == 1) {
                if (U8(moby, 0x43) != 0) {
                    moby_anim_blend(moby, 0, 0, 6);
                }
                moby_set_state(moby, 5, 2);
            } else {
                moby_set_state(moby, 4, 1);
                S32(pvars, 0x2D0) = (rand_int(580, 600) * 5 + 2) / 6;
            }
        }
        break;
    }

    switch (U8(moby, 0x20)) {
    case 1:
        if ((U8(moby, 0x60) & 2) && S64(pvars, 0x310) == 0) {
            if (U8(moby, 0x43) != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 10:
        splitter_large_death_puff(moby);
        if (U16(moby, 0x96) < 34) break;
    kill:
        moby_remove(moby);
        return;
    case 2:
        if (moby_state_entered(moby) != 0) {
            angle = rand_angle();
            radius = rand_range(4.0f, 8.0f);
            qzero(pvars + 0x2F0);
            F32(pvars, 0x2F0) = fast_cos(angle) * radius;
            F32(pvars, 0x2F4) = fast_sin(angle) * radius;
            vec_add_ab(pvars + 0x2F0, pvars + 0x2F0, pvars + 0x2E0);
            S16(pvars, 0x2D4) = rand_int(300, 530);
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
            vec_set_length(3.0f, &offset, moby + 0xC0);
            vec_add_ba(&v, moby + 0x10, &offset);
            walker_frame_move_to(moby, &v);
            if (angle_between(F32(moby, 0xF8), fast_atan2(F32(pvars, 0x2F0) - F32(moby, 0x10), F32(pvars, 0x2F4) - F32(moby, 0x14))) > 0.17453292f) {
                vec_rotate_axis(moby + 0xC0, moby + 0xC0, moby + 0xE0, 0.09075713f);
                vec_rotate_axis(moby + 0xD0, moby + 0xD0, moby + 0xE0, 0.09075713f);
                F32(moby, 0xF8) = fast_atan2(F32(moby, 0xC0), F32(moby, 0xC4));
            }
        } else {
            u8 *yaw_ptr2;
            walker_step(F32(moby, 0xF8), moby, pvars + 0x2F0);
            yaw_ptr2 = moby + 0xF8;
            angle_approach(yaw_ptr2, fast_atan2(F32(pvars, 0x2F0) - F32(moby, 0x10), F32(pvars, 0x2F4) - F32(moby, 0x14)), 0.0050265486f, 0.0050265486f, 0.12566371f, pvars + 0x2DC, 0);
        }
        if (vec_distance_xy(moby + 0x10, pvars + 0x2F0) < 0.75f) {
            angle = rand_angle();
            radius = rand_range(2.0f, 6.0f);
            qzero(pvars + 0x2F0);
            F32(pvars, 0x2F0) = fast_cos(angle) * radius;
            F32(pvars, 0x2F4) = fast_sin(angle) * radius;
            vec_add_ab(pvars + 0x2F0, pvars + 0x2F0, pvars + 0x2E0);
        }
        if (timer_tick_short(pvars + 0x2D4) != 0) {
            if (U8(moby, 0x43) != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
            moby_set_state(moby, 1, -1);
        }
        splitter_large_trail(moby);
        break;
    case 3:
        yaw_ptr = moby + 0xF8;
        angle_approach(yaw_ptr, fast_atan2(F32(pvars, 0x220) - F32(moby, 0x10), F32(pvars, 0x224) - F32(moby, 0x14)), 0.004886922f, 0.0018849557f, 0.06981318f, pvars + 0x2DC, 0);
        if (moby_state_entered(moby) != 0) {
            S32(pvars, 0x314) = 0;
            F32(pvars, 0x2E8) = F32(moby, 0x18);
            F32(pvars, 0x2F8) = F32(moby, 0x18);
        }
        if (U8(moby, 0x42) == 9) {
            frame = moby_anim_frame_number(moby);
            if (frame > 8.0f && frame < 19.0f) {
                leap_dir.x = fast_cos(F32(pvars, 0x324));
                leap_dir.y = fast_sin(F32(pvars, 0x324));
                leap_dir.z = 0.0f;
                vec_set_length(0.13636364f, &step, &leap_dir);
                vec_add_ba(&v, moby + 0x10, &step);
            }
            if (frame > 8.0f && frame < 14.0f) {
                approach_eased(&v.z, F32(pvars, 0x2F8) + 1.5f + 1.0f, 0.75f, 1.5f, 0.1875f, pvars + 0x318);
            }
            if (frame == 14.0f) {
                S32(pvars, 0x318) = 0;
            }
            if (frame > 14.0f && frame < 19.0f) {
                F32(moby, 0x48) = 0.7f;
                goal_z = &v.z;
                approach_eased(goal_z, raycast_down_height_front(0.5f, moby + 0x10, 0, 0), 0.14999999f, 1.8f, 0.089999996f, pvars + 0x318);
            }
            if (frame > 8.0f && frame < 19.0f) {
                vec_sub_ab(&offset, &v, moby + 0x10);
                walker_move_by(moby, &offset);
            }
        }
        if (U8(moby, 0x60) & 2) {
            F32(moby, 0x48) = 1.0f;
            moby_set_state(moby, 5, -1);
            if (U8(moby, 0x43) != 0) {
                moby_anim_blend(moby, 0, 0, 5);
            }
        }
        break;
    case 5:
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
            walker_frame_move_to(moby, pvars + 0x220);
            F32(moby, 0xF8) = fast_atan2(F32(moby, 0xC0), F32(moby, 0xC4));
        } else {
            walker_step_facing_point(moby, pvars + 0x220);
        }
        if (vec_distance_xy(moby + 0x10, pvars + 0x220) < 1.5f
            && angle_between(F32(moby, 0xF8), fast_atan2(F32(pvars, 0x220) - F32(moby, 0x10), F32(pvars, 0x224) - F32(moby, 0x14))) < 0.43633232f) {
            if (U8(moby, 0x43) != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            moby_set_state(moby, 6, -1);
        }
        splitter_large_trail(moby);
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
            walker_set_params(0.051200002f, 0.56000006f, 0.010053097f, 0.25132743f, moby);
        }
        if (U8(moby, 0x42) == 1 && anim_frame_reached(30.0f, moby) != 0) {
            moby_set_state(moby, 7, -1);
            if (U8(moby, 0x43) != 7) {
                moby_anim_blend(moby, 7, 0, 5);
            }
        }
        if (moby_anim_frame_number(moby) > 11.0f && moby_anim_frame_number(moby) < 18.0f && U8(moby, 0x42) == 1) {
            ball_damage_pushed_at_joint(moby, 0, 0.75f, S32(pvars, 0x230) == hero_moby[0] ? 1 : 0x10001, (f32)U8(pvars, 0x45), 1.5f, 0, 1, 0);
        }
        break;
    case 7:
        if (U8(moby, 0x60) & 2) {
            moby_set_state(moby, 5, -1);
            if (U8(moby, 0x43) != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        break;
    }
    splitter_large_visuals(moby);
}
/* localdecomp:end func_L08_0039B088 */
