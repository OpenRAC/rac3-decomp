#include "common.h"

/* localdecomp:start func_L18_004AF840 */
typedef struct { s32 id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 available; u8 pad[3]; } E_004AF840;
extern E_004AF840 D_L18_002ECBA8[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
int func_L01_0041A4F0(void);

/* Refreshes the available flag of each row of a table that ends at a zero id (probably the rows
   of a menu). By mode: 0 and 2 are set by their progress bit or challenge mode; 1 by any bit of
   its zero-ended list or challenge mode; 3 and any other mode by the saved byte D_00142693 or
   challenge mode. */
void func_L18_004AF840(void) {
    s32 index;

    index = 0;
    while (D_L18_002ECBA8[index].id != 0) {
        switch (D_L18_002ECBA8[index].mode) {
        case 0:
            D_L18_002ECBA8[index].available = (D_00142BA0[D_L18_002ECBA8[index].c.bit >> 2] & (1 << (D_L18_002ECBA8[index].c.bit & 31))) || func_L01_0041A4F0();
            break;
        case 1: {
            s32 k;
            D_L18_002ECBA8[index].available = 0;
            for (k = 0; D_L18_002ECBA8[index].c.list[k] != 0; k++)
                D_L18_002ECBA8[index].available = D_L18_002ECBA8[index].available || (D_00142BA0[D_L18_002ECBA8[index].c.list[k] >> 2] & (1 << (D_L18_002ECBA8[index].c.list[k] & 31))) || func_L01_0041A4F0();
            break;
        }
        case 2:
            D_L18_002ECBA8[index].available = (D_00142BA0[D_L18_002ECBA8[index].c.bit >> 2] & (1 << (D_L18_002ECBA8[index].c.bit & 31))) || func_L01_0041A4F0();
            break;
        case 3:
            /* Written out apart from the default (cross-jumping merges the two bodies): one more path
               into the shared `i++`, which gives gcse's `i + 1` temporary the weight that keeps it
               in i's register, as in retail. */
            D_L18_002ECBA8[index].available = D_00142693[0] || func_L01_0041A4F0();
            break;
        case 4:
        default:
            D_L18_002ECBA8[index].available = D_00142693[0] || func_L01_0041A4F0();
            break;
        }
        index++;
    }
}
/* localdecomp:end func_L18_004AF840 */
