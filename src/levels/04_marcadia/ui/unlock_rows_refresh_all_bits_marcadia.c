#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_004AB470 */
typedef struct UnlockRowAllBits {
    int key;
    int unk_04;
    int unk_08;
    unsigned bits;
    int mode;
    unsigned char unlocked;
} UnlockRowAllBits;
extern UnlockRowAllBits unlock_rows_all_bits_marcadia[];
__asm__(".extern D_L04_002EC758, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes the unlocked byte of every entry in a table (ended by a zero first word) according
   to the entry's mode: one progress bit, all of a list of bits, or nothing but challenge mode.
   Challenge mode unlocks every mode except the plain single-bit one (2), and entry 0x1C3 in the
   default mode is always unlocked. Probably a menu's list of extras. */
void unlock_rows_refresh_all_bits_marcadia(void) {
    int i;
    int j;
    for (i = 0; unlock_rows_all_bits_marcadia[i].key; i++) {
        switch (unlock_rows_all_bits_marcadia[i].mode) {
        case 0:
            unlock_rows_all_bits_marcadia[i].unlocked = challenge_mode_active() ||
                (popup_seen_bits[unlock_rows_all_bits_marcadia[i].bits >> 2] & (1 << (unlock_rows_all_bits_marcadia[i].bits & 0x1F)));
            break;
        case 1:
            unlock_rows_all_bits_marcadia[i].unlocked = 1;
            for (j = 0; ((unsigned *)unlock_rows_all_bits_marcadia[i].bits)[j]; j++) {
                unlock_rows_all_bits_marcadia[i].unlocked = challenge_mode_active() ||
                    (unlock_rows_all_bits_marcadia[i].unlocked &&
                     (popup_seen_bits[((unsigned *)unlock_rows_all_bits_marcadia[i].bits)[j] >> 2] & (1 << (((unsigned *)unlock_rows_all_bits_marcadia[i].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_rows_all_bits_marcadia[i].unlocked = (popup_seen_bits[unlock_rows_all_bits_marcadia[i].bits >> 2] & (1 << (unlock_rows_all_bits_marcadia[i].bits & 0x1F))) != 0;
            break;
        case 3:
            /* This value is overwritten at once: only the challenge mode test counts here. */
            unlock_rows_all_bits_marcadia[i].unlocked = D_00142693[0] != 0;
            unlock_rows_all_bits_marcadia[i].unlocked = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_rows_all_bits_marcadia[i].key == 0x1C3) unlock_rows_all_bits_marcadia[i].unlocked = 1;
            else {
                unlock_rows_all_bits_marcadia[i].unlocked = D_00142693[0] != 0;
                unlock_rows_all_bits_marcadia[i].unlocked = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L04_004AB470 */
