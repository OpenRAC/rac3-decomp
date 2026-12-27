#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_18.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L18_004AF840 */
extern struct PopupUnlockListAny popup_unlock_list_any[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
int challenge_mode_active(void);

/* Refreshes the available flag of each row of a table that ends at a zero id (probably the rows
   of a menu). By mode: 0 and 2 are set by their progress bit or challenge mode; 1 by any bit of
   its zero-ended list or challenge mode; 3 and any other mode by the saved byte D_00142693 or
   challenge mode. */
void popup_unlock_list_refresh_any_aridia(void) {
    s32 index;

    index = 0;
    while (popup_unlock_list_any[index].key != 0) {
        switch (popup_unlock_list_any[index].kind) {
        case 0:
            popup_unlock_list_any[index].flag = (popup_seen_bits[(u32)popup_unlock_list_any[index].bit >> 2] & (1 << ((u32)popup_unlock_list_any[index].bit & 31))) || challenge_mode_active();
            break;
        case 1: {
            s32 k;
            popup_unlock_list_any[index].flag = 0;
            for (k = 0; ((u32 *)popup_unlock_list_any[index].bit)[k] != 0; k++)
                popup_unlock_list_any[index].flag = popup_unlock_list_any[index].flag || (popup_seen_bits[((u32 *)popup_unlock_list_any[index].bit)[k] >> 2] & (1 << (((u32 *)popup_unlock_list_any[index].bit)[k] & 31))) || challenge_mode_active();
            break;
        }
        case 2:
            popup_unlock_list_any[index].flag = (popup_seen_bits[(u32)popup_unlock_list_any[index].bit >> 2] & (1 << ((u32)popup_unlock_list_any[index].bit & 31))) || challenge_mode_active();
            break;
        case 3:
            /* Written out apart from the default (cross-jumping merges the two bodies): one more path
               into the shared `i++`, which gives gcse's `i + 1` temporary the weight that keeps it
               in i's register, as in retail. */
            popup_unlock_list_any[index].flag = D_00142693[0] || challenge_mode_active();
            break;
        case 4:
        default:
            popup_unlock_list_any[index].flag = D_00142693[0] || challenge_mode_active();
            break;
        }
        index++;
    }
}
/* localdecomp:end func_L18_004AF840 */
