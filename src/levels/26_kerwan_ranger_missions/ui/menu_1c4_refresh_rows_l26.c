#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_26.h"
#include "names/levels/level_26.h"
#include "names/levels/shared.h"
#include "names/variants/levels/26_kerwan_ranger_missions/ui/menu_1c4_refresh_rows_l26.h"

/* localdecomp:start func_L26_004A6CC8 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_4A6CC8;
extern E_4A6CC8 menu_1c4_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 unlock_override_mylon;
__asm__(".extern D_001D9398_sda, 4");

/* Recomputes the unlocked flag of every row of a menu table from its mode: a game bit, a list of
   game bits that must all be set, the byte at D_00142693, or always. A non-zero `unlock_override_mylon`
   passes every test. */
void menu_1c4_refresh_rows_l26(void) {
    s32 i = 0;
    s32 next;
    while (menu_1c4_rows[i].f0 != 0) {
        switch (menu_1c4_rows[i].mode) {
        case 1: {
            s32 k;
            menu_1c4_rows[i].flag = 1;
            next = i + 1;
            for (k = 0; menu_1c4_rows[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((menu_1c4_rows[i].flag && (popup_seen_bits[menu_1c4_rows[i].c.list[k] >> 2] & (1 << (menu_1c4_rows[i].c.list[k] & 31)))) || unlock_override_mylon) v = 1;
                menu_1c4_rows[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_4A6CC8 *e = &menu_1c4_rows[i];
            u8 v = 0;
            if ((popup_seen_bits[menu_1c4_rows[i].c.bit >> 2] & (1 << (menu_1c4_rows[i].c.bit & 31))) || unlock_override_mylon) v = 1;
            e->flag = v;
            next = i + 1;
            break;
        }
        case 3: {
            E_4A6CC8 *e = &menu_1c4_rows[i];
            u8 v = 0;
            if (D_00142693[0] || unlock_override_mylon) v = 1;
            e->flag = v;
            next = i + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L26_004A6CC8 */
