#include "common.h"

/* localdecomp:start func_L31_00468F20 */
typedef struct S_468F20 {
    int key;
    int a4;
    int a8;
    unsigned bits;
    int kind;
    unsigned char unlocked;
} S_468F20;
extern S_468F20 D_L31_002EBE18[];
__asm__(".extern D_L31_002EBE18, 16");
extern unsigned D_00142BA0[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Refreshes the unlocked flag of each entry of a table ended by a zero first word. By kind: one
   progress bit (0), every bit of a list (1), one bit whatever the mode (2), otherwise the byte
   D_00142693 test, which is then overwritten by the challenge mode test; in kinds 0 and 1
   challenge mode unlocks too, and entry 0x1C3 is always unlocked in kind 4. */
void func_L31_00468F20(void) {
    int i;
    int j;
    for (i = 0; D_L31_002EBE18[i].key; i++) {
        switch (D_L31_002EBE18[i].kind) {
        case 0:
            D_L31_002EBE18[i].unlocked = func_L01_0041A4F0() ||
                (D_00142BA0[D_L31_002EBE18[i].bits >> 2] & (1 << (D_L31_002EBE18[i].bits & 0x1F)));
            break;
        case 1:
            D_L31_002EBE18[i].unlocked = 1;
            for (j = 0; ((unsigned *)D_L31_002EBE18[i].bits)[j]; j++) {
                D_L31_002EBE18[i].unlocked = func_L01_0041A4F0() ||
                    (D_L31_002EBE18[i].unlocked &&
                     (D_00142BA0[((unsigned *)D_L31_002EBE18[i].bits)[j] >> 2] & (1 << (((unsigned *)D_L31_002EBE18[i].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L31_002EBE18[i].unlocked = (D_00142BA0[D_L31_002EBE18[i].bits >> 2] & (1 << (D_L31_002EBE18[i].bits & 0x1F))) != 0;
            break;
        case 3:
            D_L31_002EBE18[i].unlocked = D_00142693[0] != 0;
            D_L31_002EBE18[i].unlocked = func_L01_0041A4F0();
            break;
        case 4:
        default:
            if (D_L31_002EBE18[i].key == 0x1C3) D_L31_002EBE18[i].unlocked = 1;
            else {
                D_L31_002EBE18[i].unlocked = D_00142693[0] != 0;
                D_L31_002EBE18[i].unlocked = func_L01_0041A4F0();
            }
            break;
        }
    }
}
/* localdecomp:end func_L31_00468F20 */
