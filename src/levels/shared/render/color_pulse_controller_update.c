#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/shared.h"
#include "pvars/shared_render.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_00352618 */
extern s32 frame_counter;
extern u8 *moby_array;
extern s16 *moby_groups[];
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 PulseColor(s32, s32, float);

/*
 * Pulses a color, blended between the two packed in pvars, onto the drawn mobys of its moby group
 * (state 1) or of up to four mobys listed in pvars (state 2). pvars word 8 sets the period.
 */
void color_pulse_controller_update(struct Moby *moby) {
    struct ColorPulseControllerVars *pvars = moby->pvar;
    int i;
    int listed;
    int color_a;
    int color_b;
    s16 *members;
    struct Moby *member;
    int period;
    float phase;

    switch (moby->state) {
    case 0:
        listed = 0;
        color_a = pvars->unk_0C << 24; color_a |= pvars->unk_08 << 16; color_a |= pvars->unk_04 << 8; color_a |= pvars->unk_00;
        pvars->color_a = color_a;
        color_b = pvars->unk_1C << 24; color_b |= pvars->unk_18 << 16; color_b |= pvars->unk_14 << 8; color_b |= pvars->unk_10;
        pvars->color_b = color_b;
        pvars->counter = 0;
        if (pvars->unk_30 != -1) {
            pvars->counter = 1;
            do {
                if (++listed >= 4) break;
                if (((s32 *)pvars)[12 + listed] == -1) break;
                pvars->counter++;
            } while (1);
        }
        if (pvars->counter) {
            moby_set_state(moby, 2, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_group_count(moby->group, -1, 0) >= 2) {
            members = moby_groups[moby->group];
            do {
                member = moby_array + ((*(u16 *)members & 0x7FFF) << 8);
                if (member->in_view) {
                    period = (pvars->unk_20 * 5 + 2) / 6;
                    phase = (float)(frame_counter % period) * 6.2831855f / (float)period - 3.1415927f;
                    member->glow_color = PulseColor(pvars->color_a, pvars->color_b, phase);
                }
            } while (*members++ >= 0);
        }
    /* State 1 falls through to here, so listed mobys are pulsed in both states. */
    case 2:
        for (i = 0; i < pvars->counter; i++) {
            struct Moby *target = moby_array + (((s32 *)pvars)[12 + i] << 8);
            if (target->in_view) {
                period = (pvars->unk_20 * 5 + 2) / 6;
                phase = (float)(frame_counter % period) * 6.2831855f / (float)period - 3.1415927f;
                target->glow_color = PulseColor(pvars->color_a, pvars->color_b, phase);
            }
        }
        break;
    }
}
/* localdecomp:end func_L05_00352618 */
