#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L13_0047CDC0 (src/levels/13_holostar_studios_ratchet/L13_0047CDC0.c) */
/* localdecomp:start func_L13_00479200 */
typedef struct Menu1c3Row {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} Menu1c3Row;
extern Menu1c3Row menu_1c3_rows_holostar_us[];
__asm__(".extern D_L13_002EAC98, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
extern int challenge_mode_active(void);

/* Walks a table of entries until a null one and sets each entry's flag from a bit (or any of a list
 * of bits) in the global flag array, or when challenge_mode_active returns nonzero. */
void menu_1c3_refresh_rows_us(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (menu_1c3_rows_holostar_us[i].a0) {
        switch (menu_1c3_rows_holostar_us[i].kind) {
        case 0:
            menu_1c3_rows_holostar_us[i].flag = (popup_seen_bits_us[menu_1c3_rows_holostar_us[i].c >> 2] & (1 << (menu_1c3_rows_holostar_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            menu_1c3_rows_holostar_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)menu_1c3_rows_holostar_us[i].c)[j]; j++) {
                menu_1c3_rows_holostar_us[i].flag = menu_1c3_rows_holostar_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)menu_1c3_rows_holostar_us[i].c)[j] >> 2] & (1 << (((unsigned *)menu_1c3_rows_holostar_us[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            menu_1c3_rows_holostar_us[i].flag = (popup_seen_bits_us[menu_1c3_rows_holostar_us[i].c >> 2] & (1 << (menu_1c3_rows_holostar_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            menu_1c3_rows_holostar_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L13_00479200 */
