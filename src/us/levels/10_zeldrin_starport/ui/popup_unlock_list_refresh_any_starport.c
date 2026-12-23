#include "common.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L10_0047BF78 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_47C860;
extern E_47C860 popup_unlock_list_any_starport_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 challenge_mode_active();

/* Recomputes the flag byte of each entry of a table (until a zero id): set when its bit (or any bit
 * of its list) is set in the global bit array, or a global byte is set, or challenge_mode_active is
 * true. */
void popup_unlock_list_refresh_any_starport_us(void) {
    s32 i = 0;
    s32 n;
    while (popup_unlock_list_any_starport_us[i].f0 != 0) {
        switch (popup_unlock_list_any_starport_us[i].mode) {
        case 0: {
            E_47C860 *e = &popup_unlock_list_any_starport_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[popup_unlock_list_any_starport_us[i].c.bit >> 2] & (1 << (popup_unlock_list_any_starport_us[i].c.bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            popup_unlock_list_any_starport_us[i].flag = 0;
            n = i + 1;
            for (k = 0; popup_unlock_list_any_starport_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if (popup_unlock_list_any_starport_us[i].flag || (popup_seen_bits_us[popup_unlock_list_any_starport_us[i].c.list[k] >> 2] & (1 << (popup_unlock_list_any_starport_us[i].c.list[k] & 31))) || challenge_mode_active()) v = 1;
                popup_unlock_list_any_starport_us[i].flag = v;
            }
            break;
        }
        case 2: {
            E_47C860 *e = &popup_unlock_list_any_starport_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[popup_unlock_list_any_starport_us[i].c.bit >> 2] & (1 << (popup_unlock_list_any_starport_us[i].c.bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            do { n = i + 1; } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            E_47C860 *e = &popup_unlock_list_any_starport_us[i];
            u8 v = 0;
            if (D_00142693[0] || challenge_mode_active()) v = 1;
            e->flag = v;
            do { n = i + 1; } while (0);
            break;
        }
        }
        i = n;
    }
}
/* localdecomp:end func_L10_0047BF78 */
