#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L34_00470F18 (src/levels/34_vidcomic_3/L34_00470F18.c) */
/* localdecomp:start func_L01_004994A8 */
typedef struct UnlockListEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockListEntry;
extern UnlockListEntry menu_1c3_rows_us[];
__asm__(".extern D_L01_002EC3B8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks the table `menu_1c3_rows_us` and sets each entry's flag from a bit (or a list of bits) in a
 * global bitset, or from a global byte, ORed with challenge_mode_active. */
void menu_1c3_refresh_rows(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (menu_1c3_rows_us[i].a0) {
        switch (menu_1c3_rows_us[i].kind) {
        case 0:
            menu_1c3_rows_us[i].flag = (popup_seen_bits_us[menu_1c3_rows_us[i].c >> 2] & (1 << (menu_1c3_rows_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            menu_1c3_rows_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)menu_1c3_rows_us[i].c)[j]; j++) {
                menu_1c3_rows_us[i].flag = menu_1c3_rows_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)menu_1c3_rows_us[i].c)[j] >> 2] & (1 << (((unsigned *)menu_1c3_rows_us[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            menu_1c3_rows_us[i].flag = (popup_seen_bits_us[menu_1c3_rows_us[i].c >> 2] & (1 << (menu_1c3_rows_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            menu_1c3_rows_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L01_004994A8 */
