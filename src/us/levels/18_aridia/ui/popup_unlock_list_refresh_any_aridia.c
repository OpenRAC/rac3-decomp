#include "common.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L18_004AF840 (src/levels/18_aridia/L18_004AF840.c) */
/* localdecomp:start func_L18_004ABAA0 */
typedef struct UnlockListEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockListEntry;
extern UnlockListEntry aridia_unlock_list_us[];
__asm__(".extern D_L18_002ECBF8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks the table `aridia_unlock_list_us` until a zero entry and sets each entry's flag from bits in the
 * global bit array `popup_seen_bits_us`, from D_00142693, or from challenge_mode_active, depending on the
 * entry kind. */
void aridia_unlock_list_refresh_us(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (aridia_unlock_list_us[i].a0) {
        switch (aridia_unlock_list_us[i].kind) {
        case 0:
            aridia_unlock_list_us[i].flag = (popup_seen_bits_us[aridia_unlock_list_us[i].c >> 2] & (1 << (aridia_unlock_list_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            aridia_unlock_list_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)aridia_unlock_list_us[i].c)[j]; j++) {
                aridia_unlock_list_us[i].flag = aridia_unlock_list_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)aridia_unlock_list_us[i].c)[j] >> 2] & (1 << (((unsigned *)aridia_unlock_list_us[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            aridia_unlock_list_us[i].flag = (popup_seen_bits_us[aridia_unlock_list_us[i].c >> 2] & (1 << (aridia_unlock_list_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            aridia_unlock_list_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L18_004ABAA0 */
