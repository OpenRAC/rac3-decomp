#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_0040F070 */
typedef struct {
    /* 0x00 */ int key;
    /* 0x04 */ int off;
} LevelUnlockEntry;
extern LevelUnlockEntry level_unlock_table_thran[];
__asm__(".extern D_L19_002D3F80, 16");
extern unsigned char level_visited[8];
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 in challenge mode. Otherwise, for id 0x67 it returns whether the flag at `tyhrranosis_boss_defeated_flag`
   is set; for an id in the level's table it returns 1 when the table's index equals the second
   argument or that byte of `level_visited` is set. Returns 0 for anything else. */
int level_unlock_available_thran(int id, int index) {
    int i;
    if (challenge_mode_active(id, index) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; level_unlock_table_thran[i].key != 0; i++) {
        if (id == level_unlock_table_thran[i].key) {
            if (level_unlock_table_thran[i].off == index || level_visited[level_unlock_table_thran[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L19_0040F070 */
