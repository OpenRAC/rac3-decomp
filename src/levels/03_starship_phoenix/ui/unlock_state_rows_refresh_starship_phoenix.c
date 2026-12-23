#include "common.h"

/* localdecomp:start func_L03_0048B918 */
typedef struct {
    s32 p0;
    s32 pad4;
    s32 pad8;
    u32 *list;
    u32 type;
    u8 flag;
    u8 pad15[3];
} S_0048B918;
extern S_0048B918 D_L03_002EBD18[];
extern s32 D_00142BA0[];
extern u8 D_00142693 __attribute__((section(".data")));
extern s32 D_001D9518;
__asm__(".extern D_001D9518, 4");
/* Refreshes the flag of every entry in the table at D_L03_002EBD18: type 1 needs every bit it
   lists in D_00142BA0, types 0 and 2 the one bit they name, type 3 D_00142693 and type 4
   nothing; D_001D9518 being non-zero sets the flag of types 0 to 3 regardless. */
void func_L03_0048B918(void) {
    s32 i = 0;
    s32 next;
    s32 bit_index;
    s32 unlock_all;
    s32 mask;
    u32 bit;
    u32 listed_bit;
    s32 listed_mask;
    S_0048B918 *entry;
    while (D_L03_002EBD18[i].p0 != 0) {
        switch (D_L03_002EBD18[i].type) {
        case 1:
            entry = &D_L03_002EBD18[i];
            entry->flag = 1;
            next = i + 1;
            bit_index = 0;
            if (D_L03_002EBD18[i].list[0] != 0) {
                unlock_all = D_001D9518;
                do {
                    entry->flag = (entry->flag != 0 && (listed_bit = D_L03_002EBD18[i].list[bit_index], listed_mask = 1 << (listed_bit & 0x1F), D_00142BA0[listed_bit >> 2] & listed_mask)) || unlock_all != 0;
                    bit_index++;
                } while (D_L03_002EBD18[i].list[bit_index] != 0);
            }
            break;
        case 0:
        case 2:
            bit = (u32)D_L03_002EBD18[i].list;
            mask = 1 << (bit & 0x1F);
            D_L03_002EBD18[i].flag = (D_00142BA0[bit >> 2] & mask) || D_001D9518 != 0;
            next = i + 1;
            break;
        case 3:
            D_L03_002EBD18[i].flag = D_00142693 != 0 || D_001D9518 != 0;
            next = i + 1;
            break;
        case 4:
        default:
            D_L03_002EBD18[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L03_0048B918 */
