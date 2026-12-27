#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L02_0046E600 */
extern struct UnlockListEntries unlock_list_entries_florana_us[];
__asm__(".extern D_L02_002E9A88, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks a table of entries and sets each entry's flag from a global bit array: by kind, a single
 * bit, all bits in a list, one bit alone, or a fixed flag, ORed with a helper `challenge_mode_active`
 * result. */
void florana_unlock_list_refresh_us(void) {
    int i;
    int j;
    for (i = 0; unlock_list_entries_florana_us[i].id; i++) {
        switch (unlock_list_entries_florana_us[i].kind) {
        case 0:
            unlock_list_entries_florana_us[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[(u32)unlock_list_entries_florana_us[i].bits >> 2] & (1 << ((u32)unlock_list_entries_florana_us[i].bits & 0x1F)));
            break;
        case 1:
            unlock_list_entries_florana_us[i].flag = 1;
            for (j = 0; ((unsigned *)unlock_list_entries_florana_us[i].bits)[j]; j++) {
                unlock_list_entries_florana_us[i].flag = challenge_mode_active() ||
                    (unlock_list_entries_florana_us[i].flag &&
                     (popup_seen_bits_us[((unsigned *)unlock_list_entries_florana_us[i].bits)[j] >> 2] & (1 << (((unsigned *)unlock_list_entries_florana_us[i].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_list_entries_florana_us[i].flag = (popup_seen_bits_us[(u32)unlock_list_entries_florana_us[i].bits >> 2] & (1 << ((u32)unlock_list_entries_florana_us[i].bits & 0x1F))) != 0;
            break;
        case 3:
            /* BUG: the next line writes over this, so the byte has no effect, here and below. */
            unlock_list_entries_florana_us[i].flag = D_00142693[0] != 0;
            unlock_list_entries_florana_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_list_entries_florana_us[i].id == 0x1C3) unlock_list_entries_florana_us[i].flag = 1;
            else {
                unlock_list_entries_florana_us[i].flag = D_00142693[0] != 0;
                unlock_list_entries_florana_us[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L02_0046E600 */
