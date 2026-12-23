#include "common.h"

/* localdecomp:start func_L02_00473410 */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } bits; s32 mode; u8 unlocked; u8 pad[3]; } E_00473410;
extern E_00473410 D_L02_002E9EC8[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
int func_L01_0041A4F0(void);

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit, any bit of a list, or the byte D_00142693; challenge mode always sets it. */
void func_L02_00473410(void) {
    s32 i;

    i = 0;
    while (D_L02_002E9EC8[i].key != 0) {
        switch (D_L02_002E9EC8[i].mode) {
        case 0:
            D_L02_002E9EC8[i].unlocked = (D_00142BA0[D_L02_002E9EC8[i].bits.bit >> 2] & (1 << (D_L02_002E9EC8[i].bits.bit & 31))) || func_L01_0041A4F0();
            break;
        case 1: {
            s32 j;
            D_L02_002E9EC8[i].unlocked = 0;
            for (j = 0; D_L02_002E9EC8[i].bits.list[j] != 0; j++)
                D_L02_002E9EC8[i].unlocked = D_L02_002E9EC8[i].unlocked || (D_00142BA0[D_L02_002E9EC8[i].bits.list[j] >> 2] & (1 << (D_L02_002E9EC8[i].bits.list[j] & 31))) || func_L01_0041A4F0();
            break;
        }
        case 2:
            D_L02_002E9EC8[i].unlocked = (D_00142BA0[D_L02_002E9EC8[i].bits.bit >> 2] & (1 << (D_L02_002E9EC8[i].bits.bit & 31))) || func_L01_0041A4F0();
            break;
        case 3:
            /* Written out apart from the default (cross-jumping merges the two bodies): one more path
               into the shared `i++`, which gives gcse's `i + 1` temporary the weight that keeps it
               in i's register, as in retail. */
            D_L02_002E9EC8[i].unlocked = D_00142693[0] || func_L01_0041A4F0();
            break;
        case 4:
        default:
            D_L02_002E9EC8[i].unlocked = D_00142693[0] || func_L01_0041A4F0();
            break;
        }
        i++;
    }
}
/* localdecomp:end func_L02_00473410 */
