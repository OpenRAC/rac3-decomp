#include "common.h"

/* localdecomp:start func_L39_00563E40 */
#include "vu0.h"

/* Draws the shield's five arcs, the multiplayer copy of func_L01_00342640 (shield_arcs_draw).
 * Each live arc keeps the spacing of its ten points but is re-anchored at the shield's centre, its
 * alpha is D_L39_0024B544 times frames left over life, and it is drawn as a closed loop through
 * func_L01_00409658, in the D_L39_0024B4FC colour for object class 0x1192.
 * The head point is copied through an inline helper, as in the sibling func_L39_005635D0
 * (L39_00563370.c): the copy gets its own row address, so the head store has its own 0xA0
 * product and the .w store reuses that address. The callee is declared in the order the matched
 * caller func_L20_003D8248 uses (floats before the colours); under the EABI the int and float
 * arguments take the same registers in either order. */
__asm__(".extern D_L39_0024B544, 4");
__asm__(".extern D_L39_0024B4F8, 4");
__asm__(".extern D_L39_0024B4FC, 4");
extern vu0_v4 D_L39_003CD480[][10];
extern s16 D_L39_0024D6D0[] __attribute__((section(".sdata")));
extern s16 D_L39_0024D6E0[] __attribute__((section(".sdata")));
extern s16 D_L39_0024D6F0[] __attribute__((section(".sdata")));
extern f32 D_L39_0024D714;
extern f32 D_L39_0024B544;
extern s32 D_L39_0024B4F8;
extern s32 D_L39_0024B4FC;

/* Copies the vector at v to d. */
static __inline__ void vcopy_00563E40(vu0_v4 *dst, vu0_v4 *src)
{
    *dst = *src;
}

void func_L39_00563E40(u8 *moby)
{
    extern void func_L01_00409658(void *, s32, s32, s32, f32, f32, f32, s32, s32, s32);
    vu0_v4 center;
    vu0_v4 offsets[10];
    s32 i;
    s32 j;
    s32 k;
    s32 alpha;
    s32 color;

    center = *(vu0_v4 *)(*(u8 **)(moby + 0x68) + 0x30);
    for (i = 0; i < 5; i++) {
        if (D_L39_0024D6D0[i] != 0) {
            for (j = 1; j < 10; j++) {
                vec_sub_ab(&offsets[j], &D_L39_003CD480[i][j], &D_L39_003CD480[i][j - 1]);
            }
            vcopy_00563E40(&D_L39_003CD480[i][0], &center);
            D_L39_003CD480[i][0].w = 0.04f;
            for (j = 1; j < 10; j++) {
                vec_add_ab(&D_L39_003CD480[i][j], &D_L39_003CD480[i][j - 1], &offsets[j]);
                D_L39_003CD480[i][j].w = 0.04f;
            }
            if (D_L39_0024D6D0[i] > 0) {
                D_L39_0024D6E0[i] = D_L39_0024B544 * ((f32)D_L39_0024D6D0[i] / (f32)D_L39_0024D6F0[i]);
            } else {
                D_L39_0024D6E0[i] = 0;
            }
        }
    }
    for (k = 0; k < 5; k++) {
        if (D_L39_0024D6D0[k] != 0) {
            alpha = D_L39_0024D6E0[k];
            alpha = (s32)((f32)alpha * D_L39_0024D714) << 24;
            color = D_L39_0024B4F8;
            if (*(s16 *)(moby + 0xAA) == 0x1192) {
                color = D_L39_0024B4FC;
            }
            func_L01_00409658(D_L39_003CD480[k], 0x17, 0xE, 0xA, 0.0f, 4.0f, 0.0f, alpha | 0x7F7F7F, alpha | color, 1);
        }
    }
}
/* localdecomp:end func_L39_00563E40 */
