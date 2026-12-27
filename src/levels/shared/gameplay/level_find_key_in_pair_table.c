#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_004700B8 */
extern u32 level_current[];
extern s32 level_key_table_starts[];
extern s32 level_key_table[];
/* Searches the current level's slice of a value table for the given value. Returns its index, -1
   if it is not there, or 0 when the level number is 19 or more. */
s32 level_find_key_in_pair_table(s32 value) {
    u32 level;
    s32 i;
    level = level_current[0];
    if (level >= 19) {
        return 0;
    }
    for (i = level_key_table_starts[level]; i < level_key_table_starts[level + 1]; i++) {
        if (level_key_table[i] == value) {
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L04_004700B8 */
