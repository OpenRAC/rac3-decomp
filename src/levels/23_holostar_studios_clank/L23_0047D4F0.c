#include "common.h"
typedef struct S_47D4F0 {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} S_47D4F0;

/* localdecomp:start func_L23_0047D4F0 */
extern S_47D4F0 D_L23_002ECFB8[];
__asm__(".extern D_L23_002ECFB8, 16");
extern unsigned D_00142BA0[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Refreshes the flag of every entry in the table at D_L23_002ECFB8 by its kind: a single bit or
   a list of bits in D_00142BA0, or a value derived from func_L01_0041A4F0 (which also overrides
   the bit tests of kinds 0 and 1). Probably these are unlock flags. */
void func_L23_0047D4F0(void) {
    int i;
    int j;
    for (i = 0; D_L23_002ECFB8[i].a0; i++) {
        switch (D_L23_002ECFB8[i].kind) {
        case 0:
            D_L23_002ECFB8[i].flag = func_L01_0041A4F0() ||
                (D_00142BA0[D_L23_002ECFB8[i].c >> 2] & (1 << (D_L23_002ECFB8[i].c & 0x1F)));
            break;
        case 1:
            D_L23_002ECFB8[i].flag = 1;
            for (j = 0; ((unsigned *)D_L23_002ECFB8[i].c)[j]; j++) {
                D_L23_002ECFB8[i].flag = func_L01_0041A4F0() ||
                    (D_L23_002ECFB8[i].flag &&
                     (D_00142BA0[((unsigned *)D_L23_002ECFB8[i].c)[j] >> 2] & (1 << (((unsigned *)D_L23_002ECFB8[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L23_002ECFB8[i].flag = (D_00142BA0[D_L23_002ECFB8[i].c >> 2] & (1 << (D_L23_002ECFB8[i].c & 0x1F))) != 0;
            break;
        case 3:
            D_L23_002ECFB8[i].flag = D_00142693[0] != 0;
            D_L23_002ECFB8[i].flag = func_L01_0041A4F0();
            break;
        case 4:
        default:
            if (D_L23_002ECFB8[i].a0 == 0x1C3) D_L23_002ECFB8[i].flag = 1;
            else {
                D_L23_002ECFB8[i].flag = D_00142693[0] != 0;
                D_L23_002ECFB8[i].flag = func_L01_0041A4F0();
            }
            break;
        }
    }
}
/* localdecomp:end func_L23_0047D4F0 */
