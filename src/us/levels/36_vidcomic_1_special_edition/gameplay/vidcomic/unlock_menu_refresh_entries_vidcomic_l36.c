#include "common.h"
#include "names/us/levels/level_36.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L36_0046C7C8 */
extern struct UnlockMenuEntries unlock_menu_entries_vidcomic_us_l36[];
__asm__(".extern D_L36_002EC568, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks a table of entries and sets each entry's flag from a global bit array: a single bit, all
 * bits of a list, one bit alone, or a fixed flag, ORed with challenge_mode_active. */
void unlock_menu_refresh_flags_vidcomic_us(void) {
    int i;
    int j;
    for (i = 0; unlock_menu_entries_vidcomic_us_l36[i].title_text; i++) {
        switch (unlock_menu_entries_vidcomic_us_l36[i].kind) {
        case 0:
            unlock_menu_entries_vidcomic_us_l36[i].unlocked = challenge_mode_active() ||
                (popup_seen_bits_us[unlock_menu_entries_vidcomic_us_l36[i].data >> 2] & (1 << (unlock_menu_entries_vidcomic_us_l36[i].data & 0x1F)));
            break;
        case 1:
            unlock_menu_entries_vidcomic_us_l36[i].unlocked = 1;
            for (j = 0; ((unsigned *)unlock_menu_entries_vidcomic_us_l36[i].data)[j]; j++) {
                unlock_menu_entries_vidcomic_us_l36[i].unlocked = challenge_mode_active() ||
                    (unlock_menu_entries_vidcomic_us_l36[i].unlocked &&
                     (popup_seen_bits_us[((unsigned *)unlock_menu_entries_vidcomic_us_l36[i].data)[j] >> 2] & (1 << (((unsigned *)unlock_menu_entries_vidcomic_us_l36[i].data)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_menu_entries_vidcomic_us_l36[i].unlocked = (popup_seen_bits_us[unlock_menu_entries_vidcomic_us_l36[i].data >> 2] & (1 << (unlock_menu_entries_vidcomic_us_l36[i].data & 0x1F))) != 0;
            break;
        case 3:
            unlock_menu_entries_vidcomic_us_l36[i].unlocked = D_00142693[0] != 0;
            unlock_menu_entries_vidcomic_us_l36[i].unlocked = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_menu_entries_vidcomic_us_l36[i].title_text == 0x1C3) unlock_menu_entries_vidcomic_us_l36[i].unlocked = 1;
            else {
                unlock_menu_entries_vidcomic_us_l36[i].unlocked = D_00142693[0] != 0;
                unlock_menu_entries_vidcomic_us_l36[i].unlocked = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L36_0046C7C8 */
