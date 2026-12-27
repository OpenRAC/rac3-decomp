#include "common.h"
#include "names/us/levels/level_27.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L27_0046EB18 */
typedef struct PopupUnlockEntry {
    int unk_00;
    int unk_04;
    int unk_08;
    unsigned c;
    int kind;
    unsigned char flag;
} PopupUnlockEntry;
extern PopupUnlockEntry popup_unlock_list_aquatos_base_us[];
__asm__(".extern D_L27_002EE6E8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active();

/* Fills the flag byte of each entry of a table, from bit flags in a global bit array, with
 * challenge_mode_active making flags true; entry kinds decide whether one bit, all of a list, or a
 * fixed flag is used. */
void popup_unlock_list_refresh_us(void) {
    int i;
    int j;
    for (i = 0; popup_unlock_list_aquatos_base_us[i].unk_00; i++) {
        switch (popup_unlock_list_aquatos_base_us[i].kind) {
        case 0:
            popup_unlock_list_aquatos_base_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[popup_unlock_list_aquatos_base_us[i].c >> 2] & (1 << (popup_unlock_list_aquatos_base_us[i].c & 0x1F)));
            break;
        case 1:
            popup_unlock_list_aquatos_base_us[i].flag = 1;
            for (j = 0; ((unsigned *)popup_unlock_list_aquatos_base_us[i].c)[j]; j++) {
                popup_unlock_list_aquatos_base_us[i].flag = challenge_mode_active() ||
                    (popup_unlock_list_aquatos_base_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)popup_unlock_list_aquatos_base_us[i].c)[j] >> 2] & (1 << (((unsigned *)popup_unlock_list_aquatos_base_us[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            popup_unlock_list_aquatos_base_us[i].flag = (popup_seen_bits_us[popup_unlock_list_aquatos_base_us[i].c >> 2] & (1 << (popup_unlock_list_aquatos_base_us[i].c & 0x1F))) != 0;
            break;
        case 3:
            /* BUG: the next line writes over this, so the byte has no effect, here and below. */
            popup_unlock_list_aquatos_base_us[i].flag = D_00142693[0] != 0;
            popup_unlock_list_aquatos_base_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (popup_unlock_list_aquatos_base_us[i].unk_00 == 0x1C3) popup_unlock_list_aquatos_base_us[i].flag = 1;
            else {
                popup_unlock_list_aquatos_base_us[i].flag = D_00142693[0] != 0;
                popup_unlock_list_aquatos_base_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L27_0046EB18 */
