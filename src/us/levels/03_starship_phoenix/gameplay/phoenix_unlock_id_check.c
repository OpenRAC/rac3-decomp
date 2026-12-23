#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_004070C8 (src/levels/03_starship_phoenix/L03_004070C8.c) */
/* localdecomp:start func_L03_00404848 */
typedef struct { int key; int off; } UnlockIdRequirement;
extern UnlockIdRequirement unlock_id_requirements_phoenix_us[];
__asm__(".extern D_L03_002D0940, 16");
extern unsigned char level_visited_us[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge_mode_active is set, or for id 0x67 when a global flag is nonzero,
 * otherwise looks the id up in a table and returns whether its flag byte is set (or the offset
 * matches a1). */
int phoenix_unlock_id_check_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; unlock_id_requirements_phoenix_us[i].key != 0; i++) {
        if (a0 == unlock_id_requirements_phoenix_us[i].key) {
            if (unlock_id_requirements_phoenix_us[i].off == a1 || level_visited_us[unlock_id_requirements_phoenix_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L03_00404848 */
