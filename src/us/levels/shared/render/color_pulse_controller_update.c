#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L05_00351690 */
extern s32 frame_counter_daxx_us;
extern u8 *moby_array_base_daxx_us;
extern s16 *moby_groups_daxx_us[];
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 PulseColor(s32, s32, float);

/* Moby state machine for a colour pulser: in state 0 it packs its vars into two colours and a
 * target list, then sets state 1 or 2. In later states it sets each target moby's colour using
 * PulseColor, with a phase from the global tick. */
void color_pulse_controller_update(u8 *obj) {
    int *vars = *(int **)(obj + 0x68);
    int i;
    int n;
    int first;
    int second;
    s16 *ids;
    u8 *member;
    int period;
    float phase;

    switch (obj[0x20]) {
    case 0:
        n = 0;
        first = vars[3] << 24; first |= vars[2] << 16; first |= vars[1] << 8; first |= vars[0];
        vars[10] = first;
        second = vars[7] << 24; second |= vars[6] << 16; second |= vars[5] << 8; second |= vars[4];
        vars[11] = second;
        vars[9] = 0;
        if (vars[12] != -1) {
            vars[9] = 1;
            do {
                if (++n >= 4) break;
                if (vars[12 + n] == -1) break;
                vars[9]++;
            } while (1);
        }
        if (vars[9]) {
            moby_set_state(obj, 2, -1);
        } else {
            moby_set_state(obj, 1, -1);
        }
        break;
    case 1:
        if (moby_group_count(obj[0x21], -1, 0) >= 2) {
            ids = moby_groups_daxx_us[obj[0x21]];
            do {
                member = moby_array_base_daxx_us + ((*(u16 *)ids & 0x7FFF) << 8);
                if (member[0x31]) {
                    phase = (float)(frame_counter_daxx_us % vars[8]) * 6.2831855f / (float)vars[8] - 3.1415927f;
                    *(int *)(member + 0x78) = PulseColor(vars[10], vars[11], phase);
                }
            } while (*ids++ >= 0);
        }
    case 2:
        for (i = 0; i < vars[9]; i++) {
            u8 *target = moby_array_base_daxx_us + (vars[12 + i] << 8);
            if (target[0x31]) {
                phase = (float)(frame_counter_daxx_us % vars[8]) * 6.2831855f / (float)vars[8] - 3.1415927f;
                *(int *)(target + 0x78) = PulseColor(vars[10], vars[11], phase);
            }
        }
        break;
    }
}
/* localdecomp:end func_L05_00351690 */
