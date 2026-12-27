#include "common.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L14_00482B50 */
extern struct PopupUnlockList popup_unlock_list_koros_us[];
__asm__(".extern D_L14_002EDC68, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes a table of flags: for each entry, sets its flag from a bit (or all bits of a list) in
 * the global flag array, or from challenge_mode_active, depending on the entry kind. */
void popup_unlock_list_refresh_koros_us(void) {
    int i;
    int j;
    for (i = 0; popup_unlock_list_koros_us[i].key; i++) {
        switch (popup_unlock_list_koros_us[i].kind) {
        case 0:
            popup_unlock_list_koros_us[i].unlocked = challenge_mode_active() ||
                (popup_seen_bits_us[popup_unlock_list_koros_us[i].bits >> 2] & (1 << (popup_unlock_list_koros_us[i].bits & 0x1F)));
            break;
        case 1:
            popup_unlock_list_koros_us[i].unlocked = 1;
            for (j = 0; ((unsigned *)popup_unlock_list_koros_us[i].bits)[j]; j++) {
                popup_unlock_list_koros_us[i].unlocked = challenge_mode_active() ||
                    (popup_unlock_list_koros_us[i].unlocked &&
                     (popup_seen_bits_us[((unsigned *)popup_unlock_list_koros_us[i].bits)[j] >> 2] & (1 << (((unsigned *)popup_unlock_list_koros_us[i].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            popup_unlock_list_koros_us[i].unlocked = (popup_seen_bits_us[popup_unlock_list_koros_us[i].bits >> 2] & (1 << (popup_unlock_list_koros_us[i].bits & 0x1F))) != 0;
            break;
        case 3:
            /* BUG: the next line writes over this, so the byte has no effect, here and below. */
            popup_unlock_list_koros_us[i].unlocked = D_00142693[0] != 0;
            popup_unlock_list_koros_us[i].unlocked = challenge_mode_active();
            break;
        case 4:
        default:
            if (popup_unlock_list_koros_us[i].key == 0x1C3) popup_unlock_list_koros_us[i].unlocked = 1;
            else {
                popup_unlock_list_koros_us[i].unlocked = D_00142693[0] != 0;
                popup_unlock_list_koros_us[i].unlocked = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L14_00482B50 */
