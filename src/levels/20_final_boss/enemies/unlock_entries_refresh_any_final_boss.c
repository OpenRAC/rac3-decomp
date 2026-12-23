#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/enemies/unlock_entries_refresh_any_final_boss.h"

typedef struct UnlockListEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockListEntry;

/* localdecomp:start func_L20_004BCDD8 */
/* PAL port of the NTSC-U match src/us/levels/func_L20_004B8F78.c */

extern UnlockListEntry unlock_entries_any[];
__asm__(".extern D_L20_002F6008, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes the flag of every row in the table at `unlock_entries_any` (probably whether a menu entry
   is unlocked). The flag is set by one progress bit, by any bit in a list, or by a fixed byte,
   and always by challenge mode. */
void unlock_entries_refresh_any_final_boss(void) {
    int i;
    int j;
    int next;
    i = 0;
    while (unlock_entries_any[i].a0) {
        switch (unlock_entries_any[i].kind) {
        case 0:
            unlock_entries_any[i].flag = (popup_seen_bits[unlock_entries_any[i].c >> 2] & (1 << (unlock_entries_any[i].c & 0x1F))) || challenge_mode_active();
            next = i + 1;
            break;
        case 1:
            unlock_entries_any[i].flag = 0;
            next = i + 1;
            for (j = 0; ((unsigned *)unlock_entries_any[i].c)[j]; j++) {
                unlock_entries_any[i].flag = unlock_entries_any[i].flag ||
                    (popup_seen_bits[((unsigned *)unlock_entries_any[i].c)[j] >> 2] & (1 << (((unsigned *)unlock_entries_any[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            i = next;
            continue;
        case 2:
            unlock_entries_any[i].flag = (popup_seen_bits[unlock_entries_any[i].c >> 2] & (1 << (unlock_entries_any[i].c & 0x1F))) || challenge_mode_active();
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
/* localdecomp:end func_L20_004BCDD8 */
