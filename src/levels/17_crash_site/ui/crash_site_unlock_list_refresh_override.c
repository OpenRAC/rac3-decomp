#include "common.h"

/* localdecomp:start func_L17_004771A8 */
typedef struct { s32 id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 available; u8 pad[3]; } E_4771A8;
extern E_4771A8 D_L17_002F40D8[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_L17_001D93D8;
__asm__(".extern D_L17_001D93D8, 4");

/* Refreshes the available flag of each row of a table that ends at a zero id (probably the rows
   of a menu). By mode: 0 and 2 are set by their progress bit; 1 needs every bit of its
   zero-ended list; 3 follows the saved byte D_00142693; any other mode is always available.
   D_L17_001D93D8 (probably the challenge-mode flag) also sets modes 0 to 3. */
void func_L17_004771A8(void) {
    s32 index = 0;
    s32 next_index;
    while (D_L17_002F40D8[index].id != 0) {
        switch (D_L17_002F40D8[index].mode) {
        case 1: {
            s32 k;
            D_L17_002F40D8[index].available = 1;
            next_index = index + 1;
            for (k = 0; D_L17_002F40D8[index].c.list[k] != 0; k++) {
                u8 available = 0;
                if ((D_L17_002F40D8[index].available && (D_00142BA0[D_L17_002F40D8[index].c.list[k] >> 2] & (1 << (D_L17_002F40D8[index].c.list[k] & 31)))) || D_L17_001D93D8) available = 1;
                D_L17_002F40D8[index].available = available;
            }
            break;
        }
        case 0:
        case 2: {
            E_4771A8 *entry = &D_L17_002F40D8[index];
            u8 available = 0;
            if ((D_00142BA0[D_L17_002F40D8[index].c.bit >> 2] & (1 << (D_L17_002F40D8[index].c.bit & 31))) || D_L17_001D93D8) available = 1;
            entry->available = available;
            next_index = index + 1;
            break;
        }
        case 3: {
            E_4771A8 *entry = &D_L17_002F40D8[index];
            u8 available = 0;
            if (D_00142693[0] || D_L17_001D93D8) available = 1;
            entry->available = available;
            next_index = index + 1;
            break;
        }
        case 4:
        default:
            D_L17_002F40D8[index].available = 1;
            next_index = index + 1;
            break;
        }
        index = next_index;
    }
}
/* localdecomp:end func_L17_004771A8 */
