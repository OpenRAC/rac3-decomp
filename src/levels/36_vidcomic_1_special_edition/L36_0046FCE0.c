#include "common.h"

/* localdecomp:start func_L36_0046FCE0 */
typedef struct S_46FCE0 {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} S_46FCE0;
extern S_46FCE0 D_L36_002EC598[];
__asm__(".extern D_L36_002EC598, 16");
extern unsigned D_00142BA0[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Recomputes the flag byte of every entry in the level table D_L36_002EC598 by its kind: one bit
   of D_00142BA0, all the bits of a list, the bit alone, or challenge mode (func_L01_0041A4F0).
   Probably unlock flags. */
void func_L36_0046FCE0(void) {
    int i;
    int j;
    for (i = 0; D_L36_002EC598[i].a0; i++) {
        switch (D_L36_002EC598[i].kind) {
        case 0:
            D_L36_002EC598[i].flag = func_L01_0041A4F0() ||
                (D_00142BA0[D_L36_002EC598[i].c >> 2] & (1 << (D_L36_002EC598[i].c & 0x1F)));
            break;
        case 1:
            D_L36_002EC598[i].flag = 1;
            for (j = 0; ((unsigned *)D_L36_002EC598[i].c)[j]; j++) {
                D_L36_002EC598[i].flag = func_L01_0041A4F0() ||
                    (D_L36_002EC598[i].flag &&
                     (D_00142BA0[((unsigned *)D_L36_002EC598[i].c)[j] >> 2] & (1 << (((unsigned *)D_L36_002EC598[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L36_002EC598[i].flag = (D_00142BA0[D_L36_002EC598[i].c >> 2] & (1 << (D_L36_002EC598[i].c & 0x1F))) != 0;
            break;
        case 3:
            D_L36_002EC598[i].flag = D_00142693[0] != 0;
            /* This overwrites the line above, so only challenge mode decides. */
            D_L36_002EC598[i].flag = func_L01_0041A4F0();
            break;
        case 4:
        default:
            if (D_L36_002EC598[i].a0 == 0x1C3) D_L36_002EC598[i].flag = 1;
            else {
                D_L36_002EC598[i].flag = D_00142693[0] != 0;
                D_L36_002EC598[i].flag = func_L01_0041A4F0();
            }
            break;
        }
    }
}
/* localdecomp:end func_L36_0046FCE0 */
