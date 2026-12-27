#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_16.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L16_004AEF38 */
extern struct Menu1c4Rows menu_1c4_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 menu_rows_force_unlocked;
__asm__(".extern D_001D94D8, 4");

/* Refreshes the available flag of each row of a table that ends at a zero id (probably the rows
   of a menu). By mode: 0 and 2 are set by their progress bit; 1 needs every bit of its
   zero-ended list; 3 follows the saved byte D_00142693; any other mode is always available.
   `menu_rows_force_unlocked` (probably the challenge-mode flag) also sets modes 0 to 3. */
void menu_1c4_refresh_rows_kerwan(void) {
    s32 index = 0;
    s32 next_index;
    while (menu_1c4_rows[index].label_id != 0) {
        switch (menu_1c4_rows[index].state) {
        case 1: {
            s32 k;
            menu_1c4_rows[index].flag = 1;
            next_index = index + 1;
            for (k = 0; ((u32 *)menu_1c4_rows[index].list)[k] != 0; k++) {
                u8 available = 0;
                if ((menu_1c4_rows[index].flag && (popup_seen_bits[((u32 *)menu_1c4_rows[index].list)[k] >> 2] & (1 << (((u32 *)menu_1c4_rows[index].list)[k] & 31)))) || menu_rows_force_unlocked) available = 1;
                menu_1c4_rows[index].flag = available;
            }
            break;
        }
        case 0:
        case 2: {
            struct Menu1c4Rows *entry = &menu_1c4_rows[index];
            u8 available = 0;
            if ((popup_seen_bits[(u32)menu_1c4_rows[index].list >> 2] & (1 << ((u32)menu_1c4_rows[index].list & 31))) || menu_rows_force_unlocked) available = 1;
            entry->flag = available;
            next_index = index + 1;
            break;
        }
        case 3: {
            struct Menu1c4Rows *entry = &menu_1c4_rows[index];
            u8 available = 0;
            if (D_00142693[0] || menu_rows_force_unlocked) available = 1;
            entry->flag = available;
            next_index = index + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows[index].flag = 1;
            next_index = index + 1;
            break;
        }
        index = next_index;
    }
}
/* localdecomp:end func_L16_004AEF38 */
