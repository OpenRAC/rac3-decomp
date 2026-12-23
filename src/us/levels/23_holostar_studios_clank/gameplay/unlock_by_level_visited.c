#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L23_003FCA50 (src/levels/23_holostar_studios_clank/L23_003FCA50.c) */
typedef struct { int key; int off; } UnlockFlagLink;

/* localdecomp:start func_L23_003FA4A0 */
extern UnlockFlagLink unlock_level_table_holostar_us[];
__asm__(".extern D_L23_002D26C0, 16");
extern unsigned char level_visited_us[8];
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when `challenge_mode_active` (challenge_mode_active) says so, or when a lookup of a0 in the
 * level's key/offset table matches a1 or a set flag byte; id 0x67 checks a separate byte instead. */
int unlock_by_level_visited_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; unlock_level_table_holostar_us[i].key != 0; i++) {
        if (a0 == unlock_level_table_holostar_us[i].key) {
            if (unlock_level_table_holostar_us[i].off == a1 || level_visited_us[unlock_level_table_holostar_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L23_003FA4A0 */
