#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L05_00358FF8 (src/levels/shared/L05_00355DD8.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_00357F78 */
typedef struct {
    vu0_v4 v00, v10, v20, v30, v40, v50, v60, v70;
} SoldierBotJointMatrices;

typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 flags;
    u8 p21[0x9F];
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    vu0_v4 vF0;
} SoldierBotTorso;

typedef struct {
    u8 p0;
    u8 b1;
    u8 p2[0xE];
    vu0_v4 v10;
    u8 p20[0xC];
    f32 f2C;
    u8 p30[0xC];
    f32 f3C;
} SoldierBotJointLayer;

typedef struct {
    u8 p0[0x220];
    vu0_v4 v220;
    u8 p230[0x1BC];
    SoldierBotTorso *q;
    u8 p3F0[0x18];
    s16 h408;
    s16 h40A;
    u8 p40C[4];
    SoldierBotJointLayer r;
} P_00358FF8;

typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 p20[0xC];
    f32 f2C;
    u8 p30[4];
    u16 h34;
    u8 p36[0x32];
    P_00358FF8 *p;
    u8 p6C[0x54];
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    vu0_v4 vF0;
} M_00358FF8;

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

extern void func_00388BD0(void *, void *);
extern void func_003C4F30(void *, s32, void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void func_00388E38(void *, void *);
extern void func_00388F08(void *, void *, void *);
extern f32 lensq_cc2e8(void *);
extern s32 float_within(f32, f32, f32);
extern f32 func_00388730(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern s32 func_L05_00354B48(void *);
extern s32 func_L05_00354AB0(void *);
extern void matrix_invert_rotation(void *, void *);
extern void func_003888C8(void *, void *, void *);
extern f32 func_00388A28(f32, f32);
extern void joint_layer_hook(void *, s32, void *);
extern f32 angle_spring(f32 *, f32, f32 *, f32, f32, f32, s32);
extern f32 func_00388978(f32);
extern f32 func_00388960(f32);

void soldier_bot_torso_place_us(M_00358FF8 *m) {
    P_00358FF8 *p;
    SoldierBotTorso *q;
    SoldierBotJointLayer *r;
    s16 *st;
    SoldierBotJointMatrices c;
    vu0_v4 v80, v90, vA0, vB0, vC0, vD0, vE0;
    s32 loc;
    f32 fa, fb;
    f32 f20, f21, f22, f23, len, dot, lenA, lenB;
    vu0_v4 *pc;

    p = m->p;
    q = p->q;
    st = &p->h40A;
    if (!(m->h34 & 0x100)) {
        func_00388BD0(&m->vC0, &m->vF0);
    }
    if (q->flags & 8) {
        qzero(&q->vF0);
        q->flags &= 0xFC;
        p->h40A = 0;
        p->h408 = 0;
    }
    loc = 0;
    func_003C4F30(m, 1, &loc, &c);
    func_003886E8(&c.v30, &c.v30, m->f2C * 0.0009765625f);
    func_00388E38(&c.v40, &m->vC0);
    c.v70 = m->pos;
    func_00388F08(&c, &c.v40, &c);
    q->pos = c.v30;
    if (q->flags & 0x10) {
        return;
    }
    if (q->flags & 4) {
        v80 = c.v20;
        if (p->h408 != 1) {
            vA0 = q->vE0;
            vec_sub_ab(&vB0, &v80, &vA0);
            lenA = lensq_cc2e8(&vB0);
            f20 = (soldier_bot_torso_up_follow_step_us * soldier_bot_torso_up_follow_step_us);
            if (float_within(0.0f, lenA, f20)) {
                p->h408 = 1;
            } else {
                p->h408 = 0;
                func_003886E8(&vB0, &vB0, sqrt_asm(f20 / lenA));
                vec_add_ab(&v80, &vB0, &vA0);
                func_00388830(&v80, &v80, 1.0f);
            }
        }
    } else {
        v80 = c.v60;
        if (p->h408 != 2) {
            vA0 = q->vE0;
            vec_sub_ab(&vB0, &v80, &vA0);
            lenB = lensq_cc2e8(&vB0);
            f20 = (soldier_bot_torso_up_follow_step_us * soldier_bot_torso_up_follow_step_us);
            if (float_within(0.0f, lenB, f20)) {
                p->h408 = 2;
            } else {
                p->h408 = 0;
                func_003886E8(&vB0, &vB0, sqrt_asm(f20 / lenB));
                vec_add_ab(&v80, &vB0, &vA0);
                func_00388830(&v80, &v80, 1.0f);
            }
        }
    }
    *(vu0_q *)&q->vE0 = *(vu0_q *)&v80;
    f21 = (soldier_bot_torso_aim_turn_step_us * soldier_bot_torso_aim_turn_step_us);
    if (func_L05_00354B48(q)) {
        f21 = f21 * 4.0f;
    }
    if (q->flags & 1) {
        vec_sub_ba(&v90, &p->v220, &q->pos);
        f23 = 0.0f;
        dot = func_00388730(&v80, &v90);
        func_003886E8(&vA0, &v80, dot);
        vec_sub_ba(&v90, &v90, &vA0);
        vB0 = c.v40;
        dot = func_00388730(&v80, &vB0);
        func_003886E8(&vA0, &v80, dot);
        vec_sub_ab(&vB0, &vB0, &vA0);
        f20 = func_00388730(&vB0, &v90);
        if (f20 < f23) {
            dot = lensq_cc2e8(&vB0);
            func_003886E8(&vA0, &vB0, f20 / dot);
            vec_sub_ab(&v90, &v90, &vA0);
        }
        f22 = 1.0f;
        func_00388830(&v90, &v90, f22);
        vC0 = q->vC0;
        dot = func_00388730(&v90, &vC0);
        if (dot < 0.96f) {
            *st = 0;
        }
        if (*st != 2) {
            dot = func_00388730(&v80, &vC0);
            func_003886E8(&vA0, &v80, dot);
            vec_sub_ba(&vC0, &vC0, &vA0);
            func_00388830(&vC0, &vC0, f22);
            vec_sub_ab(&vD0, &v90, &vC0);
            f20 = lensq_cc2e8(&vD0);
            if (float_within(f23, f20, f21)) {
                *st = 2;
            } else {
                *st = 0;
                func_003886E8(&vD0, &vD0, sqrt_asm(f21 / f20));
                vec_add_ab(&v90, &vD0, &vC0);
                func_00388830(&v90, &v90, f22);
            }
        }
    } else {
        if (q->flags & 4) {
            v90 = c.v00;
        } else {
            v90 = c.v40;
        }
        f22 = 1.0f;
        dot = func_00388730(&v80, &v90);
        func_003886E8(&vA0, &v80, dot);
        vec_sub_ab(&v90, &v90, &vA0);
        func_00388830(&v90, &v90, f22);
        if (*st != 1) {
            vB0 = q->vC0;
            dot = func_00388730(&v80, &vB0);
            func_003886E8(&vA0, &v80, dot);
            vec_sub_ba(&vB0, &vB0, &vA0);
            func_00388830(&vB0, &vB0, f22);
            vec_sub_ab(&vC0, &v90, &vB0);
            len = lensq_cc2e8(&vC0);
            f20 = (soldier_bot_torso_rest_turn_step_us * soldier_bot_torso_rest_turn_step_us);
            if (float_within(0.0f, len, f20)) {
                *st = 1;
            } else {
                *st = 0;
                func_003886E8(&vC0, &vC0, sqrt_asm(f20 / len));
                vec_add_ab(&v90, &vC0, &vB0);
                func_00388830(&v90, &v90, f22);
            }
        }
    }
    q->vC0 = v90;
    pc = &q->vC0;
    func_00388758(&q->vD0, &v90, &v80);
    r = &p->r;
    f21 = 0.0f;
    if (q->flags & 2) {
        matrix_invert_rotation(&vA0, pc);
        f20 = soldier_bot_aim_pivot_height_us;
        if (func_L05_00354AB0(m)) {
            f20 = soldier_bot_aim_pivot_height_anims_11_13_us;
        }
        func_003886E8(&vD0, &m->vE0, f20);
        vec_add_ba(&vE0, &vD0, &m->pos);
        vec_sub_ba(&vD0, &p->v220, &vE0);
        func_00388830(&vD0, &vD0, 1.0f);
        func_003888C8(&vD0, &vD0, &vA0);
        if (vD0.x < soldier_bot_aim_min_forward_us) {
            if (vD0.z < 0.0f) {
                f21 = -soldier_bot_aim_pitch_limit_us;
            } else {
                f21 = soldier_bot_aim_pitch_limit_us;
            }
        } else {
            f21 = func_00388A28(vD0.x, vD0.z);
        }
        f21 = f21 * 0.5f;
    }
    if (r->b1 == 0) {
        joint_layer_hook(q, 5, r);
    }
    fa = r->f2C;
    fb = r->f3C;
    angle_spring(&fa, f21, &fb, 0.03f, 0.3f, 0.0f, 0);
    r->f2C = fa;
    r->f3C = fb;
    loc = 5;
    func_003C4F30(q, 1, &loc, &c);
    matrix_invert_rotation(&vA0, &c);
    r->v10 = vB0;
    func_003886E8(&r->v10, &r->v10, func_00388978(fa));
    r->v10.w = func_00388960(fa);
}
/* localdecomp:end func_L05_00357F78 */
