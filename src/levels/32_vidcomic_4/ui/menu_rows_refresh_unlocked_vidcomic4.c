#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_32.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L32_00473368 */
extern struct MenuRows menu_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
s32 challenge_mode_active(void);

/* Sets the available flag of every entry in the table at `menu_rows`: true when its unlock
   bit (or any bit of its list) or flag is set, or in challenge mode. */
void menu_rows_refresh_unlocked_vidcomic4(void) {
    s32 i;
    s32 j;
    for (i = 0; menu_rows[i].unk_00 != 0; i++) {
        switch (menu_rows[i].kind) {
        case 0:
            menu_rows[i].flag = (popup_seen_bits[menu_rows[i].unk_0C >> 2] & (1 << (menu_rows[i].unk_0C & 0x1F))) || challenge_mode_active();
            break;
        case 1:
            menu_rows[i].flag = 0;
            for (j = 0; ((u32 *)menu_rows[i].unk_0C)[j] != 0; j++) {
                menu_rows[i].flag = menu_rows[i].flag ||
                    (popup_seen_bits[((u32 *)menu_rows[i].unk_0C)[j] >> 2] & (1 << (((u32 *)menu_rows[i].unk_0C)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            break;
        case 2:
            menu_rows[i].flag = (popup_seen_bits[menu_rows[i].unk_0C >> 2] & (1 << (menu_rows[i].unk_0C & 0x1F))) || challenge_mode_active();
            break;
        case 3:
            menu_rows[i].flag = D_00142693[0] || challenge_mode_active();
            break;
        case 4:
        default:
            menu_rows[i].flag = D_00142693[0] || challenge_mode_active();
            break;
        }
    }
}
/* localdecomp:end func_L32_00473368 */
