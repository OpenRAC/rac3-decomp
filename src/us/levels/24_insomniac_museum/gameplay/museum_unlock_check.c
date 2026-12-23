#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L24_00401EE0 (src/levels/24_insomniac_museum/L24_00401EE0.c) */
/* localdecomp:start func_L24_003FF720 */
typedef struct { int key; int off; } MuseumUnlockLevelUs;
extern MuseumUnlockLevelUs museum_unlock_level_table_us[];
__asm__(".extern D_L24_002CF4C0, 16");
extern unsigned char level_visited_us[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge mode is active or a flag keyed by a0 is set (a0 0x67 reads a fixed flag,
 * others look up a key table, which also matches a1); else 0. */
int museum_unlock_check_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; museum_unlock_level_table_us[i].key != 0; i++) {
        if (a0 == museum_unlock_level_table_us[i].key) {
            if (museum_unlock_level_table_us[i].off == a1 || level_visited_us[museum_unlock_level_table_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L24_003FF720 */
