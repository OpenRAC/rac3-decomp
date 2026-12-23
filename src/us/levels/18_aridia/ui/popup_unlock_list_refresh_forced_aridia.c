#include "common.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L18_004B0948 (src/levels/18_aridia/L18_004B0948.c) */
/* localdecomp:start func_L18_004ACBA8 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_4B0948;
extern E_4B0948 aridia_unlock_list_override_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D93C8_sda;
__asm__(".extern D_001D93C8_sda, 4");

/* Walks the `aridia_unlock_list_override_us` table and sets each row's flag from a bit (or all of a list of bits) in
 * `popup_seen_bits_us`, from D_00142693, or to 1, with an override from `unlock_override_aridia_us`. */
void aridia_unlock_list_refresh_override_us(void) {
    s32 i = 0;
    s32 n;
    while (aridia_unlock_list_override_us[i].f0 != 0) {
        switch (aridia_unlock_list_override_us[i].mode) {
        case 1: {
            s32 k;
            aridia_unlock_list_override_us[i].flag = 1;
            n = i + 1;
            for (k = 0; aridia_unlock_list_override_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((aridia_unlock_list_override_us[i].flag && (popup_seen_bits_us[aridia_unlock_list_override_us[i].c.list[k] >> 2] & (1 << (aridia_unlock_list_override_us[i].c.list[k] & 31)))) || D_001D93C8_sda) v = 1;
                aridia_unlock_list_override_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_4B0948 *e = &aridia_unlock_list_override_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[aridia_unlock_list_override_us[i].c.bit >> 2] & (1 << (aridia_unlock_list_override_us[i].c.bit & 31))) || D_001D93C8_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_4B0948 *e = &aridia_unlock_list_override_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D93C8_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            aridia_unlock_list_override_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L18_004ACBA8 */
