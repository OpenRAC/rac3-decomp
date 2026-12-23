#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/level_08.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_0047F170 */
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

/* same shape as `menu_rows_refresh_unlocked_vidcomic4` (level 32) */
void menu_rows_refresh_unlocked_aquatos(void) {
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
/* localdecomp:end func_L08_0047F170 */
