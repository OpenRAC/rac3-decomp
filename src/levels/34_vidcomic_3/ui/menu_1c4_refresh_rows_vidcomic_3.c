#include "common.h"

/* localdecomp:start func_L34_00472020 */
/* same code as func_L31 (level 31) / func_L02_00474518 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_472020;
extern E_472020 D_L34_002ECB98[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D9358_sda;
__asm__(".extern D_001D9358_sda, 4");

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit, all bits of a list, the byte D_00142693, or always set; D_001D9358 nonzero sets
   it regardless. */
void func_L34_00472020(void) {
    s32 i = 0;
    s32 next;
    while (D_L34_002ECB98[i].f0 != 0) {
        switch (D_L34_002ECB98[i].mode) {
        case 1: {
            s32 j;
            D_L34_002ECB98[i].flag = 1;
            next = i + 1;
            for (j = 0; D_L34_002ECB98[i].c.list[j] != 0; j++) {
                u8 unlocked = 0;
                if ((D_L34_002ECB98[i].flag && (D_00142BA0[D_L34_002ECB98[i].c.list[j] >> 2] & (1 << (D_L34_002ECB98[i].c.list[j] & 31)))) || D_001D9358_sda) unlocked = 1;
                D_L34_002ECB98[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_472020 *entry = &D_L34_002ECB98[i];
            u8 unlocked = 0;
            if ((D_00142BA0[D_L34_002ECB98[i].c.bit >> 2] & (1 << (D_L34_002ECB98[i].c.bit & 31))) || D_001D9358_sda) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_472020 *entry = &D_L34_002ECB98[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_001D9358_sda) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            D_L34_002ECB98[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L34_00472020 */
