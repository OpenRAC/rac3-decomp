#include "common.h"

typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_470E10;

/* localdecomp:start func_L36_00470E10 */
extern E_470E10 D_L36_002ECA28[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 func_L01_0041A4F0(void);

/* Recomputes the flag byte of every entry in the level table D_L36_002ECA28 by its mode: a bit
   of D_00142BA0, any bit of a list, or the byte D_00142693; challenge mode (func_L01_0041A4F0)
   also sets it. Probably unlock flags. */
void func_L36_00470E10(void) {
    s32 i = 0;
    while (D_L36_002ECA28[i].f0 != 0) {
        switch (D_L36_002ECA28[i].mode) {
        case 0: {
            E_470E10 *row = &D_L36_002ECA28[i];
            u8 enabled = 0;
            if ((D_00142BA0[D_L36_002ECA28[i].c.bit >> 2] & (1 << (D_L36_002ECA28[i].c.bit & 31))) || func_L01_0041A4F0()) enabled = 1;
            row->flag = enabled;
            break;
        }
        case 1: {
            s32 k = 0;
            D_L36_002ECA28[i].flag = 0;
            for (; D_L36_002ECA28[i].c.list[k] != 0; k++) {
                D_L36_002ECA28[i].flag = D_L36_002ECA28[i].flag || (D_00142BA0[D_L36_002ECA28[i].c.list[k] >> 2] & (1 << (D_L36_002ECA28[i].c.list[k] & 31))) || func_L01_0041A4F0();
            }
            break;
        }
        case 2: {
            E_470E10 *row = &D_L36_002ECA28[i];
            u8 enabled = 0;
            if ((D_00142BA0[D_L36_002ECA28[i].c.bit >> 2] & (1 << (D_L36_002ECA28[i].c.bit & 31))) || func_L01_0041A4F0()) enabled = 1;
            do { do { row->flag = enabled; } while (0); } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            E_470E10 *row = &D_L36_002ECA28[i];
            u8 enabled = 0;
            if (D_00142693[0] || func_L01_0041A4F0()) enabled = 1;
            do { do { row->flag = enabled; } while (0); } while (0);
            break;
        }
        }
        i++;
    }
}
/* localdecomp:end func_L36_00470E10 */
