#include "common.h"

/* localdecomp:start func_L29_004A8248 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_004A8248;
extern E_004A8248 D_L29_002EC4A8[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
int func_L01_0041A4F0(void);

/* Recomputes the flag byte of every entry in the table at D_L29_002EC4A8 (probably whether each
   menu entry is unlocked), up to the entry with id 0. By kind it tests one bit of D_00142BA0
   (kinds 0 and 2), any bit of a zero-ended list (kind 1) or the byte D_00142693 (other kinds);
   challenge mode passes all of them. */
void func_L29_004A8248(void) {
    s32 index;

    index = 0;
    while (D_L29_002EC4A8[index].f0 != 0) {
        switch (D_L29_002EC4A8[index].mode) {
        case 0:
            D_L29_002EC4A8[index].flag = (D_00142BA0[D_L29_002EC4A8[index].c.bit >> 2] & (1 << (D_L29_002EC4A8[index].c.bit & 31))) || func_L01_0041A4F0();
            break;
        case 1: {
            s32 k;
            D_L29_002EC4A8[index].flag = 0;
            for (k = 0; D_L29_002EC4A8[index].c.list[k] != 0; k++)
                D_L29_002EC4A8[index].flag = D_L29_002EC4A8[index].flag || (D_00142BA0[D_L29_002EC4A8[index].c.list[k] >> 2] & (1 << (D_L29_002EC4A8[index].c.list[k] & 31))) || func_L01_0041A4F0();
            break;
        }
        case 2:
            D_L29_002EC4A8[index].flag = (D_00142BA0[D_L29_002EC4A8[index].c.bit >> 2] & (1 << (D_L29_002EC4A8[index].c.bit & 31))) || func_L01_0041A4F0();
            break;
        case 3:
            /* Written out apart from the default (cross-jumping merges the two bodies): one more path
               into the shared `i++`, which gives gcse's `i + 1` temporary the weight that keeps it
               in i's register, as in retail. */
            D_L29_002EC4A8[index].flag = D_00142693[0] || func_L01_0041A4F0();
            break;
        case 4:
        default:
            D_L29_002EC4A8[index].flag = D_00142693[0] || func_L01_0041A4F0();
            break;
        }
        index++;
    }
}
/* localdecomp:end func_L29_004A8248 */
