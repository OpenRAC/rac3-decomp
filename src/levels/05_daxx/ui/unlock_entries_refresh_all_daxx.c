#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L05_004950C0 */
typedef struct UnlockEntryAll {
    int key;
    int a4;
    int a8;
    unsigned bits;
    int mode;
    unsigned char unlocked;
} UnlockEntryAll;
extern UnlockEntryAll unlock_entries_all[];
__asm__(".extern D_L05_002EE978, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit (mode 0 also passes in challenge mode, 2 does not), all bits of a list (1), or
   challenge mode alone, except that entry 0x1C3 is always set. */
void unlock_entries_refresh_all_daxx(void) {
    int i;
    int j;
    for (i = 0; unlock_entries_all[i].key; i++) {
        switch (unlock_entries_all[i].mode) {
        case 0:
            unlock_entries_all[i].unlocked = challenge_mode_active() ||
                (popup_seen_bits[unlock_entries_all[i].bits >> 2] & (1 << (unlock_entries_all[i].bits & 0x1F)));
            break;
        case 1:
            unlock_entries_all[i].unlocked = 1;
            for (j = 0; ((unsigned *)unlock_entries_all[i].bits)[j]; j++) {
                unlock_entries_all[i].unlocked = challenge_mode_active() ||
                    (unlock_entries_all[i].unlocked &&
                     (popup_seen_bits[((unsigned *)unlock_entries_all[i].bits)[j] >> 2] & (1 << (((unsigned *)unlock_entries_all[i].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_entries_all[i].unlocked = (popup_seen_bits[unlock_entries_all[i].bits >> 2] & (1 << (unlock_entries_all[i].bits & 0x1F))) != 0;
            break;
        case 3:
            /* Overwritten by the next line, so this byte has no effect here. */
            unlock_entries_all[i].unlocked = D_00142693[0] != 0;
            unlock_entries_all[i].unlocked = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_entries_all[i].key == 0x1C3) unlock_entries_all[i].unlocked = 1;
            else {
                unlock_entries_all[i].unlocked = D_00142693[0] != 0;
                unlock_entries_all[i].unlocked = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L05_004950C0 */
