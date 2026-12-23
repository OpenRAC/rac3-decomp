#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_29.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L29_004A7118 */
typedef struct UnlockMenuEntryRangerMissions {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockMenuEntryRangerMissions;
extern UnlockMenuEntryRangerMissions unlock_menu_entries_ranger_missions[];
__asm__(".extern D_L29_002EC018, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Recomputes the flag byte of every entry in the table at `unlock_menu_entries_ranger_missions` (probably whether each
   menu entry is unlocked), up to the entry with id 0. By kind it tests one bit of `popup_seen_bits`,
   all of a zero-ended list of bits, or challenge mode; challenge mode also passes kinds 0 and 1,
   and id 0x1C3 of the default kind is always set. */
void unlock_menu_refresh_entries_ranger_missions(void) {
    int index;
    int j;
    for (index = 0; unlock_menu_entries_ranger_missions[index].a0; index++) {
        switch (unlock_menu_entries_ranger_missions[index].kind) {
        case 0:
            unlock_menu_entries_ranger_missions[index].flag = challenge_mode_active() ||
                (popup_seen_bits[unlock_menu_entries_ranger_missions[index].c >> 2] & (1 << (unlock_menu_entries_ranger_missions[index].c & 0x1F)));
            break;
        case 1:
            unlock_menu_entries_ranger_missions[index].flag = 1;
            for (j = 0; ((unsigned *)unlock_menu_entries_ranger_missions[index].c)[j]; j++) {
                unlock_menu_entries_ranger_missions[index].flag = challenge_mode_active() ||
                    (unlock_menu_entries_ranger_missions[index].flag &&
                     (popup_seen_bits[((unsigned *)unlock_menu_entries_ranger_missions[index].c)[j] >> 2] & (1 << (((unsigned *)unlock_menu_entries_ranger_missions[index].c)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_menu_entries_ranger_missions[index].flag = (popup_seen_bits[unlock_menu_entries_ranger_missions[index].c >> 2] & (1 << (unlock_menu_entries_ranger_missions[index].c & 0x1F))) != 0;
            break;
        case 3:
            unlock_menu_entries_ranger_missions[index].flag = D_00142693[0] != 0;
            unlock_menu_entries_ranger_missions[index].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_menu_entries_ranger_missions[index].a0 == 0x1C3) unlock_menu_entries_ranger_missions[index].flag = 1;
            else {
                unlock_menu_entries_ranger_missions[index].flag = D_00142693[0] != 0;
                unlock_menu_entries_ranger_missions[index].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L29_004A7118 */
