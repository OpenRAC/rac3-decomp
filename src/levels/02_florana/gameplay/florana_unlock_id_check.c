#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_003F2870 */
typedef struct { int id; int flag_index; } UnlockIdRequirement;
extern int challenge_mode_active(int, int);
extern UnlockIdRequirement unlock_id_requirements[];
extern unsigned char tyhrranosis_boss_defeated_flag[];
extern unsigned char level_visited[] __attribute__((section(".sdata")));

/* Returns 1 if entry id is available: always in challenge mode; id 0x67 depends on a saved byte;
   an id listed in the table needs its flag index to equal extra_flag or its flag byte to be set;
   other ids are not available. Probably an unlock test. */
int florana_unlock_id_check(int id, int extra_flag) {
    int i;

    if (challenge_mode_active(id, extra_flag) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; unlock_id_requirements[i].id != 0; i++) {
        if (id == unlock_id_requirements[i].id) {
            if (unlock_id_requirements[i].flag_index == extra_flag || level_visited[unlock_id_requirements[i].flag_index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L02_003F2870 */
