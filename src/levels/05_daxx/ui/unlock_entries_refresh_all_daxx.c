#include "common.h"

/* localdecomp:start func_L05_004950C0 */
typedef struct S_4950C0 {
    int key;
    int a4;
    int a8;
    unsigned bits;
    int mode;
    unsigned char unlocked;
} S_4950C0;
extern S_4950C0 D_L05_002EE978[];
__asm__(".extern D_L05_002EE978, 16");
extern unsigned D_00142BA0[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit (mode 0 also passes in challenge mode, 2 does not), all bits of a list (1), or
   challenge mode alone, except that entry 0x1C3 is always set. */
void func_L05_004950C0(void) {
    int i;
    int j;
    for (i = 0; D_L05_002EE978[i].key; i++) {
        switch (D_L05_002EE978[i].mode) {
        case 0:
            D_L05_002EE978[i].unlocked = func_L01_0041A4F0() ||
                (D_00142BA0[D_L05_002EE978[i].bits >> 2] & (1 << (D_L05_002EE978[i].bits & 0x1F)));
            break;
        case 1:
            D_L05_002EE978[i].unlocked = 1;
            for (j = 0; ((unsigned *)D_L05_002EE978[i].bits)[j]; j++) {
                D_L05_002EE978[i].unlocked = func_L01_0041A4F0() ||
                    (D_L05_002EE978[i].unlocked &&
                     (D_00142BA0[((unsigned *)D_L05_002EE978[i].bits)[j] >> 2] & (1 << (((unsigned *)D_L05_002EE978[i].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L05_002EE978[i].unlocked = (D_00142BA0[D_L05_002EE978[i].bits >> 2] & (1 << (D_L05_002EE978[i].bits & 0x1F))) != 0;
            break;
        case 3:
            /* Overwritten by the next line, so this byte has no effect here. */
            D_L05_002EE978[i].unlocked = D_00142693[0] != 0;
            D_L05_002EE978[i].unlocked = func_L01_0041A4F0();
            break;
        case 4:
        default:
            if (D_L05_002EE978[i].key == 0x1C3) D_L05_002EE978[i].unlocked = 1;
            else {
                D_L05_002EE978[i].unlocked = D_00142693[0] != 0;
                D_L05_002EE978[i].unlocked = func_L01_0041A4F0();
            }
            break;
        }
    }
}
/* localdecomp:end func_L05_004950C0 */
