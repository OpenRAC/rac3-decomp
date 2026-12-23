#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_14.h"
#include "names/levels/level_11.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L14_00487620 */
/* from rac3's `popup_unlock_list_refresh_any_obani_moons` (same table walk) */
typedef struct { s32 label_id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 unlocked; u8 pad[3]; } E_487620;
extern E_487620 popup_unlock_list_any[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Refreshes the unlocked flag of each row in a zero-ended table (probably menu rows) from a game
   bit, a list of bits or D_00142693; challenge mode unlocks every row. */
void popup_unlock_list_refresh_any_koros(void) {
    s32 i;

    i = 0;
    while (popup_unlock_list_any[i].label_id != 0) {
        switch (popup_unlock_list_any[i].mode) {
        case 0:
            popup_unlock_list_any[i].unlocked = (popup_seen_bits[popup_unlock_list_any[i].c.bit >> 2] & (1 << (popup_unlock_list_any[i].c.bit & 31))) || challenge_mode_active();
            break;
        case 1: {
            s32 k;
            popup_unlock_list_any[i].unlocked = 0;
            for (k = 0; popup_unlock_list_any[i].c.list[k] != 0; k++)
                popup_unlock_list_any[i].unlocked = popup_unlock_list_any[i].unlocked || (popup_seen_bits[popup_unlock_list_any[i].c.list[k] >> 2] & (1 << (popup_unlock_list_any[i].c.list[k] & 31))) || challenge_mode_active();
            break;
        }
        case 2:
            popup_unlock_list_any[i].unlocked = (popup_seen_bits[popup_unlock_list_any[i].c.bit >> 2] & (1 << (popup_unlock_list_any[i].c.bit & 31))) || challenge_mode_active();
            /* As in `popup_unlock_list_refresh_any_obani_moons`: the two wraps give gcse's `i + 1` temporary 12 references, so it outranks the inner loop's flag temporary. */
            do { do { goto next; } while (0); } while (0);
        case 3:
        case 4:
        default:
            popup_unlock_list_any[i].unlocked = D_00142693[0] || challenge_mode_active();
        }
    next:
        i++;
    }
}
/* localdecomp:end func_L14_00487620 */
