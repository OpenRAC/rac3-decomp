#include "common.h"
#include "names/us/levels/level_29.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L29_004A35B8 */
extern struct UnlockMenuEntriesRangerMissions unlock_menu_entries_ranger_missions_us[];
__asm__(".extern D_L29_002EBFE8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks the table at `unlock_menu_entries_ranger_missions_us` and sets each entry's flag from the bit (or list of bits) it
 * names in the `popup_seen_bits_us` bit array, or from challenge_mode_active; kinds 3 and 4 use D_00142693. */
void unlock_menu_refresh_entries_ranger_missions_us(void) {
    int i;
    int j;
    for (i = 0; unlock_menu_entries_ranger_missions_us[i].unk_00; i++) {
        switch (unlock_menu_entries_ranger_missions_us[i].kind) {
        case 0:
            unlock_menu_entries_ranger_missions_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[unlock_menu_entries_ranger_missions_us[i].unk_0C >> 2] & (1 << (unlock_menu_entries_ranger_missions_us[i].unk_0C & 0x1F)));
            break;
        case 1:
            unlock_menu_entries_ranger_missions_us[i].flag = 1;
            for (j = 0; ((unsigned *)unlock_menu_entries_ranger_missions_us[i].unk_0C)[j]; j++) {
                unlock_menu_entries_ranger_missions_us[i].flag = challenge_mode_active() ||
                    (unlock_menu_entries_ranger_missions_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)unlock_menu_entries_ranger_missions_us[i].unk_0C)[j] >> 2] & (1 << (((unsigned *)unlock_menu_entries_ranger_missions_us[i].unk_0C)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_menu_entries_ranger_missions_us[i].flag = (popup_seen_bits_us[unlock_menu_entries_ranger_missions_us[i].unk_0C >> 2] & (1 << (unlock_menu_entries_ranger_missions_us[i].unk_0C & 0x1F))) != 0;
            break;
        case 3:
            unlock_menu_entries_ranger_missions_us[i].flag = D_00142693[0] != 0;
            unlock_menu_entries_ranger_missions_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_menu_entries_ranger_missions_us[i].unk_00 == 0x1C3) unlock_menu_entries_ranger_missions_us[i].flag = 1;
            else {
                unlock_menu_entries_ranger_missions_us[i].flag = D_00142693[0] != 0;
                unlock_menu_entries_ranger_missions_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L29_004A35B8 */
