#include "common.h"

/* localdecomp:start func_L01_0049CD08 */
typedef struct { s32 label_id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 enabled; u8 pad[3]; } E_0049CD08;
extern E_0049CD08 D_L01_002EC368[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
int func_L01_0041A4F0(void);

/* Recomputes the enabled flag of every row of the menu titled with text 0x1C3: set when its game
   bit (or any bit in its list) is set, or D_00142693 for the other modes, and always in
   challenge mode. */
void func_L01_0049CD08(void) {
    s32 i;

    i = 0;
    while (D_L01_002EC368[i].label_id != 0) {
        switch (D_L01_002EC368[i].mode) {
        case 0:
            D_L01_002EC368[i].enabled = (D_00142BA0[D_L01_002EC368[i].c.bit >> 2] & (1 << (D_L01_002EC368[i].c.bit & 31))) || func_L01_0041A4F0();
            break;
        case 1: {
            s32 k;
            D_L01_002EC368[i].enabled = 0;
            for (k = 0; D_L01_002EC368[i].c.list[k] != 0; k++)
                D_L01_002EC368[i].enabled = D_L01_002EC368[i].enabled || (D_00142BA0[D_L01_002EC368[i].c.list[k] >> 2] & (1 << (D_L01_002EC368[i].c.list[k] & 31))) || func_L01_0041A4F0();
            break;
        }
        case 2:
            D_L01_002EC368[i].enabled = (D_00142BA0[D_L01_002EC368[i].c.bit >> 2] & (1 << (D_L01_002EC368[i].c.bit & 31))) || func_L01_0041A4F0();
            break;
        case 3:
            /* Written out apart from the default (cross-jumping merges the two bodies): one more path
               into the shared `i++`, which gives gcse's `i + 1` temporary the weight that keeps it
               in i's register, as in retail. */
            D_L01_002EC368[i].enabled = D_00142693[0] || func_L01_0041A4F0();
            break;
        case 4:
        default:
            D_L01_002EC368[i].enabled = D_00142693[0] || func_L01_0041A4F0();
            break;
        }
        i++;
    }
}
/* localdecomp:end func_L01_0049CD08 */
