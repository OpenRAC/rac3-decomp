#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `tyhrranoid_fly_to_point` in src/levels/shared/enemies/tyhrranoid_hover.c.
 * Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667.
 */
#include "vu0.h"
extern f32 tyhrranoid_hover_bob_height_us, tyhrranoid_hover_bob_rate_us, D_L13_001DE6EC_003ACEF8;

/* localdecomp:start func_L13_003ACEF8 */
__asm__(".extern D_L13_001DE70C, 4");
__asm__(".extern D_L13_001DE710, 4");
extern f32 tyhrranoid_hover_bob_height_us;
extern f32 tyhrranoid_hover_bob_rate_us;
extern s32 walker_step_facing_point(void *);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern void moby_bank_with_velocity_us(struct Moby *, u8 *, f32);
extern f32 fast_atan2_us(f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);

/* One frame of flying to a point (passed through in a1): steps the walker without the bob offset,
   reapplies the bob, tilts with the motion and turns towards the target. Returns the walker's
   flags. */
s32 tyhrranoid_fly_to_point_us(struct Moby *o) {
    struct TyhrranoidFlyVars *p;
    s32 r;
    f32 a;
    u8 *q = &o->rotation.z;

    p = o->pvar;
    o->position.z = o->position.z - p->unk_3B4;
    r = walker_step_facing_point(o);
    a = angle_add_us(p->angle, tyhrranoid_hover_bob_rate_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    p->angle = a;
    p->unk_3B4 = fast_sin_us(a) * tyhrranoid_hover_bob_height_us;
    o->position.z = o->position.z + p->unk_3B4;
    moby_bank_with_velocity_us(o, &p->walker.velocity.x, p->walker.turn_speed);
    a = fast_atan2_us(p->target_info.position.x - o->position.x, p->target_info.position.y - o->position.y);
    angle_approach(q, &p->walker.turn_speed, 0, a, p->walker.turn_accel, p->walker.turn_brake, p->walker.max_turn_speed);
    return r;
}
/* localdecomp:end func_L13_003ACEF8 */
