#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/level_03.h"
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

/* localdecomp:start func_L03_0048A810 */
/* Starship Phoenix: n = i + 1 in every case and i = n after the switch, as in the siblings
   `unlock_state_rows_refresh_starship_phoenix` / `phoenix_unlock_list_refresh`; cases 3 and 4 are written out separately (jump2
   cross-jumps them), which gives n enough references to share i's register. */

extern UnlockEntryAny unlock_entries_any[];
extern s32 popup_seen_bits[];
extern u8 D_00142693 __attribute__((section(".data")));
extern s32 challenge_mode_active(void);
/* Refreshes the flag of every entry in the table at `unlock_entries_any`: set when any of the bits it
   lists in `popup_seen_bits` is set (types 0 to 2), when D_00142693 is set (types 3, 4 and others), or
   whenever challenge mode is active. Probably decides which choices are unlocked. */
void unlock_entries_refresh_any_phoenix(void) {
    s32 i = 0;
    s32 bit_index;
    s32 mask;
    u32 bit;
    u32 first_bit;
    s32 first_mask;
    u32 listed_bit;
    s32 listed_mask;
    s32 n;
    while (unlock_entries_any[i].active != 0) {
        switch (unlock_entries_any[i].type) {
        case 0:
            first_bit = (u32)unlock_entries_any[i].list;
            first_mask = 1 << (first_bit & 0x1F);
            unlock_entries_any[i].flag = (popup_seen_bits[first_bit >> 2] & first_mask) || challenge_mode_active() != 0;
            n = i + 1;
            break;
        case 1:
            unlock_entries_any[i].flag = 0;
            n = i + 1;
            bit_index = 0;
            if (unlock_entries_any[i].list[0] != 0) {
                do {
                    unlock_entries_any[i].flag = unlock_entries_any[i].flag != 0
                        || (listed_bit = unlock_entries_any[i].list[bit_index], listed_mask = 1 << (listed_bit & 0x1F), popup_seen_bits[listed_bit >> 2] & listed_mask)
                        || challenge_mode_active() != 0;
                    bit_index++;
                } while (unlock_entries_any[i].list[bit_index] != 0);
            }
            break;
        case 2:
            bit = (u32)unlock_entries_any[i].list;
            mask = 1 << (bit & 0x1F);
            unlock_entries_any[i].flag = (popup_seen_bits[bit >> 2] & mask) || challenge_mode_active() != 0;
            n = i + 1;
            break;
        case 3:
            unlock_entries_any[i].flag = D_00142693 != 0 || challenge_mode_active() != 0;
            n = i + 1;
            break;
        case 4:
        default:
            unlock_entries_any[i].flag = D_00142693 != 0 || challenge_mode_active() != 0;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L03_0048A810 */
