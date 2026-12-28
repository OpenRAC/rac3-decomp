#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/tyhrranosis_records.h"
extern u8 *moby_array_base_tyhrranosis_us;

/* localdecomp:start func_L09_003BDB60 */

extern struct Hero hero_us;
__asm__(".extern D_001A4BE0, 16");
extern u8 D_L09_001D66B0_003BDB60;
__asm__(".extern D_L09_001D66B0_003BDB60, 16");
extern f32 angle_sub_us(f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void matrix_from_angles_xyz_us(void *, void *);

/* Sweeps the boss's aim back and forth, between the direction of the hero and the opposite one
   relative to its side, and counts each completed swing in the pvars. */
void boss_sweep_aim_us(struct Moby *a0) {
    struct BossSweepAimVars *p = a0->pvar;
    vu0_v4 v;
    struct BossSweepAimRecord *e;
    f32 a;

    e = moby_array_base_tyhrranosis_us + (p->moby_index << 8);
    v = *(vu0_v4 *)&D_L09_001D66B0_003BDB60;
    v.y = -DEG_TO_RAD(1.0f);
    v.x = p->unk_CDC;
    a = angle_sub_us(a0->rotation.z, DEG_TO_RAD(90.0f));
    if (p->old_direction == -1) {
        a = angle_sub_us(angle_add_us(fast_atan2_us(hero_us.pos.x - e->unk_10,
                                                      hero_us.pos.y - e->unk_14),
                                        DEG_TO_RAD(180.0f)),
                          a);
        angle_approach(&v, a, p->goal, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(85.0f) * NTSC_FRAME_TIME, p->old_direction);
        if (angle_between_us(v.x, a) < DEG_TO_RAD(1.0f)) {
            s8 old = p->old_direction;
            p->old_direction = 1;
            if (old != 1) {
                p->unk_D2E++;
            }
        }
    } else {
        a = angle_sub_us(fast_atan2_us(hero_us.pos.x - e->unk_10,
                                        hero_us.pos.y - e->unk_14),
                          a);
        angle_approach(&v, a, p->goal, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(85.0f) * NTSC_FRAME_TIME, p->old_direction);
        if (angle_between_us(v.x, a) < DEG_TO_RAD(1.0f)) {
            s8 old = p->old_direction;
            p->old_direction = -1;
            if (old != -1) {
                p->unk_D2E++;
            }
        }
    }
    p->unk_CDC = v.x;
    matrix_from_angles_xyz_us(p->unk_C50, &v);
}
/* localdecomp:end func_L09_003BDB60 */
