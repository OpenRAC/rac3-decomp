#include "common.h"

/* localdecomp:start func_L03_004896E0 */
typedef struct {
    s32 id;
    s32 pad4;
    s32 pad8;
    u32 *list;
    u32 type;
    u8 available;
    u8 pad15[3];
} S_004896E0;
extern S_004896E0 D_L03_002EB498[];
extern s32 D_00142BA0[];
extern u8 D_00142693 __attribute__((section(".data")));
extern s32 func_L01_0041A4F0(void);
/* Recomputes the available flag of every entry in the table D_L03_002EB498, up to the entry with
   id 0. By type it tests one bit of D_00142BA0, all of a zero-ended list of bits, or challenge
   mode; challenge mode also passes types 0 and 1, and id 0x1C3 of the default type is always
   available. */
void func_L03_004896E0(void) {
    s32 index = 0;
    s32 next_index;
    s32 j;
    s32 m;
    u32 bit;
    u32 x;
    s32 k;
    S_004896E0 *entry;
    u32 y;
    s32 q;
    while (D_L03_002EB498[index].id != 0) {
        switch (D_L03_002EB498[index].type) {
        case 0:
            D_L03_002EB498[index].available = func_L01_0041A4F0() != 0
                || (y = (u32)D_L03_002EB498[index].list, q = 1 << (y & 0x1F), D_00142BA0[y >> 2] & q);
            next_index = index + 1;
            break;
        case 1:
            D_L03_002EB498[index].available = 1;
            next_index = index + 1;
            j = 0;
            if (D_L03_002EB498[index].list[0] != 0) {
                do {
                    D_L03_002EB498[index].available = func_L01_0041A4F0() != 0
                        || (D_L03_002EB498[index].available != 0 && (x = D_L03_002EB498[index].list[j], k = 1 << (x & 0x1F), D_00142BA0[x >> 2] & k));
                    j++;
                } while (D_L03_002EB498[index].list[j] != 0);
            }
            break;
        case 2:
            bit = (u32)D_L03_002EB498[index].list;
            m = 1 << (bit & 0x1F);
            D_L03_002EB498[index].available = (D_00142BA0[bit >> 2] & m) != 0;
            next_index = index + 1;
            break;
        case 3:
            next_index = index + 1;
            D_L03_002EB498[index].available = D_00142693 != 0;
            D_L03_002EB498[index].available = func_L01_0041A4F0();
            break;
        case 4:
        default:
            entry = &D_L03_002EB498[index];
            if (entry->id == 0x1C3) {
                entry->available = 1;
                next_index = index + 1;
            } else {
                next_index = index + 1;
                entry->available = D_00142693 != 0;
                entry->available = func_L01_0041A4F0();
            }
            break;
        }
        index = next_index;
    }
}
/* localdecomp:end func_L03_004896E0 */
