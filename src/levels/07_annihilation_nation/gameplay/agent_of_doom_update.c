#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L07_0035B3B8 */
typedef union { vu0_q q; f32 f[4]; } AgentOfDoomVector;
struct AgentOfDoomMoby;
typedef struct AgentOfDoomVars {
    u8 pad0[0x64];
    f32 f64;
    u8 pad68[0x134 - 0x68];
    u8 f134[0xC];
    struct AgentOfDoomMoby *f140;
    u8 f144[0xC];
    s32 f150;
    u8 pad154[0x160 - 0x154];
    AgentOfDoomVector v160;
    AgentOfDoomVector v170;
    AgentOfDoomVector v180;
    AgentOfDoomVector v190;
    AgentOfDoomVector v1A0;
    u8 pad1B0[0x1C0 - 0x1B0];
    s32 f1C0;
    u8 pad1C4[4];
    f32 f1C8;
    f32 f1CC;
    struct AgentOfDoomMoby *f1D0;
    f32 f1D4;
} AgentOfDoomVars;
typedef struct AgentOfDoomMoby {
    u8 pad0[0x10];
    union { vu0_q pos; f32 pf[4]; };
    u8 state;
    u8 pad21[0x1F];
    u8 pad40[2];
    u8 anim;
    u8 b43;
    u8 pad44[4];
    f32 speed;
    u8 pad4C[0x14];
    u8 b60;
    u8 pad61[7];
    AgentOfDoomVars *vars;
    u8 pad6C[0xC];
    u32 w78;
    u8 pad7C[0xF8 - 0x7C];
    f32 yaw;
} AgentOfDoomMoby;
typedef struct { AgentOfDoomMoby *p; s32 pad[3]; } G16_35B3B8;
extern G16_35B3B8 hero_moby;
extern G16_35B3B8 D_001E8C18;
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
extern f32 *moby_damage_record(void *);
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
            vars->f1D0 = p;
            vars->v190.q = p->pos;
            vars->v180.q = p->pos;
            vars->v1A0.q = p->pos;
            agent_of_doom_find_way(moby, 12.0f);
            vars->v170.q = moby->pos;
            walker_set_params(moby, 0.0052000005f, 0.050000004f, 0.0050265486f, 0.25132743f);
        }
        mode = agent_drop_check((u8 *)moby);
        if (mode == 0) {
            agent_of_doom_go_straight(moby);
            point.q = hero_position;
            if (vec_distance_xy(&vars->v1A0, &point) > 1.0f) {
                vars->v180.q = vars->f1D0->pos;
                vars->v1A0.q = vars->f1D0->pos;
                agent_of_doom_find_way(moby, 12.0f);
                vars->v170.q = moby->pos;
                vars->f1C0 = 0;
            }
            vp = &vars->v180;
            if (vec_distance_xy(&moby->pos, vp) < 0.75f) {
                vars->v180.q = vars->f1D0->pos;
                vars->v1A0.q = vars->f1D0->pos;
                agent_of_doom_find_way(moby, 12.0f);
                vars->v170.q = moby->pos;
                vars->f1C0 = 0;
            }
            if (vec_distance_xy(&moby->pos, &vars->v170) > 4.0f) {
                vars->v180.q = vars->f1D0->pos;
                vars->v1A0.q = vars->f1D0->pos;
                agent_of_doom_find_way(moby, 12.0f);
                vars->v170.q = moby->pos;
                vars->f1C0 = 0;
            }
            vars->v190.q = vars->f1D0->pos;
            yp = &moby->yaw;
            walker_step(moby, vp, moby->yaw);
            ang = fast_atan2(vars->v180.f[0] - moby->pf[0], vars->v180.f[1] - moby->pf[1]);
            angle_approach(yp, ang, vars->f134, 0.012566371f, 0.012566371f, 0.62831855f, 0);
        }
        if (vec_distance_xy(&moby->pos, &hero_position) < 2.0f) {
            if (moby->b43 != 5) moby_anim_blend(moby, 5, 0, 8);
            moby_set_state(moby, 0, -1);
        }
        if (mode == 1) {
            if (vars->f1CC <= moby->pf[2] || fabs_asm(moby->pf[2] - vars->f1CC) < 0.5f) {
                moby_set_state(moby, 7, -1);
            } else {
                moby_set_state(moby, 8, -1);
            }
            if (moby->b43 != 8) moby_anim_blend(moby, 8, 0, 7);
        } else if (mode == 2) {
            yp = &moby->yaw;
            ang = fast_atan2(vars->v190.f[0] - moby->pf[0], vars->v190.f[1] - moby->pf[1]);
            angle_approach(yp, ang, vars->f134, 0.012566371f, 0.012566371f, 0.62831855f, 0);
        }
        break;
    }
    case 7: {
        f32 d;
        f32 *s;
        vu0_q *pp;
        pp = &moby->pos;
        point.q = moby->pos;
        if (moby_state_entered(moby)) {
            vars->f1C8 = 0;
            vars->f1D4 = moby->pf[2];
            vars->v160.f[2] = vars->f1CC;
            vars->f150 = 0;
        }
        if (vars->f140) {
            s = moby_damage_record(vars->f140);
            d = vec_distance_xy(pp, &vars->f140->pos);
            if (d < 1.5f && vars->f140 && vars->f140->state != 0xFE && vars->f140->state != 0xFD && s && *s > 0.0f) {
                agent_of_doom_explode(moby);
                break;
            }
            coll_sphere_push(&moby->pos, 1, (u8 *)moby, 0.3f);
            if (D_001E8C18.p == vars->f140) {
                agent_of_doom_explode(moby);
                break;
            }
        }
        d = moby_anim_frame_number(moby);
        if ((moby->anim == 8 && 7.0f <= d) || (*(long *)&moby->pad40 & 0xFFFF0000) == 0x07FF0000 ||
            moby->anim == 6 || (moby->anim == 7 && d <= 28.0f)) {
            if (moby->pf[2] != vars->f1CC) {
                f32 k = 0.20000002f;
                offset.f[0] = fast_cos(moby->yaw) * k;
                offset.f[1] = fast_sin(moby->yaw) * k;
                offset.f[2] = 0;
                vec_add_ab(&point, &point, &offset);
            }
        }
        if (moby->b43 == 6) {
            if (fabs_asm(vars->f1CC - moby->pf[2]) <= 1.35f) {
                if (moby->anim == 6) moby_anim_blend(moby, 7, 0, 0);
                else moby_anim_blend(moby, 7, 0, 7);
            } else if (moby->anim != 6) {
                approach_eased(&point.f[2], &vars->f1C8, vars->f1CC, 0.002f, 0.004f, 0.080000006f);
            } else {
                approach_eased(&point.f[2], &vars->f1C8, vars->f1CC, 0.016f, 0.040000003f, 0.76000005f);
            }
        }
        if ((*(long *)&moby->pad40 & 0xFFFF0000) == 0x08080000) {
            if (7.0f <= moby_anim_frame_number(moby) && moby->anim == moby->b43) {
                approach_eased(&point.f[2], &vars->f1C8, vars->f1D4 + 1.35f, 0.028f, 0.008f, 0.6f);
            }
            if (moby->b60 & 2) {
                vars->f1C8 = 0;
                if (moby->b43 != 6) moby_anim_blend(moby, 6, 0, 12);
            }
        }
        if (moby->anim == 7) {
            if (moby_anim_frame_number(moby) <= 28.0f) {
                approach_eased(&point.f[2], &vars->f1C8, vars->f1CC, 0.012f, 0.040000003f, 0.15f);
            }
            if (moby->b60 & 2) {
                if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
                moby_set_state(moby, 3, -1);
            }
        }
        if (moby->b43 == 7 && moby->anim != moby->b43 && moby->anim != 6) {
            approach_eased(&point.f[2], &vars->f1C8, vars->f1CC, 0.002f, 0.012f, 0.080000006f);
        }
        vec_sub_ab(&offset, &point, &moby->pos);
        walker_move_by(moby, &offset);
        break;
    }
    case 8: {
        f32 d;
        f32 *s;
        vu0_q *pp;
        pp = &moby->pos;
        point.q = moby->pos;
        if (moby_state_entered(moby)) {
            vars->f1C8 = 0;
            vars->f1D4 = moby->pf[2];
            vars->v160.f[2] = vars->f1CC;
            vars->f150 = 0;
        }
        if (vars->f140) {
            s = moby_damage_record(vars->f140);
            d = vec_distance_xy(pp, &vars->f140->pos);
            if (d < 1.5f && vars->f140 && vars->f140->state != 0xFE && vars->f140->state != 0xFD && s && *s > 0.0f) {
                agent_of_doom_explode(moby);
                break;
            }
            coll_sphere_push(&moby->pos, 1, (u8 *)moby, 0.3f);
            if (D_001E8C18.p == vars->f140) {
                agent_of_doom_explode(moby);
                break;
            }
        }
        d = moby_anim_frame_number(moby);
        if ((moby->anim == 8 && 7.0f <= d) || (*(long *)&moby->pad40 & 0xFFFF0000) == 0x07FF0000 ||
            moby->anim == 6 || (moby->anim == 7 && d <= 28.0f)) {
            if (moby->pf[2] != vars->f1CC) {
                f32 k = 0.26000002f;
                offset.f[0] = fast_cos(moby->yaw) * k;
                offset.f[1] = fast_sin(moby->yaw) * k;
                offset.f[2] = 0;
                vec_add_ab(&point, &moby->pos, &offset);
            }
        }
        if (moby->b43 == 6) {
            if (fabs_asm(vars->f1CC - moby->pf[2]) <= 1.0f && vars->f1C8 <= 0.0f) {
                if (moby->anim == 6) moby_anim_blend(moby, 7, 0, 0);
                else moby_anim_blend(moby, 7, 0, 7);
            } else if (moby->anim != 6) {
                approach_eased(&point.f[2], &vars->f1C8, vars->f1CC, 0.016f, 0.040000003f, 0.76000005f);
            } else {
                approach_eased(&point.f[2], &vars->f1C8, vars->f1CC, 0.016f, 0.040000003f, 0.76000005f);
            }
        }
        if ((*(long *)&moby->pad40 & 0xFFFF0000) == 0x08080000) {
            if (7.0f <= moby_anim_frame_number(moby) && moby->anim == moby->b43) {
                approach_eased(&point.f[2], &vars->f1C8, vars->f1CC + 4.0f, 0.028f, 0.008f, 1.2f);
            }
            if (moby->b60 & 2) {
                if (moby->b43 != 6) moby_anim_blend(moby, 6, 0, 12);
            }
        }
        if (moby->anim == 7) {
            if (moby_anim_frame_number(moby) <= 28.0f) {
                approach_eased(&point.f[2], &vars->f1C8, vars->f1CC, 0.016f, 0.040000003f, 0.76000005f);
            }
            if (moby->b60 & 2) {
                if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
                moby_set_state(moby, 3, -1);
            }
        }
        if (moby->b43 == 7 && moby->anim != moby->b43 && moby->anim != 6) {
            approach_eased(&point.f[2], &vars->f1C8, vars->f1CC, 0.016f, 0.040000003f, 0.76000005f);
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
                    if (moby->b43 != hit) moby_anim_blend(moby, 1, 0, 3);
                } else {
                    if (moby->b43 != 4) moby_anim_blend(moby, 4, 0, 3);
                }
            }
        }
        if (moby->anim == 4) {
            if (anim_frame_reached(moby, 30.0f)) {
                hit = 1;
                if (rand_below(2)) {
                    if (moby->b43 != hit) moby_anim_blend(moby, 1, 0, 3);
                } else {
                    if (moby->b43 != 5) moby_anim_blend(moby, 5, 0, 3);
                }
            }
        }
        if (moby->anim == 1) {
            if (anim_frame_reached(moby, 35.0f)) {
                hit = 1;
                if (rand_below(2)) {
                    if (moby->b43 != 5) moby_anim_blend(moby, 5, 0, 3);
                } else {
                    if (moby->b43 != 4) moby_anim_blend(moby, 4, 0, 3);
                }
            }
        }
        if (hit) {
            if (!rand_below(10)) {
                if (moby->b43 != 2) moby_anim_blend(moby, 2, 0, 14);
                moby_set_state(moby, 1, -1);
            }
            if (4.0f < vec_distance_xy(&moby->pos, &hero_position)) {
                if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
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
            vars->f64 = 0.4f;
            walker_set_params(moby, 0.00040000002f, 0.0050000004f, 0.0025132743f, 0.020943953f);
            a = rand_angle();
            b = rand_range(2.0f, 6.0f);
            qzero(&vars->v160);
            vars->v160.f[0] = fast_cos(a) * b;
            vars->v160.f[1] = fast_sin(a) * b;
            vec_add_ba(&vars->v160, &vars->v160, &hero_position);
        }
        walker_step(moby, &vars->v160, moby->yaw);
        yp = &moby->yaw;
        ang = fast_atan2(vars->v160.f[0] - moby->pf[0], vars->v160.f[1] - moby->pf[1]);
            angle_approach(yp, ang, vars->f134, 0.0018151426f, 0.0018151426f, 0.020943953f, 0);
        if (vec_distance_xy(&moby->pos, &vars->v160) <= 0.5f) {
            f32 a;
            f32 b;
            a = rand_angle();
            b = rand_range(2.0f, 6.0f);
            qzero(&vars->v160);
            vars->v160.f[0] = fast_cos(a) * b;
            vars->v160.f[1] = fast_sin(a) * b;
            vec_add_ab(&vars->v160, &vars->v160, &hero_position);
        }
        if (7.0f < vec_distance_xy(&moby->pos, &hero_position)) {
            if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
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
        f32 *s;
        if (moby_state_entered(moby)) {
            AgentOfDoomMoby *p;
            walker_set_params(moby, 0.0052000005f, 0.050000004f, 0.0050265486f, 0.25132743f);
            p = vars->f140;
            vars->f1D0 = p;
            vars->v190.q = p->pos;
            vars->v180.q = p->pos;
            vars->v1A0.q = p->pos;
            agent_of_doom_find_way(moby, 12.0f);
            vars->v170.q = moby->pos;
            moby->w78 = 0x80202080;
        }
        mode = agent_drop_check((u8 *)moby);
        if (mode == 0) {
            agent_of_doom_go_straight(moby);
            point.q = vars->f1D0->pos;
            if (vec_distance_xy(&vars->v1A0, &point) > 1.0f) {
                vars->v180.q = vars->f1D0->pos;
                vars->v1A0.q = vars->f1D0->pos;
                agent_of_doom_find_way(moby, 12.0f);
                vars->v170.q = moby->pos;
                vars->f1C0 = 0;
            }
            pp = &moby->pos;
            vp = &vars->v180;
            if (vec_distance_xy(pp, vp) < 0.75f) {
                vars->v180.q = vars->f1D0->pos;
                vars->v1A0.q = vars->f1D0->pos;
                agent_of_doom_find_way(moby, 12.0f);
                vars->v170.q = moby->pos;
                vars->f1C0 = 0;
            }
            if (vec_distance_xy(pp, &vars->v170) > 4.0f) {
                vars->v180.q = vars->f1D0->pos;
                vars->v1A0.q = vars->f1D0->pos;
                agent_of_doom_find_way(moby, 12.0f);
                vars->v170.q = moby->pos;
                vars->f1C0 = 0;
            }
            yp = &moby->yaw;
            walker_step(moby, vp, moby->yaw);
            ang = fast_atan2(vars->v180.f[0] - moby->pf[0], vars->v180.f[1] - moby->pf[1]);
            angle_approach(yp, ang, vars->f134, 0.012566371f, 0.012566371f, 0.62831855f, 0);
        }
        vars->v190.q = vars->f1D0->pos;
        if (mode == 1) {
            if (vars->f1CC <= moby->pf[2] || fabs_asm(moby->pf[2] - vars->f1CC) < 0.5f) {
                moby_set_state(moby, 7, -1);
            } else {
                moby_set_state(moby, 8, -1);
            }
            if (moby->b43 != 8) moby_anim_blend(moby, 8, 0, 7);
        } else if (mode == 2) {
            yp = &moby->yaw;
            ang = fast_atan2(vars->v190.f[0] - moby->pf[0], vars->v190.f[1] - moby->pf[1]);
            angle_approach(yp, ang, vars->f134, 0.012566371f, 0.012566371f, 0.62831855f, 0);
        }
        if (vars->f140) {
            s = moby_damage_record(vars->f140);
            if (vars->f140 == 0 || vars->f140->state == 0xFE || vars->f140->state == 0xFD || (s && *s <= 0.0f)) {
                moby_set_state(moby, 3, -1);
                if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
            }
            if (vec_distance_xy(&moby->pos, &vars->f140->pos) < 1.5f) agent_of_doom_explode(moby);
        } else {
            moby_set_state(moby, 3, -1);
            if (moby->b43 != 3) moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    }
    }
    if (timer_tick(vars->f144)) agent_of_doom_explode(moby);
}
/* localdecomp:end func_L07_0035B3B8 */

/* localdecomp:start func_L07_0035C880 */
extern void moby_point_position(void *, s32, void *);
extern void fx_billboard(void *, int, int, int, float, float, float);

/* Draw callback: draws a glow at the robot's points 2 and 3, colored differently while it is
   chasing (state 5). */
void agent_of_doom_draw_glows(u8 *moby)
{
    u8 point[0x10];
    s32 color;

    color = moby[0x20] == 5 ? 0x40202080 : 0x40802020;
    moby_point_position(moby, 2, point);
    fx_billboard(point, 0xB, color, 1, 0.1f, 0.08f, 0.0f);
    moby_point_position(moby, 3, point);
    fx_billboard(point, 0xB, color, 1, 0.1f, 0.08f, 0.0f);
}
/* localdecomp:end func_L07_0035C880 */

/* localdecomp:start func_L07_0035C958 */
extern void *target_search_level(void *, s32, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void agent_of_doom_draw_glows(u8 *);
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
        vars->f140 = enemy;
        if (enemy && moby->state != 8 && moby->state != 7) {
            vars->f1D0 = enemy;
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
