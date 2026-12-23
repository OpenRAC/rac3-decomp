#include "common.h"

/* localdecomp:start func_L26_004A5BC0 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_004A5BC0;
extern E_004A5BC0 D_L26_002EC1A8[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
int func_L01_0041A4F0(void);

/* Recomputes the unlocked flag of every row of a menu table from its mode: a game bit, any of a
   list of game bits, or the byte at D_00142693; challenge mode always passes. */
void func_L26_004A5BC0(void) {
    s32 i;

    i = 0;
    while (D_L26_002EC1A8[i].f0 != 0) {
        switch (D_L26_002EC1A8[i].mode) {
        case 0:
            D_L26_002EC1A8[i].flag = (D_00142BA0[D_L26_002EC1A8[i].c.bit >> 2] & (1 << (D_L26_002EC1A8[i].c.bit & 31))) || func_L01_0041A4F0();
            break;
        case 1: {
            s32 k;
            D_L26_002EC1A8[i].flag = 0;
            for (k = 0; D_L26_002EC1A8[i].c.list[k] != 0; k++)
                D_L26_002EC1A8[i].flag = D_L26_002EC1A8[i].flag || (D_00142BA0[D_L26_002EC1A8[i].c.list[k] >> 2] & (1 << (D_L26_002EC1A8[i].c.list[k] & 31))) || func_L01_0041A4F0();
            break;
        }
        case 2:
            D_L26_002EC1A8[i].flag = (D_00142BA0[D_L26_002EC1A8[i].c.bit >> 2] & (1 << (D_L26_002EC1A8[i].c.bit & 31))) || func_L01_0041A4F0();
            break;
        case 3:
            /* Written out apart from the default (cross-jumping merges the two bodies): one more path
               into the shared `i++`, which gives gcse's `i + 1` temporary the weight that keeps it
               in i's register, as in retail. */
            D_L26_002EC1A8[i].flag = D_00142693[0] || func_L01_0041A4F0();
            break;
        case 4:
        default:
            D_L26_002EC1A8[i].flag = D_00142693[0] || func_L01_0041A4F0();
            break;
        }
        i++;
    }
}
/* localdecomp:end func_L26_004A5BC0 */
