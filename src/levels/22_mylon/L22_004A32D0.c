#include "common.h"

typedef struct S_4961F0 {
    int id;
    int a4;
    int a8;
    unsigned bit_or_list;
    int kind;
    unsigned char flag;
} S_4961F0;

/* localdecomp:start func_L22_004A32D0 */
/* PAL port of the NTSC-U match src/us/levels/func_L22_0049F8E8.c */

extern S_4961F0 D_L22_002EDDC8[];
__asm__(".extern D_L22_002EDDC8, 16");
extern unsigned D_142BA0[];
__asm__(".extern D_142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Recomputes the flag byte of every entry in the table at D_L22_002EDDC8 (probably whether each
   menu entry is unlocked). An entry passes on its bit of D_142BA0 (any bit of its list for kind
   1), on the byte D_00142693 for kinds 3 and up, or in challenge mode. */
void func_L22_004A32D0(void) {
    int i;
    int j;
    int next_index;
    i = 0;
    while (D_L22_002EDDC8[i].id) {
        switch (D_L22_002EDDC8[i].kind) {
        case 0:
            D_L22_002EDDC8[i].flag = (D_142BA0[D_L22_002EDDC8[i].bit_or_list >> 2] & (1 << (D_L22_002EDDC8[i].bit_or_list & 0x1F))) || func_L01_0041A4F0();
            next_index = i + 1;
            break;
        case 1:
            D_L22_002EDDC8[i].flag = 0;
            next_index = i + 1;
            for (j = 0; ((unsigned *)D_L22_002EDDC8[i].bit_or_list)[j]; j++) {
                D_L22_002EDDC8[i].flag = D_L22_002EDDC8[i].flag ||
                    (D_142BA0[((unsigned *)D_L22_002EDDC8[i].bit_or_list)[j] >> 2] & (1 << (((unsigned *)D_L22_002EDDC8[i].bit_or_list)[j] & 0x1F))) ||
                    func_L01_0041A4F0();
            }
            i = next_index;
            continue;
        case 2:
            D_L22_002EDDC8[i].flag = (D_142BA0[D_L22_002EDDC8[i].bit_or_list >> 2] & (1 << (D_L22_002EDDC8[i].bit_or_list & 0x1F))) || func_L01_0041A4F0();
            next_index = i + 1;
            break;
        case 3:
        case 4:
        default:
            D_L22_002EDDC8[i].flag = D_00142693[0] || func_L01_0041A4F0();
            next_index = i + 1;
            break;
        }
        i = next_index;
    }
}
/* localdecomp:end func_L22_004A32D0 */
