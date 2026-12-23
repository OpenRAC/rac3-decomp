#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x18];
    f32 pos_z;
} SkillPointCrate;

/* localdecomp:start func_L01_0033C4B8 */
__asm__(".extern D_L01_001DCFB4, 4");

extern s32 level_current[];
extern s32 skill_point_12_crate_count;
extern void skill_point_award(s32 a0);

/* On level 8, counts calls made with a crate below height 330 and awards skill point 12 from the
   46th one on. */
void crate_skill_point_12_count(SkillPointCrate *crate) {
    if (level_current[0] == 8) {
        if (crate->pos_z < 330.0f) {
            skill_point_12_crate_count++;
        }
        if (skill_point_12_crate_count >= 46) {
            skill_point_award(12);
        }
    }
}
/* localdecomp:end func_L01_0033C4B8 */
