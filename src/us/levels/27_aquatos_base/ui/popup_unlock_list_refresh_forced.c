#include "common.h"
#include "names/us/levels/level_27.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L27_00474338 (src/levels/27_aquatos_base/L27_00474338.c) */
/* localdecomp:start func_L27_00470D50 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_474338;
extern E_474338 popup_unlock_list_forced_aquatos_base_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9488_sda;
__asm__(".extern D_001D9488_sda, 4");

/* Walks the `popup_unlock_list_forced_aquatos_base_us` table and sets each row's flag from a bit (or all of a list of bits) in
 * `popup_seen_bits_us`, from D_00142693, or to 1, with an override from `popup_unlock_force_all_us`. */
void popup_unlock_list_refresh_forced_us(void) {
    s32 i = 0;
    s32 n;
    while (popup_unlock_list_forced_aquatos_base_us[i].f0 != 0) {
        switch (popup_unlock_list_forced_aquatos_base_us[i].mode) {
        case 1: {
            s32 k;
            popup_unlock_list_forced_aquatos_base_us[i].flag = 1;
            n = i + 1;
            for (k = 0; popup_unlock_list_forced_aquatos_base_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((popup_unlock_list_forced_aquatos_base_us[i].flag && (popup_seen_bits_us[popup_unlock_list_forced_aquatos_base_us[i].c.list[k] >> 2] & (1 << (popup_unlock_list_forced_aquatos_base_us[i].c.list[k] & 31)))) || D_001D9488_sda) v = 1;
                popup_unlock_list_forced_aquatos_base_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_474338 *e = &popup_unlock_list_forced_aquatos_base_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[popup_unlock_list_forced_aquatos_base_us[i].c.bit >> 2] & (1 << (popup_unlock_list_forced_aquatos_base_us[i].c.bit & 31))) || D_001D9488_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_474338 *e = &popup_unlock_list_forced_aquatos_base_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9488_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            popup_unlock_list_forced_aquatos_base_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L27_00470D50 */
