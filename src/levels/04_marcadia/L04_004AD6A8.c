#include "common.h"

/* localdecomp:start func_L04_004AD6A8 */
typedef struct {
    u32 key;
    u32 f4;
    u32 f8;
    u32 *bits;
    u32 mode;
    u8 unlocked;
    u8 pad[3];
} S_2ECFD8;

extern S_2ECFD8 D_L04_002ECFD8[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D9358_sda;
__asm__(".extern D_001D9358_sda, 4");

/* Refreshes the unlocked byte of every entry in a third table of the same kind: all of a list of
   progress bits, one bit, a global byte, or always set, according to the entry's mode. A
   non-zero D_001D9358 passes every test. */
void func_L04_004AD6A8(void) {
    s32 i;

    for (i = 0; D_L04_002ECFD8[i].key != 0; i++) {
        switch (D_L04_002ECFD8[i].mode) {
        case 1: {
            s32 j;

            D_L04_002ECFD8[i].unlocked = 1;
            for (j = 0; D_L04_002ECFD8[i].bits[j] != 0; j++) {
                D_L04_002ECFD8[i].unlocked =
                    ((D_L04_002ECFD8[i].unlocked != 0) &&
                     (D_00142BA0[D_L04_002ECFD8[i].bits[j] >> 2] &
                      (1 << (D_L04_002ECFD8[i].bits[j] & 0x1F)))) ||
                    (D_001D9358_sda != 0);
            }
            break;
        }
        case 0:
        case 2: {
            u32 bit = (u32)D_L04_002ECFD8[i].bits;

            D_L04_002ECFD8[i].unlocked = ((D_00142BA0[bit >> 2] & (1 << (bit & 0x1F))) != 0) ||
                                    (D_001D9358_sda != 0);
            break;
        }
        case 3:
            D_L04_002ECFD8[i].unlocked = (D_00142693[0] != 0) || (D_001D9358_sda != 0);
            break;
        case 4:
        default:
            D_L04_002ECFD8[i].unlocked = 1;
            break;
        }
    }
}
/* localdecomp:end func_L04_004AD6A8 */
