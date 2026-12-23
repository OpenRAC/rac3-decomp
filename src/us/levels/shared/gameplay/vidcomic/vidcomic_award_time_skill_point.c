#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_00357B88 (src/levels/shared/L30_00357570.c) */
/* localdecomp:start func_L30_00356A80 */
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern s32 D_L30_001E1428_00356A80;
__asm__(".extern D_L30_001E1428_00356A80, 16");
extern void skill_point_award(s32);

/* Unlocks one of five level-specific entries (25 to 29) with `skill_point_award` when the current
 * level id (31 to 35) has a score at or below its own threshold. */
void vidcomic_award_time_skill_point(void) {
    switch (level_current_us) {
    case 31:
        if (D_L30_001E1428_00356A80 <= 9600) {
            skill_point_award(25);
        }
        break;
    case 32:
        if (D_L30_001E1428_00356A80 <= 17100) {
            skill_point_award(26);
        }
        break;
    case 33:
        if (D_L30_001E1428_00356A80 <= 7800) {
            skill_point_award(27);
        }
        break;
    case 34:
        if (D_L30_001E1428_00356A80 <= 6600) {
            skill_point_award(28);
        }
        break;
    case 35:
        if (D_L30_001E1428_00356A80 <= 7200) {
            skill_point_award(29);
        }
        break;
    }
}
/* localdecomp:end func_L30_00356A80 */
