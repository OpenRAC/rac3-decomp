#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L08_0047F170 (src/levels/08_aquatos/L08_0047F170.c) */
/* localdecomp:start func_L08_0047B448 */
typedef struct MenuUnlockRow {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} MenuUnlockRow;
extern MenuUnlockRow menu_rows_aquatos_us[];
__asm__(".extern D_L08_002EBB78, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks the `menu_rows_aquatos_us` table and sets each row's flag from a bit (or any of a list of bits) in
 * `popup_seen_bits_us`, from D_00142693, or when challenge_mode_active returns true. */
void menu_rows_refresh_unlocked_aquatos_us(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (menu_rows_aquatos_us[i].a0) {
        switch (menu_rows_aquatos_us[i].kind) {
        case 0:
            menu_rows_aquatos_us[i].flag = (popup_seen_bits_us[menu_rows_aquatos_us[i].c >> 2] & (1 << (menu_rows_aquatos_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            menu_rows_aquatos_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)menu_rows_aquatos_us[i].c)[j]; j++) {
                menu_rows_aquatos_us[i].flag = menu_rows_aquatos_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)menu_rows_aquatos_us[i].c)[j] >> 2] & (1 << (((unsigned *)menu_rows_aquatos_us[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            menu_rows_aquatos_us[i].flag = (popup_seen_bits_us[menu_rows_aquatos_us[i].c >> 2] & (1 << (menu_rows_aquatos_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            menu_rows_aquatos_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L08_0047B448 */
