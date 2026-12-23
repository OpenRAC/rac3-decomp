#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_22.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L22_0041F3B8 */
typedef struct { int key; int index; } ItemLevelEntry;
extern ItemLevelEntry item_level_table[];
__asm__(".extern D_L22_002D3000, 16");
extern unsigned char level_visited[8];
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 if `challenge_mode_active` (the challenge-mode check) passes, or if key is found in this
   level's table with a matching index or with the `level_visited` byte for the table's index set. Key
   0x67 instead tests the byte `tyhrranosis_boss_defeated_flag`. Otherwise returns 0. */
int item_available_on_level_mylon(int key, int index) {
    int i;
    if (challenge_mode_active(key, index) != 0) return 1;
    if (key == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; item_level_table[i].key != 0; i++) {
        if (key == item_level_table[i].key) {
            if (item_level_table[i].index == index || level_visited[item_level_table[i].index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L22_0041F3B8 */
