#include "common.h"

typedef struct {
    u8 a;
    u8 b;
    u8 pad[238];
} S_00341C10;

/* localdecomp:start func_L01_00342640 */
#include "vu0.h"

/* Draws the shield's five arcs (config/names.tsv: shield_arcs_draw; the multiplayer copy is
 * func_L39_00563E40). Each live arc keeps the spacing of its ten points but is re-anchored at the
 * shield's centre, its alpha is D_L01_001DD290 times frames left over life, and it is drawn as a
 * closed loop through func_L01_00409658 with the kind and colour of the current level's entry in
 * D_L01_002C5600.
 * The head point is copied through an inline helper, so its store has its own 0xA0 product and
 * the .w store reuses that row address. The callee is declared in the order the matched caller
 * func_L20_003D8248 uses (floats before the colours); under the EABI the int and float arguments
 * take the same registers in either order. */
extern vu0_v4 D_L01_00279480[][10];
extern s16 D_L01_001E1990[] __attribute__((section(".sdata")));
extern s16 D_L01_001E19A0[] __attribute__((section(".sdata")));
extern s16 D_L01_001E19B0[] __attribute__((section(".sdata")));
extern f32 D_L01_001DD290;
__asm__(".extern D_L01_001DD290, 4");
extern f32 D_L01_001E19D4;
extern u8 D_001425C0[];
extern S_00341C10 D_L01_002C5600[];
static __inline__ void vcopy_00342640(vu0_v4 *d, vu0_v4 *v)
{
    *d = *v;
}

void func_L01_00342640(u8 *self) {
    extern void func_L01_00409658(void *, s32, s32, s32, f32, f32, f32, s32, s32, s32);
    vu0_v4 origin;
    vu0_v4 delta[10];
    s32 i, j, k, level, kind;
    s32 alpha;
    u32 color;

    origin = *(vu0_v4 *)(*(u8 **)(self + 0x68) + 0x30);
    for (i = 0; i < 5; i++) {
        if (D_L01_001E1990[i]) {
            for (j = 1; j < 10; j++)
                vec_sub_ab(&delta[j], &D_L01_00279480[i][j], &D_L01_00279480[i][j - 1]);
            vcopy_00342640(&D_L01_00279480[i][0], &origin);
            D_L01_00279480[i][0].w = 0.04f;
            for (j = 1; j < 10; j++) {
                vec_add_ab(&D_L01_00279480[i][j], &D_L01_00279480[i][j - 1], &delta[j]);
                D_L01_00279480[i][j].w = 0.04f;
            }
            if (D_L01_001E1990[i] > 0)
                D_L01_001E19A0[i] = (s32)(D_L01_001DD290 * ((f32)D_L01_001E1990[i] / (f32)D_L01_001E19B0[i]));
            else
                D_L01_001E19A0[i] = 0;
        }
    }
    level = (D_001425C0[0x16] + D_L01_002C5600)->b;
    kind = 23;
    if ((u32)(level - 2) < 2) kind = 15;
    else if (level >= 4) kind = 48;
    for (k = 0; k < 5; k++) {
        if (D_L01_001E1990[k]) {
            alpha = D_L01_001E19A0[k];
            alpha = (s32)((f32)alpha * D_L01_001E19D4) << 24;
            color = 0x7F7F7F;
            if (level < 4) {
                color = 0x7F4040;
                if (level != 3) {
                    color = 0x606020;
                    if (level != 2) color = level == 1 ? 0x2040DF : 0x205080;
                }
            }
            func_L01_00409658(D_L01_00279480[k], kind, 14, 10, 0.0f, 4.0f, 0.0f, alpha | 0x7F7F7F, alpha | color, 1);
        }
    }
}
/* localdecomp:end func_L01_00342640 */
