#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L39_0053C248 */
#include "vu0.h"
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);

/* Returns the height of point above the shot moby, measured along the shot's up direction. */
f32 mine_height_of_point(u8 *moby, void *point) {
    vu0_v4 delta;
    vu0_v4 up;
    vu0_q qa, qb;
    u8 *pvars = *(u8 **)(moby + 0x68);
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)point));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(moby + 0x10)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(delta) : "j"(qa));
    vec_set_length(&up, pvars + 0x20, 1.0f);
    return vec3_dot(&delta, &up);
}
/* localdecomp:end func_L39_0053C248 */
