#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_0021f6c0.h"

/* localdecomp:start func_L03_00449C30 */
extern s32 map_path_table[];
extern s32 func_L03_00449C80(void *a0, s32 a1);
/* Calls func_L03_00449C80 with entry a1 of the table `map_path_table`; returns 0 for -1 or an
   empty entry. */
s32 map_path_start_by_index(void *a0, s32 index) {
    s32 entry;
    if (index == -1) return 0;
    entry = map_path_table[index];
    if (entry == 0) return 0;
    return func_L03_00449C80(a0, entry);
}
/* localdecomp:end func_L03_00449C30 */
