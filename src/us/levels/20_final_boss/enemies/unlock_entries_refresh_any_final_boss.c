#include "common.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L20_004BCDD8 (src/levels/20_final_boss/L20_004BCDD8.c) */
/* localdecomp:start func_L20_004B8F78 */
typedef struct UnlockListEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockListEntry;
extern UnlockListEntry unlock_entries_any_final_boss_us[];
__asm__(".extern D_L20_002F5FD8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks the table at `unlock_entries_any_final_boss_us` and sets each entry's flag from the bit (or list of bits) it
 * names in the `popup_seen_bits_us` bit array, or true when challenge_mode_active returns non-zero; kinds 3
 * and 4 use D_00142693. */
void unlock_entries_refresh_any_final_boss_us(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (unlock_entries_any_final_boss_us[i].a0) {
        switch (unlock_entries_any_final_boss_us[i].kind) {
        case 0:
            unlock_entries_any_final_boss_us[i].flag = (popup_seen_bits_us[unlock_entries_any_final_boss_us[i].c >> 2] & (1 << (unlock_entries_any_final_boss_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            unlock_entries_any_final_boss_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)unlock_entries_any_final_boss_us[i].c)[j]; j++) {
                unlock_entries_any_final_boss_us[i].flag = unlock_entries_any_final_boss_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)unlock_entries_any_final_boss_us[i].c)[j] >> 2] & (1 << (((unsigned *)unlock_entries_any_final_boss_us[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            unlock_entries_any_final_boss_us[i].flag = (popup_seen_bits_us[unlock_entries_any_final_boss_us[i].c >> 2] & (1 << (unlock_entries_any_final_boss_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            unlock_entries_any_final_boss_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L20_004B8F78 */
