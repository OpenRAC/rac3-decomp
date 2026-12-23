#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L06_0042B660 */
#include "vu0.h"
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);

/* Moves the point pos towards target by at most max_step and returns the distance still left. */
f32 vec_move_towards(f32 max_step, u8 *pos, u8 *target) {
    struct {
        vu0_q d;
        vu0_q t;
    } v;
    vu0_q qa, qb;
    f32 distance;
    f32 step;
    vec_sub_ab(&v.t, target, pos);
    v.d = v.t;
    step = vec_length(&v.d);
    distance = step;
    if (max_step < step) {
        step = max_step;
    } else if (step < -max_step) {
        step = -max_step;
    }
    vec_set_length(&v.d, &v.d, step);
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)pos));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(v.d));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)pos) : "j"(qa));
    v.t = qa;
    return distance - step;
}
/* localdecomp:end func_L06_0042B660 */
