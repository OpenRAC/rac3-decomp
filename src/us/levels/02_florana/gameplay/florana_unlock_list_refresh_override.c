#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_00474518 (src/levels/02_florana/L02_00474518.c) */
/* localdecomp:start func_L02_00470838 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_474518;
extern E_474518 unlock_list_entries_override_florana_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D93C8_sda;
__asm__(".extern D_001D93C8_sda, 4");

/* Walks the level's condition table and sets each entry's flag byte from global bit flags (single
 * bit, list of bits, or fixed byte, by entry mode), forcing it on when a global override is set. */
void florana_unlock_list_refresh_override_us(void) {
    s32 i = 0;
    s32 n;
    while (unlock_list_entries_override_florana_us[i].f0 != 0) {
        switch (unlock_list_entries_override_florana_us[i].mode) {
        case 1: {
            s32 k;
            unlock_list_entries_override_florana_us[i].flag = 1;
            n = i + 1;
            for (k = 0; unlock_list_entries_override_florana_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((unlock_list_entries_override_florana_us[i].flag && (popup_seen_bits_us[unlock_list_entries_override_florana_us[i].c.list[k] >> 2] & (1 << (unlock_list_entries_override_florana_us[i].c.list[k] & 31)))) || D_001D93C8_sda) v = 1;
                unlock_list_entries_override_florana_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_474518 *e = &unlock_list_entries_override_florana_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[unlock_list_entries_override_florana_us[i].c.bit >> 2] & (1 << (unlock_list_entries_override_florana_us[i].c.bit & 31))) || D_001D93C8_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_474518 *e = &unlock_list_entries_override_florana_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D93C8_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            unlock_list_entries_override_florana_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L02_00470838 */
