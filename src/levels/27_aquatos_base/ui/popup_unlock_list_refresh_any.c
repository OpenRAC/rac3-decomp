#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_27.h"
#include "names/levels/level_27.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L27_00473230 */
extern struct PopupUnlockListAny popup_unlock_list_any[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit (0 and 2), any bit of a list (1), or the byte D_00142693; challenge mode also
   sets it, though not for an empty list. */
void popup_unlock_list_refresh_any(void) {
    s32 i = 0;
    s32 next;
    while (popup_unlock_list_any[i].key != 0) {
        switch (popup_unlock_list_any[i].kind) {
        case 0:
            popup_unlock_list_any[i].flag = (popup_seen_bits[(u32)popup_unlock_list_any[i].bit >> 2] & (1 << ((u32)popup_unlock_list_any[i].bit & 31))) || challenge_mode_active();
            next = i + 1;
            break;
        case 1: {
            s32 j;
            popup_unlock_list_any[i].flag = 0;
            next = i + 1;
            for (j = 0; ((u32 *)popup_unlock_list_any[i].bit)[j] != 0; j++)
                popup_unlock_list_any[i].flag = popup_unlock_list_any[i].flag || (popup_seen_bits[((u32 *)popup_unlock_list_any[i].bit)[j] >> 2] & (1 << (((u32 *)popup_unlock_list_any[i].bit)[j] & 31))) || challenge_mode_active();
            i = next;
            continue;
        }
        case 2:
            popup_unlock_list_any[i].flag = (popup_seen_bits[(u32)popup_unlock_list_any[i].bit >> 2] & (1 << ((u32)popup_unlock_list_any[i].bit & 31))) || challenge_mode_active();
            next = i + 1;
            break;
        case 3:
        case 4:
        default:
            popup_unlock_list_any[i].flag = D_00142693[0] || challenge_mode_active();
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L27_00473230 */
