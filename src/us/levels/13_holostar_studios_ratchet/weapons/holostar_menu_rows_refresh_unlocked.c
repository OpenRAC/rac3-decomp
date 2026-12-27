#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/globals_weapons.h"

/* localdecomp:start func_L13_004780D0 */
extern struct UnlockMenuRows unlock_menu_rows_holostar_us[];
__asm__(".extern D_L13_002EA808, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks a table of entries until a null one and sets each entry's flag from a bit (or list of bits)
 * in the global flag array, or from challenge_mode_active; some kinds ignore the bits and use only
 * the mode. */
void unlock_menu_refresh_entries_us(void) {
    int i;
    int j;
    for (i = 0; unlock_menu_rows_holostar_us[i].unk_00; i++) {
        switch (unlock_menu_rows_holostar_us[i].kind) {
        case 0:
            unlock_menu_rows_holostar_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[unlock_menu_rows_holostar_us[i].unk_0C >> 2] & (1 << (unlock_menu_rows_holostar_us[i].unk_0C & 0x1F)));
            break;
        case 1:
            unlock_menu_rows_holostar_us[i].flag = 1;
            for (j = 0; ((unsigned *)unlock_menu_rows_holostar_us[i].unk_0C)[j]; j++) {
                unlock_menu_rows_holostar_us[i].flag = challenge_mode_active() ||
                    (unlock_menu_rows_holostar_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)unlock_menu_rows_holostar_us[i].unk_0C)[j] >> 2] & (1 << (((unsigned *)unlock_menu_rows_holostar_us[i].unk_0C)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_menu_rows_holostar_us[i].flag = (popup_seen_bits_us[unlock_menu_rows_holostar_us[i].unk_0C >> 2] & (1 << (unlock_menu_rows_holostar_us[i].unk_0C & 0x1F))) != 0;
            break;
        case 3:
            unlock_menu_rows_holostar_us[i].flag = D_00142693[0] != 0;
            unlock_menu_rows_holostar_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_menu_rows_holostar_us[i].unk_00 == 0x1C3) unlock_menu_rows_holostar_us[i].flag = 1;
            else {
                unlock_menu_rows_holostar_us[i].flag = D_00142693[0] != 0;
                unlock_menu_rows_holostar_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L13_004780D0 */
