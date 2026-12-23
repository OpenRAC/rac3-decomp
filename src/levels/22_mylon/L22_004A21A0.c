#include "common.h"

/* localdecomp:start func_L22_004A21A0 */
typedef struct S_4A21A0 {
    int id;
    int a4;
    int a8;
    unsigned bit_or_list;
    int kind;
    unsigned char flag;
} S_4A21A0;
extern S_4A21A0 D_L22_002ED938[];
__asm__(".extern D_L22_002ED938, 16");
extern unsigned D_00142BA0[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int func_L01_0041A4F0(void);

/* Recomputes the flag byte of every entry in the table at D_L22_002ED938 (probably whether each
   menu entry is unlocked). Depending on the entry's kind it tests one bit of D_00142BA0, all
   bits of a zero-terminated list, or a fixed byte; challenge mode also passes kinds 0 and 1. For
   kinds 3 and up the flag ends up as the challenge-mode result, except id 0x1C3 (kind 4 and up),
   which is always set. */
void func_L22_004A21A0(void) {
    int i;
    int j;
    for (i = 0; D_L22_002ED938[i].id; i++) {
        switch (D_L22_002ED938[i].kind) {
        case 0:
            D_L22_002ED938[i].flag = func_L01_0041A4F0() ||
                (D_00142BA0[D_L22_002ED938[i].bit_or_list >> 2] & (1 << (D_L22_002ED938[i].bit_or_list & 0x1F)));
            break;
        case 1:
            D_L22_002ED938[i].flag = 1;
            for (j = 0; ((unsigned *)D_L22_002ED938[i].bit_or_list)[j]; j++) {
                D_L22_002ED938[i].flag = func_L01_0041A4F0() ||
                    (D_L22_002ED938[i].flag &&
                     (D_00142BA0[((unsigned *)D_L22_002ED938[i].bit_or_list)[j] >> 2] & (1 << (((unsigned *)D_L22_002ED938[i].bit_or_list)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L22_002ED938[i].flag = (D_00142BA0[D_L22_002ED938[i].bit_or_list >> 2] & (1 << (D_L22_002ED938[i].bit_or_list & 0x1F))) != 0;
            break;
        case 3:
            D_L22_002ED938[i].flag = D_00142693[0] != 0;
            D_L22_002ED938[i].flag = func_L01_0041A4F0();
            break;
        case 4:
        default:
            if (D_L22_002ED938[i].id == 0x1C3) D_L22_002ED938[i].flag = 1;
            else {
                D_L22_002ED938[i].flag = D_00142693[0] != 0;
                D_L22_002ED938[i].flag = func_L01_0041A4F0();
            }
            break;
        }
    }
}
/* localdecomp:end func_L22_004A21A0 */
