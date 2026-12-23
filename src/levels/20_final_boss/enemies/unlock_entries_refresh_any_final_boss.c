#include "common.h"

typedef struct S_4961F0 {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} S_4961F0;

/* localdecomp:start func_L20_004BCDD8 */
/* PAL port of the NTSC-U match src/us/levels/func_L20_004B8F78.c */

extern S_4961F0 D_L20_002F6008[];
__asm__(".extern D_L20_002F6008, 16");
extern unsigned D_142BA0[];
__asm__(".extern D_142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Refreshes the flag of every row in the table at D_L20_002F6008 (probably whether a menu entry
   is unlocked). The flag is set by one progress bit, by any bit in a list, or by a fixed byte,
   and always by challenge mode. */
void func_L20_004BCDD8(void) {
    int i;
    int j;
    int next;
    i = 0;
    while (D_L20_002F6008[i].a0) {
        switch (D_L20_002F6008[i].kind) {
        case 0:
            D_L20_002F6008[i].flag = (D_142BA0[D_L20_002F6008[i].c >> 2] & (1 << (D_L20_002F6008[i].c & 0x1F))) || func_L01_0041A4F0();
            next = i + 1;
            break;
        case 1:
            D_L20_002F6008[i].flag = 0;
            next = i + 1;
            for (j = 0; ((unsigned *)D_L20_002F6008[i].c)[j]; j++) {
                D_L20_002F6008[i].flag = D_L20_002F6008[i].flag ||
                    (D_142BA0[((unsigned *)D_L20_002F6008[i].c)[j] >> 2] & (1 << (((unsigned *)D_L20_002F6008[i].c)[j] & 0x1F))) ||
                    func_L01_0041A4F0();
            }
            i = next;
            continue;
        case 2:
            D_L20_002F6008[i].flag = (D_142BA0[D_L20_002F6008[i].c >> 2] & (1 << (D_L20_002F6008[i].c & 0x1F))) || func_L01_0041A4F0();
            next = i + 1;
            break;
        case 3:
        case 4:
        default:
            D_L20_002F6008[i].flag = D_00142693[0] || func_L01_0041A4F0();
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L20_004BCDD8 */
