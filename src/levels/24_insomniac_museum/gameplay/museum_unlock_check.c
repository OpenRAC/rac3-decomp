#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_00401EE0 */
typedef struct { int key; int off; } MuseumUnlockLevelUs;
extern MuseumUnlockLevelUs museum_unlock_level_table[];
__asm__(".extern D_L24_002CF500, 16");
extern unsigned char level_visited[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 if challenge mode is active, or if id passes its unlock test: id 0x67 needs the flag
   at 0x14271D, ids listed in the table need their entry to equal index or its flag to be set.
   Otherwise returns 0. */
int museum_unlock_check(int id, int index) {
    int i;
    if (challenge_mode_active(id, index) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; museum_unlock_level_table[i].key != 0; i++) {
        if (id == museum_unlock_level_table[i].key) {
            if (museum_unlock_level_table[i].off == index || level_visited[museum_unlock_level_table[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L24_00401EE0 */
