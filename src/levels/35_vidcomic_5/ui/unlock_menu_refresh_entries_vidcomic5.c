#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_35.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_0046A100;

/* localdecomp:start func_L35_0046A100 */
extern E_0046A100 unlock_menu_entries[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Refreshes the flag of each entry in the table (probably which menu entries are unlocked). By
   kind it is one bit of `popup_seen_bits`, all bits of a list, or D_00142693; challenge mode also sets
   it. */
void unlock_menu_refresh_entries_vidcomic5(void) {
    s32 i = 0;
    s32 next;
    while (unlock_menu_entries[i].f0 != 0) {
        switch (unlock_menu_entries[i].mode) {
        case 0: {
            E_0046A100 *entry = &unlock_menu_entries[i];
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
                E_0046A100 *entry = &unlock_menu_entries[i];
                u8 unlocked = 0;
                if (challenge_mode_active() || (entry->flag && (popup_seen_bits[unlock_menu_entries[i].c.list[k] >> 2] & (1 << (unlock_menu_entries[i].c.list[k] & 31))))) unlocked = 1;
                entry->flag = unlocked;
            }
            break;
        }
        case 2: {
            E_0046A100 *entry = &unlock_menu_entries[i];
            next = i + 1;
            entry->flag = (popup_seen_bits[unlock_menu_entries[i].c.bit >> 2] & (1 << (unlock_menu_entries[i].c.bit & 31))) != 0;
            break;
        }
        case 3: {
            E_0046A100 *entry = &unlock_menu_entries[i];
            next = i + 1;
            /* This value is overwritten at once by the challenge mode check. */
            entry->flag = D_00142693[0] != 0;
            entry->flag = challenge_mode_active();
            break;
        }
        case 4:
        default: {
            E_0046A100 *entry = &unlock_menu_entries[i];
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
/* localdecomp:end func_L35_0046A100 */
