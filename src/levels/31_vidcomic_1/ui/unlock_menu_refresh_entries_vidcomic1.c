#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_31.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L31_00468F20 */
typedef struct UnlockMenuEntryVidcomicOne {
    int key;
    int a4;
    int a8;
    unsigned bits;
    int kind;
    unsigned char unlocked;
} UnlockMenuEntryVidcomicOne;
extern UnlockMenuEntryVidcomicOne unlock_menu_entries[];
__asm__(".extern D_L31_002EBE18, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes the unlocked flag of each entry of a table ended by a zero first word. By kind: one
   progress bit (0), every bit of a list (1), one bit whatever the mode (2), otherwise the byte
   D_00142693 test, which is then overwritten by the challenge mode test; in kinds 0 and 1
   challenge mode unlocks too, and entry 0x1C3 is always unlocked in kind 4. */
void unlock_menu_refresh_entries_vidcomic1(void) {
    int i;
    int j;
    for (i = 0; unlock_menu_entries[i].key; i++) {
        switch (unlock_menu_entries[i].kind) {
        case 0:
            unlock_menu_entries[i].unlocked = challenge_mode_active() ||
                (popup_seen_bits[unlock_menu_entries[i].bits >> 2] & (1 << (unlock_menu_entries[i].bits & 0x1F)));
            break;
        case 1:
            unlock_menu_entries[i].unlocked = 1;
            for (j = 0; ((unsigned *)unlock_menu_entries[i].bits)[j]; j++) {
                unlock_menu_entries[i].unlocked = challenge_mode_active() ||
                    (unlock_menu_entries[i].unlocked &&
                     (popup_seen_bits[((unsigned *)unlock_menu_entries[i].bits)[j] >> 2] & (1 << (((unsigned *)unlock_menu_entries[i].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_menu_entries[i].unlocked = (popup_seen_bits[unlock_menu_entries[i].bits >> 2] & (1 << (unlock_menu_entries[i].bits & 0x1F))) != 0;
            break;
        case 3:
            unlock_menu_entries[i].unlocked = D_00142693[0] != 0;
            unlock_menu_entries[i].unlocked = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_menu_entries[i].key == 0x1C3) unlock_menu_entries[i].unlocked = 1;
            else {
                unlock_menu_entries[i].unlocked = D_00142693[0] != 0;
                unlock_menu_entries[i].unlocked = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L31_00468F20 */
