#include "common.h"

/* localdecomp:start func_L14_004864F0 */
typedef struct S_4864F0 {
    int label_id;
    int a4;
    int a8;
    unsigned bits;
    int kind;
    unsigned char unlocked;
} S_4864F0;
extern S_4864F0 D_L14_002EDC98[];
__asm__(".extern D_L14_002EDC98, 16");
extern unsigned D_00142BA0[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Refreshes the flag byte of each entry in a zero-ended table (probably menu rows): by kind,
   from a game bit, all bits of a list or D_00142693, with challenge mode overriding all but kind
   2; entry 0x1C3 is always set. */
void func_L14_004864F0(void) {
    int i;
    int j;
    for (i = 0; D_L14_002EDC98[i].label_id; i++) {
        switch (D_L14_002EDC98[i].kind) {
        case 0:
            D_L14_002EDC98[i].unlocked = func_L01_0041A4F0() ||
                (D_00142BA0[D_L14_002EDC98[i].bits >> 2] & (1 << (D_L14_002EDC98[i].bits & 0x1F)));
            break;
        case 1:
            D_L14_002EDC98[i].unlocked = 1;
            for (j = 0; ((unsigned *)D_L14_002EDC98[i].bits)[j]; j++) {
                D_L14_002EDC98[i].unlocked = func_L01_0041A4F0() ||
                    (D_L14_002EDC98[i].unlocked &&
                     (D_00142BA0[((unsigned *)D_L14_002EDC98[i].bits)[j] >> 2] & (1 << (((unsigned *)D_L14_002EDC98[i].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L14_002EDC98[i].unlocked = (D_00142BA0[D_L14_002EDC98[i].bits >> 2] & (1 << (D_L14_002EDC98[i].bits & 0x1F))) != 0;
            break;
        case 3:
            D_L14_002EDC98[i].unlocked = D_00142693[0] != 0;
            D_L14_002EDC98[i].unlocked = func_L01_0041A4F0();
            break;
        case 4:
        default:
            if (D_L14_002EDC98[i].label_id == 0x1C3) D_L14_002EDC98[i].unlocked = 1;
            else {
                D_L14_002EDC98[i].unlocked = D_00142693[0] != 0;
                D_L14_002EDC98[i].unlocked = func_L01_0041A4F0();
            }
            break;
        }
    }
}
/* localdecomp:end func_L14_004864F0 */
