#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_004B7C20 (src/levels/09_tyhrranosis/L09_004B7C20.c) */
/* localdecomp:start func_L09_004B4180 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_4B7C20;
extern E_4B7C20 D_L09_002ED048[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 unlock_override_tyhrranosis_us;
__asm__(".extern D_L09_001D94C8, 4");

/* Walks the level's condition table and sets each entry's flag byte from global bit flags (single
 * bit, list of bits, or fixed byte, by entry mode), forcing it on when a global override is set. */
void menu_1c4_refresh_rows_tyhrranosis(void) {
    s32 i = 0;
    s32 n;
    while (D_L09_002ED048[i].f0 != 0) {
        switch (D_L09_002ED048[i].mode) {
        case 1: {
            s32 k;
            D_L09_002ED048[i].flag = 1;
            n = i + 1;
            for (k = 0; D_L09_002ED048[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((D_L09_002ED048[i].flag && (popup_seen_bits_us[D_L09_002ED048[i].c.list[k] >> 2] & (1 << (D_L09_002ED048[i].c.list[k] & 31)))) || unlock_override_tyhrranosis_us) v = 1;
                D_L09_002ED048[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_4B7C20 *e = &D_L09_002ED048[i];
            u8 v = 0;
            if ((popup_seen_bits_us[D_L09_002ED048[i].c.bit >> 2] & (1 << (D_L09_002ED048[i].c.bit & 31))) || unlock_override_tyhrranosis_us) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_4B7C20 *e = &D_L09_002ED048[i];
            u8 v = 0;
            if (D_00142693[0] || unlock_override_tyhrranosis_us) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            D_L09_002ED048[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L09_004B4180 */
