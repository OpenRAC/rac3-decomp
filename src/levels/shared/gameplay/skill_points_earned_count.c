#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00494088 */
extern u8 skill_point_flags[];

/* Counts the set entries among the first 32 skill point flags and returns the total. */
s32 skill_points_earned_count(void) {
    s32 count = 0;
    s32 i;
    for (i = 0; i < 32; i++) {
        if (skill_point_flags[i] != 0) {
            count++;
        }
    }
    return count;
}
/* localdecomp:end func_L01_00494088 */
