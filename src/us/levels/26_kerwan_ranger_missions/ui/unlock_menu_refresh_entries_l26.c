#include "common.h"
#include "names/us/levels/level_26.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L26_004A4A90 (src/levels/26_kerwan_ranger_missions/L26_004A4A90.c) */
/* localdecomp:start func_L26_004A0DB0 */
typedef struct UnlockMenuRowL26 {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockMenuRowL26;
extern UnlockMenuRowL26 unlock_menu_entries_l26_us[];
__asm__(".extern D_L26_002EBD68, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes a table of flags: for each entry, sets its flag from a bit (or all bits of a list) in
 * the global flag array, or from challenge_mode_active, depending on the entry kind. */
void unlock_menu_refresh_entries_l26_us(void) {
    int i;
    int j;
    for (i = 0; unlock_menu_entries_l26_us[i].a0; i++) {
        switch (unlock_menu_entries_l26_us[i].kind) {
        case 0:
            unlock_menu_entries_l26_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[unlock_menu_entries_l26_us[i].c >> 2] & (1 << (unlock_menu_entries_l26_us[i].c & 0x1F)));
            break;
        case 1:
            unlock_menu_entries_l26_us[i].flag = 1;
            for (j = 0; ((unsigned *)unlock_menu_entries_l26_us[i].c)[j]; j++) {
                unlock_menu_entries_l26_us[i].flag = challenge_mode_active() ||
                    (unlock_menu_entries_l26_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)unlock_menu_entries_l26_us[i].c)[j] >> 2] & (1 << (((unsigned *)unlock_menu_entries_l26_us[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_menu_entries_l26_us[i].flag = (popup_seen_bits_us[unlock_menu_entries_l26_us[i].c >> 2] & (1 << (unlock_menu_entries_l26_us[i].c & 0x1F))) != 0;
            break;
        case 3:
            unlock_menu_entries_l26_us[i].flag = D_00142693[0] != 0;
            unlock_menu_entries_l26_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_menu_entries_l26_us[i].a0 == 0x1C3) unlock_menu_entries_l26_us[i].flag = 1;
            else {
                unlock_menu_entries_l26_us[i].flag = D_00142693[0] != 0;
                unlock_menu_entries_l26_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L26_004A0DB0 */
