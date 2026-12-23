#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L04_004A8A00 */
typedef struct UnlockListEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockListEntry;
extern UnlockListEntry menu_1c3_rows_marcadia_us[];
__asm__(".extern D_L04_002ECC38, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Recomputes the flag byte of each entry of a table (until a zero id) by its kind: set when any of
 * its listed bits is set in the global bit array, or a global byte is set, or challenge_mode_active
 * is true. */
void menu_1c3_refresh_rows_marcadia_us(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (menu_1c3_rows_marcadia_us[i].a0) {
        switch (menu_1c3_rows_marcadia_us[i].kind) {
        case 0:
            menu_1c3_rows_marcadia_us[i].flag = (popup_seen_bits_us[menu_1c3_rows_marcadia_us[i].c >> 2] & (1 << (menu_1c3_rows_marcadia_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            menu_1c3_rows_marcadia_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)menu_1c3_rows_marcadia_us[i].c)[j]; j++) {
                menu_1c3_rows_marcadia_us[i].flag = menu_1c3_rows_marcadia_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)menu_1c3_rows_marcadia_us[i].c)[j] >> 2] & (1 << (((unsigned *)menu_1c3_rows_marcadia_us[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            menu_1c3_rows_marcadia_us[i].flag = (popup_seen_bits_us[menu_1c3_rows_marcadia_us[i].c >> 2] & (1 << (menu_1c3_rows_marcadia_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            menu_1c3_rows_marcadia_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L04_004A8A00 */
