#include "common.h"

/* localdecomp:start func_L39_005B5558 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_005B5558;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    V_005B5558 v20;
    V_005B5558 v30;
    V_005B5558 v40;
} S_005B5558;

extern S_005B5558 D_L39_0025F740;

extern void func_L01_004463D0(s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern void func_0013D528(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern s32 func_L01_003FB640(void *, f32, s32, void *);

/* Moves from pos towards np with collision: rejects steps that climb or drop more than maxh,
   slides along walls hit by a line test and, unless flag 2 is set, pushes a sphere of the given
   radius out of the world. Writes the resulting x and y to pos and returns 1 if nothing blocked
   the move. Flag 1 allows drops; dz is the height above the feet used for the tests. */
s32 func_L39_005B5558(void *moby, V_005B5558 *pos, V_005B5558 *new_pos, s32 flags, f32 height, f32 radius, f32 max_step, f32 max_slope) {
    V_005B5558 delta;
    V_005B5558 t;
    V_005B5558 a;
    V_005B5558 b;
    V_005B5558 up;
    S_005B5558 *hit;
    s32 unblocked = 1;
    s32 i;
    f32 ground_z;
    f32 old_z;
    f32 step;
    f32 lift;
    s32 mask_flag = flags & 2;
    s32 down;

    new_pos->z += height;
    ground_z = ((f32 (*)(void *))func_L01_004463D0)(new_pos);
    new_pos->z -= height;
    old_z = pos->z;
    if (fabs_asm(ground_z - old_z) > max_step) {
        down = !(flags & 1);
        if ((down && ground_z < old_z) || old_z < ground_z) {
            *new_pos = *pos;
            unblocked = 0;
        }
    }

    vec_sub_ba(&delta, new_pos, pos);
    func_0038CF68(&t, &delta, radius * 1.2f);
    *(vu0_q *)&up = 0;
    up.z = height;
    vec_add_ab(&a, pos, &up);
    vec_add_ab(&b, &a, &t);
    if (unblocked && func_003D3CB0(&a, &b, mask_flag | 0x24, moby, 0)) {
        hit = &D_L39_0025F740;
        if (hit->f1C > 0) {
            if (max_slope <= func_0038D160(hit->v40.z, func_0038CED8(&hit->v40))) {
                hit->v40.z = 0.0f;
                func_0013D528(&hit->v40, &hit->v40);
                step = -delta.x * hit->v40.x - delta.y * hit->v40.y;
                if (step > 0.0f) {
                    unblocked = 0;
                    func_0038CE20(&hit->v40, &hit->v40, step);
                    vec_add_ba(&delta, &delta, &hit->v40);
                }
            }
            vec_add_ab(new_pos, pos, &delta);
        }
    }

    if (!(flags & 2)) {
        lift = height + radius;
        for (i = 0; i < 6; i++) {
            V_005B5558 p = *new_pos;
            p.z += lift;
            if (func_L01_003FB640(&p, radius, 0x24, moby)) {
                f32 tilt = func_0038D160(func_0038CF38(new_pos, &D_L39_0025F740.v20), D_L39_0025F740.v20.z - new_pos->z);
                if (D_L39_0025F740.f18 != 0 || max_slope < tilt) {
                    *new_pos = D_L39_0025F740.v30;
                    unblocked = 0;
                    new_pos->z -= lift;
                }
            } else {
                break;
            }
        }
    }

    new_pos->z += height;
    ground_z = ((f32 (*)(void *))func_L01_004463D0)(new_pos);
    new_pos->z -= height;
    old_z = pos->z;
    if (fabs_asm(ground_z - old_z) > max_step) {
        down = !(flags & 1);
        if ((down && ground_z < old_z) || old_z < ground_z) {
            *new_pos = *pos;
            unblocked = 0;
        }
    }
    pos->x = new_pos->x;
    pos->y = new_pos->y;
    return unblocked;
}
/* localdecomp:end func_L39_005B5558 */
