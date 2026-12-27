#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/level_20.h"
#include "names/variants/levels/20_final_boss/enemies/unlock_entries_refresh_all_final_boss.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L20_004BDEE0 */
extern struct UnlockEntriesAll unlock_entries_all[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 unlock_override;
__asm__(".extern D_L20_001D94D8, 4");

/* Refreshes the flag of every row in the table at `unlock_entries_all` (probably whether a menu entry
   is unlocked). The flag needs one progress bit, all bits of a list, or a fixed byte; the word
   `unlock_override` forces it on. */
void unlock_entries_refresh_all_final_boss(void) {
    s32 i = 0;
    s32 next;
    while (unlock_entries_all[i].id != 0) {
        switch (unlock_entries_all[i].kind) {
        case 1: {
            s32 k;
            unlock_entries_all[i].flag = 1;
            next = i + 1;
            for (k = 0; (*(u32 **)&unlock_entries_all[i].bits)[k] != 0; k++) {
                u8 unlocked = 0;
                if ((unlock_entries_all[i].flag && (popup_seen_bits[(*(u32 **)&unlock_entries_all[i].bits)[k] >> 2] & (1 << ((*(u32 **)&unlock_entries_all[i].bits)[k] & 31)))) || unlock_override) unlocked = 1;
                unlock_entries_all[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            struct UnlockEntriesAll *row = &unlock_entries_all[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[unlock_entries_all[i].bits >> 2] & (1 << (unlock_entries_all[i].bits & 31))) || unlock_override) unlocked = 1;
            row->flag = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            struct UnlockEntriesAll *row = &unlock_entries_all[i];
            u8 unlocked = 0;
            if (D_00142693[0] || unlock_override) unlocked = 1;
            row->flag = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            unlock_entries_all[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L20_004BDEE0 */
