#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_00469A80 (src/levels/30_vidcomic_unnamed/L30_00469A80.c) */
/* localdecomp:start func_L30_00466310 */
typedef struct UnlockMenuEntryVidcomic {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockMenuEntryVidcomic;
extern UnlockMenuEntryVidcomic popup_unlock_list_vidcomic_unnamed_us[];
__asm__(".extern D_L30_002EA668, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes the unlock flag byte of every entry in a table: depending on the entry kind it tests
 * one or several bits of a bit array (or challenge_mode_active) and stores the result. */
void popup_unlock_list_refresh_vidcomic_unnamed_us(void) {
    int i;
    int j;
    for (i = 0; popup_unlock_list_vidcomic_unnamed_us[i].a0; i++) {
        switch (popup_unlock_list_vidcomic_unnamed_us[i].kind) {
        case 0:
            popup_unlock_list_vidcomic_unnamed_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[popup_unlock_list_vidcomic_unnamed_us[i].c >> 2] & (1 << (popup_unlock_list_vidcomic_unnamed_us[i].c & 0x1F)));
            break;
        case 1:
            popup_unlock_list_vidcomic_unnamed_us[i].flag = 1;
            for (j = 0; ((unsigned *)popup_unlock_list_vidcomic_unnamed_us[i].c)[j]; j++) {
                popup_unlock_list_vidcomic_unnamed_us[i].flag = challenge_mode_active() ||
                    (popup_unlock_list_vidcomic_unnamed_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)popup_unlock_list_vidcomic_unnamed_us[i].c)[j] >> 2] & (1 << (((unsigned *)popup_unlock_list_vidcomic_unnamed_us[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            popup_unlock_list_vidcomic_unnamed_us[i].flag = (popup_seen_bits_us[popup_unlock_list_vidcomic_unnamed_us[i].c >> 2] & (1 << (popup_unlock_list_vidcomic_unnamed_us[i].c & 0x1F))) != 0;
            break;
        case 3:
            popup_unlock_list_vidcomic_unnamed_us[i].flag = D_00142693[0] != 0;
            popup_unlock_list_vidcomic_unnamed_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (popup_unlock_list_vidcomic_unnamed_us[i].a0 == 0x1C3) popup_unlock_list_vidcomic_unnamed_us[i].flag = 1;
            else {
                popup_unlock_list_vidcomic_unnamed_us[i].flag = D_00142693[0] != 0;
                popup_unlock_list_vidcomic_unnamed_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L30_00466310 */
