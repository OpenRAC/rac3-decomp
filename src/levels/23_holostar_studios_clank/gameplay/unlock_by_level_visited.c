#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L23_003FCA50 */
extern struct UnlockLevelTable unlock_level_table[];
__asm__(".extern D_L23_002D2680, 16");
extern unsigned char level_visited[8];
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 if `challenge_mode_active` does. Otherwise, id 0x67 returns whether `tyhrranosis_boss_defeated_flag` is set, and
   any other id is looked up in a table: it returns 1 if the entry's index equals `index` or the
   flag at that index in `level_visited` is set. */
int unlock_by_level_visited(int id, int index) {
    int i;
    if (challenge_mode_active(id, index) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; unlock_level_table[i].key != 0; i++) {
        if (id == unlock_level_table[i].key) {
            if (unlock_level_table[i].flag_index == index || level_visited[unlock_level_table[i].flag_index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L23_003FCA50 */
