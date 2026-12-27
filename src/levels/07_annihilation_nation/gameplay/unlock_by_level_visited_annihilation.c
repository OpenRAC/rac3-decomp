#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "structs/enemies_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L07_0041A4B8 */
extern struct UnlockLevelTable unlock_level_table_annihilation[];
__asm__(".extern D_L07_002D3200, 16");
extern unsigned char level_visited[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 if `challenge_mode_active` is true, or if id passes its unlock test: id 0x67 needs one
   global flag, ids listed in the table need their entry to equal index or its flag to be set.
   Otherwise returns 0. */
int unlock_by_level_visited_annihilation(int id, int index) {
    int i;
    if (challenge_mode_active(id, index) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; unlock_level_table_annihilation[i].key != 0; i++) {
        if (id == unlock_level_table_annihilation[i].key) {
            if (unlock_level_table_annihilation[i].flag_index == index || level_visited[unlock_level_table_annihilation[i].flag_index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_0041A4B8 */
