#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_35.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_0046C338;

/* localdecomp:start func_L35_0046C338 */
extern E_0046C338 unlock_entries_forced[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 D_001D9358;
__asm__(".extern D_001D9358, 4");

/* Refreshes the flag of each entry in the table (probably which menu entries are unlocked). By
   kind it needs one bit of `popup_seen_bits`, all bits of a list, or D_00142693, with D_001D9358
   overriding; other kinds are always set. */
void unlock_refresh_rows_forced_vidcomic5(void) {
    s32 i = 0;
    s32 next;
    while (unlock_entries_forced[i].f0 != 0) {
        switch (unlock_entries_forced[i].mode) {
        case 1: {
            s32 k;
            unlock_entries_forced[i].flag = 1;
            next = i + 1;
            for (k = 0; unlock_entries_forced[i].c.list[k] != 0; k++) {
                u8 unlocked = 0;
                if ((unlock_entries_forced[i].flag && (popup_seen_bits[unlock_entries_forced[i].c.list[k] >> 2] & (1 << (unlock_entries_forced[i].c.list[k] & 31)))) || D_001D9358) unlocked = 1;
                unlock_entries_forced[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_0046C338 *entry = &unlock_entries_forced[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[unlock_entries_forced[i].c.bit >> 2] & (1 << (unlock_entries_forced[i].c.bit & 31))) || D_001D9358) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_0046C338 *entry = &unlock_entries_forced[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_001D9358) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            unlock_entries_forced[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L35_0046C338 */
