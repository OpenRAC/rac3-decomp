#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"


/* localdecomp:start func_L03_0032CB68 */
extern u8 story_flags_us[];
extern s32 item_ammo_22[];
extern u8 hero_item_locked_us[];
extern s32 func_L03_004949C8(s32, s32, s32, s32);
extern void func_L03_0042F238(s32, s32, s32);
extern void func_L03_003AD838(void);

/* Calls func_L03_004949C8 with 8 or 9 depending on the vars' mode, clears a global counter byte,
 * resets a global flag, calls func_L03_003AD838, sets a 0xF0 timer and puts the object in state 9. */
void vr_course_finish_us(struct Moby *object) {
    struct VrCourseVars *vars = object->pvar;
    struct StoryFlag *base;
    s32 value;
    u32 count;
    if (vars->mode != 0) {
        func_L03_004949C8(8, 0, (s32)object, 0x1936);
    } else {
        vars->unk_108 = 0;
        func_L03_004949C8(9, 0, (s32)object, 0x1936);
    }
    base = story_flags_us;
    value = base->stashed;
    count = value;
    if (value != 0) {
        s32 *destination = item_ammo_22;
        value = 0;
        base->stashed = 0;
        do {
            *destination = count - 1;
        } while (0);
    }
    hero_item_locked_us[0] = 0;
    func_L03_003AD838();
    vars->timer = 0xF0;
    func_L03_0042F238((s32)object, 9, -1);
}
/* localdecomp:end func_L03_0032CB68 */
