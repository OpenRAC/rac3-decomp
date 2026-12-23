#include "common.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L14_004864F0 (src/levels/14_koros/L14_004864F0.c) */
/* localdecomp:start func_L14_00482B50 */
typedef struct PopupUnlockEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} PopupUnlockEntry;
extern PopupUnlockEntry popup_unlock_list_koros_us[];
__asm__(".extern D_L14_002EDC68, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes a table of flags: for each entry, sets its flag from a bit (or all bits of a list) in
 * the global flag array, or from challenge_mode_active, depending on the entry kind. */
void popup_unlock_list_refresh_koros_us(void) {
    int i;
    int j;
    for (i = 0; popup_unlock_list_koros_us[i].a0; i++) {
        switch (popup_unlock_list_koros_us[i].kind) {
        case 0:
            popup_unlock_list_koros_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[popup_unlock_list_koros_us[i].c >> 2] & (1 << (popup_unlock_list_koros_us[i].c & 0x1F)));
            break;
        case 1:
            popup_unlock_list_koros_us[i].flag = 1;
            for (j = 0; ((unsigned *)popup_unlock_list_koros_us[i].c)[j]; j++) {
                popup_unlock_list_koros_us[i].flag = challenge_mode_active() ||
                    (popup_unlock_list_koros_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)popup_unlock_list_koros_us[i].c)[j] >> 2] & (1 << (((unsigned *)popup_unlock_list_koros_us[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            popup_unlock_list_koros_us[i].flag = (popup_seen_bits_us[popup_unlock_list_koros_us[i].c >> 2] & (1 << (popup_unlock_list_koros_us[i].c & 0x1F))) != 0;
            break;
        case 3:
            popup_unlock_list_koros_us[i].flag = D_00142693[0] != 0;
            popup_unlock_list_koros_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (popup_unlock_list_koros_us[i].a0 == 0x1C3) popup_unlock_list_koros_us[i].flag = 1;
            else {
                popup_unlock_list_koros_us[i].flag = D_00142693[0] != 0;
                popup_unlock_list_koros_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L14_00482B50 */
