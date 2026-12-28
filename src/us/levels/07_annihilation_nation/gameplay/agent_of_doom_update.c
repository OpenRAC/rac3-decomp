#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"

#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L07_0035A4F8 */
extern AgentOfDoomUpdateView hero_moby;
extern AgentOfDoomUpdateView D_L07_001E8C18_0035A4F8;
extern vu0_q hero_position_us;

extern s32 agent_of_doom_seek_enemy_us(AgentOfDoomMoby *);
extern void agent_of_doom_find_way(AgentOfDoomMoby *, f32);
extern void agent_of_doom_go_straight(AgentOfDoomMoby *);
extern void agent_of_doom_explode(AgentOfDoomMoby *);
extern s32 moby_state_entered(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 agent_drop_check(u8 *);
extern f32 vec_distance_xy_us(void *, void *);
extern void walker_step(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 moby_anim_frame_number(void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void approach_eased_us(void *, void *, f32, f32, f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 rand_below_us(s32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern void walker_move_by(void *, void *);
extern s32 timer_tick_us(void *);

/* Update of a deployed helper robot, probably an Agent of Doom: it follows the hero, wanders near
   him when close, jumps or drops to reach goals, chases any enemy it has found and blows up on
   reaching it or when its lifetime timer runs out. */
void agent_of_doom_update_us(AgentOfDoomMoby *m) {
    AgentOfDoomVars *v = m->vars;
    AgentOfDoomVector pos0;
    AgentOfDoomVector t;

    agent_of_doom_seek_enemy_us(m);
    switch (m->state) {
    case 3: {
        s32 mode;
        f32 ang;
        f32 *yp;
        AgentOfDoomVector *vp;
        if (moby_state_entered(m)) {
            AgentOfDoomMoby *p = hero_moby.p;
            v->goal_moby = p;
            v->unk_190.pos = p->pos;
            v->waypoint.pos = p->pos;
            v->searched_goal.pos = p->pos;
            agent_of_doom_find_way(m, 12.0f);
            v->search_position.pos = m->pos;
            walker_set_params(m, 0.003611111f, 0.041666668f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        mode = agent_drop_check((u8 *)m);
        if (mode == 0) {
            agent_of_doom_go_straight(m);
            pos0.pos = hero_position_us;
            if (vec_distance_xy_us(&v->searched_goal, &pos0) > 1.0f) {
                v->waypoint.pos = v->goal_moby->pos;
                v->searched_goal.pos = v->goal_moby->pos;
                agent_of_doom_find_way(m, 12.0f);
                v->search_position.pos = m->pos;
                v->stuck_frames = 0;
            }
            vp = &v->waypoint;
            if (vec_distance_xy_us(&m->pos, vp) < 0.75f) {
                v->waypoint.pos = v->goal_moby->pos;
                v->searched_goal.pos = v->goal_moby->pos;
                agent_of_doom_find_way(m, 12.0f);
                v->search_position.pos = m->pos;
                v->stuck_frames = 0;
            }
            if (vec_distance_xy_us(&m->pos, &v->search_position) > 4.0f) {
                v->waypoint.pos = v->goal_moby->pos;
                v->searched_goal.pos = v->goal_moby->pos;
                agent_of_doom_find_way(m, 12.0f);
                v->search_position.pos = m->pos;
                v->stuck_frames = 0;
            }
            v->unk_190.pos = v->goal_moby->pos;
            yp = &m->yaw;
            walker_step(m, vp, m->yaw);
            ang = fast_atan2_us(v->waypoint.f[0] - m->pf[0], v->waypoint.f[1] - m->pf[1]);
            angle_approach(yp, ang, v->goal, DEG_TO_RAD(0.5f), DEG_TO_RAD(0.5f), DEG_TO_RAD(30.0f), 0);
        }
        if (vec_distance_xy_us(&m->pos, &hero_position_us) < 2.0f) {
            if (m->cur_seq != 5) moby_anim_blend_us(m, 5, 0, 10);
            moby_set_state(m, 0, -1);
        }
        if (mode == 1) {
            if (v->target <= m->pf[2] || fabs_asm(m->pf[2] - v->target) < 0.5f) {
                moby_set_state(m, 7, -1);
            } else {
                moby_set_state(m, 8, -1);
            }
            if (m->cur_seq != 8) moby_anim_blend_us(m, 8, 0, 8);
        } else if (mode == 2) {
            yp = &m->yaw;
            ang = fast_atan2_us(v->unk_190.f[0] - m->pf[0], v->unk_190.f[1] - m->pf[1]);
            angle_approach(yp, ang, v->goal, DEG_TO_RAD(0.5f), DEG_TO_RAD(0.5f), DEG_TO_RAD(30.0f), 0);
        }
        break;
    }
    case 7: {
        f32 d;
        struct DamageRecord *s;
        vu0_q *pp;
        pp = &m->pos;
        pos0.pos = m->pos;
        if (moby_state_entered(m)) {
            v->vel_x = 0;
            v->unk_1D4 = m->pf[2];
            v->goal2.f[2] = v->target;
            v->unk_150 = 0;
        }
        if (v->moby) {
            s = moby_damage_record_us(v->moby);
            d = vec_distance_xy_us(pp, &v->moby->pos);
            if (d < 1.5f && v->moby && v->moby->state != 0xFE && v->moby->state != 0xFD && s && s->health > 0.0f) {
                agent_of_doom_explode(m);
                break;
            }
            coll_sphere_push(&m->pos, 1, (u8 *)m, 0.3f);
            if (D_L07_001E8C18_0035A4F8.p == v->moby) {
                agent_of_doom_explode(m);
                break;
            }
        }
        d = moby_anim_frame_number(m);
        if ((m->anim == 8 && 7.0f <= d) || (*(long *)&m->pad40 & 0xFFFF0000) == 0x07FF0000 ||
            m->anim == 6 || (m->anim == 7 && d <= 28.0f)) {
            if (m->pf[2] != v->target) {
                f32 k = 0.16666667f;
                t.f[0] = fast_cos_us(m->yaw) * k;
                t.f[1] = fast_sin_us(m->yaw) * k;
                t.f[2] = 0;
                vec_add_ab(&pos0, &pos0, &t);
            }
        }
        if (m->cur_seq == 6) {
            if (fabs_asm(v->target - m->pf[2]) <= 1.35f) {
                if (m->anim == 6) moby_anim_blend_us(m, 7, 0, 0);
                else moby_anim_blend_us(m, 7, 0, 8);
            } else if (m->anim != 6) {
                approach_eased_us(&pos0.f[2], &v->vel_x, v->target, 0.0013888889f, 0.0027777778f, 0.06666667f);
            } else {
                approach_eased_us(&pos0.f[2], &v->vel_x, v->target, 0.011111111f, 0.027777778f, 0.6333334f);
            }
        }
        if ((*(long *)&m->pad40 & 0xFFFF0000) == 0x08080000) {
            if (7.0f <= moby_anim_frame_number(m) && m->anim == m->cur_seq) {
                approach_eased_us(&pos0.f[2], &v->vel_x, v->unk_1D4 + 1.35f, 0.019444445f, 0.0055555557f, 0.5f);
            }
            if (m->anim_flags & 2) {
                v->vel_x = 0;
                if (m->cur_seq != 6) moby_anim_blend_us(m, 6, 0, 15);
            }
        }
        if (m->anim == 7) {
            if (moby_anim_frame_number(m) <= 28.0f) {
                approach_eased_us(&pos0.f[2], &v->vel_x, v->target, 0.008333334f, 0.027777778f, 0.125f);
            }
            if (m->anim_flags & 2) {
                if (m->cur_seq != 3) moby_anim_blend_us(m, 3, 0, 10);
                moby_set_state(m, 3, -1);
            }
        }
        if (m->cur_seq == 7 && m->anim != m->cur_seq && m->anim != 6) {
            approach_eased_us(&pos0.f[2], &v->vel_x, v->target, 0.0013888889f, 0.008333334f, 0.06666667f);
        }
        vec_sub_ab(&t, &pos0, &m->pos);
        walker_move_by(m, &t);
        break;
    }
    case 8: {
        f32 d;
        struct DamageRecord *s;
        vu0_q *pp;
        pp = &m->pos;
        pos0.pos = m->pos;
        if (moby_state_entered(m)) {
            v->vel_x = 0;
            v->unk_1D4 = m->pf[2];
            v->goal2.f[2] = v->target;
            v->unk_150 = 0;
        }
        if (v->moby) {
            s = moby_damage_record_us(v->moby);
            d = vec_distance_xy_us(pp, &v->moby->pos);
            if (d < 1.5f && v->moby && v->moby->state != 0xFE && v->moby->state != 0xFD && s && s->health > 0.0f) {
                agent_of_doom_explode(m);
                break;
            }
            coll_sphere_push(&m->pos, 1, (u8 *)m, 0.3f);
            if (D_L07_001E8C18_0035A4F8.p == v->moby) {
                agent_of_doom_explode(m);
                break;
            }
        }
        d = moby_anim_frame_number(m);
        if ((m->anim == 8 && 7.0f <= d) || (*(long *)&m->pad40 & 0xFFFF0000) == 0x07FF0000 ||
            m->anim == 6 || (m->anim == 7 && d <= 28.0f)) {
            if (m->pf[2] != v->target) {
                f32 k = 0.21666668f;
                t.f[0] = fast_cos_us(m->yaw) * k;
                t.f[1] = fast_sin_us(m->yaw) * k;
                t.f[2] = 0;
                vec_add_ab(&pos0, &m->pos, &t);
            }
        }
        if (m->cur_seq == 6) {
            if (fabs_asm(v->target - m->pf[2]) <= 1.0f && v->vel_x <= 0.0f) {
                if (m->anim == 6) moby_anim_blend_us(m, 7, 0, 0);
                else moby_anim_blend_us(m, 7, 0, 8);
            /* BUG: both branches do the same. */
            } else if (m->anim != 6) {
                approach_eased_us(&pos0.f[2], &v->vel_x, v->target, 0.011111111f, 0.027777778f, 0.6333334f);
            } else {
                approach_eased_us(&pos0.f[2], &v->vel_x, v->target, 0.011111111f, 0.027777778f, 0.6333334f);
            }
        }
        if ((*(long *)&m->pad40 & 0xFFFF0000) == 0x08080000) {
            if (7.0f <= moby_anim_frame_number(m) && m->anim == m->cur_seq) {
                approach_eased_us(&pos0.f[2], &v->vel_x, v->target + 4.0f, 0.019444445f, 0.0055555557f, 1.0f);
            }
            if (m->anim_flags & 2) {
                if (m->cur_seq != 6) moby_anim_blend_us(m, 6, 0, 15);
            }
        }
        if (m->anim == 7) {
            if (moby_anim_frame_number(m) <= 28.0f) {
                approach_eased_us(&pos0.f[2], &v->vel_x, v->target, 0.011111111f, 0.027777778f, 0.6333334f);
            }
            if (m->anim_flags & 2) {
                if (m->cur_seq != 3) moby_anim_blend_us(m, 3, 0, 10);
                moby_set_state(m, 3, -1);
            }
        }
        if (m->cur_seq == 7 && m->anim != m->cur_seq && m->anim != 6) {
            approach_eased_us(&pos0.f[2], &v->vel_x, v->target, 0.011111111f, 0.027777778f, 0.6333334f);
        }
        vec_sub_ab(&t, &pos0, &m->pos);
        walker_move_by(m, &t);
        break;
    }
    case 0: {
        s32 hit;
        hit = 0;
        if (m->anim == 5) {
            if (anim_frame_reached_us(m, 59.0f)) {
                hit = 1;
                if (rand_below_us(2)) {
                    if (m->cur_seq != hit) moby_anim_blend_us(m, 1, 0, 4);
                } else {
                    if (m->cur_seq != 4) moby_anim_blend_us(m, 4, 0, 4);
                }
            }
        }
        if (m->anim == 4) {
            if (anim_frame_reached_us(m, 30.0f)) {
                hit = 1;
                if (rand_below_us(2)) {
                    if (m->cur_seq != hit) moby_anim_blend_us(m, 1, 0, 4);
                } else {
                    if (m->cur_seq != 5) moby_anim_blend_us(m, 5, 0, 4);
                }
            }
        }
        if (m->anim == 1) {
            if (anim_frame_reached_us(m, 35.0f)) {
                hit = 1;
                if (rand_below_us(2)) {
                    if (m->cur_seq != 5) moby_anim_blend_us(m, 5, 0, 4);
                } else {
                    if (m->cur_seq != 4) moby_anim_blend_us(m, 4, 0, 4);
                }
            }
        }
        if (hit) {
            if (!rand_below_us(10)) {
                if (m->cur_seq != 2) moby_anim_blend_us(m, 2, 0, 17);
                moby_set_state(m, 1, -1);
            }
            if (4.0f < vec_distance_xy_us(&m->pos, &hero_position_us)) {
                if (m->cur_seq != 3) moby_anim_blend_us(m, 3, 0, 10);
                moby_set_state(m, 3, -1);
            }
        }
        break;
    }
    case 1: {
        f32 ang;
        f32 *yp;
        if (moby_state_entered(m)) {
            f32 a;
            f32 b;
            v->unk_64 = 0.4f;
            walker_set_params(m, 0.00027777778f, 0.004166667f, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME);
            a = rand_angle_us();
            b = rand_range_us(2.0f, 6.0f);
            qzero(&v->goal2);
            v->goal2.f[0] = fast_cos_us(a) * b;
            v->goal2.f[1] = fast_sin_us(a) * b;
            vec_add_ba(&v->goal2, &v->goal2, &hero_position_us);
        }
        walker_step(m, &v->goal2, m->yaw);
        yp = &m->yaw;
        ang = fast_atan2_us(v->goal2.f[0] - m->pf[0], v->goal2.f[1] - m->pf[1]);
            angle_approach(yp, ang, v->goal, (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME, 0);
        if (vec_distance_xy_us(&m->pos, &v->goal2) <= 0.5f) {
            f32 a;
            f32 b;
            a = rand_angle_us();
            b = rand_range_us(2.0f, 6.0f);
            qzero(&v->goal2);
            v->goal2.f[0] = fast_cos_us(a) * b;
            v->goal2.f[1] = fast_sin_us(a) * b;
            vec_add_ab(&v->goal2, &v->goal2, &hero_position_us);
        }
        if (7.0f < vec_distance_xy_us(&m->pos, &hero_position_us)) {
            if (m->cur_seq != 3) moby_anim_blend_us(m, 3, 0, 10);
            moby_set_state(m, 3, -1);
        }
        break;
    }
    case 5: {
        s32 mode;
        f32 ang;
        f32 *yp;
        AgentOfDoomVector *vp;
        vu0_q *pp;
        struct DamageRecord *s;
        if (moby_state_entered(m)) {
            AgentOfDoomMoby *p;
            walker_set_params(m, 0.003611111f, 0.041666668f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            p = v->moby;
            v->goal_moby = p;
            v->unk_190.pos = p->pos;
            v->waypoint.pos = p->pos;
            v->searched_goal.pos = p->pos;
            agent_of_doom_find_way(m, 12.0f);
            v->search_position.pos = m->pos;
            m->glow_color = 0x80202080;
        }
        mode = agent_drop_check((u8 *)m);
        if (mode == 0) {
            agent_of_doom_go_straight(m);
            pos0.pos = v->goal_moby->pos;
            if (vec_distance_xy_us(&v->searched_goal, &pos0) > 1.0f) {
                v->waypoint.pos = v->goal_moby->pos;
                v->searched_goal.pos = v->goal_moby->pos;
                agent_of_doom_find_way(m, 12.0f);
                v->search_position.pos = m->pos;
                v->stuck_frames = 0;
            }
            pp = &m->pos;
            vp = &v->waypoint;
            if (vec_distance_xy_us(pp, vp) < 0.75f) {
                v->waypoint.pos = v->goal_moby->pos;
                v->searched_goal.pos = v->goal_moby->pos;
                agent_of_doom_find_way(m, 12.0f);
                v->search_position.pos = m->pos;
                v->stuck_frames = 0;
            }
            if (vec_distance_xy_us(pp, &v->search_position) > 4.0f) {
                v->waypoint.pos = v->goal_moby->pos;
                v->searched_goal.pos = v->goal_moby->pos;
                agent_of_doom_find_way(m, 12.0f);
                v->search_position.pos = m->pos;
                v->stuck_frames = 0;
            }
            yp = &m->yaw;
            walker_step(m, vp, m->yaw);
            ang = fast_atan2_us(v->waypoint.f[0] - m->pf[0], v->waypoint.f[1] - m->pf[1]);
            angle_approach(yp, ang, v->goal, DEG_TO_RAD(0.5f), DEG_TO_RAD(0.5f), DEG_TO_RAD(30.0f), 0);
        }
        v->unk_190.pos = v->goal_moby->pos;
        if (mode == 1) {
            if (v->target <= m->pf[2] || fabs_asm(m->pf[2] - v->target) < 0.5f) {
                moby_set_state(m, 7, -1);
            } else {
                moby_set_state(m, 8, -1);
            }
            if (m->cur_seq != 8) moby_anim_blend_us(m, 8, 0, 8);
        } else if (mode == 2) {
            yp = &m->yaw;
            ang = fast_atan2_us(v->unk_190.f[0] - m->pf[0], v->unk_190.f[1] - m->pf[1]);
            angle_approach(yp, ang, v->goal, DEG_TO_RAD(0.5f), DEG_TO_RAD(0.5f), DEG_TO_RAD(30.0f), 0);
        }
        if (v->moby) {
            s = moby_damage_record_us(v->moby);
            if (v->moby == 0 || v->moby->state == 0xFE || v->moby->state == 0xFD || (s && s->health <= 0.0f)) {
                moby_set_state(m, 3, -1);
                if (m->cur_seq != 3) moby_anim_blend_us(m, 3, 0, 10);
            }
            if (vec_distance_xy_us(&m->pos, &v->moby->pos) < 1.5f) agent_of_doom_explode(m);
        } else {
            moby_set_state(m, 3, -1);
            if (m->cur_seq != 3) moby_anim_blend_us(m, 3, 0, 10);
        }
        break;
    }
    }
    if (timer_tick_us(v->unk_144)) agent_of_doom_explode(m);
}
/* localdecomp:end func_L07_0035A4F8 */
