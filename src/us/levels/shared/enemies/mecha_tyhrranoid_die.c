#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/enemies_types.h"
/* localdecomp:start func_L01_003A2A38 */
extern void moby_point_position_us(void *, s32, void *);
extern void moby_update_bounds_us(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);


/* Per-frame upkeep of a Mecha-Tyhrranoid: keeps its two beams at joints 2 and 3 (forgetting beams
   that are gone), updates its attached mobys, joint layers and timers. */
void mecha_tyhrranoid_upkeep_us(struct Moby *a0)
{
    u8 *v = a0->pvar;
    u8 **pp;
    struct Moby *m;
    s32 i;
    s32 j;
    vu0_q tmp;

    pp = (u8 **)(v + 0x2F0);
    for (i = 0; i < 2; i++, pp++) {
        m = *pp;
        if (m != 0 && m->oclass == 0x1939 && m->parent == a0 && m->state != 0xFE && m->state != 0xFD) {
            struct MechaTyhrranoidUpkeepVars *mv = m->pvar;
            if (i != 0) {
                moby_point_position_us(a0, 3, &tmp);
            } else {
                moby_point_position_us(a0, 2, &tmp);
            }
            *(vu0_q *)&mv->unk_20 = tmp;
        } else {
            *pp = 0;
        }
    }
    pp = (v + 0x3F0);
    for (j = 0; j < 8; j++) {
        if (pp[j] != 0) {
            ((MechaTyhrranoidDieSlot *)pp[j])->unk_98 = 0;
            moby_update_bounds_us(pp[j]);
        }
    }
    joint_layer_drive(a0, v + 0x300, 4, 0.0299999993f, 0.300000012f);
    timer_tick_us(v + 0x2E0);
    timer_tick_short_us(v + 0x2E4);
    if (a0->state_time < 0xFFFF) {
        a0->state_time += 1;
    }
    joint_layer_target_scale_by_flag_us(a0, v + 0x250, 5, 1, 2.5f);
}
/* localdecomp:end func_L01_003A2A38 */
