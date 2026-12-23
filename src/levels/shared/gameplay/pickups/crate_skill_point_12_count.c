#include "common.h"

typedef struct {
    u8 pad0[0x18];
    f32 pos_z;
} S_33BDC8;

/* localdecomp:start func_L01_0033C4B8 */
__asm__(".extern D_L01_001DCFB4, 4");

extern s32 D_001D545C[];
extern s32 D_L01_001DCFB4;
extern void func_L01_00459C50(s32 a0);

/* On level 8, counts calls made with a crate below height 330 and awards skill point 12 from the
   46th one on. */
void func_L01_0033C4B8(S_33BDC8 *crate) {
    if (D_001D545C[0] == 8) {
        if (crate->pos_z < 330.0f) {
            D_L01_001DCFB4++;
        }
        if (D_L01_001DCFB4 >= 46) {
            func_L01_00459C50(12);
        }
    }
}
/* localdecomp:end func_L01_0033C4B8 */
