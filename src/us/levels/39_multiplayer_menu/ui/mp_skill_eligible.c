#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006E0220 (src/levels/39_multiplayer_menu/L39_006DC228.c) */
/* localdecomp:start func_L39_006DD6C0 */
extern u8 mp_rating_eligible_flag_us[];
extern u8 net_rating_settings_us[];

/* Returns 1 when multiplayer mode is on, arg0 and arg1 are both at least 2, a global stat at 0x110
 * is above 0 and, if arg2 is at least 2, the stat at 0x10C is too; else 0. */
s32 mp_skill_eligible_us(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a3 = 0;
    f32 *p;

    if (mp_rating_eligible_flag_us[0] != 0) {
        if (arg0 >= 2) {
            temp_a3 = arg1 >= 2;
        }
    }
    arg1 = temp_a3;
    if (arg1 != 0) {
        p = (f32 *)net_rating_settings_us;
        if (p[0x110 / 4] <= 0.0f) {
            arg1 = 0;
        } else if (arg2 >= 2) {
            if (p[0x10C / 4] <= 0.0f) {
                arg1 = 0;
            }
        }
    }
    return arg1;
}
/* localdecomp:end func_L39_006DD6C0 */
