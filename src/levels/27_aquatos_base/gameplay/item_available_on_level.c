#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_27.h"
#include "names/levels/level_27.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L27_003F3290 */
typedef struct { int key; int level; } ItemLevelEntry;
extern ItemLevelEntry item_level_table[];
__asm__(".extern D_L27_002D3E40, 16");
extern unsigned char level_visited[8];
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns whether an item is available on the given level: always in challenge mode, for item
   0x67 when `tyhrranosis_boss_defeated_flag` is set, and for listed items on their level or once that level's byte at
   `level_visited` is set. */
int item_available_on_level(int item, int level) {
    int i;
    if (challenge_mode_active(item, level) != 0) return 1;
    if (item == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; item_level_table[i].key != 0; i++) {
        if (item == item_level_table[i].key) {
            if (item_level_table[i].level == level || level_visited[item_level_table[i].level] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L27_003F3290 */
