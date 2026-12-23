#include "common.h"

/* localdecomp:start func_L11_004719A8 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u32 *fC;
    s32 f10;
    u8 f14;
} E_4719A8;
extern E_4719A8 D_L11_002EEDD8[];
extern s32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 func_L01_0041A4F0(void);

/* An inline helper, as retail keeps the mask and the and: written in one expression,
 * gcc folds the test into a shift (srav/andi). */
static __inline__ s32 bit_4719A8(u32 b)
{
    return D_00142BA0[b >> 2] & (1 << (b & 0x1F));
}

/* Recomputes the unlocked flag of every row of a menu table from the row's kind: a game bit, a
   list of game bits that must all be set, or D_00142693; challenge mode unlocks most rows. The
   row with text 0x1C3 is always unlocked. */
void func_L11_004719A8(void)
{
    s32 i;
    s32 j;
    s32 next;

    i = 0;
    while (D_L11_002EEDD8[i].f0 != 0) {
        switch (D_L11_002EEDD8[i].f10) {
        case 0:
            D_L11_002EEDD8[i].f14 = func_L01_0041A4F0() || bit_4719A8((u32)D_L11_002EEDD8[i].fC);
            next = i + 1;
            break;
        case 1:
            next = i + 1;
            D_L11_002EEDD8[i].f14 = 1;
            for (j = 0; D_L11_002EEDD8[i].fC[j] != 0; j++) {
                D_L11_002EEDD8[i].f14 = func_L01_0041A4F0() || (D_L11_002EEDD8[i].f14 != 0 && bit_4719A8(D_L11_002EEDD8[i].fC[j]));
            }
            break;
        case 2:
            next = i + 1;
            D_L11_002EEDD8[i].f14 = bit_4719A8((u32)D_L11_002EEDD8[i].fC) != 0;
            break;
        case 3:
            next = i + 1;
            D_L11_002EEDD8[i].f14 = D_00142693[0] != 0;
            D_L11_002EEDD8[i].f14 = func_L01_0041A4F0();
            break;
        case 4:
        default:
            if (D_L11_002EEDD8[i].f0 == 0x1C3) {
                next = i + 1;
                D_L11_002EEDD8[i].f14 = 1;
            } else {
                next = i + 1;
                D_L11_002EEDD8[i].f14 = D_00142693[0] != 0;
                D_L11_002EEDD8[i].f14 = func_L01_0041A4F0();
            }
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L11_004719A8 */
