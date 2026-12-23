#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/05_daxx/gameplay/unlock_entries_refresh_any_daxx.h"

typedef struct UnlockListEntry {
    int key;
    int a4;
    int a8;
    unsigned bits;
    int mode;
    unsigned char unlocked;
} UnlockListEntry;

/* localdecomp:start func_L05_004961F0 */
/* PAL port of the NTSC-U match src/us/levels/func_L05_004922D0.c */

extern UnlockListEntry unlock_entries_any[];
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
    while (unlock_entries_any[i].key) {
        switch (unlock_entries_any[i].mode) {
        case 0:
            unlock_entries_any[i].unlocked = (popup_seen_bits[unlock_entries_any[i].bits >> 2] & (1 << (unlock_entries_any[i].bits & 0x1F))) || challenge_mode_active();
            next = i + 1;
            break;
        case 1:
            unlock_entries_any[i].unlocked = 0;
            next = i + 1;
            for (j = 0; ((unsigned *)unlock_entries_any[i].bits)[j]; j++) {
                unlock_entries_any[i].unlocked = unlock_entries_any[i].unlocked ||
                    (popup_seen_bits[((unsigned *)unlock_entries_any[i].bits)[j] >> 2] & (1 << (((unsigned *)unlock_entries_any[i].bits)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = next;
            continue;
        case 2:
            unlock_entries_any[i].unlocked = (popup_seen_bits[unlock_entries_any[i].bits >> 2] & (1 << (unlock_entries_any[i].bits & 0x1F))) || challenge_mode_active();
            next = i + 1;
            break;
        case 3:
        case 4:
        default:
            unlock_entries_any[i].unlocked = D_00142693[0] || challenge_mode_active();
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L05_004961F0 */
