#include "common.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L18_004AA970 */
extern MenuRowsRefreshUnlockedVidcomic4ForceableView aridia_unlock_list_forced_entry_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Refreshes a table of flags: for each entry, sets its flag from a bit (or all bits of a list) in
 * the global flag array, forced on by challenge_mode_active, depending on the entry mode. */
void aridia_unlock_list_refresh_forced_entry_us(void) {
    s32 i = 0;
    s32 n;
    while (aridia_unlock_list_forced_entry_us[i].unk_00 != 0) {
        switch (aridia_unlock_list_forced_entry_us[i].mode) {
        case 0: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &aridia_unlock_list_forced_entry_us[i];
            u8 v = 0;
            if (challenge_mode_active() || (popup_seen_bits_us[aridia_unlock_list_forced_entry_us[i].c.bit >> 2] & (1 << (aridia_unlock_list_forced_entry_us[i].c.bit & 31)))) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            aridia_unlock_list_forced_entry_us[i].flag = 1;
            n = i + 1;
            for (k = 0; aridia_unlock_list_forced_entry_us[i].c.list[k] != 0; k++) {
                MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &aridia_unlock_list_forced_entry_us[i];
                u8 v = 0;
                if (challenge_mode_active() || (e->flag && (popup_seen_bits_us[aridia_unlock_list_forced_entry_us[i].c.list[k] >> 2] & (1 << (aridia_unlock_list_forced_entry_us[i].c.list[k] & 31))))) v = 1;
                e->flag = v;
            }
            break;
        }
        case 2: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &aridia_unlock_list_forced_entry_us[i];
            n = i + 1;
            e->flag = (popup_seen_bits_us[aridia_unlock_list_forced_entry_us[i].c.bit >> 2] & (1 << (aridia_unlock_list_forced_entry_us[i].c.bit & 31))) != 0;
            break;
        }
        case 3: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &aridia_unlock_list_forced_entry_us[i];
            n = i + 1;
            e->flag = D_00142693[0] != 0;
            e->flag = challenge_mode_active();
            break;
        }
        case 4:
        default: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &aridia_unlock_list_forced_entry_us[i];
            if (e->unk_00 == 0x1C3) {
                n = i + 1;
                e->flag = 1;
            } else {
                n = i + 1;
                e->flag = D_00142693[0] != 0;
                e->flag = challenge_mode_active();
            }
            break;
        }
        }
        i = n;
    }
}
/* localdecomp:end func_L18_004AA970 */
