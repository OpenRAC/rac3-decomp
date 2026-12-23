#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_34.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L34_0046FDE8 */
typedef struct UnlockMenuEntryVidcomic3 {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockMenuEntryVidcomic3;
extern UnlockMenuEntryVidcomic3 unlock_menu_entries[];
__asm__(".extern D_L34_002EC318, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By kind: a
   progress bit (0 also passes in challenge mode, 2 does not), all bits of a list (1), or
   challenge mode alone, except that entry 0x1C3 is always unlocked in the default kind. */
void unlock_menu_refresh_entries_vidcomic_3(void) {
    int i;
    int j;
    for (i = 0; unlock_menu_entries[i].a0; i++) {
        switch (unlock_menu_entries[i].kind) {
        case 0:
            unlock_menu_entries[i].flag = challenge_mode_active() ||
                (popup_seen_bits[unlock_menu_entries[i].c >> 2] & (1 << (unlock_menu_entries[i].c & 0x1F)));
            break;
        case 1:
            unlock_menu_entries[i].flag = 1;
            for (j = 0; ((unsigned *)unlock_menu_entries[i].c)[j]; j++) {
                unlock_menu_entries[i].flag = challenge_mode_active() ||
                    (unlock_menu_entries[i].flag &&
                     (popup_seen_bits[((unsigned *)unlock_menu_entries[i].c)[j] >> 2] & (1 << (((unsigned *)unlock_menu_entries[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_menu_entries[i].flag = (popup_seen_bits[unlock_menu_entries[i].c >> 2] & (1 << (unlock_menu_entries[i].c & 0x1F))) != 0;
            break;
        case 3:
            unlock_menu_entries[i].flag = D_00142693[0] != 0;
            unlock_menu_entries[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_menu_entries[i].a0 == 0x1C3) unlock_menu_entries[i].flag = 1;
            else {
                unlock_menu_entries[i].flag = D_00142693[0] != 0;
                unlock_menu_entries[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L34_0046FDE8 */
