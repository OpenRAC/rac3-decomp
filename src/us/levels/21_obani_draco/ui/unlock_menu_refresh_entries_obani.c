#include "common.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L21_0046F2E8 */
typedef struct UnlockMenuEntryVidcomic {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockMenuEntryVidcomic;
extern UnlockMenuEntryVidcomic unlock_menu_entries_obani_us[];
__asm__(".extern D_L21_002F4A48, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks the table at `unlock_menu_entries_obani_us` until an entry with a0 of 0 and sets each entry's flag by its
 * kind, from the bit set at `popup_seen_bits_us` (single bit or all of a list) or from challenge_mode_active. */
void unlock_menu_refresh_entries_obani_us(void) {
    int i;
    int j;
    for (i = 0; unlock_menu_entries_obani_us[i].a0; i++) {
        switch (unlock_menu_entries_obani_us[i].kind) {
        case 0:
            unlock_menu_entries_obani_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[unlock_menu_entries_obani_us[i].c >> 2] & (1 << (unlock_menu_entries_obani_us[i].c & 0x1F)));
            break;
        case 1:
            unlock_menu_entries_obani_us[i].flag = 1;
            for (j = 0; ((unsigned *)unlock_menu_entries_obani_us[i].c)[j]; j++) {
                unlock_menu_entries_obani_us[i].flag = challenge_mode_active() ||
                    (unlock_menu_entries_obani_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)unlock_menu_entries_obani_us[i].c)[j] >> 2] & (1 << (((unsigned *)unlock_menu_entries_obani_us[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_menu_entries_obani_us[i].flag = (popup_seen_bits_us[unlock_menu_entries_obani_us[i].c >> 2] & (1 << (unlock_menu_entries_obani_us[i].c & 0x1F))) != 0;
            break;
        case 3:
            unlock_menu_entries_obani_us[i].flag = D_00142693[0] != 0;
            unlock_menu_entries_obani_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_menu_entries_obani_us[i].a0 == 0x1C3) unlock_menu_entries_obani_us[i].flag = 1;
            else {
                unlock_menu_entries_obani_us[i].flag = D_00142693[0] != 0;
                unlock_menu_entries_obani_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L21_0046F2E8 */
