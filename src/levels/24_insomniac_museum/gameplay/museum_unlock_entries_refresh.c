#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_00480DB0 */
typedef struct MuseumUnlockEntryUs {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} MuseumUnlockEntryUs;
extern MuseumUnlockEntryUs museum_unlock_entries[];
__asm__(".extern D_L24_002E9DD8, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By kind: a
   progress bit (0 also passes in challenge mode, 2 does not), all bits of a list (1), or
   challenge mode alone, except that entry 0x1C3 is always set. */
void museum_unlock_entries_refresh(void) {
    int i;
    int j;
    for (i = 0; museum_unlock_entries[i].a0; i++) {
        switch (museum_unlock_entries[i].kind) {
        case 0:
            museum_unlock_entries[i].flag = challenge_mode_active() ||
                (popup_seen_bits[museum_unlock_entries[i].c >> 2] & (1 << (museum_unlock_entries[i].c & 0x1F)));
            break;
        case 1:
            museum_unlock_entries[i].flag = 1;
            for (j = 0; ((unsigned *)museum_unlock_entries[i].c)[j]; j++) {
                museum_unlock_entries[i].flag = challenge_mode_active() ||
                    (museum_unlock_entries[i].flag &&
                     (popup_seen_bits[((unsigned *)museum_unlock_entries[i].c)[j] >> 2] & (1 << (((unsigned *)museum_unlock_entries[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            museum_unlock_entries[i].flag = (popup_seen_bits[museum_unlock_entries[i].c >> 2] & (1 << (museum_unlock_entries[i].c & 0x1F))) != 0;
            break;
        case 3:
            museum_unlock_entries[i].flag = D_00142693[0] != 0;
            museum_unlock_entries[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (museum_unlock_entries[i].a0 == 0x1C3) museum_unlock_entries[i].flag = 1;
            else {
                museum_unlock_entries[i].flag = D_00142693[0] != 0;
                museum_unlock_entries[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L24_00480DB0 */
