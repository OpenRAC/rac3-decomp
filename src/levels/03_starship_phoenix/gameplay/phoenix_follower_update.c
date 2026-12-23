#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/phoenix_follower_update.h"

/* localdecomp:start func_L03_0039C888 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 item_owned_1e_us[]; __asm__(".extern D_00142CBE, 16");
extern u8 story_flag_0b[]; __asm__(".extern D_001426EB, 16");
extern s32 game_mode_current; __asm__(".extern D_001D6694_sda, 4");
extern f32 D_001DE380_sda[2]; __asm__(".extern D_001DE380_sda, 8");
extern f32 D_001DE388_sda[2]; __asm__(".extern D_001DE388_sda, 8");
extern u8 hero_position[];
extern u128_t *map_path_table_0039C888[]; __asm__(".extern D_L03_0021D8C0_0039C888, 16");
extern void phoenix_follower_init();
extern void moby_remove();
extern s32 game_mode_in_cutscene();
extern void phoenix_follower_events_update();
extern f32 vec_distance_xy();
extern void walker_step_in_place();
extern s32 timer_tick();
extern s32 rand_int();
extern s32 rand_below();
extern void moby_anim_blend();
extern void moby_set_state();
extern s32 point_in_shape_group();
extern void nav_goal_update();
extern void phoenix_follower_walk_to();
extern void phoenix_follower_run_start();
extern void walker_step_facing_point();
extern void phoenix_follower_idle_start();
extern void phoenix_follower_walk_start();
extern f32 dist2_xy();
extern f32 moby_anim_frame_number();
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 timer_tick_short();
extern s32 moby_state_entered();

typedef struct PhoenixFollowerMoby PhoenixFollowerMoby;
typedef struct PhoenixFollowerPvars PhoenixFollowerPvars;
struct PhoenixFollowerPvars {
    u8 p0[0x120]; u8 x120[0x80]; u8 x1A0[0x174]; s32 x314; u8 p318[4]; s32 x31C; u8 p320[0x10];
    f32 x330; f32 x334; s16 x338; s16 x33A; s16 x33C; s16 x33E; s32 x340;
};
struct PhoenixFollowerMoby {
    u8 p0[0x10]; u8 x10[8]; f32 x18; u8 p1C[4]; u8 x20; u8 p21[0xF]; u8 x30; u8 x31; u8 p32[2]; u16 x34;
    u8 p36[0xC]; u8 x42; u8 x43; u8 p44[0x1C]; u8 x60; u8 p61[7]; PhoenixFollowerPvars *x68; u8 p6C[0x8C]; f32 xF8;
};

/* Update of a character that either follows the hero around (idle, walk, run) or goes round a
   path, now and then stopping to perform animations or climbing up and down at the first nodes. */
