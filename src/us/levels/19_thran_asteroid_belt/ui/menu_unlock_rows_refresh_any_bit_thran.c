#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L19_0048D6D0 */
typedef struct UnlockListEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockListEntry;
extern UnlockListEntry menu_unlock_any_rows_thran_us[];
__asm__(".extern D_L19_002EED18, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks a table of entries ending at a zero first field and sets each entry's flag from the game's
 * bit flags (one bit, any of a list of bits, or a byte), true also when challenge_mode_active
 * returns nonzero. */
void menu_rows_refresh_unlocks_any_thran_us(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (menu_unlock_any_rows_thran_us[i].a0) {
        switch (menu_unlock_any_rows_thran_us[i].kind) {
        case 0:
            menu_unlock_any_rows_thran_us[i].flag = (popup_seen_bits_us[menu_unlock_any_rows_thran_us[i].c >> 2] & (1 << (menu_unlock_any_rows_thran_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            menu_unlock_any_rows_thran_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)menu_unlock_any_rows_thran_us[i].c)[j]; j++) {
                menu_unlock_any_rows_thran_us[i].flag = menu_unlock_any_rows_thran_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)menu_unlock_any_rows_thran_us[i].c)[j] >> 2] & (1 << (((unsigned *)menu_unlock_any_rows_thran_us[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            menu_unlock_any_rows_thran_us[i].flag = (popup_seen_bits_us[menu_unlock_any_rows_thran_us[i].c >> 2] & (1 << (menu_unlock_any_rows_thran_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            menu_unlock_any_rows_thran_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L19_0048D6D0 */
