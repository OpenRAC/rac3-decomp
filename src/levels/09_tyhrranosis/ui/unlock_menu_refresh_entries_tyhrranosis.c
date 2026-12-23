#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_004B59E8;

/* localdecomp:start func_L09_004B59E8 */
extern E_004B59E8 unlock_menu_entries[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Refreshes the flag of every record in a table (ended by a zero first word) from the progress
   bits: by mode, one bit, all of a list of bits, or a fixed condition. Probably marks which
   entries are unlocked; challenge mode unlocks most. */
void unlock_menu_refresh_entries_tyhrranosis(void) {
    s32 i = 0;
    s32 n;
    while (unlock_menu_entries[i].key != 0) {
        switch (unlock_menu_entries[i].mode) {
        case 0: {
            E_004B59E8 *entry = &unlock_menu_entries[i];
            u8 unlocked = 0;
            if (challenge_mode_active() || (popup_seen_bits[unlock_menu_entries[i].c.bit >> 2] & (1 << (unlock_menu_entries[i].c.bit & 31)))) unlocked = 1;
            entry->flag = unlocked;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            unlock_menu_entries[i].flag = 1;
            n = i + 1;
            for (k = 0; unlock_menu_entries[i].c.list[k] != 0; k++) {
                E_004B59E8 *entry = &unlock_menu_entries[i];
                u8 unlocked = 0;
                if (challenge_mode_active() || (entry->flag && (popup_seen_bits[unlock_menu_entries[i].c.list[k] >> 2] & (1 << (unlock_menu_entries[i].c.list[k] & 31))))) unlocked = 1;
                entry->flag = unlocked;
            }
            break;
        }
        case 2: {
            E_004B59E8 *entry = &unlock_menu_entries[i];
            n = i + 1;
            entry->flag = (popup_seen_bits[unlock_menu_entries[i].c.bit >> 2] & (1 << (unlock_menu_entries[i].c.bit & 31))) != 0;
            break;
        }
        case 3: {
            E_004B59E8 *entry = &unlock_menu_entries[i];
            n = i + 1;
            entry->flag = D_00142693[0] != 0;
            entry->flag = challenge_mode_active();
            break;
        }
        case 4:
        default: {
            E_004B59E8 *entry = &unlock_menu_entries[i];
            if (entry->key == 0x1C3) {
                n = i + 1;
                entry->flag = 1;
            } else {
                n = i + 1;
                entry->flag = D_00142693[0] != 0;
                entry->flag = challenge_mode_active();
            }
            break;
        }
        }
        i = n;
    }
}
/* localdecomp:end func_L09_004B59E8 */
