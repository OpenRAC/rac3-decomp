#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_004AC5A0 */
typedef struct { s32 key; s32 unk_04; s32 unk_08; union { u32 bit; u32 *list; } c; s32 mode; u8 unlocked; u8 pad[3]; } E_004AC5A0;
extern E_004AC5A0 unlock_rows_any_bit_marcadia[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
int challenge_mode_active(void);

/* Refreshes the unlocked byte of every entry in a second table of the same kind (ended by a zero
   first word): one progress bit, any of a list of bits, or a global byte, according to the
   entry's mode. Challenge mode always unlocks. */
void unlock_rows_refresh_any_bit_marcadia(void) {
    s32 i;

    i = 0;
    while (unlock_rows_any_bit_marcadia[i].key != 0) {
        switch (unlock_rows_any_bit_marcadia[i].mode) {
        case 0:
            unlock_rows_any_bit_marcadia[i].unlocked = (popup_seen_bits[unlock_rows_any_bit_marcadia[i].c.bit >> 2] & (1 << (unlock_rows_any_bit_marcadia[i].c.bit & 31))) || challenge_mode_active();
            break;
        case 1: {
            s32 k;
            unlock_rows_any_bit_marcadia[i].unlocked = 0;
            for (k = 0; unlock_rows_any_bit_marcadia[i].c.list[k] != 0; k++)
                unlock_rows_any_bit_marcadia[i].unlocked = unlock_rows_any_bit_marcadia[i].unlocked || (popup_seen_bits[unlock_rows_any_bit_marcadia[i].c.list[k] >> 2] & (1 << (unlock_rows_any_bit_marcadia[i].c.list[k] & 31))) || challenge_mode_active();
            break;
        }
        case 2:
            unlock_rows_any_bit_marcadia[i].unlocked = (popup_seen_bits[unlock_rows_any_bit_marcadia[i].c.bit >> 2] & (1 << (unlock_rows_any_bit_marcadia[i].c.bit & 31))) || challenge_mode_active();
            break;
        case 3:
            /* Written out apart from the default (cross-jumping merges the two bodies): one more path
               into the shared `i++`, which gives gcse's `i + 1` temporary the weight that keeps it
               in i's register, as in retail. */
            unlock_rows_any_bit_marcadia[i].unlocked = D_00142693[0] || challenge_mode_active();
            break;
        case 4:
        default:
            unlock_rows_any_bit_marcadia[i].unlocked = D_00142693[0] || challenge_mode_active();
            break;
        }
        i++;
    }
}
/* localdecomp:end func_L04_004AC5A0 */
