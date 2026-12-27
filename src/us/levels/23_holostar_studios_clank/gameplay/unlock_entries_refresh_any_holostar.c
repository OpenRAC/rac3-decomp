#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L23_0047ADF0 */
extern struct UnlockEntriesAny unlock_entries_any_holostar_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
s32 challenge_mode_active(void);

/* same source as `menu_rows_refresh_unlocked_aquatos` */
void unlock_entries_refresh_any_holostar_us(void) {
    s32 i;
    s32 j;
    for (i = 0; unlock_entries_any_holostar_us[i].active != 0; i++) {
        switch (unlock_entries_any_holostar_us[i].kind) {
        case 0:
            unlock_entries_any_holostar_us[i].flag = (popup_seen_bits_us[(u32)unlock_entries_any_holostar_us[i].list >> 2] & (1 << ((u32)unlock_entries_any_holostar_us[i].list & 0x1F))) || challenge_mode_active();
            break;
        case 1:
            unlock_entries_any_holostar_us[i].flag = 0;
            for (j = 0; ((u32 *)unlock_entries_any_holostar_us[i].list)[j] != 0; j++) {
                unlock_entries_any_holostar_us[i].flag = unlock_entries_any_holostar_us[i].flag ||
                    (popup_seen_bits_us[((u32 *)unlock_entries_any_holostar_us[i].list)[j] >> 2] & (1 << (((u32 *)unlock_entries_any_holostar_us[i].list)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            break;
        case 2:
            unlock_entries_any_holostar_us[i].flag = (popup_seen_bits_us[(u32)unlock_entries_any_holostar_us[i].list >> 2] & (1 << ((u32)unlock_entries_any_holostar_us[i].list & 0x1F))) || challenge_mode_active();
            break;
        case 3:
            unlock_entries_any_holostar_us[i].flag = D_00142693[0] || challenge_mode_active();
            break;
        case 4:
        default:
            unlock_entries_any_holostar_us[i].flag = D_00142693[0] || challenge_mode_active();
            break;
        }
    }
}
/* localdecomp:end func_L23_0047ADF0 */
