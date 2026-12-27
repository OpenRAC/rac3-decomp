#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"


/* localdecomp:start func_L19_00333288 */
extern s32 walker_step_in_place(void *);
extern s32 timer_tick_us(void *);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern void gadgebot_look_at(void *, void *);
extern s32 hero_pickup_point_us[];

/* Updates a moby's look-around: runs `walker_step_in_place`, and when its timer ends picks random yaw
 * and pitch targets and a new wait, or a follow-hero mode that calls `gadgebot_look_at`; otherwise
 * copies the target angles into its joints. */
void gadgebot_idle_us(struct GadgebotIdleRecord2 *a0) {
    struct GadgebotIdleRecord *s0 = a0->unk_68;

    walker_step_in_place(a0);
    if (a0->unk_31 == 0) {
        return;
    }
    if (timer_tick_us(&s0->unk_374) != 0) {
        if (a0->unk_95 == 2) {
            s0->unk_378 = rand_range_signed_us(0.08726646f, 1.0471976f);
            s0->unk_37C = rand_range_us(-0.34906584f, 0.0f);
            s0->unk_374 = rand_int_us(30, 45);
            s0->unk_380 = 0;
        } else if (rand_below_us(4) == 0) {
            s0->unk_380 = 1;
            s0->unk_374 = rand_int_us(180, 300);
        } else {
            s0->unk_378 = rand_range_signed_us(0.08726646f, 0.34906584f);
            s0->unk_37C = rand_range_us(-0.2617994f, 0.08726646f);
            s0->unk_374 = rand_int_us(60, 120);
            s0->unk_380 = 0;
        }
    }
    if (s0->unk_380 != 0) {
        gadgebot_look_at(a0, hero_pickup_point_us);
    } else {
        f32 u = s0->unk_37C;
        f32 v = s0->unk_378;
        s0->unk_314 = u;
        s0->unk_318 = v;
        s0->unk_294 = u;
        s0->unk_298 = v;
    }
}
/* localdecomp:end func_L19_00333288 */
