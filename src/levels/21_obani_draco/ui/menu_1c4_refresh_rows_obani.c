#include "common.h"

typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_00474D00;

/* localdecomp:start func_L21_00474D00 */
/* rac3 src/levels/01_veldin/L01_0049DE10.c: func_L21_00474D00, matched on master */

extern E_00474D00 D_L21_002F5278[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D94D8_sda;
__asm__(".extern D_001D94D8_sda, 4");

/* Sets the flag of every entry of the table D_L21_002F5278 from its bit or list of bits in
   D_00142BA0, from D_00142693, or from a global override (probably which list items are
   unlocked). */
void func_L21_00474D00(void) {
    s32 i = 0;
    s32 next;
    while (D_L21_002F5278[i].f0 != 0) {
        switch (D_L21_002F5278[i].mode) {
        case 1: {
            s32 k;
            D_L21_002F5278[i].flag = 1;
            next = i + 1;
            for (k = 0; D_L21_002F5278[i].c.list[k] != 0; k++) {
                u8 unlocked = 0;
                if ((D_L21_002F5278[i].flag && (D_00142BA0[D_L21_002F5278[i].c.list[k] >> 2] & (1 << (D_L21_002F5278[i].c.list[k] & 31)))) || D_001D94D8_sda) unlocked = 1;
                D_L21_002F5278[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_00474D00 *entry = &D_L21_002F5278[i];
            u8 unlocked = 0;
            if ((D_00142BA0[D_L21_002F5278[i].c.bit >> 2] & (1 << (D_L21_002F5278[i].c.bit & 31))) || D_001D94D8_sda) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_00474D00 *entry = &D_L21_002F5278[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_001D94D8_sda) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            D_L21_002F5278[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L21_00474D00 */
