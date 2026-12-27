#include "common.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L11_0046F138 */
extern struct PopupUnlockListAny popup_unlock_list_any_obani_moons_us[];
__asm__(".extern D_L11_002EF238, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks a table of entries (until a zero first field) and sets each entry's flag byte from game
 * flag bits (a single bit, or any of a list of bits), or from a global byte, or when
 * challenge_mode_active is set. */
void popup_unlock_list_refresh_any_obani_moons_us(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (popup_unlock_list_any_obani_moons_us[i].key) {
        switch (popup_unlock_list_any_obani_moons_us[i].kind) {
        case 0:
            popup_unlock_list_any_obani_moons_us[i].flag = (popup_seen_bits_us[(u32)popup_unlock_list_any_obani_moons_us[i].bit >> 2] & (1 << ((u32)popup_unlock_list_any_obani_moons_us[i].bit & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            popup_unlock_list_any_obani_moons_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)popup_unlock_list_any_obani_moons_us[i].bit)[j]; j++) {
                popup_unlock_list_any_obani_moons_us[i].flag = popup_unlock_list_any_obani_moons_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)popup_unlock_list_any_obani_moons_us[i].bit)[j] >> 2] & (1 << (((unsigned *)popup_unlock_list_any_obani_moons_us[i].bit)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            popup_unlock_list_any_obani_moons_us[i].flag = (popup_seen_bits_us[(u32)popup_unlock_list_any_obani_moons_us[i].bit >> 2] & (1 << ((u32)popup_unlock_list_any_obani_moons_us[i].bit & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            popup_unlock_list_any_obani_moons_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L11_0046F138 */
