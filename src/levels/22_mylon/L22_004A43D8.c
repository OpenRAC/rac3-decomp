#include "common.h"

/* localdecomp:start func_L22_004A43D8 */
typedef struct { s32 id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_4A43D8;
extern E_4A43D8 D_L22_002EE1B8[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D9398_sda;
__asm__(".extern D_001D9398_sda, 4");

/* Recomputes the flag byte of every entry in the table at D_L22_002EE1B8 (probably whether each
   menu entry is unlocked). It tests one bit of D_00142BA0 (kinds 0 and 2), all bits of a
   zero-terminated list (kind 1) or the byte D_00142693 (kind 3); D_001D9398 forces a pass, and
   other kinds are always set. */
void func_L22_004A43D8(void) {
    s32 i = 0;
    s32 next_index;
    while (D_L22_002EE1B8[i].id != 0) {
        switch (D_L22_002EE1B8[i].mode) {
        case 1: {
            s32 j;
            D_L22_002EE1B8[i].flag = 1;
            next_index = i + 1;
            for (j = 0; D_L22_002EE1B8[i].c.list[j] != 0; j++) {
                u8 unlocked = 0;
                if ((D_L22_002EE1B8[i].flag && (D_00142BA0[D_L22_002EE1B8[i].c.list[j] >> 2] & (1 << (D_L22_002EE1B8[i].c.list[j] & 31)))) || D_001D9398_sda) unlocked = 1;
                D_L22_002EE1B8[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_4A43D8 *entry = &D_L22_002EE1B8[i];
            u8 unlocked = 0;
            if ((D_00142BA0[D_L22_002EE1B8[i].c.bit >> 2] & (1 << (D_L22_002EE1B8[i].c.bit & 31))) || D_001D9398_sda) unlocked = 1;
            entry->flag = unlocked;
            next_index = i + 1;
            break;
        }
        case 3: {
            E_4A43D8 *entry = &D_L22_002EE1B8[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_001D9398_sda) unlocked = 1;
            entry->flag = unlocked;
            next_index = i + 1;
            break;
        }
        case 4:
        default:
            D_L22_002EE1B8[i].flag = 1;
            next_index = i + 1;
            break;
        }
        i = next_index;
    }
}
/* localdecomp:end func_L22_004A43D8 */
