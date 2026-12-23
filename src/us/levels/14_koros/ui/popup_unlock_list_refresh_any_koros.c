#include "common.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L14_00483C80 */
typedef struct UnlockListEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockListEntry;
extern UnlockListEntry popup_unlock_list_any_koros_us[];
__asm__(".extern D_L14_002EE0F8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks a table until a zero first field and sets each entry's flag from its kind: a bit test in
 * the global flag words, an OR over a list of bits, or a byte flag, each also set when
 * challenge_mode_active returns true. */
void popup_unlock_list_refresh_any_koros_us(void) {
    int i;
    int j;
    int n;
    i = 0;
    while (popup_unlock_list_any_koros_us[i].a0) {
        switch (popup_unlock_list_any_koros_us[i].kind) {
        case 0:
            popup_unlock_list_any_koros_us[i].flag = (popup_seen_bits_us[popup_unlock_list_any_koros_us[i].c >> 2] & (1 << (popup_unlock_list_any_koros_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 1:
            popup_unlock_list_any_koros_us[i].flag = 0;
            n = i + 1;
            for (j = 0; ((unsigned *)popup_unlock_list_any_koros_us[i].c)[j]; j++) {
                popup_unlock_list_any_koros_us[i].flag = popup_unlock_list_any_koros_us[i].flag ||
                    (popup_seen_bits_us[((unsigned *)popup_unlock_list_any_koros_us[i].c)[j] >> 2] & (1 << (((unsigned *)popup_unlock_list_any_koros_us[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = n;
            continue;
        case 2:
            popup_unlock_list_any_koros_us[i].flag = (popup_seen_bits_us[popup_unlock_list_any_koros_us[i].c >> 2] & (1 << (popup_unlock_list_any_koros_us[i].c & 0x1F))) || challenge_mode_active();
            n = i + 1;
            break;
        case 3:
        case 4:
        default:
            popup_unlock_list_any_koros_us[i].flag = D_00142693[0] || challenge_mode_active();
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L14_00483C80 */
