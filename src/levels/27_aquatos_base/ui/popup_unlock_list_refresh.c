#include "common.h"

/* localdecomp:start func_L27_00472100 */
typedef struct S_472100 {
    int key;
    int a4;
    int a8;
    unsigned bits;
    int kind;
    unsigned char unlocked;
} S_472100;
extern S_472100 D_L27_002EE718[];
__asm__(".extern D_L27_002EE718, 16");
extern unsigned D_00142BA0[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0();

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By kind: one
   progress bit (0 also passes in challenge mode, 2 does not), all bits of a list (1), or
   challenge mode alone, except that entry 0x1C3 is always set in the default kind. */
void func_L27_00472100(void) {
    int i;
    int j;
    for (i = 0; D_L27_002EE718[i].key; i++) {
        switch (D_L27_002EE718[i].kind) {
        case 0:
            D_L27_002EE718[i].unlocked = func_L01_0041A4F0() ||
                (D_00142BA0[D_L27_002EE718[i].bits >> 2] & (1 << (D_L27_002EE718[i].bits & 0x1F)));
            break;
        case 1:
            D_L27_002EE718[i].unlocked = 1;
            for (j = 0; ((unsigned *)D_L27_002EE718[i].bits)[j]; j++) {
                D_L27_002EE718[i].unlocked = func_L01_0041A4F0() ||
                    (D_L27_002EE718[i].unlocked &&
                     (D_00142BA0[((unsigned *)D_L27_002EE718[i].bits)[j] >> 2] & (1 << (((unsigned *)D_L27_002EE718[i].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L27_002EE718[i].unlocked = (D_00142BA0[D_L27_002EE718[i].bits >> 2] & (1 << (D_L27_002EE718[i].bits & 0x1F))) != 0;
            break;
        case 3:
            /* This value is overwritten straight away by the challenge mode test. */
            D_L27_002EE718[i].unlocked = D_00142693[0] != 0;
            D_L27_002EE718[i].unlocked = func_L01_0041A4F0();
            break;
        case 4:
        default:
            if (D_L27_002EE718[i].key == 0x1C3) D_L27_002EE718[i].unlocked = 1;
            else {
                D_L27_002EE718[i].unlocked = D_00142693[0] != 0;
                D_L27_002EE718[i].unlocked = func_L01_0041A4F0();
            }
            break;
        }
    }
}
/* localdecomp:end func_L27_00472100 */
