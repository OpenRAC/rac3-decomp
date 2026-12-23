/* NTSC-U counterpart of func_L01_00367430 (src/levels/shared/L01_00363E68.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 D_L01_001E1CC0, D_L01_001E1CC8, D_L01_001E1CCC, D_L01_001E1D50, D_L01_001E1D54, D_L01_001E1D00;
extern f32 D_L01_001E1CA0, D_L01_001E1C28, D_L01_001E1C68;
extern s32 D_L01_001E1CA4, D_L01_001E1C60, D_L01_001E1C6C;
extern void func_003A4F28(s32);
#define slot_free_00366400(self, h) { \
    if ((h) != -1 && *(u8 **)(slot_00366400(h) + 0xDC) == (self) && slot_00366400(h)[0xD0] != 0) { \
        func_003A4F28(h); \
    } \
    (h) = -1; \
}
#define slot_bad_00366400(self, h) ((h) == -1 || *(u8 **)(slot_00366400(h) + 0xDC) != (self) || slot_00366400(h)[0xD0] == 0)
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_003666A8 */
extern s32 D_L01_001E1CA4;
extern s32 D_L01_001E1D54;
extern s32 D_L01_001DFBC0_003666A8;
extern f32 D_L01_001E1CA0;
extern s32 D_L01_001E1D50;
extern s32 D_001D545C;
extern f32 D_L01_002B38F0[];
void func_L01_003666A8(s32 a, f32 amount) {
    if (amount <= 0.0f && a != D_L01_001E1CA4) return;
    if (amount < D_L01_001E1CA0 && D_L01_001E1D54 == D_L01_001DFBC0_003666A8) return;
    D_L01_001E1CA4 = a;
    D_L01_001E1D50 = 10;
    D_L01_001E1D54 = D_L01_001DFBC0_003666A8;
    D_L01_001E1CA0 = amount;
    if (amount > 2.0f) {
        if (D_001D545C == 16) D_L01_002B38F0[5] = 0.08f;
        else D_L01_002B38F0[5] = (amount - 2.0f) * 0.05f + 0.08f;
        if (D_L01_002B38F0[5] > 1.0f) D_L01_002B38F0[5] = 1.0f;
        D_L01_002B38F0[6] = 0.08f / D_L01_002B38F0[5];
        D_L01_002B38F0[7] = 0.55f;
    } else {
        D_L01_002B38F0[5] = 0.08f;
        D_L01_002B38F0[7] = 0.0f;
    }
}
/* localdecomp:end func_L01_003666A8 */
