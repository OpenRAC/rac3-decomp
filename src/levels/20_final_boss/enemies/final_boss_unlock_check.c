#include "common.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/enemies/final_boss_unlock_check.h"

typedef struct { int key; int off; } UnlockLevelRow;

/* localdecomp:start func_L20_00438598 */
/* PAL port of the NTSC-U match src/us/levels/func_L20_00435998.c */

extern UnlockLevelRow final_boss_unlock_level_table[];
__asm__(".extern D_L20_002DB240, 16");
extern unsigned char level_visited[8];
__asm__(".extern D_1D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 if `challenge_mode_active` does, or if id is 0x67 and its own flag is set, or if id has a
   row in the table at `final_boss_unlock_level_table` whose value equals slot or whose entry in `level_visited` is set;
   else 0. */
int final_boss_unlock_check(int id, int slot) {
    int i;
    if (challenge_mode_active(id, slot) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; final_boss_unlock_level_table[i].key != 0; i++) {
        if (id == final_boss_unlock_level_table[i].key) {
            if (final_boss_unlock_level_table[i].off == slot || level_visited[final_boss_unlock_level_table[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L20_00438598 */
