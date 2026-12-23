#include "common.h"

typedef struct S_4961F0 {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} S_4961F0;

/* localdecomp:start func_L28_00464BF0 */
/* PAL port of the NTSC-U match src/us/levels/func_L28_00460E90.c */

extern S_4961F0 D_L28_002E9628[];
__asm__(".extern D_L28_002E9628, 16");
extern unsigned D_142BA0[];
__asm__(".extern D_142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Recomputes the flag byte of every entry in the table at D_L28_002E9628 (probably whether each
   menu entry is unlocked), up to the entry with id 0. By kind it tests one bit of D_00142BA0
   (kinds 0 and 2), any bit of a zero-ended list (kind 1) or the byte D_00142693 (other kinds);
   challenge mode passes all of them. */
void func_L28_00464BF0(void) {
    int index;
    int j;
    int next_index;
    index = 0;
    while (D_L28_002E9628[index].a0) {
        switch (D_L28_002E9628[index].kind) {
        case 0:
            D_L28_002E9628[index].flag = (D_142BA0[D_L28_002E9628[index].c >> 2] & (1 << (D_L28_002E9628[index].c & 0x1F))) || func_L01_0041A4F0();
            next_index = index + 1;
            break;
        case 1:
            D_L28_002E9628[index].flag = 0;
            next_index = index + 1;
            for (j = 0; ((unsigned *)D_L28_002E9628[index].c)[j]; j++) {
                D_L28_002E9628[index].flag = D_L28_002E9628[index].flag ||
                    (D_142BA0[((unsigned *)D_L28_002E9628[index].c)[j] >> 2] & (1 << (((unsigned *)D_L28_002E9628[index].c)[j] & 0x1F))) ||
                    func_L01_0041A4F0();
            }
            index = next_index;
            continue;
        case 2:
            D_L28_002E9628[index].flag = (D_142BA0[D_L28_002E9628[index].c >> 2] & (1 << (D_L28_002E9628[index].c & 0x1F))) || func_L01_0041A4F0();
            next_index = index + 1;
            break;
        case 3:
        case 4:
        default:
            D_L28_002E9628[index].flag = D_00142693[0] || func_L01_0041A4F0();
            next_index = index + 1;
            break;
        }
        index = next_index;
    }
}
/* localdecomp:end func_L28_00464BF0 */
