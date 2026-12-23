#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L05_004961F0 (src/levels/05_daxx/L05_004961F0.c) */
/* localdecomp:start func_L05_004922D0 */
typedef struct UnlockListEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockListEntry;
extern UnlockListEntry daxx_unlock_list[];
__asm__(".extern D_L05_002EEE58, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks the level's condition table and sets each entry's flag from global bit flags (single bit,
 * list of bits, or fixed byte, by entry kind), also true when challenge_mode_active returns
 * nonzero. */
void daxx_unlock_list_refresh(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (daxx_unlock_list[i].a0) {
        switch (daxx_unlock_list[i].kind) {
        case 0:
            daxx_unlock_list[i].flag = (popup_seen_bits_us[daxx_unlock_list[i].c >> 2] & (1 << (daxx_unlock_list[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            daxx_unlock_list[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)daxx_unlock_list[i].c)[j]; j++) {
                daxx_unlock_list[i].flag = daxx_unlock_list[i].flag ||
                    (popup_seen_bits_us[((unsigned *)daxx_unlock_list[i].c)[j] >> 2] & (1 << (((unsigned *)daxx_unlock_list[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            daxx_unlock_list[i].flag = (popup_seen_bits_us[daxx_unlock_list[i].c >> 2] & (1 << (daxx_unlock_list[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            daxx_unlock_list[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L05_004922D0 */
