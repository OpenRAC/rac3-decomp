#include "common.h"

/* localdecomp:start func_L04_004AC5A0 */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 unlocked; u8 pad[3]; } E_004AC5A0;
extern E_004AC5A0 D_L04_002ECBE8[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
int func_L01_0041A4F0(void);

/* Refreshes the unlocked byte of every entry in a second table of the same kind (ended by a zero
   first word): one progress bit, any of a list of bits, or a global byte, according to the
   entry's mode. Challenge mode always unlocks. */
void func_L04_004AC5A0(void) {
    s32 i;

    i = 0;
    while (D_L04_002ECBE8[i].key != 0) {
        switch (D_L04_002ECBE8[i].mode) {
        case 0:
            D_L04_002ECBE8[i].unlocked = (D_00142BA0[D_L04_002ECBE8[i].c.bit >> 2] & (1 << (D_L04_002ECBE8[i].c.bit & 31))) || func_L01_0041A4F0();
            break;
        case 1: {
            s32 k;
            D_L04_002ECBE8[i].unlocked = 0;
            for (k = 0; D_L04_002ECBE8[i].c.list[k] != 0; k++)
                D_L04_002ECBE8[i].unlocked = D_L04_002ECBE8[i].unlocked || (D_00142BA0[D_L04_002ECBE8[i].c.list[k] >> 2] & (1 << (D_L04_002ECBE8[i].c.list[k] & 31))) || func_L01_0041A4F0();
            break;
        }
        case 2:
            D_L04_002ECBE8[i].unlocked = (D_00142BA0[D_L04_002ECBE8[i].c.bit >> 2] & (1 << (D_L04_002ECBE8[i].c.bit & 31))) || func_L01_0041A4F0();
            break;
        case 3:
            /* Written out apart from the default (cross-jumping merges the two bodies): one more path
               into the shared `i++`, which gives gcse's `i + 1` temporary the weight that keeps it
               in i's register, as in retail. */
            D_L04_002ECBE8[i].unlocked = D_00142693[0] || func_L01_0041A4F0();
            break;
        case 4:
        default:
            D_L04_002ECBE8[i].unlocked = D_00142693[0] || func_L01_0041A4F0();
            break;
        }
        i++;
    }
}
/* localdecomp:end func_L04_004AC5A0 */
