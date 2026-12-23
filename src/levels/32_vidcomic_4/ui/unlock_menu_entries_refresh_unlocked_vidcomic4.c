#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_32.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L32_00472238 */
typedef struct MenuUnlockRow {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} MenuUnlockRow;
extern MenuUnlockRow unlock_menu_entries[];
__asm__(".extern D_L32_002EC698, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes the available flag of every entry in the table at `unlock_menu_entries` from its unlock
   condition: single bits, bit lists or other flags, mostly overridden by challenge mode. */
void unlock_menu_entries_refresh_unlocked_vidcomic4(void) {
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
/* localdecomp:end func_L32_00472238 */
