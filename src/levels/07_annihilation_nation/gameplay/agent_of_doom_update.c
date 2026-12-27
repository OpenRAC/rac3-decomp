#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L07_0035B3B8 */
extern AgentOfDoomUpdateView hero_moby;
extern AgentOfDoomUpdateView D_001E8C18;
extern vu0_q hero_position;

extern s32 agent_of_doom_seek_enemy(AgentOfDoomMoby *);
extern void agent_of_doom_find_way(AgentOfDoomMoby *, f32);
extern void agent_of_doom_go_straight(AgentOfDoomMoby *);
extern void agent_of_doom_explode(AgentOfDoomMoby *);
extern s32 moby_state_entered(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 agent_drop_check(u8 *);
extern f32 vec_distance_xy(void *, void *);
extern void walker_step(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 moby_anim_frame_number(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void approach_eased(void *, void *, f32, f32, f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern void walker_move_by(void *, void *);
extern s32 timer_tick(void *);

/* Update of a deployed helper robot, probably an Agent of Doom: it follows the hero, wanders
   near him when close, jumps or drops to reach goals, chases any enemy it has found and blows up
   on reaching it or when its lifetime timer runs out. */
void agent_of_doom_update(AgentOfDoomMoby *moby) {
    AgentOfDoomVars *vars = moby->vars;
    AgentOfDoomVector point;
    AgentOfDoomVector offset;

    agent_of_doom_seek_enemy(moby);
    switch (moby->state) {
    /* Follow the hero. */
    case 3: {
        s32 mode;
        f32 ang;
        f32 *yp;
        AgentOfDoomVector *vp;
        if (moby_state_entered(moby)) {
            AgentOfDoomMoby *p = hero_moby.p;
            vars->goal_moby = p;
            vars->unk_190.pos = p->pos;
            vars->waypoint.pos = p->pos;
            vars->searched_goal.pos = p->pos;
            agent_of_doom_find_way(moby, 12.0f);
            vars->search_position.pos = moby->pos;
            walker_set_params(moby, 0.0052000005f, 0.050000004f, 0.0050265486f, 0.25132743f);
        }
        mode = agent_drop_check((u8 *)moby);
        if (mode == 0) {
            agent_of_doom_go_straight(moby);
            point.pos = hero_position;
            if (vec_distance_xy(&vars->searched_goal, &point) > 1.0f) {
                vars->waypoint.pos = vars->goal_moby->pos;
                vars->searched_goal.pos = vars->goal_moby->pos;
                agent_of_doom_find_way(moby, 12.0f);
                vars->search_position.pos = moby->pos;
                vars->stuck_frames = 0;
            }
            vp = &vars->waypoint;
            if (vec_distance_xy(&moby->pos, vp) < 0.75f) {
                vars->waypoint.pos = vars->goal_moby->pos;
                vars->searched_goal.pos = vars->goal_moby->pos;
                agent_of_doom_find_way(moby, 12.0f);
                vars->search_position.pos = moby->pos;
                vars->stuck_frames = 0;
            }
            if (vec_distance_xy(&moby->pos, &vars->search_position) > 4.0f) {
                vars->waypoint.pos = vars->goal_moby->pos;
                vars->searched_goal.pos = vars->goal_moby->pos;
                agent_of_doom_find_way(moby, 12.0f);
                vars->search_position.pos = moby->pos;
                vars->stuck_frames = 0;
            }
            vars->unk_190.pos = vars->goal_moby->pos;
            yp = &moby->yaw;
            walker_step(moby, vp, moby->yaw);
            ang = fast_atan2(vars->waypoint.f[0] - moby->pf[0], vars->waypoint.f[1] - moby->pf[1]);
            angle_approach(yp, ang, vars->goal, 0.012566371f, 0.012566371f, 0.62831855f, 0);
        }
        if (vec_distance_xy(&moby->pos, &hero_position) < 2.0f) {
            if (moby->cur_seq != 5) moby_anim_blend(moby, 5, 0, 8);
            moby_set_state(moby, 0, -1);
        }
        if (mode == 1) {
            if (vars->target <= moby->pf[2] || fabs_asm(moby->pf[2] - vars->target) < 0.5f) {
                moby_set_state(moby, 7, -1);
            } else {
                moby_set_state(moby, 8, -1);
            }
            if (moby->cur_seq != 8) moby_anim_blend(moby, 8, 0, 7);
        } else if (mode == 2) {
            yp = &moby->yaw;
            ang = fast_atan2(vars->unk_190.f[0] - moby->pf[0], vars->unk_190.f[1] - moby->pf[1]);
            angle_approach(yp, ang, vars->goal, 0.012566371f, 0.012566371f, 0.62831855f, 0);
        }
        break;
    }
    case 7: {
        f32 d;
        struct DamageRecord *s;
        vu0_q *pp;
        pp = &moby->pos;
        point.pos = moby->pos;
        if (moby_state_entered(moby)) {
            vars->vel_x = 0;
            vars->unk_1D4 = moby->pf[2];
            vars->goal2.f[2] = vars->target;
            vars->unk_150 = 0;
        }
        if (vars->moby) {
            s = moby_damage_record(vars->moby);
            d = vec_distance_xy(pp, &vars->moby->pos);
            if (d < 1.5f && vars->moby && vars->moby->state != 0xFE && vars->moby->state != 0xFD && s && s->health > 0.0f) {
                agent_of_doom_explode(moby);
                break;
            }
            coll_sphere_push(&moby->pos, 1, (u8 *)moby, 0.3f);
            if (D_001E8C18.p == vars->moby) {
                agent_of_doom_explode(moby);
                break;
            }
        }
        d = moby_anim_frame_number(moby);
        if ((moby->anim == 8 && 7.0f <= d) || (*(long *)&moby->pad40 & 0xFFFF0000) == 0x07FF0000 ||
            moby->anim == 6 || (moby->anim == 7 && d <= 28.0f)) {
            if (moby->pf[2] != vars->target) {
                f32 k = 0.20000002f;
                offset.f[0] = fast_cos(moby->yaw) * k;
                offset.f[1] = fast_sin(moby->yaw) * k;
                offset.f[2] = 0;
                vec_add_ab(&point, &point, &offset);
            }
        }
        if (moby->cur_seq == 6) {
            if (fabs_asm(vars->target - moby->pf[2]) <= 1.35f) {
                if (moby->anim == 6) moby_anim_blend(moby, 7, 0, 0);
                else moby_anim_blend(moby, 7, 0, 7);
            } else if (moby->anim != 6) {
                approach_eased(&point.f[2], &vars->vel_x, vars->target, 0.002f, 0.004f, 0.080000006f);
            } else {
                approach_eased(&point.f[2], &vars->vel_x, vars->target, 0.016f, 0.040000003f, 0.76000005f);
            }
        }
        if ((*(long *)&moby->pad40 & 0xFFFF0000) == 0x08080000) {
            if (7.0f <= moby_anim_frame_number(moby) && moby->anim == moby->cur_seq) {
                approach_eased(&point.f[2], &vars->vel_x, vars->unk_1D4 + 1.35f, 0.028f, 0.008f, 0.6f);
            }
            if (moby->anim_flags & 2) {
                vars->vel_x = 0;
                if (moby->cur_seq != 6) moby_anim_blend(moby, 6, 0, 12);
            }
        }
        if (moby->anim == 7) {
            if (moby_anim_frame_number(moby) <= 28.0f) {
                approach_eased(&point.f[2], &vars->vel_x, vars->target, 0.012f, 0.040000003f, 0.15f);
            }
            if (moby->anim_flags & 2) {
                if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 8);
                moby_set_state(moby, 3, -1);
            }
        }
        if (moby->cur_seq == 7 && moby->anim != moby->cur_seq && moby->anim != 6) {
            approach_eased(&point.f[2], &vars->vel_x, vars->target, 0.002f, 0.012f, 0.080000006f);
        }
        vec_sub_ab(&offset, &point, &moby->pos);
        walker_move_by(moby, &offset);
        break;
    }
    case 8: {
        f32 d;
        struct DamageRecord *s;
        vu0_q *pp;
        pp = &moby->pos;
        point.pos = moby->pos;
        if (moby_state_entered(moby)) {
            vars->vel_x = 0;
            vars->unk_1D4 = moby->pf[2];
            vars->goal2.f[2] = vars->target;
            vars->unk_150 = 0;
        }
        if (vars->moby) {
            s = moby_damage_record(vars->moby);
            d = vec_distance_xy(pp, &vars->moby->pos);
            if (d < 1.5f && vars->moby && vars->moby->state != 0xFE && vars->moby->state != 0xFD && s && s->health > 0.0f) {
                agent_of_doom_explode(moby);
                break;
            }
            coll_sphere_push(&moby->pos, 1, (u8 *)moby, 0.3f);
            if (D_001E8C18.p == vars->moby) {
                agent_of_doom_explode(moby);
                break;
            }
        }
        d = moby_anim_frame_number(moby);
        if ((moby->anim == 8 && 7.0f <= d) || (*(long *)&moby->pad40 & 0xFFFF0000) == 0x07FF0000 ||
            moby->anim == 6 || (moby->anim == 7 && d <= 28.0f)) {
            if (moby->pf[2] != vars->target) {
                f32 k = 0.26000002f;
                offset.f[0] = fast_cos(moby->yaw) * k;
                offset.f[1] = fast_sin(moby->yaw) * k;
                offset.f[2] = 0;
                vec_add_ab(&point, &moby->pos, &offset);
            }
        }
        if (moby->cur_seq == 6) {
            if (fabs_asm(vars->target - moby->pf[2]) <= 1.0f && vars->vel_x <= 0.0f) {
                if (moby->anim == 6) moby_anim_blend(moby, 7, 0, 0);
                else moby_anim_blend(moby, 7, 0, 7);
            /* BUG: both branches do the same. */
            } else if (moby->anim != 6) {
                approach_eased(&point.f[2], &vars->vel_x, vars->target, 0.016f, 0.040000003f, 0.76000005f);
            } else {
                approach_eased(&point.f[2], &vars->vel_x, vars->target, 0.016f, 0.040000003f, 0.76000005f);
            }
        }
        if ((*(long *)&moby->pad40 & 0xFFFF0000) == 0x08080000) {
            if (7.0f <= moby_anim_frame_number(moby) && moby->anim == moby->cur_seq) {
                approach_eased(&point.f[2], &vars->vel_x, vars->target + 4.0f, 0.028f, 0.008f, 1.2f);
            }
            if (moby->anim_flags & 2) {
                if (moby->cur_seq != 6) moby_anim_blend(moby, 6, 0, 12);
            }
        }
        if (moby->anim == 7) {
            if (moby_anim_frame_number(moby) <= 28.0f) {
                approach_eased(&point.f[2], &vars->vel_x, vars->target, 0.016f, 0.040000003f, 0.76000005f);
            }
            if (moby->anim_flags & 2) {
                if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 8);
                moby_set_state(moby, 3, -1);
            }
        }
        if (moby->cur_seq == 7 && moby->anim != moby->cur_seq && moby->anim != 6) {
            approach_eased(&point.f[2], &vars->vel_x, vars->target, 0.016f, 0.040000003f, 0.76000005f);
        }
        vec_sub_ab(&offset, &point, &moby->pos);
        walker_move_by(moby, &offset);
        break;
    }
    case 0: {
        s32 hit;
        hit = 0;
        if (moby->anim == 5) {
            if (anim_frame_reached(moby, 59.0f)) {
                hit = 1;
                if (rand_below(2)) {
                    if (moby->cur_seq != hit) moby_anim_blend(moby, 1, 0, 3);
                } else {
                    if (moby->cur_seq != 4) moby_anim_blend(moby, 4, 0, 3);
                }
            }
        }
        if (moby->anim == 4) {
            if (anim_frame_reached(moby, 30.0f)) {
                hit = 1;
                if (rand_below(2)) {
                    if (moby->cur_seq != hit) moby_anim_blend(moby, 1, 0, 3);
                } else {
                    if (moby->cur_seq != 5) moby_anim_blend(moby, 5, 0, 3);
                }
            }
        }
        if (moby->anim == 1) {
            if (anim_frame_reached(moby, 35.0f)) {
                hit = 1;
                if (rand_below(2)) {
                    if (moby->cur_seq != 5) moby_anim_blend(moby, 5, 0, 3);
                } else {
                    if (moby->cur_seq != 4) moby_anim_blend(moby, 4, 0, 3);
                }
            }
        }
        if (hit) {
            if (!rand_below(10)) {
                if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 14);
                moby_set_state(moby, 1, -1);
            }
            if (4.0f < vec_distance_xy(&moby->pos, &hero_position)) {
                if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 8);
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    }
    /* Wander to random points around the hero. */
    case 1: {
        f32 ang;
        f32 *yp;
        if (moby_state_entered(moby)) {
            f32 a;
            f32 b;
            vars->unk_64 = 0.4f;
            walker_set_params(moby, 0.00040000002f, 0.0050000004f, 0.0025132743f, 0.020943953f);
            a = rand_angle();
            b = rand_range(2.0f, 6.0f);
            qzero(&vars->goal2);
            vars->goal2.f[0] = fast_cos(a) * b;
            vars->goal2.f[1] = fast_sin(a) * b;
            vec_add_ba(&vars->goal2, &vars->goal2, &hero_position);
        }
        walker_step(moby, &vars->goal2, moby->yaw);
        yp = &moby->yaw;
        ang = fast_atan2(vars->goal2.f[0] - moby->pf[0], vars->goal2.f[1] - moby->pf[1]);
            angle_approach(yp, ang, vars->goal, 0.0018151426f, 0.0018151426f, 0.020943953f, 0);
        if (vec_distance_xy(&moby->pos, &vars->goal2) <= 0.5f) {
            f32 a;
            f32 b;
            a = rand_angle();
            b = rand_range(2.0f, 6.0f);
            qzero(&vars->goal2);
            vars->goal2.f[0] = fast_cos(a) * b;
            vars->goal2.f[1] = fast_sin(a) * b;
            vec_add_ab(&vars->goal2, &vars->goal2, &hero_position);
        }
        if (7.0f < vec_distance_xy(&moby->pos, &hero_position)) {
            if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 8);
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    /* Chase the found enemy. */
    case 5: {
        s32 mode;
        f32 ang;
        f32 *yp;
        AgentOfDoomVector *vp;
        vu0_q *pp;
        struct DamageRecord *s;
        if (moby_state_entered(moby)) {
            AgentOfDoomMoby *p;
            walker_set_params(moby, 0.0052000005f, 0.050000004f, 0.0050265486f, 0.25132743f);
            p = vars->moby;
            vars->goal_moby = p;
            vars->unk_190.pos = p->pos;
            vars->waypoint.pos = p->pos;
            vars->searched_goal.pos = p->pos;
            agent_of_doom_find_way(moby, 12.0f);
            vars->search_position.pos = moby->pos;
            moby->glow_color = 0x80202080;
        }
        mode = agent_drop_check((u8 *)moby);
        if (mode == 0) {
            agent_of_doom_go_straight(moby);
            point.pos = vars->goal_moby->pos;
            if (vec_distance_xy(&vars->searched_goal, &point) > 1.0f) {
                vars->waypoint.pos = vars->goal_moby->pos;
                vars->searched_goal.pos = vars->goal_moby->pos;
                agent_of_doom_find_way(moby, 12.0f);
                vars->search_position.pos = moby->pos;
                vars->stuck_frames = 0;
            }
            pp = &moby->pos;
            vp = &vars->waypoint;
            if (vec_distance_xy(pp, vp) < 0.75f) {
                vars->waypoint.pos = vars->goal_moby->pos;
                vars->searched_goal.pos = vars->goal_moby->pos;
                agent_of_doom_find_way(moby, 12.0f);
                vars->search_position.pos = moby->pos;
                vars->stuck_frames = 0;
            }
            if (vec_distance_xy(pp, &vars->search_position) > 4.0f) {
                vars->waypoint.pos = vars->goal_moby->pos;
                vars->searched_goal.pos = vars->goal_moby->pos;
                agent_of_doom_find_way(moby, 12.0f);
                vars->search_position.pos = moby->pos;
                vars->stuck_frames = 0;
            }
            yp = &moby->yaw;
            walker_step(moby, vp, moby->yaw);
            ang = fast_atan2(vars->waypoint.f[0] - moby->pf[0], vars->waypoint.f[1] - moby->pf[1]);
            angle_approach(yp, ang, vars->goal, 0.012566371f, 0.012566371f, 0.62831855f, 0);
        }
        vars->unk_190.pos = vars->goal_moby->pos;
        if (mode == 1) {
            if (vars->target <= moby->pf[2] || fabs_asm(moby->pf[2] - vars->target) < 0.5f) {
                moby_set_state(moby, 7, -1);
            } else {
                moby_set_state(moby, 8, -1);
            }
            if (moby->cur_seq != 8) moby_anim_blend(moby, 8, 0, 7);
        } else if (mode == 2) {
            yp = &moby->yaw;
            ang = fast_atan2(vars->unk_190.f[0] - moby->pf[0], vars->unk_190.f[1] - moby->pf[1]);
            angle_approach(yp, ang, vars->goal, 0.012566371f, 0.012566371f, 0.62831855f, 0);
        }
        if (vars->moby) {
            s = moby_damage_record(vars->moby);
            if (vars->moby == 0 || vars->moby->state == 0xFE || vars->moby->state == 0xFD || (s && s->health <= 0.0f)) {
                moby_set_state(moby, 3, -1);
                if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 8);
            }
            if (vec_distance_xy(&moby->pos, &vars->moby->pos) < 1.5f) agent_of_doom_explode(moby);
        } else {
            moby_set_state(moby, 3, -1);
            if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    }
    }
    if (timer_tick(vars->unk_144)) agent_of_doom_explode(moby);
}
/* localdecomp:end func_L07_0035B3B8 */

/* localdecomp:start func_L07_0035C880 */
extern void moby_point_position(void *, s32, void *);
extern void fx_billboard(void *, int, int, int, float, float, float);

/* Draw callback: draws a glow at the robot's points 2 and 3, colored differently while it is
   chasing (state 5). */
void agent_of_doom_draw_glows(struct Moby *moby)
{
    u8 point[0x10];
    s32 color;

    color = moby->state == 5 ? 0x40202080 : 0x40802020;
    moby_point_position(moby, 2, point);
    fx_billboard(point, 0xB, color, 1, 0.1f, 0.08f, 0.0f);
    moby_point_position(moby, 3, point);
    fx_billboard(point, 0xB, color, 1, 0.1f, 0.08f, 0.0f);
}
/* localdecomp:end func_L07_0035C880 */

/* localdecomp:start func_L07_0035C958 */
extern void *target_search_level(void *, s32, f32, f32, f32, f32);
extern void draw_callback2_add(void *, void *);
extern void agent_of_doom_draw_glows(struct Moby *);
extern s32 D_001DD6B0;
__asm__(".extern D_001DD6B0, 4");
/* Looks for an enemy within 20 units and, unless the robot is jumping, switches it to chasing
   that enemy; also sets the animation speed and queues the glow draw callback. Returns 0. */
s32 agent_of_doom_seek_enemy(AgentOfDoomMoby *moby) {
    vu0_q pos;
    AgentOfDoomVars *vars = moby->vars;
    if (moby->state != 5) {
        void *enemy;
        pos = moby->pos;
        enemy = target_search_level(&pos, 0, 1.5707964f, 20.0f, -1.0f, -1.0f);
        vars->moby = enemy;
        if (enemy && moby->state != 8 && moby->state != 7) {
            vars->goal_moby = enemy;
            moby_set_state(moby, 5, -1);
            if (D_001DD6B0 == 2) {
                moby_anim_blend(moby, 0, 0, 0);
                moby->speed = 2.0f;
            } else {
                moby_anim_blend(moby, 3, 0, 8);
                moby->speed = 2.0f;
            }
        }
    }
    if (moby->anim == 2) moby->speed = 0.5f;
    else moby->speed = 1.0f;
    draw_callback2_add(agent_of_doom_draw_glows, moby);
    return 0;
}
/* localdecomp:end func_L07_0035C958 */
