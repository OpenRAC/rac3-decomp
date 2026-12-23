#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_00490538 (src/levels/19_thran_asteroid_belt/L19_00490538.c) */
/* localdecomp:start func_L19_0048C5A0 */
typedef struct UnlockMenuRefreshRowThran {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockMenuRefreshRowThran;
extern UnlockMenuRefreshRowThran unlock_menu_entries_thran_us[];
__asm__(".extern D_L19_002EE888, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks a table until a zero entry and sets each entry's flag byte from its kind: tests one or all
 * bits in a global bitset or a fixed byte, or uses challenge_mode_active. */
void unlock_menu_refresh_entries_thran_us(void) {
    int i;
    int j;
    for (i = 0; unlock_menu_entries_thran_us[i].a0; i++) {
        switch (unlock_menu_entries_thran_us[i].kind) {
        case 0:
            unlock_menu_entries_thran_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[unlock_menu_entries_thran_us[i].c >> 2] & (1 << (unlock_menu_entries_thran_us[i].c & 0x1F)));
            break;
        case 1:
            unlock_menu_entries_thran_us[i].flag = 1;
            for (j = 0; ((unsigned *)unlock_menu_entries_thran_us[i].c)[j]; j++) {
                unlock_menu_entries_thran_us[i].flag = challenge_mode_active() ||
                    (unlock_menu_entries_thran_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)unlock_menu_entries_thran_us[i].c)[j] >> 2] & (1 << (((unsigned *)unlock_menu_entries_thran_us[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_menu_entries_thran_us[i].flag = (popup_seen_bits_us[unlock_menu_entries_thran_us[i].c >> 2] & (1 << (unlock_menu_entries_thran_us[i].c & 0x1F))) != 0;
            break;
        case 3:
            unlock_menu_entries_thran_us[i].flag = D_00142693[0] != 0;
            unlock_menu_entries_thran_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_menu_entries_thran_us[i].a0 == 0x1C3) unlock_menu_entries_thran_us[i].flag = 1;
            else {
                unlock_menu_entries_thran_us[i].flag = D_00142693[0] != 0;
                unlock_menu_entries_thran_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L19_0048C5A0 */
