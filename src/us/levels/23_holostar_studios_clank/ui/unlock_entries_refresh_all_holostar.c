#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L23_00479CC0 */
extern struct UnlockEntriesAll unlock_entries_all_holostar_us[];
__asm__(".extern D_L23_002ED008, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks the table at `unlock_entries_all_holostar_us` and sets each entry's flag from the bit (or list of bits) it
 * names in the `popup_seen_bits_us` bit array, or from challenge_mode_active; kinds 3 and 4 use D_00142693. */
void unlock_entries_refresh_all_holostar_us(void) {
    int i;
    int j;
    for (i = 0; unlock_entries_all_holostar_us[i].id; i++) {
        switch (unlock_entries_all_holostar_us[i].kind) {
        case 0:
            unlock_entries_all_holostar_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[unlock_entries_all_holostar_us[i].bits >> 2] & (1 << (unlock_entries_all_holostar_us[i].bits & 0x1F)));
            break;
        case 1:
            unlock_entries_all_holostar_us[i].flag = 1;
            for (j = 0; ((unsigned *)unlock_entries_all_holostar_us[i].bits)[j]; j++) {
                unlock_entries_all_holostar_us[i].flag = challenge_mode_active() ||
                    (unlock_entries_all_holostar_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)unlock_entries_all_holostar_us[i].bits)[j] >> 2] & (1 << (((unsigned *)unlock_entries_all_holostar_us[i].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_entries_all_holostar_us[i].flag = (popup_seen_bits_us[unlock_entries_all_holostar_us[i].bits >> 2] & (1 << (unlock_entries_all_holostar_us[i].bits & 0x1F))) != 0;
            break;
        case 3:
            unlock_entries_all_holostar_us[i].flag = D_00142693[0] != 0;
            unlock_entries_all_holostar_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_entries_all_holostar_us[i].id == 0x1C3) unlock_entries_all_holostar_us[i].flag = 1;
            else {
                unlock_entries_all_holostar_us[i].flag = D_00142693[0] != 0;
                unlock_entries_all_holostar_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L23_00479CC0 */
