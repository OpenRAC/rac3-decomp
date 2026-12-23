#include "common.h"

/* localdecomp:start func_L20_003FF448 */
#include "vu0.h"

/* follows func_L05_00361498 (level 5, the same particle loop) */
extern void func_003C2F58(void *, s32, void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4C18(void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern u8 *func_L05_00468EA8(void *, void *, void *, s32, s32);
extern vu0_v4 D_L20_001E2E00;
__asm__(".extern D_L20_001DF698, 8");
extern u8 D_L20_001DF698[8];
__asm__(".extern D_L20_001DF6D0, 8");
extern u8 D_L20_001DF6D0[8];
__asm__(".extern D_L20_001DF6B0, 4");
extern s32 D_L20_001DF6B0;
__asm__(".extern D_L20_001DF6B4, 4");
extern f32 D_L20_001DF6B4;
__asm__(".extern D_L20_001DF6B8, 4");
extern f32 D_L20_001DF6B8;
__asm__(".extern D_L20_001DF6BC, 4");
extern f32 D_L20_001DF6BC;
__asm__(".extern D_L20_001DF6C0, 4");
extern f32 D_L20_001DF6C0;
__asm__(".extern D_L20_001DF6C4, 4");
extern f32 D_L20_001DF6C4;
__asm__(".extern D_L20_001DF6C8, 4");
extern f32 D_L20_001DF6C8;

/* Spawns bursts of randomly moving particles at two points on joint 2 of the companion moby,
   each pushed a set distance toward the point D_L20_001E2E00 (probably the camera). */
void func_L20_003FF448(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 velocity;
    vu0_v4 position;
    u8 joint_matrix[0x40] __attribute__((aligned(16)));
    vu0_v4 offset;
    vu0_v4 toward;
    s32 i;
    s32 j;

    *(vu0_q *)&velocity = 0;
    for (i = 0; i < 2; i++) {
        func_003C2F58(*(void **)(pvars + 0x3EC), 2, &position);
        func_003C2EC0(*(void **)(pvars + 0x3EC), 2, joint_matrix);
        func_0038D028(&offset, D_L20_001DF6D0 + i * 16, joint_matrix);
        vec_add_ab(&position, &position, &offset);
        vec_sub_ba(&toward, &D_L20_001E2E00, &position);
        func_0038CF68(&toward, &toward, D_L20_001DF6C8);
        vec_add_ab(&position, &position, &toward);
        for (j = 0; j < D_L20_001DF6B0; j++) {
            func_003C4C18(&position, D_L20_001DF6B4);
            velocity.x = func_003824E0(D_L20_001DF6B8, D_L20_001DF6BC) * 0.020000001f;
            velocity.y = func_003824E0(D_L20_001DF6B8, D_L20_001DF6BC) * 0.020000001f;
            velocity.z = func_003824E0(D_L20_001DF6C0, D_L20_001DF6C4) * 0.020000001f;
            func_L05_00468EA8(&position, &velocity, D_L20_001DF698, func_00382468(2), func_00382468(3) - 1);
        }
    }
}
/* localdecomp:end func_L20_003FF448 */
