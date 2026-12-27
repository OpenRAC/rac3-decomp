#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/05_daxx/gameplay/unlock_entries_refresh_any_daxx.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L05_004961F0 */
extern struct UnlockEntriesAny unlock_entries_any[];
__asm__(".extern D_L05_002EEE08, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit, any bit of a list, or the byte D_00142693; challenge mode always sets it. */
void unlock_entries_refresh_any_daxx(void) {
    int i;
    int j;
    int next;
    i = 0;
    while (unlock_entries_any[i].active) {
        switch (unlock_entries_any[i].kind) {
        case 0:
            unlock_entries_any[i].flag = (popup_seen_bits[(u32)unlock_entries_any[i].list >> 2] & (1 << ((u32)unlock_entries_any[i].list & 0x1F))) || challenge_mode_active();
            next = i + 1;
            break;
        case 1:
            unlock_entries_any[i].flag = 0;
            next = i + 1;
            for (j = 0; ((unsigned *)unlock_entries_any[i].list)[j]; j++) {
                unlock_entries_any[i].flag = unlock_entries_any[i].flag ||
                    (popup_seen_bits[((unsigned *)unlock_entries_any[i].list)[j] >> 2] & (1 << (((unsigned *)unlock_entries_any[i].list)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = next;
            continue;
        case 2:
            unlock_entries_any[i].flag = (popup_seen_bits[(u32)unlock_entries_any[i].list >> 2] & (1 << ((u32)unlock_entries_any[i].list & 0x1F))) || challenge_mode_active();
            next = i + 1;
            break;
        case 3:
        case 4:
        default:
            unlock_entries_any[i].flag = D_00142693[0] || challenge_mode_active();
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L05_004961F0 */
