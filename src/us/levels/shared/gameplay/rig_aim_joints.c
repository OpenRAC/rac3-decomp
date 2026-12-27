#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `rig_aim_joints` in src/levels/shared/gameplay/rig_update_lean_and_jets.c.
 * Constants changed from PAL to NTSC-U: 0.0432 -> 0.03; 0.432 -> 0.3.
 */
#include "vu0.h"
#include "structs/gameplay_types.h"
extern void vec_scale_us(void *, void *, f32);
extern f32 angle_add_us(f32, f32);

/* localdecomp:start func_L01_003AB888 */

extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 timer_tick_us(void *);
extern void func_L01_0044B5C8_003AB888(void *, void *, s32, f32, f32);
extern void func_L01_00442038_003AB888(void *, s32);
extern f32 vec_length_xy_us(void *);
extern void func_L01_0040C920_003AB888(void *, void *);
extern void moby_point_position_us(void *, void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern void mat3_from_euler_vu0_us(u8 *a0, u8 *a1);
extern void matrix_multiply_us(void *, void *, void *);
extern void matrix_to_angles_us(void *, void *);
extern void func_L01_003AB820_003AB888(s32 arg0, s32 arg1, void *arg2, void *arg3);

/* Turns the rig's listed joints toward the aim point, pulling the point back while a recoil is
   running. When there is no target, or it is outside the allowed facing, it restarts the aim
   delay and lets the joints relax. */
void rig_aim_joints_us(RigAimBody *o, RigAimVars *m) {
    vu0_v4 dir;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 rot;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 m70[3];
    vu0_v4 mA0[3];
    vu0_v4 mD0[3];
    vu0_v4 v100;
    RigAimSettings *cfg;
    RigAimJoint *e;
    u8 *ent;
    s32 i;
    f32 a;
    f32 s;
    f32 len;
    f32 t;

    cfg = m->cfg;
    if (cfg->n == 0) {
        return;
    }
    a = angle_add_us(o->angle, cfg->angle);
    dir.x = fast_cos_us(a);
    dir.y = fast_sin_us(a);
    *(s32 *)&dir.z = 0;
    vec_rotate_by_matrix_us(&v10, m->unk_D90, o->unk_C0);
    vec_add_ba(&v10, &v10, &o->unk_10);
    vec_sub_ab(&v40, &m->unk_70, &v10);
    v50 = v40;
    *(s32 *)&v50.z = 0;
    vec_set_length_us(&v50, &v50, 1.0f);
    if (o->unk_20 < 2 || m->unk_CE0 == 0
        || (m->unk_CEC <= 0 && (o->unk_95 == 3 || m->unk_44 != 1 || v50.x * dir.x + v50.y * dir.y < cfg->unk_20))) {
        timer_tick_us(&m->unk_C60);
        if (m->unk_C60 < cfg->unk_24) {
            m->unk_C60 = cfg->unk_24;
        }
        e = cfg->e;
        for (i = 0; i < cfg->n; i++) {
            ent = &m->ent[e->unk_04 * 128];
            qzero(ent + 0x60);
            func_L01_0044B5C8_003AB888(m->moby, ent, e->joint, 0.0299999993f, 0.300000012f);
            e++;
        }
        return;
    }
    if (o->unk_95 == 3) {
        timer_tick_us(&m->unk_C60);
        if (m->unk_C60 < cfg->unk_24) {
            m->unk_C60 = cfg->unk_24;
        }
    } else if (timer_tick_us(&m->unk_C60) != 0 && o->unk_95 != 2) {
        func_L01_00442038_003AB888(o, 2);
    }
    len = vec_length_xy_us(&v40);
    if (len < cfg->unk_28 * 0.5f + cfg->unk_2C) {
        s = cfg->unk_2C - len;
    } else {
        s = cfg->unk_28 * -0.5f;
    }
    if (m->unk_CEC > 0) {
        t = (f32)m->unk_CEC / (f32)m->unk_CE0;
        t = s + cfg->unk_28 * (1.0f - t);
    } else {
        t = s;
    }
    vec_scale_us(&v100, &v50, t);
    vec_add_ab(&v60, &v100, &m->unk_70);
    func_L01_0040C920_003AB888(mD0, o->unk_C0);
    qzero(&rot);
    e = cfg->e;
    for (i = 0; i < cfg->n; i++) {
        ent = &m->ent[e->unk_04 * 128];
        moby_point_position_us(m->moby, e->joint, &v10);
        vec_sub_ab(&v20, &v60, &v10);
        rot.y = -fast_atan2_us(vec_length_xy_us(&v20), v20.z);
        rot.z = fast_atan2_us(v20.x, v20.y);
        mat3_from_euler_vu0_us(m70, &rot);
        matrix_multiply_us(mA0, mD0, m70);
        matrix_to_angles_us(mA0, ent + 0x60);
        func_L01_003AB820_003AB888((s32)o, (s32)m, e, ent + 0x60);
        func_L01_0044B5C8_003AB888(m->moby, ent, e->joint, 0.0299999993f, 0.300000012f);
        e++;
    }
}
/* localdecomp:end func_L01_003AB888 */
