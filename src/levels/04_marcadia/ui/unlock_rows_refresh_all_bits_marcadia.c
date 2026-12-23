#include "common.h"

/* localdecomp:start func_L04_004AB470 */
typedef struct S_4AB470 {
    int key;
    int a4;
    int a8;
    unsigned bits;
    int mode;
    unsigned char unlocked;
} S_4AB470;
extern S_4AB470 D_L04_002EC758[];
__asm__(".extern D_L04_002EC758, 16");
extern unsigned D_00142BA0[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Refreshes the unlocked byte of every entry in a table (ended by a zero first word) according
   to the entry's mode: one progress bit, all of a list of bits, or nothing but challenge mode.
   Challenge mode unlocks every mode except the plain single-bit one (2), and entry 0x1C3 in the
   default mode is always unlocked. Probably a menu's list of extras. */
void func_L04_004AB470(void) {
    int i;
    int j;
    for (i = 0; D_L04_002EC758[i].key; i++) {
        switch (D_L04_002EC758[i].mode) {
        case 0:
            D_L04_002EC758[i].unlocked = func_L01_0041A4F0() ||
                (D_00142BA0[D_L04_002EC758[i].bits >> 2] & (1 << (D_L04_002EC758[i].bits & 0x1F)));
            break;
        case 1:
            D_L04_002EC758[i].unlocked = 1;
            for (j = 0; ((unsigned *)D_L04_002EC758[i].bits)[j]; j++) {
                D_L04_002EC758[i].unlocked = func_L01_0041A4F0() ||
                    (D_L04_002EC758[i].unlocked &&
                     (D_00142BA0[((unsigned *)D_L04_002EC758[i].bits)[j] >> 2] & (1 << (((unsigned *)D_L04_002EC758[i].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L04_002EC758[i].unlocked = (D_00142BA0[D_L04_002EC758[i].bits >> 2] & (1 << (D_L04_002EC758[i].bits & 0x1F))) != 0;
            break;
        case 3:
            /* This value is overwritten at once: only the challenge mode test counts here. */
            D_L04_002EC758[i].unlocked = D_00142693[0] != 0;
            D_L04_002EC758[i].unlocked = func_L01_0041A4F0();
            break;
        case 4:
        default:
            if (D_L04_002EC758[i].key == 0x1C3) D_L04_002EC758[i].unlocked = 1;
            else {
                D_L04_002EC758[i].unlocked = D_00142693[0] != 0;
                D_L04_002EC758[i].unlocked = func_L01_0041A4F0();
            }
            break;
        }
    }
}
/* localdecomp:end func_L04_004AB470 */
