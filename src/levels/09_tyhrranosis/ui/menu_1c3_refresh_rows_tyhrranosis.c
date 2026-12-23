#include "common.h"

typedef struct S_4961F0 {
    int key;
    int a4;
    int a8;
    unsigned bits;
    int kind;
    unsigned char flag;
} S_4961F0;

/* localdecomp:start func_L09_004B6B18 */
/* PAL port of the NTSC-U match src/us/levels/func_L09_004B3078.c */

extern S_4961F0 D_L09_002ECC08[];
__asm__(".extern D_L09_002ECC08, 16");
extern unsigned D_142BA0[];
__asm__(".extern D_142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Like func_L09_004B59E8 for a second table: each record's flag is set from one progress bit,
   from any of a list of bits, or from a global byte, and challenge mode always sets it. */
void func_L09_004B6B18(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (D_L09_002ECC08[i].key) {
        switch (D_L09_002ECC08[i].kind) {
        case 0:
            D_L09_002ECC08[i].flag = (D_142BA0[D_L09_002ECC08[i].bits >> 2] & (1 << (D_L09_002ECC08[i].bits & 0x1F))) || func_L01_0041A4F0();
            n = i + 1;
            break;
        case 1:
            D_L09_002ECC08[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)D_L09_002ECC08[i].bits)[j]; j++) {
                D_L09_002ECC08[i].flag = D_L09_002ECC08[i].flag ||
                    (D_142BA0[((unsigned *)D_L09_002ECC08[i].bits)[j] >> 2] & (1 << (((unsigned *)D_L09_002ECC08[i].bits)[j] & 0x1F))) ||
                    func_L01_0041A4F0();
            }
            i = n;
            continue;
        case 2:
            D_L09_002ECC08[i].flag = (D_142BA0[D_L09_002ECC08[i].bits >> 2] & (1 << (D_L09_002ECC08[i].bits & 0x1F))) || func_L01_0041A4F0();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            D_L09_002ECC08[i].flag = D_00142693[0] || func_L01_0041A4F0();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L09_004B6B18 */
