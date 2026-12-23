#include "common.h"
#include "names/us/levels/level_29.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L29_004A7118 (src/levels/29_tyhrranosis_ranger_missions/L29_004A7118.c) */
/* localdecomp:start func_L29_004A35B8 */
typedef struct UnlockMenuEntryRangerMissions {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockMenuEntryRangerMissions;
extern UnlockMenuEntryRangerMissions unlock_menu_entries_ranger_missions_us[];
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
    for (i = 0; unlock_menu_entries_ranger_missions_us[i].a0; i++) {
        switch (unlock_menu_entries_ranger_missions_us[i].kind) {
        case 0:
            unlock_menu_entries_ranger_missions_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[unlock_menu_entries_ranger_missions_us[i].c >> 2] & (1 << (unlock_menu_entries_ranger_missions_us[i].c & 0x1F)));
            break;
        case 1:
            unlock_menu_entries_ranger_missions_us[i].flag = 1;
            for (j = 0; ((unsigned *)unlock_menu_entries_ranger_missions_us[i].c)[j]; j++) {
                unlock_menu_entries_ranger_missions_us[i].flag = challenge_mode_active() ||
                    (unlock_menu_entries_ranger_missions_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)unlock_menu_entries_ranger_missions_us[i].c)[j] >> 2] & (1 << (((unsigned *)unlock_menu_entries_ranger_missions_us[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_menu_entries_ranger_missions_us[i].flag = (popup_seen_bits_us[unlock_menu_entries_ranger_missions_us[i].c >> 2] & (1 << (unlock_menu_entries_ranger_missions_us[i].c & 0x1F))) != 0;
            break;
        case 3:
            unlock_menu_entries_ranger_missions_us[i].flag = D_00142693[0] != 0;
            unlock_menu_entries_ranger_missions_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_menu_entries_ranger_missions_us[i].a0 == 0x1C3) unlock_menu_entries_ranger_missions_us[i].flag = 1;
            else {
                unlock_menu_entries_ranger_missions_us[i].flag = D_00142693[0] != 0;
                unlock_menu_entries_ranger_missions_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L29_004A35B8 */
