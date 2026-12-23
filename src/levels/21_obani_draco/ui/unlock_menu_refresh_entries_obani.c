#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_21.h"
#include "names/levels/level_01.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_00472AC8;

/* localdecomp:start func_L21_00472AC8 */
/* rac3 src/levels/01_veldin/L01_0049BBD8.c: `unlock_menu_refresh_entries`, matched on master */

extern E_00472AC8 unlock_menu_entries[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Walks a table ending in a zero entry and sets each entry's flag according to its mode, from
   bits of the array `popup_seen_bits`, challenge mode or fixed rules (probably which list items are
   unlocked). */
void unlock_menu_refresh_entries_obani(void) {
    s32 i = 0;
    s32 next;
    while (unlock_menu_entries[i].f0 != 0) {
        switch (unlock_menu_entries[i].mode) {
        case 0: {
            E_00472AC8 *entry = &unlock_menu_entries[i];
            u8 unlocked = 0;
            if (challenge_mode_active() || (popup_seen_bits[unlock_menu_entries[i].c.bit >> 2] & (1 << (unlock_menu_entries[i].c.bit & 31)))) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 1: {
            s32 k;
            unlock_menu_entries[i].flag = 1;
            next = i + 1;
            for (k = 0; unlock_menu_entries[i].c.list[k] != 0; k++) {
                E_00472AC8 *entry = &unlock_menu_entries[i];
                u8 unlocked = 0;
                if (challenge_mode_active() || (entry->flag && (popup_seen_bits[unlock_menu_entries[i].c.list[k] >> 2] & (1 << (unlock_menu_entries[i].c.list[k] & 31))))) unlocked = 1;
                entry->flag = unlocked;
            }
            break;
        }
        case 2: {
            E_00472AC8 *entry = &unlock_menu_entries[i];
            next = i + 1;
            entry->flag = (popup_seen_bits[unlock_menu_entries[i].c.bit >> 2] & (1 << (unlock_menu_entries[i].c.bit & 31))) != 0;
            break;
        }
        case 3: {
            E_00472AC8 *entry = &unlock_menu_entries[i];
            next = i + 1;
            /* This value is overwritten by the next line. */
            entry->flag = D_00142693[0] != 0;
            entry->flag = challenge_mode_active();
            break;
        }
        case 4:
        default: {
            E_00472AC8 *entry = &unlock_menu_entries[i];
            if (entry->f0 == 0x1C3) {
                next = i + 1;
                entry->flag = 1;
            } else {
                next = i + 1;
                entry->flag = D_00142693[0] != 0;
                entry->flag = challenge_mode_active();
            }
            break;
        }
        }
        i = next;
    }
}
/* localdecomp:end func_L21_00472AC8 */
