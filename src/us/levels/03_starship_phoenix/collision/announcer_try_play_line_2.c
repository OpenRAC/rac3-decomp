#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/*
 * NTSC-U version of `phoenix_announcer_check_skill_points` in
 * src/levels/03_starship_phoenix/collision/announcer_try_play_line.c. Constants changed from PAL
 * to NTSC-U: 2500 -> 3000.
 */
/* localdecomp:start func_L03_003C99E8 */
extern u8 story_flags_us[];
extern u8 hero_position_us[];
extern s16 armor_worn_us[];
__asm__(".extern D_001426A0, 16");
extern void skill_point_award(s32);
extern s32 func_00382380(void *, s32, s32);

/* Checks three unlock conditions (five stat bytes at 100 plus flags, a counter held under 3000
 * frames, and a global value of 4) and calls `skill_point_award` with 2, 3 or 4 for each that holds. */
void phoenix_announcer_check_skill_points_us(struct Moby *a0) {
    struct PhoenixAnnouncerVars *s = a0->pvar;
    struct StoryFlag *t = story_flags_us;
    s32 r;
    if (t->unk_4B >= 100 && t->unk_4C >= 100 && t->unk_4D >= 100 && t->unk_4E >= 100 && t->unk_4F >= 100 && (t->unk_51 & 0x3E) == 0x3E) {
        skill_point_award(2);
    }
    if (func_00382380(hero_position_us, s->timing_cuboid, 0) != 0) {
        s->ticks_inside = s->ticks_inside + 1;
        if (s->ticks_inside < 0xBB8) {
            if (func_00382380(hero_position_us, s->goal_cuboid, 0) != 0) {
                skill_point_award(3);
            }
        }
    } else {
        s->ticks_inside = 0;
    }
    if (armor_worn_us[0] == 4) {
        skill_point_award(4);
    }
}
/* localdecomp:end func_L03_003C99E8 */
