#include "common.h"
#include "names/levels/data_06.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/unlock_menu_refresh_entries_phoenix_attack.h"

typedef struct UnlockMenuEntryVidcomic {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockMenuEntryVidcomic;

/* localdecomp:start func_L06_0047ED70 */
/* PAL port of the NTSC-U match src/us/levels/func_L06_0047B730.c */

extern UnlockMenuEntryVidcomic unlock_menu_entries[];
__asm__(".extern D_L06_002EA058, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Recomputes the flag of every entry in the table `unlock_menu_entries` (ends at id 0). The entry's
   kind picks the rule: a bit of `popup_seen_bits`, all bits of a zero-ended list, or `challenge_mode_active`
   (probably challenge mode), which also overrides most of them. */
void unlock_menu_refresh_entries_phoenix_attack(void) {
    int i;
    int j;
    for (i = 0; unlock_menu_entries[i].a0; i++) {
        switch (unlock_menu_entries[i].kind) {
        case 0:
            unlock_menu_entries[i].flag = challenge_mode_active() ||
                (popup_seen_bits[unlock_menu_entries[i].c >> 2] & (1 << (unlock_menu_entries[i].c & 0x1F)));
            break;
        case 1:
            unlock_menu_entries[i].flag = 1;
            for (j = 0; ((unsigned *)unlock_menu_entries[i].c)[j]; j++) {
                unlock_menu_entries[i].flag = challenge_mode_active() ||
                    (unlock_menu_entries[i].flag &&
                     (popup_seen_bits[((unsigned *)unlock_menu_entries[i].c)[j] >> 2] & (1 << (((unsigned *)unlock_menu_entries[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_menu_entries[i].flag = (popup_seen_bits[unlock_menu_entries[i].c >> 2] & (1 << (unlock_menu_entries[i].c & 0x1F))) != 0;
            break;
        case 3:
            unlock_menu_entries[i].flag = D_00142693[0] != 0;
            unlock_menu_entries[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_menu_entries[i].a0 == 0x1C3) unlock_menu_entries[i].flag = 1;
            else {
                unlock_menu_entries[i].flag = D_00142693[0] != 0;
                unlock_menu_entries[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L06_0047ED70 */
