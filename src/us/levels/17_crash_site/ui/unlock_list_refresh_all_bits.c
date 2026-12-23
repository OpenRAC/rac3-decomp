#include "common.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L17_00474F70 (src/levels/17_crash_site/L17_00474F70.c) */
/* localdecomp:start func_L17_00471890 */
typedef struct UnlockListEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockListEntry;
extern UnlockListEntry unlock_list_all_bits_l17_us[];
__asm__(".extern D_L17_002F3828, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks a table until a zero first field and sets each entry's flag from its kind: a bit test in
 * the global flag words, an AND over a list of bits, or the result of challenge_mode_active. */
void unlock_list_refresh_all_bits_us(void) {
    int i;
    int j;
    for (i = 0; unlock_list_all_bits_l17_us[i].a0; i++) {
        switch (unlock_list_all_bits_l17_us[i].kind) {
        case 0:
            unlock_list_all_bits_l17_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[unlock_list_all_bits_l17_us[i].c >> 2] & (1 << (unlock_list_all_bits_l17_us[i].c & 0x1F)));
            break;
        case 1:
            unlock_list_all_bits_l17_us[i].flag = 1;
            for (j = 0; ((unsigned *)unlock_list_all_bits_l17_us[i].c)[j]; j++) {
                unlock_list_all_bits_l17_us[i].flag = challenge_mode_active() ||
                    (unlock_list_all_bits_l17_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)unlock_list_all_bits_l17_us[i].c)[j] >> 2] & (1 << (((unsigned *)unlock_list_all_bits_l17_us[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_list_all_bits_l17_us[i].flag = (popup_seen_bits_us[unlock_list_all_bits_l17_us[i].c >> 2] & (1 << (unlock_list_all_bits_l17_us[i].c & 0x1F))) != 0;
            break;
        case 3:
            unlock_list_all_bits_l17_us[i].flag = D_00142693[0] != 0;
            unlock_list_all_bits_l17_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_list_all_bits_l17_us[i].a0 == 0x1C3) unlock_list_all_bits_l17_us[i].flag = 1;
            else {
                unlock_list_all_bits_l17_us[i].flag = D_00142693[0] != 0;
                unlock_list_all_bits_l17_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L17_00471890 */
