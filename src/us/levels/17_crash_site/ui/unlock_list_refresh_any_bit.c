#include "common.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L17_004760A0 (src/levels/17_crash_site/L17_004760A0.c) */
/* localdecomp:start func_L17_004729C0 */
typedef struct UnlockListEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockListEntry;
extern UnlockListEntry unlock_list_any_bit_l17_us[];
__asm__(".extern D_L17_002F3CB8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks a table of entries ending at a zero first field and sets each entry's flag from the game's
 * bit flags (one bit, a list of bits, or a byte), true also when challenge_mode_active returns
 * nonzero. */
void unlock_list_refresh_any_bit_us(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (unlock_list_any_bit_l17_us[i].a0) {
        switch (unlock_list_any_bit_l17_us[i].kind) {
        case 0:
            unlock_list_any_bit_l17_us[i].flag = (popup_seen_bits_us[unlock_list_any_bit_l17_us[i].c >> 2] & (1 << (unlock_list_any_bit_l17_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            unlock_list_any_bit_l17_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)unlock_list_any_bit_l17_us[i].c)[j]; j++) {
                unlock_list_any_bit_l17_us[i].flag = unlock_list_any_bit_l17_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)unlock_list_any_bit_l17_us[i].c)[j] >> 2] & (1 << (((unsigned *)unlock_list_any_bit_l17_us[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            unlock_list_any_bit_l17_us[i].flag = (popup_seen_bits_us[unlock_list_any_bit_l17_us[i].c >> 2] & (1 << (unlock_list_any_bit_l17_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            unlock_list_any_bit_l17_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L17_004729C0 */
