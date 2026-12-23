#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L08_003FD438 (src/levels/08_aquatos/L08_003FD438.c) */
/* localdecomp:start func_L08_003FA8D8 */
typedef struct { int key; int off; } LevelGatedIdRow;
extern LevelGatedIdRow level_gated_id_rows_aquatos_us[];
__asm__(".extern D_L08_002D0E00, 16");
extern unsigned char level_visited_us[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge_mode_active says so, or when the key a0 is found in a table and its
 * offset matches a1 or its flag byte is set; key 0x67 tests a fixed flag byte. */
int level_gated_id_is_available_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; level_gated_id_rows_aquatos_us[i].key != 0; i++) {
        if (a0 == level_gated_id_rows_aquatos_us[i].key) {
            if (level_gated_id_rows_aquatos_us[i].off == a1 || level_visited_us[level_gated_id_rows_aquatos_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L08_003FA8D8 */
