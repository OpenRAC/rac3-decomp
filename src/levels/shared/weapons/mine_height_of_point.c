#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L39_0053C248 */
#include "vu0.h"
extern f32 vec3_dot(void *, void *);

/* Returns the height of point above the shot moby, measured along the shot's up direction. */
f32 mine_height_of_point(struct Moby *moby, void *point) {
    vu0_v4 delta;
    vu0_v4 up;
    vu0_q qa, qb;
    struct MineHeightOfPointVars *pvars = moby->pvar;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)point));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(moby->position));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(delta) : "j"(qa));
    vec_set_length(&up, &pvars->unk_20, 1.0f);
    return vec3_dot(&delta, &up);
}
/* localdecomp:end func_L39_0053C248 */
