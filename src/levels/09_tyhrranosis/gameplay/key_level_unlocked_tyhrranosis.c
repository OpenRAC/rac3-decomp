#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L09_00433068 */
typedef struct {
    /* 0x00 */ int key;
    /* 0x04 */ int index;
} KeyLevelEntry;
extern KeyLevelEntry key_level_table_tyhrranosis[];
__asm__(".extern D_L09_002D1D80, 16");
extern unsigned char level_visited[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern s32 challenge_mode_active(void);

/* Returns 1 in challenge mode. Otherwise, for key 0x67 tests one flag byte; for a key found in
   the level's table, returns 1 if the table's index equals the given one or that index's flag is
   set; else 0. */
int key_level_unlocked_tyhrranosis(int key, int index) {
    int i;
    if (challenge_mode_active() != 0) return 1;
    if (key == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; key_level_table_tyhrranosis[i].key != 0; i++) {
        if (key == key_level_table_tyhrranosis[i].key) {
            if (key_level_table_tyhrranosis[i].index == index || level_visited[key_level_table_tyhrranosis[i].index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L09_00433068 */
