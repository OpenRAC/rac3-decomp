#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_004AD6A8 (src/levels/04_marcadia/L04_004AD6A8.c) */
/* localdecomp:start func_L04_004A9B08 */
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 *fC;
    u32 f10;
    u8 f14;
    u8 pad[3];
} UnlockRowOverride;

extern UnlockRowOverride menu_1c4_rows_marcadia_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9388_sda;
__asm__(".extern D_001D9388_sda, 4");

/* Walks a table until a zero entry and sets each entry's flag byte from its kind: tests one or all
 * bits in a global bitset, a fixed byte, or always 1, and also sets it when a global override is
 * on. */
void menu_1c4_refresh_rows_marcadia_us(void) {
    s32 i;

    for (i = 0; menu_1c4_rows_marcadia_us[i].f0 != 0; i++) {
        switch (menu_1c4_rows_marcadia_us[i].f10) {
        case 1: {
            s32 j;

            menu_1c4_rows_marcadia_us[i].f14 = 1;
            for (j = 0; menu_1c4_rows_marcadia_us[i].fC[j] != 0; j++) {
                menu_1c4_rows_marcadia_us[i].f14 =
                    ((menu_1c4_rows_marcadia_us[i].f14 != 0) &&
                     (popup_seen_bits_us[menu_1c4_rows_marcadia_us[i].fC[j] >> 2] &
                      (1 << (menu_1c4_rows_marcadia_us[i].fC[j] & 0x1F)))) ||
                    (D_001D9388_sda != 0);
            }
            break;
        }
        case 0:
        case 2: {
            u32 v = (u32)menu_1c4_rows_marcadia_us[i].fC;

            menu_1c4_rows_marcadia_us[i].f14 = ((popup_seen_bits_us[v >> 2] & (1 << (v & 0x1F))) != 0) ||
                                    (D_001D9388_sda != 0);
            break;
        }
        case 3:
            menu_1c4_rows_marcadia_us[i].f14 = (D_00142693[0] != 0) || (D_001D9388_sda != 0);
            break;
        case 4:
        default:
            menu_1c4_rows_marcadia_us[i].f14 = 1;
            break;
        }
    }
}
/* localdecomp:end func_L04_004A9B08 */
