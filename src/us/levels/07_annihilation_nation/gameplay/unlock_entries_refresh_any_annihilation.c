#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_0049BB68 (src/levels/07_annihilation_nation/L07_0049BB68.c) */
/* localdecomp:start func_L07_00498388 */
typedef struct UnlockListEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockListEntry;
extern UnlockListEntry annihilation_unlock_list_us[];
__asm__(".extern D_L07_002EE288, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks the table `annihilation_unlock_list_us` until a zero entry and sets each entry's flag from the matching
 * bit(s) in the global bit array `popup_seen_bits_us`, or when challenge_mode_active is true. */
void annihilation_unlock_list_refresh_us(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (annihilation_unlock_list_us[i].a0) {
        switch (annihilation_unlock_list_us[i].kind) {
        case 0:
            annihilation_unlock_list_us[i].flag = (popup_seen_bits_us[annihilation_unlock_list_us[i].c >> 2] & (1 << (annihilation_unlock_list_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            annihilation_unlock_list_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)annihilation_unlock_list_us[i].c)[j]; j++) {
                annihilation_unlock_list_us[i].flag = annihilation_unlock_list_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)annihilation_unlock_list_us[i].c)[j] >> 2] & (1 << (((unsigned *)annihilation_unlock_list_us[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            annihilation_unlock_list_us[i].flag = (popup_seen_bits_us[annihilation_unlock_list_us[i].c >> 2] & (1 << (annihilation_unlock_list_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            annihilation_unlock_list_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L07_00498388 */
