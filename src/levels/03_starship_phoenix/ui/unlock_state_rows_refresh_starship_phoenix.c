#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_0048B918 */
typedef struct {
    s32 p0;
    s32 pad4;
    s32 pad8;
    u32 *list;
    u32 type;
    u8 flag;
    u8 pad15[3];
} StarshipUnlockStateRow;
extern StarshipUnlockStateRow unlock_state_rows[];
extern s32 popup_seen_bits[];
extern u8 D_00142693 __attribute__((section(".data")));
extern s32 unlock_state_rows_force_all_starship_phoenix;
__asm__(".extern D_001D9518, 4");
/* Refreshes the flag of every entry in the table at `unlock_state_rows`: type 1 needs every bit it
   lists in `popup_seen_bits`, types 0 and 2 the one bit they name, type 3 D_00142693 and type 4
   nothing; `unlock_state_rows_force_all_starship_phoenix` being non-zero sets the flag of types 0 to 3 regardless. */
void unlock_state_rows_refresh_starship_phoenix(void) {
    s32 i = 0;
    s32 next;
    s32 bit_index;
    s32 unlock_all;
    s32 mask;
    u32 bit;
    u32 listed_bit;
    s32 listed_mask;
    StarshipUnlockStateRow *entry;
    while (unlock_state_rows[i].p0 != 0) {
        switch (unlock_state_rows[i].type) {
        case 1:
            entry = &unlock_state_rows[i];
            entry->flag = 1;
            next = i + 1;
            bit_index = 0;
            if (unlock_state_rows[i].list[0] != 0) {
                unlock_all = unlock_state_rows_force_all_starship_phoenix;
                do {
                    entry->flag = (entry->flag != 0 && (listed_bit = unlock_state_rows[i].list[bit_index], listed_mask = 1 << (listed_bit & 0x1F), popup_seen_bits[listed_bit >> 2] & listed_mask)) || unlock_all != 0;
                    bit_index++;
                } while (unlock_state_rows[i].list[bit_index] != 0);
            }
            break;
        case 0:
        case 2:
            bit = (u32)unlock_state_rows[i].list;
            mask = 1 << (bit & 0x1F);
            unlock_state_rows[i].flag = (popup_seen_bits[bit >> 2] & mask) || unlock_state_rows_force_all_starship_phoenix != 0;
            next = i + 1;
            break;
        case 3:
            unlock_state_rows[i].flag = D_00142693 != 0 || unlock_state_rows_force_all_starship_phoenix != 0;
            next = i + 1;
            break;
        case 4:
        default:
            unlock_state_rows[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L03_0048B918 */
