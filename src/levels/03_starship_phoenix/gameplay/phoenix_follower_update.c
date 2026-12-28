#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/phoenix_follower_update.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L03_0039C888 */
extern u8 item_owned_1e_us[]; __asm__(".extern D_00142CBE, 16");
extern u8 story_flag_0b[]; __asm__(".extern D_001426EB, 16");
extern s32 game_mode_current; __asm__(".extern D_001D6694_sda, 4");
extern f32 D_001DE380_sda[2]; __asm__(".extern D_001DE380_sda, 8");
extern f32 D_001DE388_sda[2]; __asm__(".extern D_001DE388_sda, 8");
extern u8 hero_position[];
extern vu0_q *map_path_table_0039C888[]; __asm__(".extern D_L03_0021D8C0_0039C888, 16");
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

typedef struct PhoenixFollowerPvars PhoenixFollowerPvars;

/* Update of a character that either follows the hero around (idle, walk, run) or goes round a
   path, now and then stopping to perform animations or climbing up and down at the first nodes. */
void phoenix_follower_update(struct Moby *moby) {
    PhoenixFollowerPvars *pvars;
    f32 distance;
    int roll;
    phoenix_follower_init(moby);
    if (item_owned_1e_us[0] != 0) {
        moby_remove(moby);
        return;
    }
    if (game_mode_current == 2) {
        moby->in_view = 0;
        moby->mode_flags |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        moby->in_view = 1;
        moby->mode_flags &= 0xFFFE;
    }
    phoenix_follower_events_update(moby);
    pvars = moby->pvar;
    distance = vec_distance_xy((u8 *)&moby->position, hero_position);
    switch (moby->state) {
    case 1:
        walker_step_in_place(moby);
        if (timer_tick(&pvars->timer2)) {
            roll = rand_int(600, 900);
            pvars->timer2 = (roll * 5 + 2) / 6;
            if (rand_below(2)) {
                if (moby->cur_seq != 8) moby_anim_blend(moby, 8, 0, 8);
            } else {
                if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 8);
            }
            moby_set_state(moby, 4, -1);
        }
        if (distance > 10.0f) {
            if (point_in_shape_group(hero_position, pvars->zone) == 0) {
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
        if (moby->anim_flags & 2) {
            phoenix_follower_idle_start(moby, pvars);
        }
        break;
    case 3:
        nav_goal_update(moby, &pvars->nav_goal.waypoint.x, 0, 0);
        phoenix_follower_walk_to(moby, &pvars->nav_goal.waypoint.x, pvars);
        if (distance < 6.0f || point_in_shape_group(hero_position, pvars->zone) != 0) {
            phoenix_follower_idle_start(moby, pvars);
        } else if (distance > 20.0f) {
            phoenix_follower_run_start(moby, pvars);
        }
        break;
    case 2:
        nav_goal_update(moby, &pvars->nav_goal.waypoint.x, 0, 0);
        walker_step_facing_point(moby, &pvars->nav_goal.waypoint.x);
        if (distance < 4.0f || point_in_shape_group(hero_position, pvars->zone) != 0) {
            phoenix_follower_idle_start(moby, pvars);
        } else if (distance < 16.0f) {
            phoenix_follower_walk_start(moby, pvars);
        }
        break;
    case 6: {
        vu0_q *tab = map_path_table_0039C888[pvars->path_index];
        vu0_q v = tab[pvars->unk_338 + 1];
        phoenix_follower_walk_to(moby, &v, pvars);
        if (story_flag_0b[0] == 0 && rand_below(0x2D0) == 0) {
            if (rand_below(2)) {
                if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 3);
            } else {
                if (moby->cur_seq != 8) moby_anim_blend(moby, 8, 0, 3);
            }
            moby_set_state(moby, 10, -1);
        } else {
            distance = dist2_xy((u8 *)&moby->position, (u8 *)tab + ((pvars->unk_338 << 4) + 0x10));
            if (distance < 0.0001f) {
                vu0_q *t2 = map_path_table_0039C888[pvars->path_index];
                u16 s = pvars->unk_338;
                pvars->unk_33E = s;
                pvars->unk_338 = s + pvars->unk_33A;
                if (pvars->unk_338 >= *(s32 *)t2) {
                    int n = *(u16 *)t2 - 2;
                    pvars->unk_33A = -1;
                    pvars->unk_338 = n;
                }
                if (pvars->unk_338 < 0) {
                    pvars->unk_338 = 1;
                    pvars->unk_33A = 1;
                }
                if (pvars->unk_33E < 2) {
                    if (rand_below(4) == 0) {
                        pvars->unk_330 = moby->position.z;
                        pvars->unk_334 = 0;
                        if (moby->cur_seq != 4) moby_anim_blend(moby, 4, 0, 3);
                        moby_set_state(moby, 7, -1);
                    }
                }
            }
        }
        break;
    }
    case 7:
        if (moby->prev_seq == 4 && moby_anim_frame_number(moby) > 8.0f) {
            int i = pvars->unk_33E;
            pvars->unk_334 += (D_001DE380_sda[i] - pvars->unk_334) * 0.18f;
            moby->rotation.z = angle_add(moby->rotation.z, angle_sub(D_001DE388_sda[i], moby->rotation.z) * 0.1f);
            moby->position.z = pvars->unk_330 + pvars->unk_334;
        }
        if (moby->anim_flags & 2) {
            roll = rand_int(60, 120);
            pvars->timer = (roll * 5 + 2) / 6;
            if (moby->cur_seq != 5) moby_anim_blend(moby, 5, 0, 3);
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        if (timer_tick_short(&pvars->timer)) {
            if (moby->cur_seq != 6) moby_anim_blend(moby, 6, 0, 3);
            moby_set_state(moby, 9, -1);
        }
        break;
    case 9:
        if (moby->prev_seq == 6 && moby_anim_frame_number(moby) > 1.0f) {
            pvars->unk_334 = pvars->unk_334 * 0.96000004f;
            moby->position.z = pvars->unk_330 + pvars->unk_334;
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 3);
            moby_set_state(moby, 6, -1);
        }
        break;
    case 10:
    case 11:
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 3);
            moby_set_state(moby, 6, -1);
        }
        break;
    case 12:
        if (moby_state_entered(moby)) {
            pvars->timer2 = rand_int(0x177, 0x2EE);
        }
        if (timer_tick(&pvars->timer2)) {
            if (moby->cur_seq != 9) moby_anim_blend(moby, 9, 0, 15);
            moby_set_state(moby, 13, -1);
        }
        break;
    case 13:
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 7) moby_anim_blend(moby, 7, 0, 15);
            moby_set_state(moby, 12, -1);
        }
        break;
    }
    moby_look_at_update(moby, pvars->look, 2, 4, moby->state == 1 || moby->state == 12);
}
/* localdecomp:end func_L03_0039C888 */

