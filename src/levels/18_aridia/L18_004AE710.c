#include "common.h"

/* localdecomp:start func_L18_004AE710 */
typedef struct { s32 id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 available; u8 pad[3]; } E_4AE710;
extern E_4AE710 D_L18_002EC718[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 func_L01_0041A4F0(void);

/* Refreshes the available flag of each row of a table that ends at a zero id (probably the rows
   of a menu). By mode: 0 is set by its progress bit or challenge mode; 1 needs every bit of its
   zero-ended list, or challenge mode; 2 is its progress bit alone; 3 and any other mode follow
   challenge mode, except that id 0x1C3 is always available. */
void func_L18_004AE710(void) {
    s32 index = 0;
    s32 next_index;
    while (D_L18_002EC718[index].id != 0) {
        switch (D_L18_002EC718[index].mode) {
        case 0: {
            E_4AE710 *entry = &D_L18_002EC718[index];
            u8 available = 0;
            if (func_L01_0041A4F0() || (D_00142BA0[D_L18_002EC718[index].c.bit >> 2] & (1 << (D_L18_002EC718[index].c.bit & 31)))) available = 1;
            entry->available = available;
            next_index = index + 1;
            break;
        }
        case 1: {
            s32 k;
            D_L18_002EC718[index].available = 1;
            next_index = index + 1;
            for (k = 0; D_L18_002EC718[index].c.list[k] != 0; k++) {
                E_4AE710 *entry = &D_L18_002EC718[index];
                u8 available = 0;
                if (func_L01_0041A4F0() || (entry->available && (D_00142BA0[D_L18_002EC718[index].c.list[k] >> 2] & (1 << (D_L18_002EC718[index].c.list[k] & 31))))) available = 1;
                entry->available = available;
            }
            break;
        }
        case 2: {
            E_4AE710 *entry = &D_L18_002EC718[index];
            next_index = index + 1;
            entry->available = (D_00142BA0[D_L18_002EC718[index].c.bit >> 2] & (1 << (D_L18_002EC718[index].c.bit & 31))) != 0;
            break;
        }
        case 3: {
            E_4AE710 *entry = &D_L18_002EC718[index];
            next_index = index + 1;
            /* Overwritten by the next line, so this byte has no effect here. */
            entry->available = D_00142693[0] != 0;
            entry->available = func_L01_0041A4F0();
            break;
        }
        case 4:
        default: {
            E_4AE710 *entry = &D_L18_002EC718[index];
            if (entry->id == 0x1C3) {
                next_index = index + 1;
                entry->available = 1;
            } else {
                next_index = index + 1;
                entry->available = D_00142693[0] != 0;
                entry->available = func_L01_0041A4F0();
            }
            break;
        }
        }
        index = next_index;
    }
}
/* localdecomp:end func_L18_004AE710 */
