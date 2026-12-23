#include "common.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L11_003F3560 (src/levels/11_obani_moons/L11_003F3560.c) */
/* localdecomp:start func_L11_003F0CE0 */
typedef struct { int key; int off; } ObaniUnlockLevelEntry;
extern ObaniUnlockLevelEntry obani_unlock_level_table_us[];
__asm__(".extern D_L11_002D44C0, 16");
extern unsigned char level_visited_us[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* the code of func_L05_00413A00, with level 11's table */
/* Returns 1 when challenge_mode_active says so, when a0 is 0x67 and a flag is set, or when a0
 * matches a key in level 11's table and its entry or a flag is set; else 0. */
int obani_entry_unlocked_by_level_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; obani_unlock_level_table_us[i].key != 0; i++) {
        if (a0 == obani_unlock_level_table_us[i].key) {
            if (obani_unlock_level_table_us[i].off == a1 || level_visited_us[obani_unlock_level_table_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L11_003F0CE0 */
