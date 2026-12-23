#include "common.h"
#include "names/us/levels/level_27.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L27_003F3290 (src/levels/27_aquatos_base/L27_003F3290.c) */
/* localdecomp:start func_L27_003F0E30 */
typedef struct { int key; int off; } ItemLevelEntry;
extern ItemLevelEntry item_level_table_aquatos_base_us[];
__asm__(".extern D_L27_002D3E00, 16");
extern unsigned char level_visited_us[8];
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge_mode_active is set, or when the id's entry in table `item_level_table_aquatos_base_us`
 * matches a1 or its flag is nonzero (0x67 uses a global byte), else 0. */
int item_available_on_level_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; item_level_table_aquatos_base_us[i].key != 0; i++) {
        if (a0 == item_level_table_aquatos_base_us[i].key) {
            if (item_level_table_aquatos_base_us[i].off == a1 || level_visited_us[item_level_table_aquatos_base_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L27_003F0E30 */
