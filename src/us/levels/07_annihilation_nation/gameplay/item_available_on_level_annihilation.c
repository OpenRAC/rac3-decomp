#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L07_00417ED8 */
typedef struct { int key; int off; } ItemLevelEntry;
extern ItemLevelEntry item_level_table_annihilation_us[];
__asm__(".extern D_L07_002D31C0, 16");
extern unsigned char level_visited_us[8];
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge_mode_active is set, or for key 0x67 when `tyhrranosis_boss_defeated_flag_us` is non-zero, or when
 * the key's table entry in `item_level_table_annihilation_us` matches a1 or its flag in `level_visited_us` is set; else 0. */
int item_available_on_level_annihilation_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; item_level_table_annihilation_us[i].key != 0; i++) {
        if (a0 == item_level_table_annihilation_us[i].key) {
            if (item_level_table_annihilation_us[i].off == a1 || level_visited_us[item_level_table_annihilation_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_00417ED8 */
