#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/02_florana/gameplay/florana_unlock_list_refresh_override.h"

/* localdecomp:start func_L02_00474518 */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } bits; s32 mode; u8 unlocked; u8 pad[3]; } E_474518;
extern E_474518 unlock_list_entries_override[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 unlock_override_mylon;
__asm__(".extern D_001D9398_sda, 4");

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit, all bits of a list, the byte D_00142693, or always set; `unlock_override_mylon` nonzero sets
   it regardless. */
void florana_unlock_list_refresh_override(void) {
    s32 i = 0;
    s32 next;
    while (unlock_list_entries_override[i].key != 0) {
        switch (unlock_list_entries_override[i].mode) {
        case 1: {
            s32 j;
            unlock_list_entries_override[i].unlocked = 1;
            next = i + 1;
            for (j = 0; unlock_list_entries_override[i].bits.list[j] != 0; j++) {
                u8 unlocked = 0;
                if ((unlock_list_entries_override[i].unlocked && (popup_seen_bits[unlock_list_entries_override[i].bits.list[j] >> 2] & (1 << (unlock_list_entries_override[i].bits.list[j] & 31)))) || unlock_override_mylon) unlocked = 1;
                unlock_list_entries_override[i].unlocked = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_474518 *entry = &unlock_list_entries_override[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[unlock_list_entries_override[i].bits.bit >> 2] & (1 << (unlock_list_entries_override[i].bits.bit & 31))) || unlock_override_mylon) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_474518 *entry = &unlock_list_entries_override[i];
            u8 unlocked = 0;
            if (D_00142693[0] || unlock_override_mylon) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            unlock_list_entries_override[i].unlocked = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L02_00474518 */