void phoenix_follower_update(PhoenixFollowerMoby *moby) {
    PhoenixFollowerPvars *pvars;
    f32 distance;
    int roll;
    phoenix_follower_init(moby);
    if (item_owned_1e_us[0] != 0) {
        moby_remove(moby);
        return;
    }
    if (game_mode_current == 2) {
        moby->x31 = 0;
        moby->x34 |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        moby->x31 = 1;
        moby->x34 &= 0xFFFE;
    }
    phoenix_follower_events_update(moby);
    pvars = moby->x68;
    distance = vec_distance_xy(moby->x10, hero_position);
    switch (moby->x20) {
    case 1:
        walker_step_in_place(moby);
        if (timer_tick(&pvars->x340)) {
            roll = rand_int(600, 900);
            pvars->x340 = (roll * 5 + 2) / 6;
            if (rand_below(2)) {
                if (moby->x43 != 8) moby_anim_blend(moby, 8, 0, 8);
            } else {
                if (moby->x43 != 3) moby_anim_blend(moby, 3, 0, 8);
            }
            moby_set_state(moby, 4, -1);
        }
        if (distance > 10.0f) {
            if (point_in_shape_group(hero_position, pvars->x31C) == 0) {
                if (distance >= 18.0f) {
                    phoenix_follower_run_start(moby, pvars);
                } else {
                    phoenix_follower_walk_start(moby, pvars);
                }
            }
        }
        break;
    case 4:
    case 5:
        if (moby->x60 & 2) {
            phoenix_follower_idle_start(moby, pvars);
        }
        break;
    case 3:
        nav_goal_update(moby, pvars->x120, 0, 0);
        phoenix_follower_walk_to(moby, pvars->x120, pvars);
        if (distance < 6.0f || point_in_shape_group(hero_position, pvars->x31C) != 0) {
            phoenix_follower_idle_start(moby, pvars);
        } else if (distance > 20.0f) {
            phoenix_follower_run_start(moby, pvars);
        }
        break;
    case 2:
        nav_goal_update(moby, pvars->x120, 0, 0);
        walker_step_facing_point(moby, pvars->x120);
        if (distance < 4.0f || point_in_shape_group(hero_position, pvars->x31C) != 0) {
            phoenix_follower_idle_start(moby, pvars);
        } else if (distance < 16.0f) {
            phoenix_follower_walk_start(moby, pvars);
        }
        break;
    case 6: {
        u128_t *tab = map_path_table_0039C888[pvars->x314];
        u128_t v = tab[pvars->x338 + 1];
        phoenix_follower_walk_to(moby, &v, pvars);
        if (story_flag_0b[0] == 0 && rand_below(0x2D0) == 0) {
            if (rand_below(2)) {
                if (moby->x43 != 3) moby_anim_blend(moby, 3, 0, 3);
            } else {
                if (moby->x43 != 8) moby_anim_blend(moby, 8, 0, 3);
            }
            moby_set_state(moby, 10, -1);
        } else {
            distance = dist2_xy(moby->x10, (u8 *)tab + ((pvars->x338 << 4) + 0x10));
            if (distance < 0.0001f) {
                u128_t *t2 = map_path_table_0039C888[pvars->x314];
                u16 s = pvars->x338;
                pvars->x33E = s;
                pvars->x338 = s + (u16)pvars->x33A;
                if (pvars->x338 >= *(s32 *)t2) {
                    int n = *(u16 *)t2 - 2;
                    pvars->x33A = -1;
                    pvars->x338 = n;
                }
                if (pvars->x338 < 0) {
                    pvars->x338 = 1;
                    pvars->x33A = 1;
                }
                if (pvars->x33E < 2) {
                    if (rand_below(4) == 0) {
                        pvars->x330 = moby->x18;
                        pvars->x334 = 0;
                        if (moby->x43 != 4) moby_anim_blend(moby, 4, 0, 3);
                        moby_set_state(moby, 7, -1);
                    }
                }
            }
        }
        break;
    }
    case 7:
        if (moby->x42 == 4 && moby_anim_frame_number(moby) > 8.0f) {
            int i = pvars->x33E;
            pvars->x334 += (D_001DE380_sda[i] - pvars->x334) * 0.18f;
            moby->xF8 = angle_add(moby->xF8, angle_sub(D_001DE388_sda[i], moby->xF8) * 0.1f);
            moby->x18 = pvars->x330 + pvars->x334;
        }
        if (moby->x60 & 2) {
            roll = rand_int(60, 120);
            pvars->x33C = (roll * 5 + 2) / 6;
            if (moby->x43 != 5) moby_anim_blend(moby, 5, 0, 3);
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        if (timer_tick_short(&pvars->x33C)) {
            if (moby->x43 != 6) moby_anim_blend(moby, 6, 0, 3);
            moby_set_state(moby, 9, -1);
        }
        break;
    case 9:
        if (moby->x42 == 6 && moby_anim_frame_number(moby) > 1.0f) {
            pvars->x334 = pvars->x334 * 0.96000004f;
            moby->x18 = pvars->x330 + pvars->x334;
        }
        if (moby->x60 & 2) {
            if (moby->x43 != 1) moby_anim_blend(moby, 1, 0, 3);
            moby_set_state(moby, 6, -1);
        }
        break;
    case 10:
    case 11:
        if (moby->x60 & 2) {
            if (moby->x43 != 1) moby_anim_blend(moby, 1, 0, 3);
            moby_set_state(moby, 6, -1);
        }
        break;
    case 12:
        if (moby_state_entered(moby)) {
            pvars->x340 = rand_int(0x177, 0x2EE);
        }
        if (timer_tick(&pvars->x340)) {
            if (moby->x43 != 9) moby_anim_blend(moby, 9, 0, 15);
            moby_set_state(moby, 13, -1);
        }
        break;
    case 13:
        if (moby->x60 & 2) {
            if (moby->x43 != 7) moby_anim_blend(moby, 7, 0, 15);
            moby_set_state(moby, 12, -1);
        }
        break;
    }
    moby_look_at_update(moby, pvars->x1A0, 2, 4, moby->x20 == 1 || moby->x20 == 12);
}
/* localdecomp:end func_L03_0039C888 */

/* localdecomp:start func_L03_0039D038 */
extern f32 func_00431070(f32, f32);
extern void phoenix_follower_path_start(u8 *, u8 *);
extern void phoenix_follower_idle_start(void *, void *);
extern void func_00446C10(u8 *, u8 *, u8 *);
extern u8 story_flag_08[];
extern u8 *hero_moby[];

/* First-frame setup of the character: walking parameters and an idle timer, then starts it on
   its path or standing, depending on `story_flag_08`. */
void phoenix_follower_init(u8 *moby) {
    u8 *pvars;
    f32 idle_time;
    if (moby[0x20] == 0) {
        pvars = *(u8 **)(moby + 0x68);
        idle_time = func_00431070(300.0f, 600.0f);
        *(f32 *)(pvars + 0x30) = 1.0f;
        *(f32 *)(pvars + 0x38) = 1.0f;
        *(f32 *)(pvars + 0x50) = 0.010053097f;
        *(f32 *)(pvars + 0x34) = 0.2f;
        *(f32 *)(pvars + 0x40) = 1.4835298f;
        *(f32 *)(pvars + 0x3C) = 1.0f;
        *(s32 *)(pvars + 0x340) = (s32)((idle_time * 5.0f + 2.0f) / 6.0f);
        *(f32 *)(pvars + 0x60) = 0.34906584f;
        *(f32 *)(pvars + 0x5C) = 0.00392f;
        *(f32 *)(pvars + 0x64) = 0.01f;
        *(f32 *)(pvars + 0x4C) = 0.50265485f;
        *(f32 *)(pvars + 0x54) = 0.010053097f;
        if (story_flag_08[0] != 0) {
            phoenix_follower_path_start(moby, pvars);
        } else {
            moby[0x30] = 0xFF;
            func_00446C10(moby, hero_moby[0], pvars + 0x120);
            phoenix_follower_idle_start(moby, pvars);
        }
    }
}
/* localdecomp:end func_L03_0039D038 */

/* localdecomp:start func_L03_0039D188 */
extern u8 story_flags[];
extern u16 D_00143954[];
extern u16 D_001A864C[];
extern s32 help_state[];
extern u8 hero_position[];
extern s32 moby_array;
extern s32 D_00142C10[];
extern u8 game_camera_position[];
extern s32 point_in_cuboid();
extern void moby_set_triggered();
extern void objectives_refresh_all();
extern void phoenix_follower_path_start();
extern f32 vec_distance_squared();
extern void moby_ground_probe();
extern s32 damage_queue_get();
extern void moby_anim_blend();
extern void moby_set_state();

typedef struct {
    u8 p0[0x20]; u8 x20; u8 p21[0xF]; u8 x30; u8 x31; u8 p32[2]; u8 x34; u8 p35[0xE]; u8 x43;
    u8 p44[0x23]; u8 x67; u8 p68[4]; u8 x6C; u8 p6D[2]; u8 x6F; u8 p70[0x38]; u8 xA8;
} PhoenixFollowerEventMoby;
typedef struct { u8 p[0x310]; s32 x310; u8 p314[4]; s32 x318; } PhoenixFollowerEventPvars;

/* Per-frame events of the character: triggers a one-time scene when the hero enters its cuboid,
   switches it to its path when flagged, probes the ground and reacts to hits. */
void phoenix_follower_events_update(PhoenixFollowerEventMoby *moby) {
    PhoenixFollowerEventPvars *pvars = *(PhoenixFollowerEventPvars **)((u8 *)moby + 0x68);
    if (story_flags[8] == 0) {
        if (D_00143954[0] == 0 || (D_001A864C[0] != 0 && help_state[0] == 0 && help_state[9] == -1)) {
            if (point_in_cuboid(hero_position, pvars->x310, 0) != 0) {
                moby_set_triggered(moby_array + (pvars->x318 << 8), 1);
                story_flags[8] = 1;
                objectives_refresh_all();
            }
        }
    }
    if (moby->x20 < 6 && (D_00142C10[0] & 0x10000)) {
        phoenix_follower_path_start(moby, pvars);
    }
    if (((moby->x34) ^ 1) & 1) {
        if (moby->x31 != 0) {
            if (vec_distance_squared(game_camera_position, (u8 *)moby + 0x10) < 576.0f) {
                moby_ground_probe(moby);
                moby->x6F = 0x16;
            }
        }
    }
    if ((u8)(moby->x20 - 1) < 4) {
        if (damage_queue_get(moby, -1, 0) != 0) {
            if (moby->x43 != 10) moby_anim_blend(moby, 10, 4, 2);
            moby_set_state(moby, 5, -1);
        }
    } else {
        if (moby->x20 == 6) {
            if (damage_queue_get(moby, -1, 0) != 0) {
                if (moby->x43 != 10) moby_anim_blend(moby, 10, 4, 2);
                moby_set_state(moby, 11, -1);
            }
        }
    }
    moby->xA8 = 0xFF;
}
/* localdecomp:end func_L03_0039D188 */

/* localdecomp:start func_L03_0039D380 */
#include "vu0.h"
typedef struct { u8 pad0[0x43]; u8 b43; } PhoenixFollowerIdleMoby;
typedef struct { u8 pad0[0x58]; s32 f58; u8 pad5C[0x74]; vu0_v4 vD0; } PhoenixFollowerIdlePvars;
/* Stops the character: picks one of two idle animations, clears its speed and goes to state 1. */
void phoenix_follower_idle_start(void *moby_arg, void *pvars_arg) {
    PhoenixFollowerIdleMoby *moby = moby_arg;
    PhoenixFollowerIdlePvars *pvars = pvars_arg;
    if (rand_below(2) != 0) {
        if (moby->b43 != 7) {
            moby_anim_blend(moby, 7, 0, 8);
        }
    } else if (moby->b43 != 0) {
        moby_anim_blend(moby, 0, 0, 8);
    }
    pvars->f58 = 0;
    qzero(&pvars->vD0);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L03_0039D380 */

/* localdecomp:start func_L03_0039D418 */
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void vec_set_length(u8 *, u8 *, f32);
extern void nav_goal_set_moby(u8 *, u8 *, u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern u8 *hero_moby[];

/* Makes the character walk after the hero (state 3). */
void phoenix_follower_walk_start(u8 *moby, u8 *pvars) {
    if (moby[0x43] != 1) moby_anim_blend(moby, 1, 0, 8);
    *(f32 *)(pvars + 0x50) = 0.002f;
    *(f32 *)(pvars + 0x54) = 0.004f;
    *(f32 *)(pvars + 0x58) = 0.0600000024f;
    if (0.0600000024f < *(f32 *)(pvars + 0xE0)) {
        vec_set_length(pvars + 0xD0, pvars + 0xD0, 0.0600000024f);
        *(f32 *)(pvars + 0xE0) = *(f32 *)(pvars + 0x58);
    }
    nav_goal_set_moby(moby, hero_moby[0], pvars + 0x120);
    moby_set_state(moby, 3, -1);
}
/* localdecomp:end func_L03_0039D418 */

/* localdecomp:start func_L03_0039D4D8 */
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void nav_goal_set_moby(u8 *, u8 *, u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern u8 *hero_moby[];

/* Makes the character run after the hero (state 2). */
void phoenix_follower_run_start(u8 *moby, u8 *pvars) {
    if (moby[0x43] != 2) {
        moby_anim_blend(moby, 2, 0, 8);
    }
    *(f32 *)(pvars + 0x58) = 0.24000001f;
    *(f32 *)(pvars + 0x50) = 0.0048f;
    *(f32 *)(pvars + 0x54) = 0.006f;
    nav_goal_set_moby(moby, hero_moby[0], pvars + 0x120);
    moby_set_state(moby, 2, -1);
}
/* localdecomp:end func_L03_0039D4D8 */

/* localdecomp:start func_L03_0039D578 */
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern u8 *map_path_table[];
extern s32 D_00142C14[];
extern s32 D_001DE390_sda;
__asm__(".extern D_001DE390_sda, 4");

/* Puts the character at the start of its path in state 6, or, if bit 0x200000 of D_00142C14 is
   set, at a fixed spot in state 12. */
void phoenix_follower_path_start(u8 *moby, u8 *pvars) {
    *(u128_t *)(moby + 0x10) = *(u128_t *)(map_path_table[*(s32 *)(pvars + 0x314)] + 0x10);
    if (moby[0x43] != 1) moby_anim_blend(moby, 1, 0, 0);
    *(f32 *)(pvars + 0x58) = 0.060000002f;
    *(f32 *)(pvars + 0x4C) = 0.12566371f;
    *(f32 *)(pvars + 0x50) = 0.0025132743f;
    *(f32 *)(pvars + 0x54) = 0.0025132743f;
    pvars[0x344] = 0xFF;
    *(s16 *)(pvars + 0x338) = 1;
    *(s16 *)(pvars + 0x33A) = 1;
    moby_set_state(moby, 6, -1);
    moby[0x30] = 0x40;
    if (D_00142C14[0] & 0x200000) {
        *(u128_t *)(moby + 0x10) = *(u128_t *)&D_001DE390_sda;
        *(f32 *)(moby + 0xF8) = 1.5707964f;
        if (moby[0x43] != 7) moby_anim_blend(moby, 7, 0, 0);
        moby_set_state(moby, 12, -1);
    }
}
/* localdecomp:end func_L03_0039D578 */

/* localdecomp:start func_L03_0039D6A8 */
#include "vu0.h"
typedef struct { u8 pad0[0x10]; vu0_v4 v10; u8 pad20[0x22]; u8 b42; u8 pad43[0xB5]; f32 fF8; } PhoenixFollowerWalkMoby;
typedef struct { u8 pad0[0x320]; vu0_v4 v320; u8 pad330[0x14]; u8 b344; } PhoenixFollowerStepPvars;
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_point_position(void *, s32, void *);
/* Walks the character towards a point. While turning in animation 1 it shifts the moby so the
   planted foot stays where it was. */
void phoenix_follower_walk_to(void *moby_arg, void *goal, void *pvars_arg) {
    PhoenixFollowerWalkMoby *moby = moby_arg;
    PhoenixFollowerStepPvars *pvars = pvars_arg;
    f32 *t = goal;
    vu0_v4 foot;
    vu0_v4 slip;
    s32 foot_index;
    if (moby->b42 == 1 && 0.17453292f < angle_between(fast_atan2(t[0] - moby->v10.x, t[1] - moby->v10.y), moby->fF8)) {
        f32 x;
        foot_index = 0;
        x = moby_anim_frame_number(moby);
        if (2.5f <= x && x < 18.0f) foot_index = 1;
        walker_step_facing_point(moby, goal);
        moby_point_position(moby, foot_index, &foot);
        if (pvars->b344 == foot_index) {
            vec_sub_ba(&slip, &pvars->v320, &foot);
            slip.z = 0;
            vec_add_ba(&moby->v10, &moby->v10, &slip);
        } else {
            pvars->v320 = foot;
        }
        pvars->b344 = foot_index;
    } else {
        pvars->b344 = 0xFF;
        walker_step_facing_point(moby, goal);
    }
}
/* localdecomp:end func_L03_0039D6A8 */
