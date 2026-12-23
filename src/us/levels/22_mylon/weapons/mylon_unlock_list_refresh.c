#include "common.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L22_004A32D0 (src/levels/22_mylon/L22_004A32D0.c) */
/* localdecomp:start func_L22_0049F8E8 */
typedef struct Menu1c3RowMylon {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} Menu1c3RowMylon;
extern Menu1c3RowMylon menu_1c3_rows_mylon_us[];
__asm__(".extern D_L22_002EDD98, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks the table at `menu_1c3_rows_mylon_us` until an entry with a0 of 0 and sets each entry's flag if its
 * bit (or any bit of its list) is set in `popup_seen_bits_us`, or by D_00142693, or challenge_mode_active. */
void menu_1c3_refresh_rows_mylon_us(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (menu_1c3_rows_mylon_us[i].a0) {
        switch (menu_1c3_rows_mylon_us[i].kind) {
        case 0:
            menu_1c3_rows_mylon_us[i].flag = (popup_seen_bits_us[menu_1c3_rows_mylon_us[i].c >> 2] & (1 << (menu_1c3_rows_mylon_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            menu_1c3_rows_mylon_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)menu_1c3_rows_mylon_us[i].c)[j]; j++) {
                menu_1c3_rows_mylon_us[i].flag = menu_1c3_rows_mylon_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)menu_1c3_rows_mylon_us[i].c)[j] >> 2] & (1 << (((unsigned *)menu_1c3_rows_mylon_us[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            menu_1c3_rows_mylon_us[i].flag = (popup_seen_bits_us[menu_1c3_rows_mylon_us[i].c >> 2] & (1 << (menu_1c3_rows_mylon_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            menu_1c3_rows_mylon_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L22_0049F8E8 */
