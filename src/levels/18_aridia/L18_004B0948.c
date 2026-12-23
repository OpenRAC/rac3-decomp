#include "common.h"

/* localdecomp:start func_L18_004B0948 */
typedef struct { s32 id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 available; u8 pad[3]; } E_4B0948;
extern E_4B0948 D_L18_002ECF98[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D9398_sda;
__asm__(".extern D_001D9398_sda, 4");

/* Refreshes the available flag of each row of a table that ends at a zero id (probably the rows
   of a menu). By mode: 0 and 2 are set by their progress bit; 1 needs every bit of its
   zero-ended list; 3 follows the saved byte D_00142693; any other mode is always available.
   D_001D9398_sda (probably the challenge-mode flag) also sets modes 0 to 3. */
void func_L18_004B0948(void) {
    s32 index = 0;
    s32 next_index;
    while (D_L18_002ECF98[index].id != 0) {
        switch (D_L18_002ECF98[index].mode) {
        case 1: {
            s32 k;
            D_L18_002ECF98[index].available = 1;
            next_index = index + 1;
            for (k = 0; D_L18_002ECF98[index].c.list[k] != 0; k++) {
                u8 available = 0;
                if ((D_L18_002ECF98[index].available && (D_00142BA0[D_L18_002ECF98[index].c.list[k] >> 2] & (1 << (D_L18_002ECF98[index].c.list[k] & 31)))) || D_001D9398_sda) available = 1;
                D_L18_002ECF98[index].available = available;
            }
            break;
        }
        case 0:
        case 2: {
            E_4B0948 *entry = &D_L18_002ECF98[index];
            u8 available = 0;
            if ((D_00142BA0[D_L18_002ECF98[index].c.bit >> 2] & (1 << (D_L18_002ECF98[index].c.bit & 31))) || D_001D9398_sda) available = 1;
            entry->available = available;
            next_index = index + 1;
            break;
        }
        case 3: {
            E_4B0948 *entry = &D_L18_002ECF98[index];
            u8 available = 0;
            if (D_00142693[0] || D_001D9398_sda) available = 1;
            entry->available = available;
            next_index = index + 1;
            break;
        }
        case 4:
        default:
            D_L18_002ECF98[index].available = 1;
            next_index = index + 1;
            break;
        }
        index = next_index;
    }
}
/* localdecomp:end func_L18_004B0948 */