/* localdecomp:start func_L03_0039D038 */
extern f32 func_00431070(f32, f32);
extern void phoenix_follower_path_start(struct Moby *, struct PhoenixFollowerVars *);
extern void phoenix_follower_idle_start(void *, void *);
extern void func_00446C10(struct Moby *, u8 *, u8 *);
extern u8 story_flag_08[];
extern u8 *hero_moby[];

/* First-frame setup of the character: walking parameters and an idle timer, then starts it on
   its path or standing, depending on `story_flag_08`. */
void phoenix_follower_init(struct Moby *moby) {
    struct PhoenixFollowerVars *pvars;
    f32 idle_time;
    if (moby->state == 0) {
        pvars = moby->pvar;
        idle_time = func_00431070(300.0f, 600.0f);
        pvars->walker_radius = 1.0f;
        pvars->step_up = 1.0f;
        pvars->accel = 0.010053097f;
        pvars->clearance = 0.2f;
        pvars->max_slope = 1.4835298f;
        pvars->step_down = 1.0f;
        pvars->unk_340 = (s32)((idle_time * 5.0f + 2.0f) / 6.0f);
        pvars->turn_limit = 0.34906584f;
        pvars->gravity = 0.00392f;
        pvars->stop_distance = 0.01f;
        pvars->max_turn_speed = 0.50265485f;
        pvars->brake = 0.010053097f;
        if (story_flag_08[0] != 0) {
            phoenix_follower_path_start(moby, pvars);
        } else {
            moby->update_dist = 0xFF;
            func_00446C10(moby, hero_moby[0], pvars->goal);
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


/* Per-frame events of the character: triggers a one-time scene when the hero enters its cuboid,
   switches it to its path when flagged, probes the ground and reacts to hits. */
void phoenix_follower_events_update(PhoenixFollowerEventMoby *moby) {
    PhoenixFollowerEventPvars *pvars = *(PhoenixFollowerEventPvars **)moby->unk_68;
    if (story_flags[8] == 0) {
        if (D_00143954[0] == 0 || (D_001A864C[0] != 0 && help_state[0] == 0 && help_state[9] == -1)) {
            if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) != 0) {
                moby_set_triggered(moby_array + (pvars->moby_index << 8), 1);
                story_flags[8] = 1;
                objectives_refresh_all();
            }
        }
    }
    if (moby->state < 6 && (D_00142C10[0] & 0x10000)) {
        phoenix_follower_path_start(moby, pvars);
    }
    if (((moby->unk_34) ^ 1) & 1) {
        if (moby->in_view != 0) {
            if (vec_distance_squared(game_camera_position, moby->unk_10) < 576.0f) {
                moby_ground_probe(moby);
                moby->shadow_range = 0x16;
            }
        }
    }
    if ((u8)(moby->state - 1) < 4) {
        if (damage_queue_get(moby, -1, 0) != 0) {
            if (moby->cur_seq != 10) moby_anim_blend(moby, 10, 4, 2);
            moby_set_state(moby, 5, -1);
        }
    } else {
        if (moby->state == 6) {
            if (damage_queue_get(moby, -1, 0) != 0) {
                if (moby->cur_seq != 10) moby_anim_blend(moby, 10, 4, 2);
                moby_set_state(moby, 11, -1);
            }
        }
    }
    moby->hit = 0xFF;
}
/* localdecomp:end func_L03_0039D188 */

/* localdecomp:start func_L03_0039D380 */
#include "vu0.h"
/* Stops the character: picks one of two idle animations, clears its speed and goes to state 1. */
void phoenix_follower_idle_start(void *moby_arg, void *pvars_arg) {
    struct Moby *moby = moby_arg;
    PhoenixFollowerIdlePvars *pvars = pvars_arg;
    if (rand_below(2) != 0) {
        if (moby->cur_seq != 7) {
            moby_anim_blend(moby, 7, 0, 8);
        }
    } else if (moby->cur_seq != 0) {
        moby_anim_blend(moby, 0, 0, 8);
    }
    pvars->unk_58 = 0;
    qzero(&pvars->unk_D0);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L03_0039D380 */

/* localdecomp:start func_L03_0039D418 */
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void vec_set_length(u8 *, u8 *, f32);
extern void nav_goal_set_moby(struct Moby *, u8 *, u8 *);
extern void moby_set_state(struct Moby *, s32, s32);

/* Makes the character walk after the hero (state 3). */
void phoenix_follower_walk_start(struct Moby *moby, struct PhoenixFollowerVars *pvars) {
    if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 8);
    pvars->accel = 0.002f;
    pvars->brake = 0.004f;
    pvars->max_speed = 0.0600000024f;
    if (0.0600000024f < pvars->walker_speed) {
        vec_set_length(&pvars->unk_68[104], &pvars->unk_68[104], 0.0600000024f);
        pvars->walker_speed = pvars->max_speed;
    }
    nav_goal_set_moby(moby, hero_moby[0], pvars->goal);
    moby_set_state(moby, 3, -1);
}
/* localdecomp:end func_L03_0039D418 */

/* localdecomp:start func_L03_0039D4D8 */

/* Makes the character run after the hero (state 2). */
void phoenix_follower_run_start(struct Moby *moby, struct PhoenixFollowerVars *pvars) {
    if (moby->cur_seq != 2) {
        moby_anim_blend(moby, 2, 0, 8);
    }
    pvars->max_speed = 0.24000001f;
    pvars->accel = 0.0048f;
    pvars->brake = 0.006f;
    nav_goal_set_moby(moby, hero_moby[0], pvars->goal);
    moby_set_state(moby, 2, -1);
}
/* localdecomp:end func_L03_0039D4D8 */

/* localdecomp:start func_L03_0039D578 */
extern u8 *map_path_table[];
extern s32 D_00142C14[];
extern s32 D_001DE390_sda;


__asm__(".extern D_001DE390_sda, 4");

/* Puts the character at the start of its path in state 6, or, if bit 0x200000 of D_00142C14 is
   set, at a fixed spot in state 12. */
void phoenix_follower_path_start(struct Moby *moby, struct PhoenixFollowerVars *pvars) {
    *(vu0_q *)&moby->position = ((MapPathTableData *)map_path_table[pvars->map_path_index])->unk_10;
    if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 0);
    pvars->max_speed = 0.060000002f;
    pvars->max_turn_speed = 0.12566371f;
    pvars->accel = 0.0025132743f;
    pvars->brake = 0.0025132743f;
    pvars->unk_344 = 0xFF;
    pvars->unk_338 = 1;
    pvars->unk_33A = 1;
    moby_set_state(moby, 6, -1);
    moby->update_dist = 0x40;
    if (D_00142C14[0] & 0x200000) {
        *(vu0_q *)&moby->position = *(vu0_q *)&D_001DE390_sda;
        moby->rotation.z = 1.5707964f;
        if (moby->cur_seq != 7) moby_anim_blend(moby, 7, 0, 0);
        moby_set_state(moby, 12, -1);
    }
}
/* localdecomp:end func_L03_0039D578 */

