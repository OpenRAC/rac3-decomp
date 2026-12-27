#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L09_004B1F48 */
typedef struct UnlockEntry {
    int unk_00;
    int unk_04;
    int unk_08;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockEntry;
extern UnlockEntry D_L09_002EC7C8[];
__asm__(".extern D_L09_002EC7C8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks the table D_L09_002EC7C8 until a zero entry and sets each entry's flag from bits in the
 * global bit array `popup_seen_bits_us`, from D_00142693, or from challenge_mode_active, depending on the
 * entry kind. */
void unlock_menu_refresh_entries_tyhrranosis_us(void) {
    int i;
    int j;
    for (i = 0; D_L09_002EC7C8[i].unk_00; i++) {
        switch (D_L09_002EC7C8[i].kind) {
        case 0:
            D_L09_002EC7C8[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[D_L09_002EC7C8[i].c >> 2] & (1 << (D_L09_002EC7C8[i].c & 0x1F)));
            break;
        case 1:
            D_L09_002EC7C8[i].flag = 1;
            for (j = 0; ((unsigned *)D_L09_002EC7C8[i].c)[j]; j++) {
                D_L09_002EC7C8[i].flag = challenge_mode_active() ||
                    (D_L09_002EC7C8[i].flag &&
                     (popup_seen_bits_us[((unsigned *)D_L09_002EC7C8[i].c)[j] >> 2] & (1 << (((unsigned *)D_L09_002EC7C8[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L09_002EC7C8[i].flag = (popup_seen_bits_us[D_L09_002EC7C8[i].c >> 2] & (1 << (D_L09_002EC7C8[i].c & 0x1F))) != 0;
            break;
        case 3:
            D_L09_002EC7C8[i].flag = D_00142693[0] != 0;
            D_L09_002EC7C8[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (D_L09_002EC7C8[i].unk_00 == 0x1C3) D_L09_002EC7C8[i].flag = 1;
            else {
                D_L09_002EC7C8[i].flag = D_00142693[0] != 0;
                D_L09_002EC7C8[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L09_004B1F48 */
