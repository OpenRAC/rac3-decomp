#include "common.h"
#include "names/us/levels/level_36.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L36_0046D8F8 */
extern struct UnlockListEntries unlock_list_entries_vidcomic_us[];
__asm__(".extern D_L36_002EC9F8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes the flag byte of every entry in a table, setting it from bits in a bit array (or
 * challenge_mode_active) according to the entry kind, with kind 1 scanning a list of bit indices. */
void unlock_list_refresh_flags_vidcomic_us(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (unlock_list_entries_vidcomic_us[i].id) {
        switch (unlock_list_entries_vidcomic_us[i].kind) {
        case 0:
            unlock_list_entries_vidcomic_us[i].flag = (popup_seen_bits_us[(u32)unlock_list_entries_vidcomic_us[i].bits >> 2] & (1 << ((u32)unlock_list_entries_vidcomic_us[i].bits & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            unlock_list_entries_vidcomic_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)unlock_list_entries_vidcomic_us[i].bits)[j]; j++) {
                unlock_list_entries_vidcomic_us[i].flag = unlock_list_entries_vidcomic_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)unlock_list_entries_vidcomic_us[i].bits)[j] >> 2] & (1 << (((unsigned *)unlock_list_entries_vidcomic_us[i].bits)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            unlock_list_entries_vidcomic_us[i].flag = (popup_seen_bits_us[(u32)unlock_list_entries_vidcomic_us[i].bits >> 2] & (1 << ((u32)unlock_list_entries_vidcomic_us[i].bits & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            unlock_list_entries_vidcomic_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L36_0046D8F8 */
