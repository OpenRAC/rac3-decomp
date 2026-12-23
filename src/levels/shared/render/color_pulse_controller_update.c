#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L05_00352618 */
extern s32 frame_counter;
extern u8 *moby_array;
extern s16 *moby_groups[];
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 PulseColor(s32, s32, float);

/* Pulses a color, blended between the two packed in pvars, onto the drawn mobys (+0x78) of its
   moby group (state 1) or of up to four mobys listed in pvars (state 2). pvars word 8 sets the
   period. */
void color_pulse_controller_update(u8 *moby) {
    int *pvars = *(int **)(moby + 0x68);
    int i;
    int listed;
    int color_a;
    int color_b;
    s16 *members;
    u8 *member;
    int period;
    float phase;

    switch (moby[0x20]) {
    case 0:
        listed = 0;
        color_a = pvars[3] << 24; color_a |= pvars[2] << 16; color_a |= pvars[1] << 8; color_a |= pvars[0];
        pvars[10] = color_a;
        color_b = pvars[7] << 24; color_b |= pvars[6] << 16; color_b |= pvars[5] << 8; color_b |= pvars[4];
        pvars[11] = color_b;
        pvars[9] = 0;
        if (pvars[12] != -1) {
            pvars[9] = 1;
            do {
                if (++listed >= 4) break;
                if (pvars[12 + listed] == -1) break;
                pvars[9]++;
            } while (1);
        }
        if (pvars[9]) {
            moby_set_state(moby, 2, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_group_count(moby[0x21], -1, 0) >= 2) {
            members = moby_groups[moby[0x21]];
            do {
                member = moby_array + ((*(u16 *)members & 0x7FFF) << 8);
                if (member[0x31]) {
                    period = (pvars[8] * 5 + 2) / 6;
                    phase = (float)(frame_counter % period) * 6.2831855f / (float)period - 3.1415927f;
                    *(int *)(member + 0x78) = PulseColor(pvars[10], pvars[11], phase);
                }
            } while (*members++ >= 0);
        }
    /* State 1 falls through to here, so listed mobys are pulsed in both states. */
    case 2:
        for (i = 0; i < pvars[9]; i++) {
            u8 *target = moby_array + (pvars[12 + i] << 8);
            if (target[0x31]) {
                period = (pvars[8] * 5 + 2) / 6;
                phase = (float)(frame_counter % period) * 6.2831855f / (float)period - 3.1415927f;
                *(int *)(target + 0x78) = PulseColor(pvars[10], pvars[11], phase);
            }
        }
        break;
    }
}
/* localdecomp:end func_L05_00352618 */
