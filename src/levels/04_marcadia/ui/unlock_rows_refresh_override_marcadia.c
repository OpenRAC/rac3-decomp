#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_004AD6A8 */
typedef struct {
    u32 key;
    u32 f4;
    u32 f8;
    u32 *bits;
    u32 mode;
    u8 unlocked;
    u8 pad[3];
} UnlockRowOverride;

extern UnlockRowOverride unlock_rows_override_marcadia[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 D_001D9358_sda;
__asm__(".extern D_001D9358_sda, 4");

/* Refreshes the unlocked byte of every entry in a third table of the same kind: all of a list of
   progress bits, one bit, a global byte, or always set, according to the entry's mode. A
   non-zero D_001D9358 passes every test. */
void unlock_rows_refresh_override_marcadia(void) {
    s32 i;

    for (i = 0; unlock_rows_override_marcadia[i].key != 0; i++) {
        switch (unlock_rows_override_marcadia[i].mode) {
        case 1: {
            s32 j;

            unlock_rows_override_marcadia[i].unlocked = 1;
            for (j = 0; unlock_rows_override_marcadia[i].bits[j] != 0; j++) {
                unlock_rows_override_marcadia[i].unlocked =
                    ((unlock_rows_override_marcadia[i].unlocked != 0) &&
                     (popup_seen_bits[unlock_rows_override_marcadia[i].bits[j] >> 2] &
                      (1 << (unlock_rows_override_marcadia[i].bits[j] & 0x1F)))) ||
                    (D_001D9358_sda != 0);
            }
            break;
        }
        case 0:
        case 2: {
            u32 bit = (u32)unlock_rows_override_marcadia[i].bits;

            unlock_rows_override_marcadia[i].unlocked = ((popup_seen_bits[bit >> 2] & (1 << (bit & 0x1F))) != 0) ||
                                    (D_001D9358_sda != 0);
            break;
        }
        case 3:
            unlock_rows_override_marcadia[i].unlocked = (D_00142693[0] != 0) || (D_001D9358_sda != 0);
            break;
        case 4:
        default:
            unlock_rows_override_marcadia[i].unlocked = 1;
            break;
        }
    }
}
/* localdecomp:end func_L04_004AD6A8 */
