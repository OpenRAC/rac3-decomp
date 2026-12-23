#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003CB910 (src/levels/03_starship_phoenix/L03_003CB5E0.c): 2500 -> 3000 */
/* localdecomp:start func_L03_003C99E8 */
typedef struct {
    u8 pad[0x7C];
    s32 f7C;
    u8 pad2[0x0C];
    s32 f8C;
    s32 f90;
} PhoenixSkillPointVars;
extern u8 story_flags_us[];
extern u8 hero_position_us[];
extern s16 armor_worn_us[];
__asm__(".extern D_001426A0, 16");
extern void skill_point_award(s32);
extern s32 func_00382380(void *, s32, s32);

/* Checks three unlock conditions (five stat bytes at 100 plus flags, a counter held under 3000
 * frames, and a global value of 4) and calls `skill_point_award` with 2, 3 or 4 for each that holds. */
void phoenix_announcer_check_skill_points_us(void *a0) {
    PhoenixSkillPointVars *s = *(PhoenixSkillPointVars **)((u8 *)a0 + 0x68);
    u8 *t = story_flags_us;
    s32 r;
    if (t[0x4B] >= 100 && t[0x4C] >= 100 && t[0x4D] >= 100 && t[0x4E] >= 100 && t[0x4F] >= 100 && (t[0x51] & 0x3E) == 0x3E) {
        skill_point_award(2);
    }
    if (func_00382380(hero_position_us, s->f8C, 0) != 0) {
        s->f90 = s->f90 + 1;
        if (s->f90 < 0xBB8) {
            if (func_00382380(hero_position_us, s->f7C, 0) != 0) {
                skill_point_award(3);
            }
        }
    } else {
        s->f90 = 0;
    }
    if (armor_worn_us[0] == 4) {
        skill_point_award(4);
    }
}
/* localdecomp:end func_L03_003C99E8 */
