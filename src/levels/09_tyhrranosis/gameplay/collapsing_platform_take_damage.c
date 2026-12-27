#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"
#include "structs/tyhrranosis_records.h"

/* localdecomp:start func_L09_003E91B8 */
void moby_colour_pulse_update(void *, void *);
u8 *damage_queue_get(struct Moby *, s32, s32);
void moby_hit_flash_start_front(void *, void *);
void moby_set_state(s32, s32, s32);

/* Takes a pending hit on a collapsing platform. Only shots (class 0x1C0C) do damage; when health
   runs out the platform starts to collapse (state 3). */
void collapsing_platform_take_damage(struct Moby *moby) {
    struct CollapsingPlatformVars *pvars;
    struct CollapsingPlatformTakeDamageHit *hit;

    if (moby->state == 0) {
        return;
    }
    pvars = moby->pvar;
    moby_colour_pulse_update(moby, &pvars->pulse);
    hit = damage_queue_get(moby, 0x80000, 0);
    if (hit != 0) {
        if (((struct Moby *)hit->unk_20)->oclass == 0x1C0C) {
            f32 damage = hit->damage;
            pvars->pulse.to[0] = 0xFF;
            pvars->unk_64 = pvars->unk_64 - (s32)damage;
            moby_hit_flash_start_front(moby, &pvars->pulse);
            if (pvars->unk_64 <= 0) {
                if (moby->state != 3) {
                    if (moby->state != 4) {
                        moby_set_state((s32)moby, 3, -1);
                    }
                }
            }
            moby->hit = 0xFF;
            return;
        }
    }
    moby->hit = 0xFF;
}
/* localdecomp:end func_L09_003E91B8 */

/* localdecomp:start func_L09_003E9298 */
void moby_set_state(s32, s32, s32);
/* Arms a collapsing platform: stores the delay in frames (-1 gives the default 125) and moves it
   to state 2. */
void collapsing_platform_trigger(struct Moby *moby, s32 delay) {
    struct CollapsingPlatformVars *pvars;

    pvars = moby->pvar;
    if (delay != -1) {
        pvars->delay = delay;
    } else {
        pvars->delay = 0x7D;
    }
    moby_set_state((s32) moby, 2, -1);
}
/* localdecomp:end func_L09_003E9298 */
