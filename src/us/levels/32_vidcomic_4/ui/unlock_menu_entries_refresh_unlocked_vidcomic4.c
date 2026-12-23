#include "common.h"
#include "names/us/levels/level_32.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L32_0046ED20 */
typedef struct UnlockMenuEntryVidcomic {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockMenuEntryVidcomic;
extern UnlockMenuEntryVidcomic unlock_entries_all_vidcomic4_us[];
__asm__(".extern D_L32_002EC668, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks a table of entries ending at a zero first field and sets each entry's flag from the game's
 * bit flags (one bit, all of a list, or a byte); challenge_mode_active forces it on for most kinds. */
void unlock_entries_refresh_all_vidcomic4_us(void) {
    int i;
    int j;
    for (i = 0; unlock_entries_all_vidcomic4_us[i].a0; i++) {
        switch (unlock_entries_all_vidcomic4_us[i].kind) {
        case 0:
            unlock_entries_all_vidcomic4_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[unlock_entries_all_vidcomic4_us[i].c >> 2] & (1 << (unlock_entries_all_vidcomic4_us[i].c & 0x1F)));
            break;
        case 1:
            unlock_entries_all_vidcomic4_us[i].flag = 1;
            for (j = 0; ((unsigned *)unlock_entries_all_vidcomic4_us[i].c)[j]; j++) {
                unlock_entries_all_vidcomic4_us[i].flag = challenge_mode_active() ||
                    (unlock_entries_all_vidcomic4_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)unlock_entries_all_vidcomic4_us[i].c)[j] >> 2] & (1 << (((unsigned *)unlock_entries_all_vidcomic4_us[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_entries_all_vidcomic4_us[i].flag = (popup_seen_bits_us[unlock_entries_all_vidcomic4_us[i].c >> 2] & (1 << (unlock_entries_all_vidcomic4_us[i].c & 0x1F))) != 0;
            break;
        case 3:
            unlock_entries_all_vidcomic4_us[i].flag = D_00142693[0] != 0;
            unlock_entries_all_vidcomic4_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_entries_all_vidcomic4_us[i].a0 == 0x1C3) unlock_entries_all_vidcomic4_us[i].flag = 1;
            else {
                unlock_entries_all_vidcomic4_us[i].flag = D_00142693[0] != 0;
                unlock_entries_all_vidcomic4_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L32_0046ED20 */