/* localdecomp:start func_L03_0039D6A8 */
#include "vu0.h"
typedef struct {
    /* 0x000 */ u8 pad0[0x320];
    /* 0x320 */ vu0_v4 foot;
    /* 0x330 */ u8 pad330[0x14];
    /* 0x344 */ u8 foot_index;
} PhoenixFollowerStepPvars;
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_point_position(void *, s32, void *);
/* Walks the character towards a point. While turning in animation 1 it shifts the moby so the
   planted foot stays where it was. */
void phoenix_follower_walk_to(void *moby_arg, void *goal, void *pvars_arg) {
    struct Moby *moby = moby_arg;
    PhoenixFollowerStepPvars *pvars = pvars_arg;
    f32 *t = goal;
    vu0_v4 foot;
    vu0_v4 slip;
    s32 foot_index;
    if (moby->prev_seq == 1 && DEG_TO_RAD(10.0f) < angle_between(fast_atan2(t[0] - moby->position.x, t[1] - moby->position.y), moby->rotation.z)) {
        f32 x;
        foot_index = 0;
        x = moby_anim_frame_number(moby);
        if (2.5f <= x && x < 18.0f) foot_index = 1;
        walker_step_facing_point(moby, goal);
        moby_point_position(moby, foot_index, &foot);
        if (pvars->foot_index == foot_index) {
            vec_sub_ba(&slip, &pvars->foot, &foot);
            slip.z = 0;
            vec_add_ba(&moby->position, &moby->position, &slip);
        } else {
            pvars->foot = foot;
        }
        pvars->foot_index = foot_index;
    } else {
        pvars->foot_index = 0xFF;
        walker_step_facing_point(moby, goal);
    }
}
/* localdecomp:end func_L03_0039D6A8 */
