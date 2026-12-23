#include "common.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L34_0046C810 */
typedef struct UnlockMenuEntryVidcomic {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockMenuEntryVidcomic;
extern UnlockMenuEntryVidcomic popup_unlock_list_vidcomic3_us[];
__asm__(".extern D_L34_002EC368, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks the table `popup_unlock_list_vidcomic3_us` and sets each entry's flag from a bit (or list of bits) in a
 * global bitset or a global byte, ORed with challenge_mode_active. */
void popup_unlock_list_refresh_vidcomic3_us(void) {
    int i;
    int j;
    for (i = 0; popup_unlock_list_vidcomic3_us[i].a0; i++) {
        switch (popup_unlock_list_vidcomic3_us[i].kind) {
        case 0:
            popup_unlock_list_vidcomic3_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[popup_unlock_list_vidcomic3_us[i].c >> 2] & (1 << (popup_unlock_list_vidcomic3_us[i].c & 0x1F)));
            break;
        case 1:
            popup_unlock_list_vidcomic3_us[i].flag = 1;
            for (j = 0; ((unsigned *)popup_unlock_list_vidcomic3_us[i].c)[j]; j++) {
                popup_unlock_list_vidcomic3_us[i].flag = challenge_mode_active() ||
                    (popup_unlock_list_vidcomic3_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)popup_unlock_list_vidcomic3_us[i].c)[j] >> 2] & (1 << (((unsigned *)popup_unlock_list_vidcomic3_us[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            popup_unlock_list_vidcomic3_us[i].flag = (popup_seen_bits_us[popup_unlock_list_vidcomic3_us[i].c >> 2] & (1 << (popup_unlock_list_vidcomic3_us[i].c & 0x1F))) != 0;
            break;
        case 3:
            popup_unlock_list_vidcomic3_us[i].flag = D_00142693[0] != 0;
            popup_unlock_list_vidcomic3_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (popup_unlock_list_vidcomic3_us[i].a0 == 0x1C3) popup_unlock_list_vidcomic3_us[i].flag = 1;
            else {
                popup_unlock_list_vidcomic3_us[i].flag = D_00142693[0] != 0;
                popup_unlock_list_vidcomic3_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L34_0046C810 */
