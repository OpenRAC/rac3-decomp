#include "common.h"

typedef struct {
    s32 active;
    s32 pad4;
    s32 pad8;
    u32 *list;
    u32 type;
    u8 flag;
    u8 pad15[3];
} S_0048A810;

/* localdecomp:start func_L03_0048A810 */
/* Starship Phoenix: n = i + 1 in every case and i = n after the switch, as in the siblings
   func_L03_0048B918 / func_L03_004896E0; cases 3 and 4 are written out separately (jump2
   cross-jumps them), which gives n enough references to share i's register. */

extern S_0048A810 D_L03_002EB928[];
extern s32 D_00142BA0[];
extern u8 D_00142693 __attribute__((section(".data")));
extern s32 func_L01_0041A4F0(void);
/* Refreshes the flag of every entry in the table at D_L03_002EB928: set when any of the bits it
   lists in D_00142BA0 is set (types 0 to 2), when D_00142693 is set (types 3, 4 and others), or
   whenever challenge mode is active. Probably decides which choices are unlocked. */
void func_L03_0048A810(void) {
    s32 i = 0;
    s32 bit_index;
    s32 mask;
    u32 bit;
    u32 first_bit;
    s32 first_mask;
    u32 listed_bit;
    s32 listed_mask;
    s32 n;
    while (D_L03_002EB928[i].active != 0) {
        switch (D_L03_002EB928[i].type) {
        case 0:
            first_bit = (u32)D_L03_002EB928[i].list;
            first_mask = 1 << (first_bit & 0x1F);
            D_L03_002EB928[i].flag = (D_00142BA0[first_bit >> 2] & first_mask) || func_L01_0041A4F0() != 0;
            n = i + 1;
            break;
        case 1:
            D_L03_002EB928[i].flag = 0;
            n = i + 1;
            bit_index = 0;
            if (D_L03_002EB928[i].list[0] != 0) {
                do {
                    D_L03_002EB928[i].flag = D_L03_002EB928[i].flag != 0
                        || (listed_bit = D_L03_002EB928[i].list[bit_index], listed_mask = 1 << (listed_bit & 0x1F), D_00142BA0[listed_bit >> 2] & listed_mask)
                        || func_L01_0041A4F0() != 0;
                    bit_index++;
                } while (D_L03_002EB928[i].list[bit_index] != 0);
            }
            break;
        case 2:
            bit = (u32)D_L03_002EB928[i].list;
            mask = 1 << (bit & 0x1F);
            D_L03_002EB928[i].flag = (D_00142BA0[bit >> 2] & mask) || func_L01_0041A4F0() != 0;
            n = i + 1;
            break;
        case 3:
            D_L03_002EB928[i].flag = D_00142693 != 0 || func_L01_0041A4F0() != 0;
            n = i + 1;
            break;
        case 4:
        default:
            D_L03_002EB928[i].flag = D_00142693 != 0 || func_L01_0041A4F0() != 0;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L03_0048A810 */
