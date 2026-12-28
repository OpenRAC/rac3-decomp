#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L19_003AFE10 */
extern void func_L19_003AFE00();
extern void moby_remove_joint_layer_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 vec_length_us(void *);
extern void divide_vector_xyz(void *, void *, f32);
extern void joint_layer_hook(void *, s32, void *);
extern void vec3_cross_us(void *, void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void moby_point_position_us(struct Moby *a0, s32 a1, u8 *a2);
extern void func_L19_00401860(void *, void *, void *);
extern s32 timer_tick_short_us(void *);
extern s32 timer_tick_us(void *);
extern void draw_callback2_add(void *, void *);
extern void soldier_glow_draw(u8 *);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);
extern void moby_update_bounds_us(void *);

/* Updates a walker-like moby: moves its linked child to its position, computes a rotation from its
 * motion and drives three joint layers (or releases them when still), ticks timers, and adds a draw
 * callback and moby_update_bounds on the child. */
void soldier_late_update_us(struct Moby *obj) {
    vu0_v4 a;
    vu0_v4 m[3];
    vu0_v4 u;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    struct SoldierVars *v = obj->pvar;
    u8 *r;
    f32 f;

    ((struct Moby *)v->child)->position = obj->position;
    if (obj->behavior == 5) {
        ((struct Moby *)v->child)->position.z -= 1.29999995f;
        func_L19_003AFE00(obj);
        if (v->layer_3D0.active != 0)
            moby_remove_joint_layer_us(obj, &v->layer_3D0);
        if (v->layer_410.active != 0)
            moby_remove_joint_layer_us(obj, &v->layer_410);
        if (v->layer_450.layer.active != 0)
            moby_remove_joint_layer_us(obj, &v->layer_450);
    } else {
        r = &v->unk_AC[100];
        if (v->unk_3AE == 0)
            vec_scale_us(r, r, 0.899999976f);
        matrix_invert_rotation(m, obj->matrix);
        vec_rotate_by_matrix_us(&a, r, m);
        f = vec_length_us(&a);
        if (0.001f < fabs_asm(f)) {
            divide_vector_xyz(&a, &a, f);
            if (v->layer_3D0.active == 0)
                joint_layer_hook(obj, 0, &v->layer_3D0);
            if (v->layer_410.active == 0)
                joint_layer_hook(obj, 0xB, &v->layer_410);
            if (v->layer_450.layer.active == 0)
                joint_layer_hook(obj, 4, &v->layer_450);
            f = f * -DEG_TO_RAD(160.0f);
            *(vu0_q *)&u = 0;
            u.z = 1.0f;
            vec3_cross_us(&b, &a, &u);
            vec_scale_us(&c, &b, fast_sin_us(f));
            c.w = fast_cos_us(f);
            moby_point_position_us(obj, 1, (u8 *)&d);
            vec_scale_us(&e, &d, -1.0f);
            func_L19_00401860(&e, &e, &c);
            vec_add_ab(&e, &e, &d);
            f = f * -0.449999988f;
            v->layer_3D0.transform = c;
            v->layer_3D0.offset = e;
            vec_scale_us(&c, &b, fast_sin_us(f));
            c.w = fast_cos_us(f);
            v->layer_410.transform = c;
            v->layer_450.layer.transform = c;
        } else {
            if (v->layer_3D0.active != 0)
                moby_remove_joint_layer_us(obj, &v->layer_3D0);
            if (v->layer_410.active != 0)
                moby_remove_joint_layer_us(obj, &v->layer_410);
            if (v->layer_450.layer.active != 0)
                moby_remove_joint_layer_us(obj, &v->layer_450);
        }
    }
    timer_tick_short_us(&v->timer_3B0);
    timer_tick_us(&v->timer_38C);
    if (obj->behavior != 5 && (((u8)obj->mode_flags ^ 1) & 1))
        draw_callback2_add(soldier_glow_draw, obj);
    if ((((u8)obj->mode_flags ^ 1) & 1))
        joint_layer_target_scale_by_flag_us(obj, v->layer, 5, 1, 2.5f);
    if (obj->behavior != 4) {
        ((struct Moby *)v->child)->collision = ((struct MobyClass *)((struct Moby *)v->child)->pclass)->collision;
        moby_update_bounds_us(v->child);
    }
    if (obj->state_time < 0xFFFF)
        obj->state_time = obj->state_time + 1;
}
/* localdecomp:end func_L19_003AFE10 */
