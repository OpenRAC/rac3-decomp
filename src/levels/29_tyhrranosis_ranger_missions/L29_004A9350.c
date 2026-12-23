#include "common.h"

/* localdecomp:start func_L29_004A9350 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_4A9350;
extern E_4A9350 D_L29_002EC898[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D9398_sda;
__asm__(".extern D_001D9398_sda, 4");

/* Recomputes the flag byte of every entry in the table at D_L29_002EC898 (probably whether each
   menu entry is unlocked), up to the entry with id 0. It tests one bit of D_00142BA0 (kinds 0
   and 2), all bits of a zero-ended list (kind 1) or the byte D_00142693 (kind 3); D_001D9398
   forces a pass, and other kinds are always set. */
void func_L29_004A9350(void) {
    s32 index = 0;
    s32 next_index;
    while (D_L29_002EC898[index].f0 != 0) {
        switch (D_L29_002EC898[index].mode) {
        case 1: {
            s32 j;
            D_L29_002EC898[index].flag = 1;
            next_index = index + 1;
            for (j = 0; D_L29_002EC898[index].c.list[j] != 0; j++) {
                u8 unlocked = 0;
                if ((D_L29_002EC898[index].flag && (D_00142BA0[D_L29_002EC898[index].c.list[j] >> 2] & (1 << (D_L29_002EC898[index].c.list[j] & 31)))) || D_001D9398_sda) unlocked = 1;
                D_L29_002EC898[index].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_4A9350 *entry = &D_L29_002EC898[index];
            u8 unlocked = 0;
            if ((D_00142BA0[D_L29_002EC898[index].c.bit >> 2] & (1 << (D_L29_002EC898[index].c.bit & 31))) || D_001D9398_sda) unlocked = 1;
            entry->flag = unlocked;
            next_index = index + 1;
            break;
        }
        case 3: {
            E_4A9350 *entry = &D_L29_002EC898[index];
            u8 unlocked = 0;
            if (D_00142693[0] || D_001D9398_sda) unlocked = 1;
            entry->flag = unlocked;
            next_index = index + 1;
            break;
        }
        case 4:
        default:
            D_L29_002EC898[index].flag = 1;
            next_index = index + 1;
            break;
        }
        index = next_index;
    }
}
/* localdecomp:end func_L29_004A9350 */
