#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L05_00413A00 */
typedef struct { int id; int flag_index; } UnlockLevelEntry;
extern UnlockLevelEntry unlock_level_table[];
__asm__(".extern D_L05_002D3F00, 16");
extern unsigned char level_visited[8];
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 if entry id is available: always in challenge mode; id 0x67 depends on a saved byte;
   an id listed in the table needs its flag index to equal extra_flag or its flag byte to be set;
   other ids are not available. Probably an unlock test. */
int unlock_by_level_visited_daxx(int id, int extra_flag) {
    int i;
    if (challenge_mode_active(id, extra_flag) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; unlock_level_table[i].id != 0; i++) {
        if (id == unlock_level_table[i].id) {
            if (unlock_level_table[i].flag_index == extra_flag || level_visited[unlock_level_table[i].flag_index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L05_00413A00 */
