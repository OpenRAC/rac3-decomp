#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L11_00472AD8 */
extern struct PopupUnlockListAny popup_unlock_list_any[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active();

/* Recomputes the enabled flag of every row of a menu table: set when the row's game bit (or any
   bit in its list) is set, or D_00142693 for the other kinds, and always in challenge mode. */
void popup_unlock_list_refresh_any_obani_moons(void) {
    s32 i;

    i = 0;
    while (popup_unlock_list_any[i].key != 0) {
        switch (popup_unlock_list_any[i].kind) {
        case 0:
            popup_unlock_list_any[i].flag = (popup_seen_bits[(u32)popup_unlock_list_any[i].bit >> 2] & (1 << ((u32)popup_unlock_list_any[i].bit & 31))) || challenge_mode_active();
            break;
        case 1: {
            s32 k;
            popup_unlock_list_any[i].flag = 0;
            for (k = 0; ((u32 *)popup_unlock_list_any[i].bit)[k] != 0; k++)
                popup_unlock_list_any[i].flag = popup_unlock_list_any[i].flag || (popup_seen_bits[((u32 *)popup_unlock_list_any[i].bit)[k] >> 2] & (1 << (((u32 *)popup_unlock_list_any[i].bit)[k] & 31))) || challenge_mode_active();
            break;
        }
        case 2:
            popup_unlock_list_any[i].flag = (popup_seen_bits[(u32)popup_unlock_list_any[i].bit >> 2] & (1 << ((u32)popup_unlock_list_any[i].bit & 31))) || challenge_mode_active();
            /* The two wraps give gcse's `i + 1` temporary 12 references, so it outranks the inner loop's flag temporary. */
            do { do { goto next; } while (0); } while (0);
        case 3:
        case 4:
        default:
            popup_unlock_list_any[i].flag = D_00142693[0] || challenge_mode_active();
        }
    next:
        i++;
    }
}
/* localdecomp:end func_L11_00472AD8 */
