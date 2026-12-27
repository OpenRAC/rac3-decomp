#include "common.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L35_00467D98 */
typedef struct MenuUnlockRow {
    int unk_00;
    int unk_04;
    int unk_08;
    unsigned c;
    int kind;
    unsigned char flag;
} MenuUnlockRow;
extern MenuUnlockRow menu_rows_vidcomic5_us[];
__asm__(".extern D_L35_002EC8B8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks a table until a zero entry and sets each entry's flag byte from its kind: tests one or any
 * bits in a global bitset or a fixed byte, and also sets it when challenge_mode_active is true. */
void menu_rows_refresh_unlocked_vidcomic5_us(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (menu_rows_vidcomic5_us[i].unk_00) {
        switch (menu_rows_vidcomic5_us[i].kind) {
        case 0:
            menu_rows_vidcomic5_us[i].flag = (popup_seen_bits_us[menu_rows_vidcomic5_us[i].c >> 2] & (1 << (menu_rows_vidcomic5_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            menu_rows_vidcomic5_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)menu_rows_vidcomic5_us[i].c)[j]; j++) {
                menu_rows_vidcomic5_us[i].flag = menu_rows_vidcomic5_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)menu_rows_vidcomic5_us[i].c)[j] >> 2] & (1 << (((unsigned *)menu_rows_vidcomic5_us[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            menu_rows_vidcomic5_us[i].flag = (popup_seen_bits_us[menu_rows_vidcomic5_us[i].c >> 2] & (1 << (menu_rows_vidcomic5_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            menu_rows_vidcomic5_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L35_00467D98 */
