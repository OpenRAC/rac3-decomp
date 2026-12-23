#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/05_daxx/gameplay/unlock_entries_refresh_forced_daxx.h"

/* localdecomp:start func_L05_004972F8 */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 unlocked; u8 pad[3]; } E_4972F8;
extern E_4972F8 unlock_entries_forced[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 unlock_override_daxx;
__asm__(".extern D_001D9418_sda, 4");

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit (0, 2), all bits of a list (1), the byte D_00142693 (3), or always set. A
   non-zero `unlock_override_daxx` passes every test. */
void unlock_entries_refresh_forced_daxx(void) {
    s32 i = 0;
    s32 next;
    while (unlock_entries_forced[i].key != 0) {
        switch (unlock_entries_forced[i].mode) {
        case 1: {
            s32 j;
            unlock_entries_forced[i].unlocked = 1;
            next = i + 1;
            for (j = 0; unlock_entries_forced[i].c.list[j] != 0; j++) {
                u8 unlocked = 0;
                if ((unlock_entries_forced[i].unlocked && (popup_seen_bits[unlock_entries_forced[i].c.list[j] >> 2] & (1 << (unlock_entries_forced[i].c.list[j] & 31)))) || unlock_override_daxx) unlocked = 1;
                unlock_entries_forced[i].unlocked = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_4972F8 *entry = &unlock_entries_forced[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[unlock_entries_forced[i].c.bit >> 2] & (1 << (unlock_entries_forced[i].c.bit & 31))) || unlock_override_daxx) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_4972F8 *entry = &unlock_entries_forced[i];
            u8 unlocked = 0;
            if (D_00142693[0] || unlock_override_daxx) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            unlock_entries_forced[i].unlocked = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L05_004972F8 */
