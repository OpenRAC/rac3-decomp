#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "pvars/soldier_bot.h"
#include "structs/moby.h"



/* localdecomp:start func_L05_00357F78 */



extern f32 soldier_bot_aim_pivot_height_us;
extern f32 soldier_bot_aim_pivot_height_anims_11_13_us;
extern f32 soldier_bot_aim_pitch_limit_us;
extern f32 soldier_bot_aim_min_forward_us;
extern f32 soldier_bot_torso_aim_turn_step_us;
extern f32 soldier_bot_torso_rest_turn_step_us;
extern f32 soldier_bot_torso_up_follow_step_us;
__asm__(".extern D_L05_001DD64C, 4");
__asm__(".extern D_L05_001DD650, 4");
__asm__(".extern D_L05_001DD654, 4");
__asm__(".extern D_L05_001DD658, 4");
__asm__(".extern D_L05_001DD65C, 4");
__asm__(".extern D_L05_001DD660, 4");
__asm__(".extern D_L05_001DD664, 4");

extern void mat3_from_euler_vu0_us(void *, void *);
extern void moby_pose_chain_us(void *, s32, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void mat4_from_mat3_us(void *, void *);
extern void mat4_multiply_us(void *, void *, void *);
extern f32 lensq_cc2e8(void *);
extern s32 float_within(f32, f32, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern s32 soldier_bot_is_in_landing_anim(void *);
extern s32 soldier_bot_is_in_flight_anim(void *);
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern void joint_layer_hook(void *, s32, void *);
extern f32 angle_spring(f32 *, f32, f32 *, f32, f32, f32, s32);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);

/* Puts the Soldier Bot's torso on a joint of its legs with damped following, turns it towards the
   target or straight ahead within limits, and pitches the aiming joint layer. */
void soldier_bot_torso_place_us(struct Moby *m) {
    struct SoldierBotVars *p;
    struct Moby *q;
    SoldierBotJointLayer *r;
    s16 *st;
    SoldierBotJointMatrices c;
    vu0_v4 v80, v90, vA0, vB0, vC0, vD0, vE0;
    s32 loc;
    f32 fa, fb;
    f32 f20, f21, f22, f23, len, dot, lenA, lenB;
    vu0_v4 *pc;

    p = m->pvar;
    q = p->torso;
    st = &p->aim_yaw;
    if (!(m->mode_flags & 0x100)) {
        mat3_from_euler_vu0_us(&m->matrix[0], &m->rotation);
    }
    if (q->state & 8) {
        qzero(&q->rotation);
        q->state &= 0xFC;
        p->aim_yaw = 0;
        p->aim_pitch = 0;
    }
    loc = 0;
    moby_pose_chain_us(m, 1, &loc, &c);
    vec_scale_us(&c.pos, &c.pos, m->scale * 0.0009765625f);
    mat4_from_mat3_us(&c.forward2, &m->matrix[0]);
    c.pos2 = m->position;
    mat4_multiply_us(&c, &c.forward2, &c);
    q->position = c.pos;
    if (q->state & 0x10) {
        return;
    }
    if (q->state & 4) {
        v80 = c.unk_20;
        if (p->aim_pitch != 1) {
            vA0 = q->matrix[2];
            vec_sub_ab(&vB0, &v80, &vA0);
            lenA = lensq_cc2e8(&vB0);
            f20 = (soldier_bot_torso_up_follow_step_us * soldier_bot_torso_up_follow_step_us);
            if (float_within(0.0f, lenA, f20)) {
                p->aim_pitch = 1;
            } else {
                p->aim_pitch = 0;
                vec_scale_us(&vB0, &vB0, sqrt_asm(f20 / lenA));
                vec_add_ab(&v80, &vB0, &vA0);
                vec_set_length_us(&v80, &v80, 1.0f);
            }
        }
    } else {
        v80 = c.unk_60;
        if (p->aim_pitch != 2) {
            vA0 = q->matrix[2];
            vec_sub_ab(&vB0, &v80, &vA0);
            lenB = lensq_cc2e8(&vB0);
            f20 = (soldier_bot_torso_up_follow_step_us * soldier_bot_torso_up_follow_step_us);
            if (float_within(0.0f, lenB, f20)) {
                p->aim_pitch = 2;
            } else {
                p->aim_pitch = 0;
                vec_scale_us(&vB0, &vB0, sqrt_asm(f20 / lenB));
                vec_add_ab(&v80, &vB0, &vA0);
                vec_set_length_us(&v80, &v80, 1.0f);
            }
        }
    }
    *(vu0_q *)&q->matrix[2] = *(vu0_q *)&v80;
    f21 = (soldier_bot_torso_aim_turn_step_us * soldier_bot_torso_aim_turn_step_us);
    if (soldier_bot_is_in_landing_anim(q)) {
        f21 = f21 * 4.0f;
    }
    if (q->state & 1) {
        vec_sub_ba(&v90, &p->aim_point, &q->position);
        f23 = 0.0f;
        dot = vec3_dot_us(&v80, &v90);
        vec_scale_us(&vA0, &v80, dot);
        vec_sub_ba(&v90, &v90, &vA0);
        vB0 = c.forward2;
        dot = vec3_dot_us(&v80, &vB0);
        vec_scale_us(&vA0, &v80, dot);
        vec_sub_ab(&vB0, &vB0, &vA0);
        f20 = vec3_dot_us(&vB0, &v90);
        if (f20 < f23) {
            dot = lensq_cc2e8(&vB0);
            vec_scale_us(&vA0, &vB0, f20 / dot);
            vec_sub_ab(&v90, &v90, &vA0);
        }
        f22 = 1.0f;
        vec_set_length_us(&v90, &v90, f22);
        vC0 = q->matrix[0];
        dot = vec3_dot_us(&v90, &vC0);
        if (dot < 0.96f) {
            *st = 0;
        }
        if (*st != 2) {
            dot = vec3_dot_us(&v80, &vC0);
            vec_scale_us(&vA0, &v80, dot);
            vec_sub_ba(&vC0, &vC0, &vA0);
            vec_set_length_us(&vC0, &vC0, f22);
            vec_sub_ab(&vD0, &v90, &vC0);
            f20 = lensq_cc2e8(&vD0);
            if (float_within(f23, f20, f21)) {
                *st = 2;
            } else {
                *st = 0;
                vec_scale_us(&vD0, &vD0, sqrt_asm(f21 / f20));
                vec_add_ab(&v90, &vD0, &vC0);
                vec_set_length_us(&v90, &v90, f22);
            }
        }
    } else {
        if (q->state & 4) {
            v90 = c.forward;
        } else {
            v90 = c.forward2;
        }
        f22 = 1.0f;
        dot = vec3_dot_us(&v80, &v90);
        vec_scale_us(&vA0, &v80, dot);
        vec_sub_ab(&v90, &v90, &vA0);
        vec_set_length_us(&v90, &v90, f22);
        if (*st != 1) {
            vB0 = q->matrix[0];
            dot = vec3_dot_us(&v80, &vB0);
            vec_scale_us(&vA0, &v80, dot);
            vec_sub_ba(&vB0, &vB0, &vA0);
            vec_set_length_us(&vB0, &vB0, f22);
            vec_sub_ab(&vC0, &v90, &vB0);
            len = lensq_cc2e8(&vC0);
            f20 = (soldier_bot_torso_rest_turn_step_us * soldier_bot_torso_rest_turn_step_us);
            if (float_within(0.0f, len, f20)) {
                *st = 1;
            } else {
                *st = 0;
                vec_scale_us(&vC0, &vC0, sqrt_asm(f20 / len));
                vec_add_ab(&v90, &vC0, &vB0);
                vec_set_length_us(&v90, &v90, f22);
            }
        }
    }
    q->matrix[0] = v90;
    pc = &q->matrix[0];
    vec3_cross_us(&q->matrix[1], &v90, &v80);
    r = &p->aim_layer;
    f21 = 0.0f;
    if (q->state & 2) {
        matrix_invert_rotation(&vA0, pc);
        f20 = soldier_bot_aim_pivot_height_us;
        if (soldier_bot_is_in_flight_anim(m)) {
            f20 = soldier_bot_aim_pivot_height_anims_11_13_us;
        }
        vec_scale_us(&vD0, &m->matrix[2], f20);
        vec_add_ba(&vE0, &vD0, &m->position);
        vec_sub_ba(&vD0, &p->aim_point, &vE0);
        vec_set_length_us(&vD0, &vD0, 1.0f);
        vec_rotate_by_matrix_us(&vD0, &vD0, &vA0);
        if (vD0.x < soldier_bot_aim_min_forward_us) {
            if (vD0.z < 0.0f) {
                f21 = -soldier_bot_aim_pitch_limit_us;
            } else {
                f21 = soldier_bot_aim_pitch_limit_us;
            }
        } else {
            f21 = fast_atan2_us(vD0.x, vD0.z);
        }
        f21 = f21 * 0.5f;
    }
    if (r->unk_01 == 0) {
        joint_layer_hook(q, 5, r);
    }
    fa = r->unk_2C;
    fb = r->unk_3C;
    angle_spring(&fa, f21, &fb, 0.03f, 0.3f, 0.0f, 0);
    r->unk_2C = fa;
    r->unk_3C = fb;
    loc = 5;
    moby_pose_chain_us(q, 1, &loc, &c);
    matrix_invert_rotation(&vA0, &c);
    r->unk_10 = vB0;
    vec_scale_us(&r->unk_10, &r->unk_10, fast_sin_us(fa));
    r->unk_10.w = fast_cos_us(fa);
}
/* localdecomp:end func_L05_00357F78 */
