#include "common.h"

/* localdecomp:start func_L01_0049DE10 */
typedef struct { s32 label_id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 unlocked; u8 pad[3]; } E_9DE10;
extern E_9DE10 D_L01_002EC758[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D94D8_sda;
__asm__(".extern D_001D94D8_sda, 4");

/* Recomputes the unlocked flag of every row of the menu titled with text 0x1C4 from game bits
   (all of them for a list) or D_00142693; a non-zero D_001D94D8 unlocks bit rows too. */
void func_L01_0049DE10(void) {
    s32 i = 0;
    s32 next;
    while (D_L01_002EC758[i].label_id != 0) {
        switch (D_L01_002EC758[i].mode) {
        case 1: {
            s32 k;
            D_L01_002EC758[i].unlocked = 1;
            next = i + 1;
            for (k = 0; D_L01_002EC758[i].c.list[k] != 0; k++) {
                u8 unlocked = 0;
                if ((D_L01_002EC758[i].unlocked && (D_00142BA0[D_L01_002EC758[i].c.list[k] >> 2] & (1 << (D_L01_002EC758[i].c.list[k] & 31)))) || D_001D94D8_sda) unlocked = 1;
                D_L01_002EC758[i].unlocked = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_9DE10 *entry = &D_L01_002EC758[i];
            u8 unlocked = 0;
            if ((D_00142BA0[D_L01_002EC758[i].c.bit >> 2] & (1 << (D_L01_002EC758[i].c.bit & 31))) || D_001D94D8_sda) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_9DE10 *entry = &D_L01_002EC758[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_001D94D8_sda) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            D_L01_002EC758[i].unlocked = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L01_0049DE10 */
