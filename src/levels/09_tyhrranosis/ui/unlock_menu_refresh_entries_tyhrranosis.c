#include "common.h"

typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_004B59E8;

/* localdecomp:start func_L09_004B59E8 */
extern E_004B59E8 D_L09_002EC778[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 func_L01_0041A4F0(void);

/* Refreshes the flag of every record in a table (ended by a zero first word) from the progress
   bits: by mode, one bit, all of a list of bits, or a fixed condition. Probably marks which
   entries are unlocked; challenge mode unlocks most. */
void func_L09_004B59E8(void) {
    s32 i = 0;
    s32 n;
    while (D_L09_002EC778[i].key != 0) {
        switch (D_L09_002EC778[i].mode) {
        case 0: {
            E_004B59E8 *entry = &D_L09_002EC778[i];
            u8 unlocked = 0;
            if (func_L01_0041A4F0() || (D_00142BA0[D_L09_002EC778[i].c.bit >> 2] & (1 << (D_L09_002EC778[i].c.bit & 31)))) unlocked = 1;
            entry->flag = unlocked;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            D_L09_002EC778[i].flag = 1;
            n = i + 1;
            for (k = 0; D_L09_002EC778[i].c.list[k] != 0; k++) {
                E_004B59E8 *entry = &D_L09_002EC778[i];
                u8 unlocked = 0;
                if (func_L01_0041A4F0() || (entry->flag && (D_00142BA0[D_L09_002EC778[i].c.list[k] >> 2] & (1 << (D_L09_002EC778[i].c.list[k] & 31))))) unlocked = 1;
                entry->flag = unlocked;
            }
            break;
        }
        case 2: {
            E_004B59E8 *entry = &D_L09_002EC778[i];
            n = i + 1;
            entry->flag = (D_00142BA0[D_L09_002EC778[i].c.bit >> 2] & (1 << (D_L09_002EC778[i].c.bit & 31))) != 0;
            break;
        }
        case 3: {
            E_004B59E8 *entry = &D_L09_002EC778[i];
            n = i + 1;
            entry->flag = D_00142693[0] != 0;
            entry->flag = func_L01_0041A4F0();
            break;
        }
        case 4:
        default: {
            E_004B59E8 *entry = &D_L09_002EC778[i];
            if (entry->key == 0x1C3) {
                n = i + 1;
                entry->flag = 1;
            } else {
                n = i + 1;
                entry->flag = D_00142693[0] != 0;
                entry->flag = func_L01_0041A4F0();
            }
            break;
        }
        }
        i = n;
    }
}
/* localdecomp:end func_L09_004B59E8 */
