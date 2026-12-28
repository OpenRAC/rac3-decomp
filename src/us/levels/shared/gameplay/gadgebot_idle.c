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
    struct GadgebotIdleRecord *s0 = a0->pvar;

    walker_step_in_place(a0);
    if (a0->in_view == 0) {
        return;
    }
    if (timer_tick_us(&s0->timer) != 0) {
        if (a0->behavior == 2) {
            s0->yaw = rand_range_signed_us(DEG_TO_RAD(5.0f), DEG_TO_RAD(60.0f));
            s0->pitch = rand_range_us(-DEG_TO_RAD(20.0f), 0.0f);
            s0->timer = rand_int_us(30, 45);
            s0->unk_380 = 0;
        } else if (rand_below_us(4) == 0) {
            s0->unk_380 = 1;
            s0->timer = rand_int_us(180, 300);
        } else {
            s0->yaw = rand_range_signed_us(DEG_TO_RAD(5.0f), DEG_TO_RAD(20.0f));
            s0->pitch = rand_range_us(-(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME), DEG_TO_RAD(5.0f));
            s0->timer = rand_int_us(60, 120);
            s0->unk_380 = 0;
        }
    }
    if (s0->unk_380 != 0) {
        gadgebot_look_at(a0, hero_pickup_point_us);
    } else {
        f32 u = s0->pitch;
        f32 v = s0->yaw;
        s0->unk_314 = u;
        s0->unk_318 = v;
        s0->unk_294 = u;
        s0->unk_298 = v;
    }
}
/* localdecomp:end func_L19_00333288 */
