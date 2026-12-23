#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L05_004950C0 (src/levels/05_daxx/L05_004950C0.c) */
/* localdecomp:start func_L05_004911A0 */
typedef struct UnlockEntryAll {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockEntryAll;
extern UnlockEntryAll D_L05_002EE9C8[];
__asm__(".extern D_L05_002EE9C8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks a table of entries and sets each flag from a global bit array, a list of bits, or a
 * challenge-mode check, depending on the entry kind. */
void unlock_entries_refresh_all_daxx(void) {
    int i;
    int j;
    for (i = 0; D_L05_002EE9C8[i].a0; i++) {
        switch (D_L05_002EE9C8[i].kind) {
        case 0:
            D_L05_002EE9C8[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[D_L05_002EE9C8[i].c >> 2] & (1 << (D_L05_002EE9C8[i].c & 0x1F)));
            break;
        case 1:
            D_L05_002EE9C8[i].flag = 1;
            for (j = 0; ((unsigned *)D_L05_002EE9C8[i].c)[j]; j++) {
                D_L05_002EE9C8[i].flag = challenge_mode_active() ||
                    (D_L05_002EE9C8[i].flag &&
                     (popup_seen_bits_us[((unsigned *)D_L05_002EE9C8[i].c)[j] >> 2] & (1 << (((unsigned *)D_L05_002EE9C8[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L05_002EE9C8[i].flag = (popup_seen_bits_us[D_L05_002EE9C8[i].c >> 2] & (1 << (D_L05_002EE9C8[i].c & 0x1F))) != 0;
            break;
        case 3:
            D_L05_002EE9C8[i].flag = D_00142693[0] != 0;
            D_L05_002EE9C8[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (D_L05_002EE9C8[i].a0 == 0x1C3) D_L05_002EE9C8[i].flag = 1;
            else {
                D_L05_002EE9C8[i].flag = D_00142693[0] != 0;
                D_L05_002EE9C8[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L05_004911A0 */
