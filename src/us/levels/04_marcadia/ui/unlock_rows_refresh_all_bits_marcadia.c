#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_004AB470 (src/levels/04_marcadia/L04_004AB470.c) */
/* localdecomp:start func_L04_004A78D0 */
typedef struct UnlockRowAllBits {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockRowAllBits;
extern UnlockRowAllBits unlock_menu_entries_marcadia_us[];
__asm__(".extern D_L04_002EC7A8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Recomputes the flag byte of each table entry (until a zero id) by its kind, from bits in a global
 * bit array or a global byte, with challenge_mode_active forcing it on in most kinds. */
void unlock_menu_refresh_entries_marcadia_us(void) {
    int i;
    int j;
    for (i = 0; unlock_menu_entries_marcadia_us[i].a0; i++) {
        switch (unlock_menu_entries_marcadia_us[i].kind) {
        case 0:
            unlock_menu_entries_marcadia_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[unlock_menu_entries_marcadia_us[i].c >> 2] & (1 << (unlock_menu_entries_marcadia_us[i].c & 0x1F)));
            break;
        case 1:
            unlock_menu_entries_marcadia_us[i].flag = 1;
            for (j = 0; ((unsigned *)unlock_menu_entries_marcadia_us[i].c)[j]; j++) {
                unlock_menu_entries_marcadia_us[i].flag = challenge_mode_active() ||
                    (unlock_menu_entries_marcadia_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)unlock_menu_entries_marcadia_us[i].c)[j] >> 2] & (1 << (((unsigned *)unlock_menu_entries_marcadia_us[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_menu_entries_marcadia_us[i].flag = (popup_seen_bits_us[unlock_menu_entries_marcadia_us[i].c >> 2] & (1 << (unlock_menu_entries_marcadia_us[i].c & 0x1F))) != 0;
            break;
        case 3:
            unlock_menu_entries_marcadia_us[i].flag = D_00142693[0] != 0;
            unlock_menu_entries_marcadia_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_menu_entries_marcadia_us[i].a0 == 0x1C3) unlock_menu_entries_marcadia_us[i].flag = 1;
            else {
                unlock_menu_entries_marcadia_us[i].flag = D_00142693[0] != 0;
                unlock_menu_entries_marcadia_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L04_004A78D0 */
