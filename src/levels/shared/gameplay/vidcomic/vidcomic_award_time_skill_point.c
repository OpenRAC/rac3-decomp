#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00357B88 */
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern s32 vidcomic_final_time;
__asm__(".extern D_L30_001E1428, 16");
extern void skill_point_award(s32);

/* Awards the current vid-comic level's time-trial skill point when the final time (in frames) is
   within that level's limit; levels 31-35 have one. */
void vidcomic_award_time_skill_point(void) {
    switch (level_current) {
    case 31:
        if (vidcomic_final_time <= 8000) {
            skill_point_award(25);
        }
        break;
    case 32:
        if (vidcomic_final_time <= 14250) {
            skill_point_award(26);
        }
        break;
    case 33:
        if (vidcomic_final_time <= 6500) {
            skill_point_award(27);
        }
        break;
    case 34:
        if (vidcomic_final_time <= 5500) {
            skill_point_award(28);
        }
        break;
    case 35:
        if (vidcomic_final_time <= 6000) {
            skill_point_award(29);
        }
        break;
    }
}
/* localdecomp:end func_L30_00357B88 */
