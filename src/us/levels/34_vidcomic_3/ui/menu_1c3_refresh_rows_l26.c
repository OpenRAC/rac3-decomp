#include "common.h"
#include "names/us/levels/level_26.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L34_00470F18 (src/levels/34_vidcomic_3/L34_00470F18.c) */
/* localdecomp:start func_L26_004A1EE0 */
typedef struct UnlockListEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockListEntry;
extern UnlockListEntry menu_rows_kerwan_rangers_us[];
__asm__(".extern D_L26_002EC1F8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks a table of entries and sets each flag from a bit in a global bit array, an OR over a list
 * of bits, or a global byte, depending on the entry kind; challenge mode forces the flag on. */
void menu_rows_refresh_unlocked_kerwan_rangers_us(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (menu_rows_kerwan_rangers_us[i].a0) {
        switch (menu_rows_kerwan_rangers_us[i].kind) {
        case 0:
            menu_rows_kerwan_rangers_us[i].flag = (popup_seen_bits_us[menu_rows_kerwan_rangers_us[i].c >> 2] & (1 << (menu_rows_kerwan_rangers_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            menu_rows_kerwan_rangers_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)menu_rows_kerwan_rangers_us[i].c)[j]; j++) {
                menu_rows_kerwan_rangers_us[i].flag = menu_rows_kerwan_rangers_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)menu_rows_kerwan_rangers_us[i].c)[j] >> 2] & (1 << (((unsigned *)menu_rows_kerwan_rangers_us[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            menu_rows_kerwan_rangers_us[i].flag = (popup_seen_bits_us[menu_rows_kerwan_rangers_us[i].c >> 2] & (1 << (menu_rows_kerwan_rangers_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            menu_rows_kerwan_rangers_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L26_004A1EE0 */
