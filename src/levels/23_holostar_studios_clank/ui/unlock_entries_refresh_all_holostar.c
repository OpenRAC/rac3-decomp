#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
typedef struct UnlockEntryAll {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockEntryAll;

/* localdecomp:start func_L23_0047D4F0 */
extern UnlockEntryAll unlock_entries_all[];
__asm__(".extern D_L23_002ECFB8, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes the flag of every entry in the table at `unlock_entries_all` by its kind: a single bit or
   a list of bits in `popup_seen_bits`, or a value derived from `challenge_mode_active` (which also overrides
   the bit tests of kinds 0 and 1). Probably these are unlock flags. */
void unlock_entries_refresh_all_holostar(void) {
    int i;
    int j;
    for (i = 0; unlock_entries_all[i].a0; i++) {
        switch (unlock_entries_all[i].kind) {
        case 0:
            unlock_entries_all[i].flag = challenge_mode_active() ||
                (popup_seen_bits[unlock_entries_all[i].c >> 2] & (1 << (unlock_entries_all[i].c & 0x1F)));
            break;
        case 1:
            unlock_entries_all[i].flag = 1;
            for (j = 0; ((unsigned *)unlock_entries_all[i].c)[j]; j++) {
                unlock_entries_all[i].flag = challenge_mode_active() ||
                    (unlock_entries_all[i].flag &&
                     (popup_seen_bits[((unsigned *)unlock_entries_all[i].c)[j] >> 2] & (1 << (((unsigned *)unlock_entries_all[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_entries_all[i].flag = (popup_seen_bits[unlock_entries_all[i].c >> 2] & (1 << (unlock_entries_all[i].c & 0x1F))) != 0;
            break;
        case 3:
            unlock_entries_all[i].flag = D_00142693[0] != 0;
            unlock_entries_all[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_entries_all[i].a0 == 0x1C3) unlock_entries_all[i].flag = 1;
            else {
                unlock_entries_all[i].flag = D_00142693[0] != 0;
                unlock_entries_all[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L23_0047D4F0 */
