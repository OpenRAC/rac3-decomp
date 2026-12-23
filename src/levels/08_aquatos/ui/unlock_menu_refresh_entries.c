#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

typedef struct { s32 id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_47E040;

/* localdecomp:start func_L08_0047E040 */
extern E_47E040 unlock_menu_entries[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Refreshes the flag of every entry of the table `unlock_menu_entries` from its mode: a progress bit, a
   list of bits, the byte D_00142693 or challenge mode. Probably decides which entries are
   unlocked. */
void unlock_menu_refresh_entries_aquatos(void) {
    s32 i = 0;
    s32 n;
    while (unlock_menu_entries[i].id != 0) {
        switch (unlock_menu_entries[i].mode) {
        case 0: {
            E_47E040 *entry = &unlock_menu_entries[i];
            u8 v = 0;
            if (challenge_mode_active() || (popup_seen_bits[unlock_menu_entries[i].c.bit >> 2] & (1 << (unlock_menu_entries[i].c.bit & 31)))) v = 1;
            entry->flag = v;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            unlock_menu_entries[i].flag = 1;
            n = i + 1;
            for (k = 0; unlock_menu_entries[i].c.list[k] != 0; k++) {
                E_47E040 *entry = &unlock_menu_entries[i];
                u8 v = 0;
                if (challenge_mode_active() || (entry->flag && (popup_seen_bits[unlock_menu_entries[i].c.list[k] >> 2] & (1 << (unlock_menu_entries[i].c.list[k] & 31))))) v = 1;
                entry->flag = v;
            }
            break;
        }
        case 2: {
            E_47E040 *entry = &unlock_menu_entries[i];
            n = i + 1;
            entry->flag = (popup_seen_bits[unlock_menu_entries[i].c.bit >> 2] & (1 << (unlock_menu_entries[i].c.bit & 31))) != 0;
            break;
        }
        case 3: {
            E_47E040 *entry = &unlock_menu_entries[i];
            n = i + 1;
            entry->flag = D_00142693[0] != 0;
            entry->flag = challenge_mode_active();
            break;
        }
        case 4:
        default: {
            E_47E040 *entry = &unlock_menu_entries[i];
            if (entry->id == 0x1C3) {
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
/* localdecomp:end func_L08_0047E040 */
