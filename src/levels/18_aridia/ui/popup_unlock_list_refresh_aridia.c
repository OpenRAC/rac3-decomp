#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_18.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L18_004AE710 */
typedef struct { s32 id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 available; u8 pad[3]; } E_4AE710;
extern E_4AE710 popup_unlock_list[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Refreshes the available flag of each row of a table that ends at a zero id (probably the rows
   of a menu). By mode: 0 is set by its progress bit or challenge mode; 1 needs every bit of its
   zero-ended list, or challenge mode; 2 is its progress bit alone; 3 and any other mode follow
   challenge mode, except that id 0x1C3 is always available. */
void popup_unlock_list_refresh_aridia(void) {
    s32 index = 0;
    s32 next_index;
    while (popup_unlock_list[index].id != 0) {
        switch (popup_unlock_list[index].mode) {
        case 0: {
            E_4AE710 *entry = &popup_unlock_list[index];
            u8 available = 0;
            if (challenge_mode_active() || (popup_seen_bits[popup_unlock_list[index].c.bit >> 2] & (1 << (popup_unlock_list[index].c.bit & 31)))) available = 1;
            entry->available = available;
            next_index = index + 1;
            break;
        }
        case 1: {
            s32 k;
            popup_unlock_list[index].available = 1;
            next_index = index + 1;
            for (k = 0; popup_unlock_list[index].c.list[k] != 0; k++) {
                E_4AE710 *entry = &popup_unlock_list[index];
                u8 available = 0;
                if (challenge_mode_active() || (entry->available && (popup_seen_bits[popup_unlock_list[index].c.list[k] >> 2] & (1 << (popup_unlock_list[index].c.list[k] & 31))))) available = 1;
                entry->available = available;
            }
            break;
        }
        case 2: {
            E_4AE710 *entry = &popup_unlock_list[index];
            next_index = index + 1;
            entry->available = (popup_seen_bits[popup_unlock_list[index].c.bit >> 2] & (1 << (popup_unlock_list[index].c.bit & 31))) != 0;
            break;
        }
        case 3: {
            E_4AE710 *entry = &popup_unlock_list[index];
            next_index = index + 1;
            /* Overwritten by the next line, so this byte has no effect here. */
            entry->available = D_00142693[0] != 0;
            entry->available = challenge_mode_active();
            break;
        }
        case 4:
        default: {
            E_4AE710 *entry = &popup_unlock_list[index];
            if (entry->id == 0x1C3) {
                next_index = index + 1;
                entry->available = 1;
            } else {
                next_index = index + 1;
                entry->available = D_00142693[0] != 0;
                entry->available = challenge_mode_active();
            }
            break;
        }
        }
        index = next_index;
    }
}
/* localdecomp:end func_L18_004AE710 */
