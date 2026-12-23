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

/* localdecomp:start func_L07_0049BB68 */
/* The code of func_L03_0048A810 (Starship Phoenix) with level 7's table: n = i + 1 in every
   case and i = n after the switch; cases 3 and 4 are written out separately (jump2 cross-jumps
   them), which gives n enough references to share i's register. */

extern S_0048A810 D_L07_002EE2B8[];
extern s32 D_00142BA0[];
extern u8 D_00142693 __attribute__((section(".data")));
extern s32 func_L01_0041A4F0(void);
/* Recomputes the flag of every entry in another level table: set by challenge mode or, according
   to type, by one saved bit, by any bit of a list or by a global byte. */
void func_L07_0049BB68(void) {
    s32 i = 0;
    s32 j;
    s32 bit_mask;
    u32 bit_id;
    u32 bit_index;
    s32 mask;
    u32 list_bit;
    s32 list_mask;
    s32 next;
    while (D_L07_002EE2B8[i].active != 0) {
        switch (D_L07_002EE2B8[i].type) {
        case 0:
            bit_index = (u32)D_L07_002EE2B8[i].list;
            mask = 1 << (bit_index & 0x1F);
            D_L07_002EE2B8[i].flag = (D_00142BA0[bit_index >> 2] & mask) || func_L01_0041A4F0() != 0;
            next = i + 1;
            break;
        case 1:
            D_L07_002EE2B8[i].flag = 0;
            next = i + 1;
            j = 0;
            if (D_L07_002EE2B8[i].list[0] != 0) {
                do {
                    D_L07_002EE2B8[i].flag = D_L07_002EE2B8[i].flag != 0
                        || (list_bit = D_L07_002EE2B8[i].list[j], list_mask = 1 << (list_bit & 0x1F), D_00142BA0[list_bit >> 2] & list_mask)
                        || func_L01_0041A4F0() != 0;
                    j++;
                } while (D_L07_002EE2B8[i].list[j] != 0);
            }
            break;
        case 2:
            bit_id = (u32)D_L07_002EE2B8[i].list;
            bit_mask = 1 << (bit_id & 0x1F);
            D_L07_002EE2B8[i].flag = (D_00142BA0[bit_id >> 2] & bit_mask) || func_L01_0041A4F0() != 0;
            next = i + 1;
            break;
        case 3:
            D_L07_002EE2B8[i].flag = D_00142693 != 0 || func_L01_0041A4F0() != 0;
            next = i + 1;
            break;
        case 4:
        default:
            D_L07_002EE2B8[i].flag = D_00142693 != 0 || func_L01_0041A4F0() != 0;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L07_0049BB68 */
