#include "common.h"

typedef struct { s32 id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 available; u8 pad[3]; } E_4AEF38;

/* localdecomp:start func_L16_004AEF38 */
extern E_4AEF38 D_L16_002F8178[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D94D8;
__asm__(".extern D_001D94D8, 4");

/* Refreshes the available flag of each row of a table that ends at a zero id (probably the rows
   of a menu). By mode: 0 and 2 are set by their progress bit; 1 needs every bit of its
   zero-ended list; 3 follows the saved byte D_00142693; any other mode is always available.
   D_001D94D8 (probably the challenge-mode flag) also sets modes 0 to 3. */
void func_L16_004AEF38(void) {
    s32 index = 0;
    s32 next_index;
    while (D_L16_002F8178[index].id != 0) {
        switch (D_L16_002F8178[index].mode) {
        case 1: {
            s32 k;
            D_L16_002F8178[index].available = 1;
            next_index = index + 1;
            for (k = 0; D_L16_002F8178[index].c.list[k] != 0; k++) {
                u8 available = 0;
                if ((D_L16_002F8178[index].available && (D_00142BA0[D_L16_002F8178[index].c.list[k] >> 2] & (1 << (D_L16_002F8178[index].c.list[k] & 31)))) || D_001D94D8) available = 1;
                D_L16_002F8178[index].available = available;
            }
            break;
        }
        case 0:
        case 2: {
            E_4AEF38 *entry = &D_L16_002F8178[index];
            u8 available = 0;
            if ((D_00142BA0[D_L16_002F8178[index].c.bit >> 2] & (1 << (D_L16_002F8178[index].c.bit & 31))) || D_001D94D8) available = 1;
            entry->available = available;
            next_index = index + 1;
            break;
        }
        case 3: {
            E_4AEF38 *entry = &D_L16_002F8178[index];
            u8 available = 0;
            if (D_00142693[0] || D_001D94D8) available = 1;
            entry->available = available;
            next_index = index + 1;
            break;
        }
        case 4:
        default:
            D_L16_002F8178[index].available = 1;
            next_index = index + 1;
            break;
        }
        index = next_index;
    }
}
/* localdecomp:end func_L16_004AEF38 */
