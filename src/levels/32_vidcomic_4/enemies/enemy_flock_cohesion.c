#include "common.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */
void func_L32_003B8230(void *);

/* localdecomp:start func_L32_003B8230 */
#include "vu0.h"

extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CF00(void *, void *);

/* Pulls every flock member toward the members' average position, more strongly the further away
   it is, up to the flock's strength. The shift is added to the start of each member's pvars. */
void func_L32_003B8230(void *flock) {
    vu0_v4 center;
    vu0_v4 v10;
    vu0_v4 pull;
    u8 *pvars = *(u8 **)((u8 *)flock + 0x68);
    u8 **slot;
    u8 *member_pvars;
    s32 i;
    f32 strength;

    qzero(&center);
    for (i = 0; i < 32; i++) {
        if (((u8 **)pvars)[i] != 0) {
            vec_add_ba(&center, &center, ((u8 **)pvars)[i] + 0x10);
        }
    }
    func_0038CE20(&center, &center, 1.0f / (f32)*(s32 *)(pvars + 0x8C));
    for (i = 0; i < 32; i++) {
        slot = &((u8 **)pvars)[i];
        if (*slot == 0) {
            continue;
        }
        member_pvars = *(u8 **)(*slot + 0x68);
        if (member_pvars == 0) {
            return;
        }
        strength = func_0038CF00(*slot + 0x10, &center) / *(f32 *)(pvars + 0x84);
        if (strength > 1.0f) {
            strength = 1.0f;
        }
        strength *= *(f32 *)(pvars + 0x80);
        vec_sub_ab(&pull, &center, *slot + 0x10);
        func_0038CF68(&pull, &pull, strength);
        vec_add_ab(member_pvars, member_pvars, &pull);
        func_0038CF68(&v10, &pull, 2.0f);
        vec_add_ab(&v10, &v10, *slot + 0x10);
    }
}
/* localdecomp:end func_L32_003B8230 */
