#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_29.h"
#include "names/levels/shared.h"
#include "names/variants/levels/29_tyhrranosis_ranger_missions/ui/menu_1c4_refresh_rows_ranger_missions.h"

/* localdecomp:start func_L29_004A9350 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_4A9350;
extern E_4A9350 menu_1c4_rows_ranger_missions[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 unlock_override_mylon;
__asm__(".extern D_001D9398_sda, 4");

/* Recomputes the flag byte of every entry in the table at `menu_1c4_rows_ranger_missions` (probably whether each
   menu entry is unlocked), up to the entry with id 0. It tests one bit of `popup_seen_bits` (kinds 0
   and 2), all bits of a zero-ended list (kind 1) or the byte D_00142693 (kind 3); `unlock_override_mylon`
   forces a pass, and other kinds are always set. */
void menu_1c4_refresh_rows_ranger_missions(void) {
    s32 index = 0;
    s32 next_index;
    while (menu_1c4_rows_ranger_missions[index].f0 != 0) {
        switch (menu_1c4_rows_ranger_missions[index].mode) {
        case 1: {
            s32 j;
            menu_1c4_rows_ranger_missions[index].flag = 1;
            next_index = index + 1;
            for (j = 0; menu_1c4_rows_ranger_missions[index].c.list[j] != 0; j++) {
                u8 unlocked = 0;
                if ((menu_1c4_rows_ranger_missions[index].flag && (popup_seen_bits[menu_1c4_rows_ranger_missions[index].c.list[j] >> 2] & (1 << (menu_1c4_rows_ranger_missions[index].c.list[j] & 31)))) || unlock_override_mylon) unlocked = 1;
                menu_1c4_rows_ranger_missions[index].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_4A9350 *entry = &menu_1c4_rows_ranger_missions[index];
            u8 unlocked = 0;
            if ((popup_seen_bits[menu_1c4_rows_ranger_missions[index].c.bit >> 2] & (1 << (menu_1c4_rows_ranger_missions[index].c.bit & 31))) || unlock_override_mylon) unlocked = 1;
            entry->flag = unlocked;
            next_index = index + 1;
            break;
        }
        case 3: {
            E_4A9350 *entry = &menu_1c4_rows_ranger_missions[index];
            u8 unlocked = 0;
            if (D_00142693[0] || unlock_override_mylon) unlocked = 1;
            entry->flag = unlocked;
            next_index = index + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows_ranger_missions[index].flag = 1;
            next_index = index + 1;
            break;
        }
        index = next_index;
    }
}
/* localdecomp:end func_L29_004A9350 */
