#include "common.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/enemies_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L20_00435998 */
extern struct UnlockLevelTable unlock_level_table_final_boss_us[];
__asm__(".extern D_L20_002DB200, 16");
extern unsigned char level_visited_us[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge mode is active, or for key 0x67 when a global byte is set; otherwise
 * looks the key up in a table and returns 1 if its entry matches the argument or its indexed flag
 * is set, else 0. */
int unlock_by_level_visited_final_boss_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; unlock_level_table_final_boss_us[i].key != 0; i++) {
        if (a0 == unlock_level_table_final_boss_us[i].key) {
            if (unlock_level_table_final_boss_us[i].flag_index == a1 || level_visited_us[unlock_level_table_final_boss_us[i].flag_index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L20_00435998 */
