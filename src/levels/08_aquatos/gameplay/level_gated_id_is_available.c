#include "common.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/variants/levels/08_aquatos/gameplay/level_gated_id_is_available.h"

typedef struct { int key; int off; } LevelGatedIdRow;

/* localdecomp:start func_L08_003FD438 */
/* PAL port of the NTSC-U match src/us/levels/func_L08_003FA8D8.c */

extern LevelGatedIdRow level_gated_id_rows_aquatos[];
__asm__(".extern D_L08_002D0E40, 16");
extern unsigned char level_visited[8];
__asm__(".extern D_1D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 if the pair is satisfied: always in challenge mode; for id 0x67, when `tyhrranosis_boss_defeated_flag` is
   set; otherwise when the id is listed in `level_gated_id_rows_aquatos` with that same number or with its
   `level_visited` byte set. */
int level_gated_id_is_available(int id, int index) {
    int i;
    if (challenge_mode_active(id, index) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; level_gated_id_rows_aquatos[i].key != 0; i++) {
        if (id == level_gated_id_rows_aquatos[i].key) {
            if (level_gated_id_rows_aquatos[i].off == index || level_visited[level_gated_id_rows_aquatos[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L08_003FD438 */
