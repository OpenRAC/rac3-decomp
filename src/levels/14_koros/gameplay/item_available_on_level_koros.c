#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_14.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L14_004047D8 */
typedef struct { int key; int required; } ItemLevelEntry;
extern ItemLevelEntry item_level_table[];
__asm__(".extern D_L14_002D3240, 16");
extern unsigned char level_visited[8];
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 in challenge mode. Otherwise id 0x67 follows the byte at `tyhrranosis_boss_defeated_flag`, and an id
   listed in the table passes if the index given is its required one or that one's byte in
   `level_visited` is set. Unlisted ids return 0. */
int item_available_on_level_koros(int id, int index) {
    int i;
    if (challenge_mode_active(id, index) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; item_level_table[i].key != 0; i++) {
        if (id == item_level_table[i].key) {
            if (item_level_table[i].required == index || level_visited[item_level_table[i].required] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L14_004047D8 */
