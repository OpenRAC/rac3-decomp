#include "common.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L34_00470F18 (src/levels/34_vidcomic_3/L34_00470F18.c) */
/* localdecomp:start func_L34_0046D940 */
typedef struct UnlockListEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockListEntry;
extern UnlockListEntry menu_rows_vidcomic3_us[];
__asm__(".extern D_L34_002EC7F8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks a table of entries and sets each entry's flag from its kind: a single flag bit, a list
 * where any bit is set, or a global condition, each also true when challenge mode is active. */
void menu_rows_refresh_unlocked_vidcomic3_us(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (menu_rows_vidcomic3_us[i].a0) {
        switch (menu_rows_vidcomic3_us[i].kind) {
        case 0:
            menu_rows_vidcomic3_us[i].flag = (popup_seen_bits_us[menu_rows_vidcomic3_us[i].c >> 2] & (1 << (menu_rows_vidcomic3_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            menu_rows_vidcomic3_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)menu_rows_vidcomic3_us[i].c)[j]; j++) {
                menu_rows_vidcomic3_us[i].flag = menu_rows_vidcomic3_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)menu_rows_vidcomic3_us[i].c)[j] >> 2] & (1 << (((unsigned *)menu_rows_vidcomic3_us[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            menu_rows_vidcomic3_us[i].flag = (popup_seen_bits_us[menu_rows_vidcomic3_us[i].c >> 2] & (1 << (menu_rows_vidcomic3_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            menu_rows_vidcomic3_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L34_0046D940 */
