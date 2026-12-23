#include "common.h"

/* localdecomp:start func_L32_00472238 */
typedef struct S_472238 {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} S_472238;
extern S_472238 D_L32_002EC698[];
__asm__(".extern D_L32_002EC698, 16");
extern unsigned D_00142BA0[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Refreshes the available flag of every entry in the table at D_L32_002EC698 from its unlock
   condition: single bits, bit lists or other flags, mostly overridden by challenge mode. */
void func_L32_00472238(void) {
    int i;
    int j;
    for (i = 0; D_L32_002EC698[i].a0; i++) {
        switch (D_L32_002EC698[i].kind) {
        case 0:
            D_L32_002EC698[i].flag = func_L01_0041A4F0() ||
                (D_00142BA0[D_L32_002EC698[i].c >> 2] & (1 << (D_L32_002EC698[i].c & 0x1F)));
            break;
        case 1:
            D_L32_002EC698[i].flag = 1;
            for (j = 0; ((unsigned *)D_L32_002EC698[i].c)[j]; j++) {
                D_L32_002EC698[i].flag = func_L01_0041A4F0() ||
                    (D_L32_002EC698[i].flag &&
                     (D_00142BA0[((unsigned *)D_L32_002EC698[i].c)[j] >> 2] & (1 << (((unsigned *)D_L32_002EC698[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L32_002EC698[i].flag = (D_00142BA0[D_L32_002EC698[i].c >> 2] & (1 << (D_L32_002EC698[i].c & 0x1F))) != 0;
            break;
        case 3:
            D_L32_002EC698[i].flag = D_00142693[0] != 0;
            D_L32_002EC698[i].flag = func_L01_0041A4F0();
            break;
        case 4:
        default:
            if (D_L32_002EC698[i].a0 == 0x1C3) D_L32_002EC698[i].flag = 1;
            else {
                D_L32_002EC698[i].flag = D_00142693[0] != 0;
                D_L32_002EC698[i].flag = func_L01_0041A4F0();
            }
            break;
        }
    }
}
/* localdecomp:end func_L32_00472238 */
