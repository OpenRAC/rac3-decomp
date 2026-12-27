#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero_types.h"
#include "structs/hero.h"

/*
 * NTSC-U version of `hero_align_to_ground` in src/levels/shared/hero/hero_wall_slide.c: spring
 * gains 0.035f/0.3f/0.001f for PAL's 0.0504f/0.432f/0.00144f, state timer limit 10 for 8.
 */
/* localdecomp:start func_L01_004F0608 */
#include "vu0.h"
extern struct Hero hero_us;
extern void vec4_transform_us(f32 *, void *, void *);
extern void vec_scale_us(HeroGroundMoveVec4f *, HeroGroundMoveVec4f *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void hero_tilt_toward_up(void *, vu0_q *, void *, f32, f32, f32);
/* Aligns the hero to the ground normal (or against gravity in gravity mode 2), sprung over
   several frames. In mode 1, while airborne, it also shifts him so that a point 0.8 units above
   his feet stays put through the turn. */
void hero_align_to_ground_us(void) {
    vu0_q matrix[4];
    vu0_v4 dir, before, after, copy;
    struct Hero *h = (struct Hero *)&hero_us;
    f32 a, b;
    *(vu0_q *)&dir = 0;
    *(vu0_q *)&before = 0;
    *(vu0_q *)&after = 0;
    dir.z = 1.0f;
    after.z = before.z = 0.8f;
    vec4_transform_us(&before.x, &before, h);
    a = 0.035f;
    b = 0.3f;
    { s32 mode = h->gravity_mode;
    dir = h->ground_normal;
    if (mode == 2) vec_scale_us((HeroGroundMoveVec4f *)&dir, (HeroGroundMoveVec4f *)&h->down, -1.0f); }
    if (h->gravity_mode == 1 && (h->air_frames < 10 || h->ground_clearance < 1.0f))
        dir = h->ground_normal;
    if (hero_us.air_frames != 0 && hero_us.unk_218 != 0) a = b = 0.001f;
    h = (struct Hero *)&hero_us;
    if (h->look_cam_mode) vec_rotate_by_matrix_us(&h->look_cam_facing, &h->look_cam_facing, &h->unk_40);
    hero_tilt_toward_up(&dir, matrix, 0, a, b, 0.0f);
    if (h->look_cam_mode) vec_rotate_by_matrix_us(&h->look_cam_facing, &h->look_cam_facing, matrix);
    if (h->gravity_mode == 1 && h->air_frames != 0) {
        vec4_transform_us(&after.x, &after, matrix);
        __asm__(
            "lqc2 $vf1, %2\n\t"
            "lqc2 $vf2, %0\n\t"
            "vsub.xyz $vf2, $vf2, $vf1\n\t"
            "lqc2 $vf1, %3\n\t"
            "sqc2 $vf1, %1\n\t"
            "sqc2 $vf2, %0\n\t"
            "lqc2 $vf1, %0\n\t"
            "lqc2 $vf2, %1\n\t"
            "vadd.xyz $vf1, $vf1, $vf2\n\t"
            "sqc2 $vf1, %0"
            : "+m"(h->pos), "=m"(copy)
            : "m"(after), "m"(before)
            : "vf1", "vf2");
    }
}
/* localdecomp:end func_L01_004F0608 */
