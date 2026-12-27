#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L19_00490538 */
extern struct MenuUnlockRows menu_unlock_rows[];
__asm__(".extern D_L19_002EE8B8, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By kind: one
   progress bit or challenge mode (0), all bits of a list or challenge mode (1), one progress bit
   alone (2), or challenge mode alone, except that entry 0x1C3 is always set in the default kind. */
void menu_unlock_rows_refresh_thran(void) {
    int i;
    int j;
    for (i = 0; menu_unlock_rows[i].key; i++) {
        switch (menu_unlock_rows[i].kind) {
        case 0:
            menu_unlock_rows[i].flag = challenge_mode_active() ||
                (popup_seen_bits[(u32)menu_unlock_rows[i].bits >> 2] & (1 << ((u32)menu_unlock_rows[i].bits & 0x1F)));
            break;
        case 1:
            menu_unlock_rows[i].flag = 1;
            for (j = 0; ((unsigned *)menu_unlock_rows[i].bits)[j]; j++) {
                menu_unlock_rows[i].flag = challenge_mode_active() ||
                    (menu_unlock_rows[i].flag &&
                     (popup_seen_bits[((unsigned *)menu_unlock_rows[i].bits)[j] >> 2] & (1 << (((unsigned *)menu_unlock_rows[i].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            menu_unlock_rows[i].flag = (popup_seen_bits[(u32)menu_unlock_rows[i].bits >> 2] & (1 << ((u32)menu_unlock_rows[i].bits & 0x1F))) != 0;
            break;
        case 3:
            /* This value is overwritten straight away by the challenge mode test. */
            menu_unlock_rows[i].flag = D_00142693[0] != 0;
            menu_unlock_rows[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (menu_unlock_rows[i].key == 0x1C3) menu_unlock_rows[i].flag = 1;
            else {
                menu_unlock_rows[i].flag = D_00142693[0] != 0;
                menu_unlock_rows[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L19_00490538 */
