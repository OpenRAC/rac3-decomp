#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_03.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef struct {
    s32 active;
    s32 pad4;
    s32 pad8;
    u32 *list;
    u32 type;
    u8 flag;
    u8 pad15[3];
} UnlockEntryAny;

/* localdecomp:start func_L07_0049BB68 */
/* The code of `unlock_entries_refresh_any_phoenix` (Starship Phoenix) with level 7's table: n = i + 1 in every
   case and i = n after the switch; cases 3 and 4 are written out separately (jump2 cross-jumps
   them), which gives n enough references to share i's register. */

extern UnlockEntryAny unlock_entries_any_annihilation[];
extern s32 popup_seen_bits[];
extern u8 D_00142693 __attribute__((section(".data")));
extern s32 challenge_mode_active(void);
/* Recomputes the flag of every entry in another level table: set by challenge mode or, according
   to type, by one saved bit, by any bit of a list or by a global byte. */
void unlock_entries_refresh_any_annihilation(void) {
    s32 i = 0;
    s32 j;
    s32 bit_mask;
    u32 bit_id;
    u32 bit_index;
    s32 mask;
    u32 list_bit;
    s32 list_mask;
    s32 next;
    while (unlock_entries_any_annihilation[i].active != 0) {
        switch (unlock_entries_any_annihilation[i].type) {
        case 0:
            bit_index = (u32)unlock_entries_any_annihilation[i].list;
            mask = 1 << (bit_index & 0x1F);
            unlock_entries_any_annihilation[i].flag = (popup_seen_bits[bit_index >> 2] & mask) || challenge_mode_active() != 0;
            next = i + 1;
            break;
        case 1:
            unlock_entries_any_annihilation[i].flag = 0;
            next = i + 1;
            j = 0;
            if (unlock_entries_any_annihilation[i].list[0] != 0) {
                do {
                    unlock_entries_any_annihilation[i].flag = unlock_entries_any_annihilation[i].flag != 0
                        || (list_bit = unlock_entries_any_annihilation[i].list[j], list_mask = 1 << (list_bit & 0x1F), popup_seen_bits[list_bit >> 2] & list_mask)
                        || challenge_mode_active() != 0;
                    j++;
                } while (unlock_entries_any_annihilation[i].list[j] != 0);
            }
            break;
        case 2:
            bit_id = (u32)unlock_entries_any_annihilation[i].list;
            bit_mask = 1 << (bit_id & 0x1F);
            unlock_entries_any_annihilation[i].flag = (popup_seen_bits[bit_id >> 2] & bit_mask) || challenge_mode_active() != 0;
            next = i + 1;
            break;
        case 3:
            unlock_entries_any_annihilation[i].flag = D_00142693 != 0 || challenge_mode_active() != 0;
            next = i + 1;
            break;
        case 4:
        default:
            unlock_entries_any_annihilation[i].flag = D_00142693 != 0 || challenge_mode_active() != 0;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L07_0049BB68 */
