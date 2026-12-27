#include "common.h"
#include "names/levels/data_09.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/variants/levels/09_tyhrranosis/ui/menu_1c3_refresh_rows_tyhrranosis.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L09_004B6B18 */
extern struct Menu1c3Rows menu_1c3_rows[];
__asm__(".extern D_L09_002ECC08, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Like `unlock_menu_refresh_entries_tyhrranosis` for a second table: each record's flag is set from one progress bit,
   from any of a list of bits, or from a global byte, and challenge mode always sets it. */
void menu_1c3_refresh_rows_tyhrranosis(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (menu_1c3_rows[i].label_id) {
        switch (menu_1c3_rows[i].kind) {
        case 0:
            menu_1c3_rows[i].flag = (popup_seen_bits[menu_1c3_rows[i].bit >> 2] & (1 << (menu_1c3_rows[i].bit & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            menu_1c3_rows[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)menu_1c3_rows[i].bit)[j]; j++) {
                menu_1c3_rows[i].flag = menu_1c3_rows[i].flag ||
                    (popup_seen_bits[((unsigned *)menu_1c3_rows[i].bit)[j] >> 2] & (1 << (((unsigned *)menu_1c3_rows[i].bit)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            menu_1c3_rows[i].flag = (popup_seen_bits[menu_1c3_rows[i].bit >> 2] & (1 << (menu_1c3_rows[i].bit & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            menu_1c3_rows[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L09_004B6B18 */
