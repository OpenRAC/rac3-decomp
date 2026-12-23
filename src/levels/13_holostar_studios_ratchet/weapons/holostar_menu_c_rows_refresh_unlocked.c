#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "names/variants/levels/13_holostar_studios_ratchet/weapons/holostar_menu_c_rows_refresh_unlocked.h"

/* localdecomp:start func_L13_0047DEC8 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_47DEC8;
extern E_47DEC8 holostar_menu_rows_c[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 unlock_override_mylon;
__asm__(".extern D_001D9398_sda, 4");

/* Recomputes the unlocked flag of every row of a menu table from a game bit, a list of game bits
   that must all be set, or D_00142693; other kinds are always unlocked. A non-zero `unlock_override_mylon`
   unlocks the bit and byte rows too. */
void holostar_menu_c_rows_refresh_unlocked(void) {
    s32 i = 0;
    s32 next;
    while (holostar_menu_rows_c[i].f0 != 0) {
        switch (holostar_menu_rows_c[i].mode) {
        case 1: {
            s32 k;
            holostar_menu_rows_c[i].flag = 1;
            next = i + 1;
            for (k = 0; holostar_menu_rows_c[i].c.list[k] != 0; k++) {
                u8 unlocked = 0;
                if ((holostar_menu_rows_c[i].flag && (popup_seen_bits[holostar_menu_rows_c[i].c.list[k] >> 2] & (1 << (holostar_menu_rows_c[i].c.list[k] & 31)))) || unlock_override_mylon) unlocked = 1;
                holostar_menu_rows_c[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_47DEC8 *entry = &holostar_menu_rows_c[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[holostar_menu_rows_c[i].c.bit >> 2] & (1 << (holostar_menu_rows_c[i].c.bit & 31))) || unlock_override_mylon) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_47DEC8 *entry = &holostar_menu_rows_c[i];
            u8 unlocked = 0;
            if (D_00142693[0] || unlock_override_mylon) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            holostar_menu_rows_c[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L13_0047DEC8 */
