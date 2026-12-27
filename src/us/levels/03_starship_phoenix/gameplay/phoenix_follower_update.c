#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_0039B188 */
extern u8 item_owned_1e_us[]; __asm__(".extern D_00142CBE, 16");
extern u8 story_flag_0b_us[]; __asm__(".extern D_001426EB, 16");
extern s32 D_001D6694_sda_0039B188; __asm__(".extern D_001D6694_sda_0039B188, 4");
extern f32 D_001DE3C0_sda[2]; __asm__(".extern D_001DE3C0_sda, 8");
extern f32 D_001DE3C8_sda[2]; __asm__(".extern D_001DE3C8_sda, 8");
extern u8 hero_position_us[];
extern vu0_q *D_L03_0021D940_0039B188[]; __asm__(".extern D_L03_0021D940_0039B188, 16");
extern void phoenix_follower_init_us();
extern void moby_remove_us();
extern s32 game_mode_in_cutscene();
extern void phoenix_follower_events_update_us();
extern f32 vec_distance_xy_us();
extern void walker_step_in_place();
extern s32 timer_tick_us();
extern s32 rand_int_us();
extern s32 rand_below_us();
extern void moby_anim_blend_us();
extern void moby_set_state();
extern s32 point_in_shape_group();
extern void nav_goal_update_us();
extern void phoenix_follower_walk_to();
extern void phoenix_follower_run_start_us();
extern void walker_step_facing_point();
extern void phoenix_follower_idle_start_us();
extern void phoenix_follower_walk_start_us();
extern f32 dist2_xy();
extern f32 moby_anim_frame_number();
extern f32 angle_sub_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern s32 timer_tick_short_us();
extern s32 moby_state_entered();

typedef struct PhoenixFollowerPvars PhoenixFollowerPvars;

/* Updates an enemy moby's AI state machine: tracks the distance to the hero, picks idle animations
 * with random timers, and switches between approaching, retreating and following a patrol table. */
