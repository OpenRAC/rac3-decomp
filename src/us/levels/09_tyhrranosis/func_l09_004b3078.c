#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_004B6B18 (src/levels/09_tyhrranosis/L09_004B6B18.c) */
/* localdecomp:start func_L09_004B3078 */
typedef struct UnlockListEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockListEntry;
extern UnlockListEntry D_L09_002ECC58[];
__asm__(".extern D_L09_002ECC58, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks the table D_L09_002ECC58 and sets each entry's flag from a bit (or a list of bits) in a
 * global bitset, or from a global byte, ORed with challenge_mode_active. */
void menu_1c3_refresh_rows_tyhrranosis(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (D_L09_002ECC58[i].a0) {
        switch (D_L09_002ECC58[i].kind) {
        case 0:
            D_L09_002ECC58[i].flag = (popup_seen_bits_us[D_L09_002ECC58[i].c >> 2] & (1 << (D_L09_002ECC58[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            D_L09_002ECC58[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)D_L09_002ECC58[i].c)[j]; j++) {
                D_L09_002ECC58[i].flag = D_L09_002ECC58[i].flag ||
                    (popup_seen_bits_us[((unsigned *)D_L09_002ECC58[i].c)[j] >> 2] & (1 << (((unsigned *)D_L09_002ECC58[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            D_L09_002ECC58[i].flag = (popup_seen_bits_us[D_L09_002ECC58[i].c >> 2] & (1 << (D_L09_002ECC58[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            D_L09_002ECC58[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L09_004B3078 */
