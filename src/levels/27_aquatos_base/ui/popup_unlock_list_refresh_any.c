#include "common.h"

/* localdecomp:start func_L27_00473230 */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } bits; s32 mode; u8 unlocked; u8 pad[3]; } E_473230;
extern E_473230 D_L27_002EEBA8[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 func_L01_0041A4F0(void);

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit (0 and 2), any bit of a list (1), or the byte D_00142693; challenge mode also
   sets it, though not for an empty list. */
void func_L27_00473230(void) {
    s32 i = 0;
    s32 next;
    while (D_L27_002EEBA8[i].key != 0) {
        switch (D_L27_002EEBA8[i].mode) {
        case 0:
            D_L27_002EEBA8[i].unlocked = (D_00142BA0[D_L27_002EEBA8[i].bits.bit >> 2] & (1 << (D_L27_002EEBA8[i].bits.bit & 31))) || func_L01_0041A4F0();
            next = i + 1;
            break;
        case 1: {
            s32 j;
            D_L27_002EEBA8[i].unlocked = 0;
            next = i + 1;
            for (j = 0; D_L27_002EEBA8[i].bits.list[j] != 0; j++)
                D_L27_002EEBA8[i].unlocked = D_L27_002EEBA8[i].unlocked || (D_00142BA0[D_L27_002EEBA8[i].bits.list[j] >> 2] & (1 << (D_L27_002EEBA8[i].bits.list[j] & 31))) || func_L01_0041A4F0();
            i = next;
            continue;
        }
        case 2:
            D_L27_002EEBA8[i].unlocked = (D_00142BA0[D_L27_002EEBA8[i].bits.bit >> 2] & (1 << (D_L27_002EEBA8[i].bits.bit & 31))) || func_L01_0041A4F0();
            next = i + 1;
            break;
        case 3:
        case 4:
        default:
            D_L27_002EEBA8[i].unlocked = D_00142693[0] || func_L01_0041A4F0();
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L27_00473230 */
