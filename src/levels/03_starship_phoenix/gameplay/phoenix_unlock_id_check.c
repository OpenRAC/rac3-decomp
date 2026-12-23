#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/phoenix_unlock_id_check.h"

typedef struct { int id; int required; } UnlockIdRequirement;

/* localdecomp:start func_L03_004070C8 */
/* PAL port of the NTSC-U match src/us/levels/func_L03_00404848.c */

extern UnlockIdRequirement unlock_id_requirements[];
__asm__(".extern D_L03_002D0900, 16");
extern unsigned char level_visited[8];
__asm__(".extern D_1D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when `challenge_mode_active` (challenge mode) holds. Otherwise id 0x67 follows the byte at
   `tyhrranosis_boss_defeated_flag`, and an id listed in `unlock_id_requirements` passes if a1 is its required entry or that
   entry's flag in `level_visited` is set; unlisted ids return 0. */
int phoenix_unlock_id_check(int id, int entry) {
    int i;
    if (challenge_mode_active(id, entry) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; unlock_id_requirements[i].id != 0; i++) {
        if (id == unlock_id_requirements[i].id) {
            if (unlock_id_requirements[i].required == entry || level_visited[unlock_id_requirements[i].required] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L03_004070C8 */
