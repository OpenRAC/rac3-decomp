#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_004896E0 */
typedef struct {
    s32 id;
    s32 pad4;
    s32 pad8;
    u32 *list;
    u32 type;
    u8 available;
    u8 pad15[3];
} UnlockListEntry;
extern UnlockListEntry unlock_list_entries[];
extern s32 popup_seen_bits[];
extern u8 D_00142693 __attribute__((section(".data")));
extern s32 challenge_mode_active(void);
/* Recomputes the available flag of every entry in the table `unlock_list_entries`, up to the entry with
   id 0. By type it tests one bit of `popup_seen_bits`, all of a zero-ended list of bits, or challenge
   mode; challenge mode also passes types 0 and 1, and id 0x1C3 of the default type is always
   available. */
void phoenix_unlock_list_refresh(void) {
    s32 index = 0;
    s32 next_index;
    s32 j;
    s32 m;
    u32 bit;
    u32 x;
    s32 k;
    UnlockListEntry *entry;
    u32 y;
    s32 q;
    while (unlock_list_entries[index].id != 0) {
        switch (unlock_list_entries[index].type) {
        case 0:
            unlock_list_entries[index].available = challenge_mode_active() != 0
                || (y = (u32)unlock_list_entries[index].list, q = 1 << (y & 0x1F), popup_seen_bits[y >> 2] & q);
            next_index = index + 1;
            break;
        case 1:
            unlock_list_entries[index].available = 1;
            next_index = index + 1;
            j = 0;
            if (unlock_list_entries[index].list[0] != 0) {
                do {
                    unlock_list_entries[index].available = challenge_mode_active() != 0
                        || (unlock_list_entries[index].available != 0 && (x = unlock_list_entries[index].list[j], k = 1 << (x & 0x1F), popup_seen_bits[x >> 2] & k));
                    j++;
                } while (unlock_list_entries[index].list[j] != 0);
            }
            break;
        case 2:
            bit = (u32)unlock_list_entries[index].list;
            m = 1 << (bit & 0x1F);
            unlock_list_entries[index].available = (popup_seen_bits[bit >> 2] & m) != 0;
            next_index = index + 1;
            break;
        case 3:
            next_index = index + 1;
            /* BUG: the next line writes over this, so the byte has no effect. */
            unlock_list_entries[index].available = D_00142693 != 0;
            unlock_list_entries[index].available = challenge_mode_active();
            break;
        case 4:
        default:
            entry = &unlock_list_entries[index];
            if (entry->id == 0x1C3) {
                entry->available = 1;
                next_index = index + 1;
            } else {
                next_index = index + 1;
                entry->available = D_00142693 != 0;
                entry->available = challenge_mode_active();
            }
            break;
        }
        index = next_index;
    }
}
/* localdecomp:end func_L03_004896E0 */
