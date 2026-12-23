#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_27.h"
#include "names/levels/level_27.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L27_00473230 */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } bits; s32 mode; u8 unlocked; u8 pad[3]; } E_473230;
extern E_473230 popup_unlock_list_any[];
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
        switch (popup_unlock_list_any[i].mode) {
        case 0:
            popup_unlock_list_any[i].unlocked = (popup_seen_bits[popup_unlock_list_any[i].bits.bit >> 2] & (1 << (popup_unlock_list_any[i].bits.bit & 31))) || challenge_mode_active();
            next = i + 1;
            break;
        case 1: {
            s32 j;
            popup_unlock_list_any[i].unlocked = 0;
            next = i + 1;
            for (j = 0; popup_unlock_list_any[i].bits.list[j] != 0; j++)
                popup_unlock_list_any[i].unlocked = popup_unlock_list_any[i].unlocked || (popup_seen_bits[popup_unlock_list_any[i].bits.list[j] >> 2] & (1 << (popup_unlock_list_any[i].bits.list[j] & 31))) || challenge_mode_active();
            i = next;
            continue;
        }
        case 2:
            popup_unlock_list_any[i].unlocked = (popup_seen_bits[popup_unlock_list_any[i].bits.bit >> 2] & (1 << (popup_unlock_list_any[i].bits.bit & 31))) || challenge_mode_active();
            next = i + 1;
            break;
        case 3:
        case 4:
        default:
            popup_unlock_list_any[i].unlocked = D_00142693[0] || challenge_mode_active();
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L27_00473230 */
