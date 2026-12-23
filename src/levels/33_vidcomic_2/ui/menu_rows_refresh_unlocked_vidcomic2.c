#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_33.h"
#include "names/levels/level_32.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L33_0046B9B0 */
/* same code as `menu_rows_refresh_unlocked_vidcomic4` (level 32) */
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

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit, any bit of a list, or the byte D_00142693; challenge mode always sets it. */
void menu_rows_refresh_unlocked_vidcomic2(void) {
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
/* localdecomp:end func_L33_0046B9B0 */
