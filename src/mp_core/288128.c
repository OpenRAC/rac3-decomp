#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00288128 */
typedef struct {
    u8 pad0[0x8];
    s32 f08;
    s32 f0C;
    u8 pad10[0x8];
    s16 f18;
    u8 pad1A[0x6];
    s32 f20;
    u8 pad24[0x15C - 0x24];
    s32 f15C;
    u8 pad160[4];
    s32 f164;
    u8 pad168[4];
    s32 f16C;
} S_00288128;
extern S_00288128 D_001A43E0_00288128;
extern s32 D_002403F8;
extern s32 D_002403FC;
extern s32 D_00242360;
__asm__(".extern D_00242360, 4");
extern void (*D_00242374)(void);
__asm__(".extern D_00242374, 4");

void func_00288128(void)
{
    S_00288128 *s = &D_001A43E0_00288128;
    s32 h;
    s32 f;

    if (s->f15C != 2 || s->f164 >= 0)
        return;
    if (s->f16C != 0) {
        D_002403F8 = 0x18;
        D_002403FC |= 0x40;
    } else if (s->f08 != 2) {
        D_002403F8 = 4;
    } else {
        h = s->f18;
        if (h == -2) {
            if (s->f0C + s->f20 < 600) {
                D_002403F8 = 0x15;
            } else {
                D_002403F8 = 0x18;
                D_002403FC |= 0x40;
            }
        } else if (h < -1) {
        } else if (h != -1) {
            D_002403F8 = 0x12;
        } else {
            f = D_002403FC;
            if (f & 0x1000) {
                s->f18 = D_00242360;
                D_00242360 = h;
                D_002403FC = f & ~0x1000;
            }
            D_002403F8 = 0x12;
        }
    }
    if (D_00242374 != 0) {
        D_00242374();
        D_00242374 = 0;
    }
}
/* localdecomp:end func_00288128 */
