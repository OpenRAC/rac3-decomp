#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L05_0035B1A0 */
/* VU0 helper: stores a + b (x, y, z) in d and copies the vector at cs to cd. */
static __inline__ void vec_add_copy_0035B1A0(void *sum, void *a, void *b, void *copy_dest, void *copy_source) {
    vu0_q x, y;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(y) : "j"(x));
    __asm__("lqc2 %0, %1" : "+j"(x) : "m"(*(vu0_v4 *)copy_source));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)copy_dest) : "j"(x));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)sum) : "j"(y));
}
/* VU0 helper: stores a - b (x, y, z) in d. */
static __inline__ void vec_sub_l_0035B1A0(void *difference, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vsub.xyz %0, %1, %0" : "+j"(qb) : "j"(qa));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)difference) : "j"(qb));
}
extern void func_003C2F58(s32, s32, void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003C5458(void *, s32, f32, f32);
extern vu0_v4 D_L05_001E2680;
__asm__(".extern D_L05_001DD6D0, 8");
extern s32 D_L05_001DD6D0[2];
__asm__(".extern D_L05_001DD6A0, 8");
extern u8 D_L05_001DD6A0[8];
__asm__(".extern D_L05_001DD698, 8");
extern f32 D_L05_001DD698[2];
__asm__(".extern D_L05_001DD690, 8");
extern f32 D_L05_001DD690[2];
__asm__(".extern D_L05_001DD6C0, 4");
extern f32 D_L05_001DD6C0;
__asm__(".extern D_L05_001DD6C8, 4");
extern s32 D_L05_001DD6C8;
__asm__(".extern D_L05_001DD6C4, 4");
extern s32 D_L05_001DD6C4;

/* Draws callback for two glows on the torso, each only while it faces the viewpoint
   (D_L05_001E2680); color and strength follow the square of the facing dot product. */
void func_L05_0035B1A0(u8 *moby)
{
    u8 *pvars;
    s32 i;
    vu0_v4 position;
    vu0_v4 joint_matrix[4];
    vu0_v4 offset;
    vu0_v4 to_view;
    vu0_v4 facing;
    vu0_v4 view_position;
    f32 facing_dot;
    vu0_v4 *dp;

    pvars = *(u8 **)(moby + 0x68);
    dp = &to_view;
    for (i = 0; i < 2; i++) {
        func_003C2F58(*(s32 *)(pvars + 0x3EC), D_L05_001DD6D0[i], &position);
        func_003C2EC0(*(void **)(pvars + 0x3EC), D_L05_001DD6D0[i], joint_matrix);
        func_0038D028(&offset, D_L05_001DD6A0 + i * 0x10, joint_matrix);
        vec_add_copy_0035B1A0(&position, &position, &offset, &view_position, &D_L05_001E2680);
        vec_sub_l_0035B1A0(&to_view, &view_position, &position);
        func_0038CF68(dp, dp, 1.0f);
        facing = joint_matrix[0];
        facing_dot = func_0038CE68(dp, &facing);
        if (D_L05_001DD6C0 < facing_dot) {
            facing_dot = facing_dot * facing_dot;
            func_003C5458(&position, func_0038DBD8(D_L05_001DD6C8, D_L05_001DD6C4, facing_dot), D_L05_001DD698[i], D_L05_001DD690[i]);
        }
    }
}
/* localdecomp:end func_L05_0035B1A0 */
