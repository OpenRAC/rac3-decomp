#include "common.h"

/* localdecomp:start func_L14_00488728 */
typedef struct { s32 label_id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 unlocked; u8 pad[3]; } E_488728;
extern E_488728 D_L14_002EE518[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_L14_001D9458;
__asm__(".extern D_L14_001D9458, 4");

/* Refreshes the unlocked flag of each row in a zero-ended table (probably menu rows) from a game
   bit, all bits of a list or D_00142693; a non-zero D_L14_001D9458 unlocks them too, and other
   modes are always unlocked. */
void func_L14_00488728(void) {
    s32 i = 0;
    s32 next;
    while (D_L14_002EE518[i].label_id != 0) {
        switch (D_L14_002EE518[i].mode) {
        case 1: {
            s32 k;
            D_L14_002EE518[i].unlocked = 1;
            next = i + 1;
            for (k = 0; D_L14_002EE518[i].c.list[k] != 0; k++) {
                u8 unlocked = 0;
                if ((D_L14_002EE518[i].unlocked && (D_00142BA0[D_L14_002EE518[i].c.list[k] >> 2] & (1 << (D_L14_002EE518[i].c.list[k] & 31)))) || D_L14_001D9458) unlocked = 1;
                D_L14_002EE518[i].unlocked = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_488728 *entry = &D_L14_002EE518[i];
            u8 unlocked = 0;
            if ((D_00142BA0[D_L14_002EE518[i].c.bit >> 2] & (1 << (D_L14_002EE518[i].c.bit & 31))) || D_L14_001D9458) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_488728 *entry = &D_L14_002EE518[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_L14_001D9458) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            D_L14_002EE518[i].unlocked = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L14_00488728 */
