#include "common.h"

/* localdecomp:start func_L19_00490538 */
typedef struct S_490538 {
    int key;
    int a4;
    int a8;
    unsigned bits;
    int kind;
    unsigned char unlocked;
} S_490538;
extern S_490538 D_L19_002EE8B8[];
__asm__(".extern D_L19_002EE8B8, 16");
extern unsigned D_00142BA0[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By kind: one
   progress bit or challenge mode (0), all bits of a list or challenge mode (1), one progress bit
   alone (2), or challenge mode alone, except that entry 0x1C3 is always set in the default kind. */
void func_L19_00490538(void) {
    int i;
    int j;
    for (i = 0; D_L19_002EE8B8[i].key; i++) {
        switch (D_L19_002EE8B8[i].kind) {
        case 0:
            D_L19_002EE8B8[i].unlocked = func_L01_0041A4F0() ||
                (D_00142BA0[D_L19_002EE8B8[i].bits >> 2] & (1 << (D_L19_002EE8B8[i].bits & 0x1F)));
            break;
        case 1:
            D_L19_002EE8B8[i].unlocked = 1;
            for (j = 0; ((unsigned *)D_L19_002EE8B8[i].bits)[j]; j++) {
                D_L19_002EE8B8[i].unlocked = func_L01_0041A4F0() ||
                    (D_L19_002EE8B8[i].unlocked &&
                     (D_00142BA0[((unsigned *)D_L19_002EE8B8[i].bits)[j] >> 2] & (1 << (((unsigned *)D_L19_002EE8B8[i].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L19_002EE8B8[i].unlocked = (D_00142BA0[D_L19_002EE8B8[i].bits >> 2] & (1 << (D_L19_002EE8B8[i].bits & 0x1F))) != 0;
            break;
        case 3:
            /* This value is overwritten straight away by the challenge mode test. */
            D_L19_002EE8B8[i].unlocked = D_00142693[0] != 0;
            D_L19_002EE8B8[i].unlocked = func_L01_0041A4F0();
            break;
        case 4:
        default:
            if (D_L19_002EE8B8[i].key == 0x1C3) D_L19_002EE8B8[i].unlocked = 1;
            else {
                D_L19_002EE8B8[i].unlocked = D_00142693[0] != 0;
                D_L19_002EE8B8[i].unlocked = func_L01_0041A4F0();
            }
            break;
        }
    }
}
/* localdecomp:end func_L19_00490538 */
