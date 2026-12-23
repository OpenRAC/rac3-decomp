#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_05.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L11_003F3560 */
typedef struct { int key; int off; } ObaniUnlockLevelEntry;
extern ObaniUnlockLevelEntry obani_unlock_level_table[];
__asm__(".extern D_L11_002D4500, 16");
extern unsigned char level_visited[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* the code of `unlock_by_level_visited_daxx`, with level 11's table */
int obani_entry_unlocked_by_level(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; obani_unlock_level_table[i].key != 0; i++) {
        if (a0 == obani_unlock_level_table[i].key) {
            if (obani_unlock_level_table[i].off == a1 || level_visited[obani_unlock_level_table[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L11_003F3560 */
