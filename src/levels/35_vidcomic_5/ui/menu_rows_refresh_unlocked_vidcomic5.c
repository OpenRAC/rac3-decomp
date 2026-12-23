#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_35.h"
#include "names/levels/level_32.h"
#include "names/levels/level_34.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L35_0046B230 */
/* same code as `menu_rows_refresh_unlocked_vidcomic4` (level 32, `menu_rows_refresh_unlocked_vidcomic3` in level 34) */
typedef struct MenuUnlockRow {
    s32 a0;
    s32 a4;
    s32 a8;
    u32 c;
    s32 kind;
    u8 flag;
} MenuUnlockRow;
extern MenuUnlockRow menu_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
s32 challenge_mode_active(void);

/* Refreshes the flag of each entry in the table (probably which menu entries are unlocked): set
   by one bit of `popup_seen_bits`, any bit of a list, D_00142693, or challenge mode, according to the
   entry's kind. */
void menu_rows_refresh_unlocked_vidcomic5(void) {
    s32 i;
    s32 j;
    for (i = 0; menu_rows[i].a0 != 0; i++) {
        switch (menu_rows[i].kind) {
        case 0:
            menu_rows[i].flag = (popup_seen_bits[menu_rows[i].c >> 2] & (1 << (menu_rows[i].c & 0x1F))) || challenge_mode_active();
            break;
        case 1:
            menu_rows[i].flag = 0;
            for (j = 0; ((u32 *)menu_rows[i].c)[j] != 0; j++) {
                menu_rows[i].flag = menu_rows[i].flag ||
                    (popup_seen_bits[((u32 *)menu_rows[i].c)[j] >> 2] & (1 << (((u32 *)menu_rows[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            break;
        case 2:
            menu_rows[i].flag = (popup_seen_bits[menu_rows[i].c >> 2] & (1 << (menu_rows[i].c & 0x1F))) || challenge_mode_active();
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
/* localdecomp:end func_L35_0046B230 */
