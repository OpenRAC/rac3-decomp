#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_render.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_00351690 */
extern s32 frame_counter_daxx_us;
extern u8 *moby_array_base_daxx_us;
extern s16 *moby_groups_daxx_us[];
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 PulseColor(s32, s32, float);

/* Moby state machine for a colour pulser: in state 0 it packs its vars into two colours and a
 * target list, then sets state 1 or 2. In later states it sets each target moby's colour using
 * PulseColor, with a phase from the global tick. */
void color_pulse_controller_update_us(struct Moby *obj) {
    struct ColorPulseControllerVars *vars = obj->pvar;
    int i;
    int n;
    int first;
    int second;
    s16 *ids;
    struct Moby *member;
    int period;
    float phase;

    switch (obj->state) {
    case 0:
        n = 0;
        first = vars->unk_0C << 24; first |= vars->unk_08 << 16; first |= vars->unk_04 << 8; first |= vars->unk_00;
        vars->color_a = first;
        second = vars->unk_1C << 24; second |= vars->unk_18 << 16; second |= vars->unk_14 << 8; second |= vars->unk_10;
        vars->color_b = second;
        vars->counter = 0;
        if (vars->unk_30 != -1) {
            vars->counter = 1;
            do {
                if (++n >= 4) break;
                if (((s32 *)vars)[12 + n] == -1) break;
                vars->counter++;
            } while (1);
        }
        if (vars->counter) {
            moby_set_state(obj, 2, -1);
        } else {
            moby_set_state(obj, 1, -1);
        }
        break;
    case 1:
        if (moby_group_count(obj->group, -1, 0) >= 2) {
            ids = moby_groups_daxx_us[obj->group];
            do {
                member = moby_array_base_daxx_us + ((*(u16 *)ids & 0x7FFF) << 8);
                if (member->in_view) {
                    phase = (float)(frame_counter_daxx_us % vars->unk_20) * 6.2831855f / (float)vars->unk_20 - 3.1415927f;
                    member->glow_color = PulseColor(vars->color_a, vars->color_b, phase);
                }
            } while (*ids++ >= 0);
        }
    case 2:
        for (i = 0; i < vars->counter; i++) {
            struct Moby *target = moby_array_base_daxx_us + (((s32 *)vars)[12 + i] << 8);
            if (target->in_view) {
                phase = (float)(frame_counter_daxx_us % vars->unk_20) * 6.2831855f / (float)vars->unk_20 - 3.1415927f;
                target->glow_color = PulseColor(vars->color_a, vars->color_b, phase);
            }
        }
        break;
    }
}
/* localdecomp:end func_L05_00351690 */
