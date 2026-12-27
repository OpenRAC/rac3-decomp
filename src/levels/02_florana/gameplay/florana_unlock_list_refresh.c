#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L02_004722E0 */
extern struct UnlockListEntries unlock_list_entries[];
__asm__(".extern D_L02_002E9A38, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By kind: a
   progress bit (0 also passes in challenge mode, 2 does not), all bits of a list (1), or
   challenge mode alone, except that entry 0x1C3 is always set. */
void florana_unlock_list_refresh(void) {
    int i;
    int j;
    for (i = 0; unlock_list_entries[i].id; i++) {
        switch (unlock_list_entries[i].kind) {
        case 0:
            unlock_list_entries[i].flag = challenge_mode_active() ||
                (popup_seen_bits[(u32)unlock_list_entries[i].bits >> 2] & (1 << ((u32)unlock_list_entries[i].bits & 0x1F)));
            break;
        case 1:
            unlock_list_entries[i].flag = 1;
            for (j = 0; ((unsigned *)unlock_list_entries[i].bits)[j]; j++) {
                unlock_list_entries[i].flag = challenge_mode_active() ||
                    (unlock_list_entries[i].flag &&
                     (popup_seen_bits[((unsigned *)unlock_list_entries[i].bits)[j] >> 2] & (1 << (((unsigned *)unlock_list_entries[i].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_list_entries[i].flag = (popup_seen_bits[(u32)unlock_list_entries[i].bits >> 2] & (1 << ((u32)unlock_list_entries[i].bits & 0x1F))) != 0;
            break;
        case 3:
            /* BUG: the next line writes over this, so the byte has no effect, here and below. */
            unlock_list_entries[i].flag = D_00142693[0] != 0;
            unlock_list_entries[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_list_entries[i].id == 0x1C3) unlock_list_entries[i].flag = 1;
            else {
                unlock_list_entries[i].flag = D_00142693[0] != 0;
                unlock_list_entries[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L02_004722E0 */
