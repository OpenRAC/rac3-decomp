#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/tyhrranosis_records.h"

/*
 * NTSC-U version of `boss_chase_camera_update` in
 * src/levels/09_tyhrranosis/enemies/boss_sweep_aim.c. Constants changed from PAL to NTSC-U: 0.0432
 * -> 0.03; 0.432 -> 0.3; 0.0418879 -> 0.0349066.
 */
#include "vu0.h"
extern u8 *moby_array_base_tyhrranosis_us;
extern struct Hero hero_us;
extern f32 fast_atan2_us(f32, f32);

/* localdecomp:start func_L09_003BDD70 */
extern vu0_q boss_chase_camera_side_offset_us __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE770, 4");
extern vu0_v4 world_up_axis_tyhrranosis_us __attribute__((section(".sdata")));
extern void camera_scripted_set_position(s32, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void camera_scripted_set_angles(s32, void *);
extern f32 cosine_ease_us(f32, f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);

/* Keeps the scripted camera at the boss, turning smoothly to look at the hero, and puts the
   weapon moby beside it, shifted sideways by up to 1.3 units depending on how far the hero is. */
void boss_chase_camera_update_us(struct Moby *a0) {
    struct BossChaseCameraVars *p = a0->pvar;
    struct BossChaseCameraWeapon *e = moby_array_base_tyhrranosis_us + (p->moby_index << 8);
    vu0_v4 t, a, b;
    struct Hero *h;
    f32 d, s, r, dist;

    e->unk_34 &= 0xFFF9;
    t = a0->position;
    camera_scripted_set_position(0, &t);
    p->angles = 0.0f;
    r = vec_distance_xy_us(&a0->position, &hero_us.body_center);
    h = &hero_us;
    angle_spring(p->unk_D64, -fast_atan2_us(r, h->body_center.z - a0->position.z),
        p->unk_D74, 0.0299999993f, 0.300000012f, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME, 0);
    angle_spring(&p->unk_D68,
        fast_atan2_us(h->body_center.x - a0->position.x,
                      h->body_center.y - a0->position.y),
        p->unk_D78, 0.0299999993f, 0.300000012f, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME, 0);
    p->unk_D6C = 0.0f;
    camera_scripted_set_angles(0, &p->angles);
    a = a0->position;
    *(vu0_q *)&b = boss_chase_camera_side_offset_us;
    d = 0.0f;
    if (h->pos.z < 332.0f)
        d = 332.0f - h->pos.z;
    s = 0.0f;
    dist = vec_distance_xy_us(&a0->position, &h->pos) - d;
    if (dist <= -5.0f)
        s = -1.3f;
    else if (dist >= 15.0f)
        s = 1.3f;
    else
        s = cosine_ease_us(0.0f, 1.3f, (dist - -5.0f) / 20.0f) * 2.0f - 1.3f;
    b.x *= s;
    b.y *= s;
    vec_rotate_axis_us(&b, &b, &world_up_axis_tyhrranosis_us, p->unk_D68);
    vec_add_ab(&a, &a, &b);
    e->unk_10 = a;
    e->unk_F8 = p->unk_D68;
}
/* localdecomp:end func_L09_003BDD70 */
