#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_0049AA38 (src/levels/07_annihilation_nation/L07_0049AA38.c) */
/* localdecomp:start func_L07_00497258 */
typedef struct UnlockMenuEntryVidcomic {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockMenuEntryVidcomic;
extern UnlockMenuEntryVidcomic annihilation_unlock_list_forced_entry_us[];
__asm__(".extern D_L07_002EDDF8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks the table at `annihilation_unlock_list_forced_entry_us` until an entry with a0 of 0 and sets each entry's flag by its
 * kind, from the bit set at `popup_seen_bits_us` (single bit or all of a list) or from challenge_mode_active. */
void annihilation_unlock_list_refresh_forced_entry_us(void) {
    int i;
    int j;
    for (i = 0; annihilation_unlock_list_forced_entry_us[i].a0; i++) {
        switch (annihilation_unlock_list_forced_entry_us[i].kind) {
        case 0:
            annihilation_unlock_list_forced_entry_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[annihilation_unlock_list_forced_entry_us[i].c >> 2] & (1 << (annihilation_unlock_list_forced_entry_us[i].c & 0x1F)));
            break;
        case 1:
            annihilation_unlock_list_forced_entry_us[i].flag = 1;
            for (j = 0; ((unsigned *)annihilation_unlock_list_forced_entry_us[i].c)[j]; j++) {
                annihilation_unlock_list_forced_entry_us[i].flag = challenge_mode_active() ||
                    (annihilation_unlock_list_forced_entry_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)annihilation_unlock_list_forced_entry_us[i].c)[j] >> 2] & (1 << (((unsigned *)annihilation_unlock_list_forced_entry_us[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            annihilation_unlock_list_forced_entry_us[i].flag = (popup_seen_bits_us[annihilation_unlock_list_forced_entry_us[i].c >> 2] & (1 << (annihilation_unlock_list_forced_entry_us[i].c & 0x1F))) != 0;
            break;
        case 3:
            annihilation_unlock_list_forced_entry_us[i].flag = D_00142693[0] != 0;
            annihilation_unlock_list_forced_entry_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (annihilation_unlock_list_forced_entry_us[i].a0 == 0x1C3) annihilation_unlock_list_forced_entry_us[i].flag = 1;
            else {
                annihilation_unlock_list_forced_entry_us[i].flag = D_00142693[0] != 0;
                annihilation_unlock_list_forced_entry_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L07_00497258 */
