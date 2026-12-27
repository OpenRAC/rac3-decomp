#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `small_carrier_fire_shot`. Constants changed from PAL to NTSC-U: 0.7 ->
 * 0.583333.
 */
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003BCA68 */
extern vu0_v4 D_L01_001E2A40_003BCA68;
extern f32 D_001DEAA4_sda;
__asm__(".extern D_001DEAA4_sda, 4");
extern void moby_point_position_us(void *, s32, void *);
extern void vec_set_length_us(void *dst, void *src, f32 s);
extern void bolt_shot_spawn_us(f32, void *, void *, void *, void *);

/*
 * Reads two joint positions of the moby (joints 12 and 11), builds a scaled target point and a
 * scaled direction vector from them, and passes both with the moby's byte to `bolt_shot_spawn_us`.
 */
void small_carrier_fire_shot_us(struct Moby *a0, void *a1) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    u8 *p = a0->pvar;
    moby_point_position_us(a0, 12, &v0);
    moby_point_position_us(a0, 11, &v10);
    vec_sub_ba(&v20, &D_L01_001E2A40_003BCA68, &v10);
    vec_set_length_us(&v20, &v20, D_001DEAA4_sda);
    vec_add_ba(&v20, &v20, &v10);
    vec_sub_ab(&v30, &v10, &v0);
    vec_set_length_us(&v30, &v30, 0.583333373f);
    bolt_shot_spawn_us((f32)p[0x44], a0, &v20, &v30, a1);
}
/* localdecomp:end func_L01_003BCA68 */