void phoenix_follower_update_us(struct Moby *a) {
    PhoenixFollowerPvars *p;
    /* q0-q2 are copies of p that copy propagation removes again. They are kept because they change the size of
       the gcse hash table (253 -> 255 buckets), which orders the pseudos of the PRE copies and so decides
       which of them gets $s3 and which $s4. */
    PhoenixFollowerPvars *q0;
    PhoenixFollowerPvars *q1;
    PhoenixFollowerPvars *q2;
    f32 f;
    int r;
    phoenix_follower_init_us(a);
    if (item_owned_1e_us[0] != 0) {
        moby_remove_us(a);
        return;
    }
    if (D_001D6694_sda_0039B188 == 2) {
        a->in_view = 0;
        a->mode_flags |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        a->in_view = 1;
        a->mode_flags &= 0xFFFE;
    }
    phoenix_follower_events_update_us(a);
    p = a->pvar;
    q0 = p;
    q1 = p;
    q2 = p;
    f = vec_distance_xy_us((u8 *)&a->position, hero_position_us);
    switch (a->state) {
    case 1:
        walker_step_in_place(a);
        if (timer_tick_us(&q0->timer2)) {
            q0->timer2 = rand_int_us(600, 900);
            if (rand_below_us(2)) {
                if (a->cur_seq != 8) moby_anim_blend_us(a, 8, 0, 10);
            } else {
                if (a->cur_seq != 3) moby_anim_blend_us(a, 3, 0, 10);
            }
            moby_set_state(a, 4, -1);
        }
        if (f > 10.0f) {
            if (point_in_shape_group(hero_position_us, q0->zone) == 0) {
                if (f >= 18.0f) {
                    phoenix_follower_run_start_us(a, q0);
                } else {
                    phoenix_follower_walk_start_us(a, q0);
                }
            }
        }
        break;
    case 4:
    case 5:
        if (a->anim_flags & 2) {
            phoenix_follower_idle_start_us(a, p);
        }
        break;
    case 3:
        nav_goal_update_us(a, &q1->nav_goal.waypoint.x, 0, 0);
        phoenix_follower_walk_to(a, &q1->nav_goal.waypoint.x, q1);
        if (f < 6.0f || point_in_shape_group(hero_position_us, q1->zone) != 0) {
            phoenix_follower_idle_start_us(a, q1);
        } else if (f > 20.0f) {
            phoenix_follower_run_start_us(a, q1);
        }
        break;
    case 2:
        nav_goal_update_us(a, &q2->nav_goal.waypoint.x, 0, 0);
        walker_step_facing_point(a, &q2->nav_goal.waypoint.x);
        if (f < 4.0f || point_in_shape_group(hero_position_us, q2->zone) != 0) {
            phoenix_follower_idle_start_us(a, q2);
        } else if (f < 16.0f) {
            phoenix_follower_walk_start_us(a, q2);
        }
        break;
    case 6: {
        vu0_q *tab = D_L03_0021D940_0039B188[q2->path_index];
        vu0_q v = tab[q2->unk_338 + 1];
        phoenix_follower_walk_to(a, &v, q2);
        if (story_flag_0b_us[0] == 0 && rand_below_us(0x2D0) == 0) {
            if (rand_below_us(2)) {
                if (a->cur_seq != 3) moby_anim_blend_us(a, 3, 0, 3);
            } else {
                if (a->cur_seq != 8) moby_anim_blend_us(a, 8, 0, 3);
            }
            moby_set_state(a, 10, -1);
        } else {
            f = dist2_xy((u8 *)&a->position, (u8 *)tab + ((q2->unk_338 << 4) + 0x10));
            if (f < 0.0001f) {
                vu0_q *t2 = D_L03_0021D940_0039B188[q2->path_index];
                u16 s = q2->unk_338;
                q2->unk_33E = s;
                q2->unk_338 = s + q2->unk_33A;
                if (q2->unk_338 >= *(s32 *)t2) {
                    int n = *(u16 *)t2 - 2;
                    q2->unk_33A = -1;
                    q2->unk_338 = n;
                }
                if (q2->unk_338 < 0) {
                    q2->unk_338 = 1;
                    q2->unk_33A = 1;
                }
                if (q2->unk_33E < 2) {
                    if (rand_below_us(4) == 0) {
                        q2->unk_330 = a->position.z;
                        q2->unk_334 = 0;
                        if (a->cur_seq != 4) moby_anim_blend_us(a, 4, 0, 3);
                        moby_set_state(a, 7, -1);
                    }
                }
            }
        }
        break;
    }
    case 7:
        if (a->prev_seq == 4 && moby_anim_frame_number(a) > 8.0f) {
            int i = p->unk_33E;
            p->unk_334 += (D_001DE3C0_sda[i] - p->unk_334) * 0.15f;
            a->rotation.z = angle_add_us(a->rotation.z, angle_sub_us(D_001DE3C8_sda[i], a->rotation.z) * 0.1f);
            a->position.z = p->unk_330 + p->unk_334;
        }
        if (a->anim_flags & 2) {
            p->timer = rand_int_us(60, 120);
            if (a->cur_seq != 5) moby_anim_blend_us(a, 5, 0, 3);
            moby_set_state(a, 8, -1);
        }
        break;
    case 8:
        if (timer_tick_short_us(&p->timer)) {
            if (a->cur_seq != 6) moby_anim_blend_us(a, 6, 0, 3);
            moby_set_state(a, 9, -1);
        }
        break;
    case 9:
        if (a->prev_seq == 6 && moby_anim_frame_number(a) > 1.0f) {
            p->unk_334 = p->unk_334 * 0.8f;
            a->position.z = p->unk_330 + p->unk_334;
        }
        if (a->anim_flags & 2) {
            if (a->cur_seq != 1) moby_anim_blend_us(a, 1, 0, 3);
            moby_set_state(a, 6, -1);
        }
        break;
    case 10:
    case 11:
        if (a->anim_flags & 2) {
            if (a->cur_seq != 1) moby_anim_blend_us(a, 1, 0, 3);
            moby_set_state(a, 6, -1);
        }
        break;
    case 12:
        if (moby_state_entered(a)) {
            p->timer2 = rand_int_us(0x1C2, 0x384);
        }
        if (timer_tick_us(&p->timer2)) {
            if (a->cur_seq != 9) moby_anim_blend_us(a, 9, 0, 15);
            moby_set_state(a, 13, -1);
        }
        break;
    case 13:
        if (a->anim_flags & 2) {
            if (a->cur_seq != 7) moby_anim_blend_us(a, 7, 0, 15);
            moby_set_state(a, 12, -1);
        }
        break;
    }
    moby_look_at_update_us(a, p->look, 2, 4, a->state == 1 || a->state == 12);
}
/* localdecomp:end func_L03_0039B188 */
