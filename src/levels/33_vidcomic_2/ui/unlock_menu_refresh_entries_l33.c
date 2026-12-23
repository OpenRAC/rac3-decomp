#include "common.h"

/* localdecomp:start func_L33_0046A880 */
typedef struct S_46A880 {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} S_46A880;
extern S_46A880 D_L33_002EBB98[];
__asm__(".extern D_L33_002EBB98, 16");
extern unsigned D_00142BA0[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By kind: a
   progress bit (0 also passes in challenge mode, 2 does not), all bits of a list (1), or
   challenge mode alone, except that entry 0x1C3 is always unlocked in the default kind. */
void func_L33_0046A880(void) {
    int i;
    int j;
    for (i = 0; D_L33_002EBB98[i].a0; i++) {
        switch (D_L33_002EBB98[i].kind) {
        case 0:
            D_L33_002EBB98[i].flag = func_L01_0041A4F0() ||
                (D_00142BA0[D_L33_002EBB98[i].c >> 2] & (1 << (D_L33_002EBB98[i].c & 0x1F)));
            break;
        case 1:
            D_L33_002EBB98[i].flag = 1;
            for (j = 0; ((unsigned *)D_L33_002EBB98[i].c)[j]; j++) {
                D_L33_002EBB98[i].flag = func_L01_0041A4F0() ||
                    (D_L33_002EBB98[i].flag &&
                     (D_00142BA0[((unsigned *)D_L33_002EBB98[i].c)[j] >> 2] & (1 << (((unsigned *)D_L33_002EBB98[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L33_002EBB98[i].flag = (D_00142BA0[D_L33_002EBB98[i].c >> 2] & (1 << (D_L33_002EBB98[i].c & 0x1F))) != 0;
            break;
        case 3:
            D_L33_002EBB98[i].flag = D_00142693[0] != 0;
            D_L33_002EBB98[i].flag = func_L01_0041A4F0();
            break;
        case 4:
        default:
            if (D_L33_002EBB98[i].a0 == 0x1C3) D_L33_002EBB98[i].flag = 1;
            else {
                D_L33_002EBB98[i].flag = D_00142693[0] != 0;
                D_L33_002EBB98[i].flag = func_L01_0041A4F0();
            }
            break;
        }
    }
}
/* localdecomp:end func_L33_0046A880 */
