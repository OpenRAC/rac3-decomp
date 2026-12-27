#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `carrier_fire_shot` in src/levels/01_veldin/enemies/carrier_update.c.
 * Constants changed from PAL to NTSC-U: 0.7 -> 0.583333.
 */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/veldin_records.h"

/* localdecomp:start func_L01_003AF630 */
extern vu0_v4 D_L01_001E2A40_003AF630;
extern void moby_point_position_us(void *, s32, void *);
extern void vec_set_length_us(void *dst, void *src, f32 s);
extern void bolt_shot_spawn_us(void *, void *, void *, void *, f32);

/* Reads two joint positions of the moby with moby_point_position, builds a point halfway to a fixed
 * vector and a scaled direction between the joints, and passes them to `bolt_shot_spawn_us` with a
 * weight taken from the moby's state. */
void carrier_fire_shot_us(struct Moby *a0, void *a1) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    struct CarrierFireShotRecord *p = a0->pvar;
    moby_point_position_us(a0, 12, &v0);
    moby_point_position_us(a0, 11, &v10);
    vec_sub_ba(&v20, &D_L01_001E2A40_003AF630, &v10);
    vec_set_length_us(&v20, &v20, 0.5f);
    vec_add_ba(&v20, &v20, &v10);
    vec_sub_ab(&v30, &v10, &v0);
    vec_set_length_us(&v30, &v30, 0.583333373f);
    bolt_shot_spawn_us(a0, &v20, &v30, a1, p->unk_354 == -1 ? (f32)p->damage.damage : 0.0f);
}
/* localdecomp:end func_L01_003AF630 */
