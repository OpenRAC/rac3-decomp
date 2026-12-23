#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_00492770 (src/levels/19_thran_asteroid_belt/L19_00492770.c) */
/* localdecomp:start func_L19_0048E7D8 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_492770;
extern E_492770 menu_unlock_rows_thran_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 menu_unlock_all_override_thran_us;
__asm__(".extern D_L19_001D9448, 4");

/* Fills the flag byte of each entry of the table at `menu_unlock_rows_thran_us` from the bits it names in the
 * `popup_seen_bits_us` bit array (all listed bits for mode 1), set to 1 when the `menu_unlock_all_override_thran_us` override is
 * on. */
void menu_rows_refresh_unlocks_thran_us(void) {
    s32 i = 0;
    s32 n;
    while (menu_unlock_rows_thran_us[i].f0 != 0) {
        switch (menu_unlock_rows_thran_us[i].mode) {
        case 1: {
            s32 k;
            menu_unlock_rows_thran_us[i].flag = 1;
            n = i + 1;
            for (k = 0; menu_unlock_rows_thran_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((menu_unlock_rows_thran_us[i].flag && (popup_seen_bits_us[menu_unlock_rows_thran_us[i].c.list[k] >> 2] & (1 << (menu_unlock_rows_thran_us[i].c.list[k] & 31)))) || menu_unlock_all_override_thran_us) v = 1;
                menu_unlock_rows_thran_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_492770 *e = &menu_unlock_rows_thran_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[menu_unlock_rows_thran_us[i].c.bit >> 2] & (1 << (menu_unlock_rows_thran_us[i].c.bit & 31))) || menu_unlock_all_override_thran_us) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_492770 *e = &menu_unlock_rows_thran_us[i];
            u8 v = 0;
            if (D_00142693[0] || menu_unlock_all_override_thran_us) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            menu_unlock_rows_thran_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L19_0048E7D8 */
