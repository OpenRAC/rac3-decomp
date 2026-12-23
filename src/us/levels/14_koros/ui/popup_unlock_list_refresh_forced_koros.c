#include "common.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L14_00488728 (src/levels/14_koros/L14_00488728.c) */
/* localdecomp:start func_L14_00484D88 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_488728;
extern E_488728 popup_unlock_list_forced_koros_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 popup_unlock_force_all_koros_us;
__asm__(".extern D_L14_001D9488, 4");

/* Walks a table of entries ending in a zero entry and sets each entry's flag byte from its mode:
 * from bits in the global bit array, from a list of bits that must all be set, from one global
 * byte, or always 1. */
void popup_unlock_list_refresh_forced_koros_us(void) {
    s32 i = 0;
    s32 n;
    while (popup_unlock_list_forced_koros_us[i].f0 != 0) {
        switch (popup_unlock_list_forced_koros_us[i].mode) {
        case 1: {
            s32 k;
            popup_unlock_list_forced_koros_us[i].flag = 1;
            n = i + 1;
            for (k = 0; popup_unlock_list_forced_koros_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((popup_unlock_list_forced_koros_us[i].flag && (popup_seen_bits_us[popup_unlock_list_forced_koros_us[i].c.list[k] >> 2] & (1 << (popup_unlock_list_forced_koros_us[i].c.list[k] & 31)))) || popup_unlock_force_all_koros_us) v = 1;
                popup_unlock_list_forced_koros_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_488728 *e = &popup_unlock_list_forced_koros_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[popup_unlock_list_forced_koros_us[i].c.bit >> 2] & (1 << (popup_unlock_list_forced_koros_us[i].c.bit & 31))) || popup_unlock_force_all_koros_us) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_488728 *e = &popup_unlock_list_forced_koros_us[i];
            u8 v = 0;
            if (D_00142693[0] || popup_unlock_force_all_koros_us) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            popup_unlock_list_forced_koros_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L14_00484D88 */
