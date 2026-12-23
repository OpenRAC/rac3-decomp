#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 pad0[0xF2];
    u16 timer;
    u8 mode;
    u8 padF5[0x108 - 0xF5];
    s32 state;
} Vars_L03_0032CB68;

/* localdecomp:start func_L03_0032CB68 */
extern u8 story_flags_us[];
extern s32 item_ammo_22[];
extern u8 hero_item_locked_us[];
extern s32 func_L03_004949C8(s32, s32, s32, s32);
extern void func_L03_0042F238(s32, s32, s32);
extern void func_L03_003AD838(void);

/* Calls func_L03_004949C8 with 8 or 9 depending on the vars' mode, clears a global counter byte,
 * resets a global flag, calls func_L03_003AD838, sets a 0xF0 timer and puts the object in state 9. */
void vr_course_finish(u8 *object) {
    Vars_L03_0032CB68 *vars = *(Vars_L03_0032CB68 **)(object + 0x68);
    u8 *base;
    s32 value;
    u32 count;
    if (vars->mode != 0) {
        func_L03_004949C8(8, 0, (s32)object, 0x1936);
    } else {
        vars->state = 0;
        func_L03_004949C8(9, 0, (s32)object, 0x1936);
    }
    base = story_flags_us;
    value = base[0xE3];
    count = value;
    if (value != 0) {
        s32 *destination = item_ammo_22;
        value = 0;
        base[0xE3] = 0;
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
