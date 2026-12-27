#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"

/*
 * NTSC-U version of `soldier_bot_fire` in src/levels/shared/gameplay/soldier_bot_face_point.c.
 * Constants changed from PAL to NTSC-U: 0.2 -> 0.166667.
 */
#include "vu0.h"
#include "structs/moby.h"
extern s32 soldier_bot_has_line_of_fire(u8 *);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_point_position_us(s32, s32, void *);

/* localdecomp:start func_L05_00359C28 */
extern s32 rand_below_us(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void projectile_1c33_spawn_us(void *, void *, void *, void *, f32);
extern void moby_play_sound_us(s32, s32, void *);

/* Fires a projectile from the owner's joint toward a target near the owner's stored position
 * (sometimes jittered by a random vector), scaled by 1/6, and plays sound 3. */
void soldier_bot_fire_us(struct Moby *moby)
{
    struct EnemyPairFireRecord *v;
    vu0_v4 p;
    vu0_v4 d;
    vu0_v4 a;
    vu0_v4 t;
    vu0_v4 r;
    vu0_v4 m[4];

    v = moby->pvar;
    t = v->target_info.position;
    if (rand_below_us(4) == 0 && soldier_bot_has_line_of_fire(moby) == 0) {
        vec_random_direction_length(&r, 0.8f, 1.2f);
        if (rand_below_us(2)) {
            r.x = -r.x;
        }
        if (rand_below_us(2)) {
            r.y = -r.y;
        }
        vec_add_ab(&t, &t, &r);
    }
    moby_point_position_us((s32)v->unk_3EC, 0, &p);
    moby_joint_matrix_us(v->unk_3EC, 0, m);
    vec_set_length_us(&a, m, 0.1f);
    vec_add_ba(&p, &p, &a);
    vec_sub_ab(&d, &t, &p);
    vec_set_length_us(&d, &d, 0.166666672f);
    projectile_1c33_spawn_us(moby, v->target_info.target, &p, &d, v->damage.damage);
    moby_play_sound_us(3, 0, moby);
}
/* localdecomp:end func_L05_00359C28 */
