#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
extern s32 rand_below_us(s32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L19_003B08B0 */
extern f32 moby_anim_frame_number(void *);
extern void vec_random_direction_length(f32 *, f32, f32);
extern s32 soldier_line_of_fire_clear(struct Moby *obj);
extern void moby_joint_matrix_us(void *, s32, void *);
extern u8 *shot_spawn_us(void *, void *, void *, f32, s32);

/* At certain animation frames, spawns a projectile from a joint of the moby, aimed at a target
 * point with random jitter; returns 1 when it is not time yet and 0 when the spawn check fails. */
s32 soldier_fire_shot_us(struct Moby *obj) {
    vu0_v4 f;
    vu0_v4 g;
    vu0_v4 e;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c[4];
    struct SoldierVars *v;
    struct SoldierFireShotRecord *p;
    s32 t;
    s32 n;

    v = obj->pvar;
    t = (s32)moby_anim_frame_number(obj);
    if (v->unk_382 == 4) {
        if (t < 4 || t >= 12)
            return 1;
        v->unk_382 = 12;
        n = 3;
    } else {
        if (t < 12)
            return 1;
        v->unk_382 = 4;
        n = 2;
    }
    a = v->target_info.position;
    p = v->target_info.target;
    if (p != 0 && a.z + 5.0f < obj->position.z)
        a = p->unk_10;
    if (rand_below_us(4) == 0) {
        vec_random_direction_length(&b.x, 0.8f, 1.2f);
        if (rand_below_us(2))
            b.x = -b.x;
        if (rand_below_us(2))
            b.y = -b.y;
        vec_add_ab(&a, &a, &b);
    }
    if (soldier_line_of_fire_clear(obj) == 0)
        return 0;
    moby_joint_matrix_us(obj, n, c);
    vec_scale_us(&e, &c[0], 0.1f);
    vec_add_ba(&f, &c[3], &e);
    vec_sub_ba(&g, &a, &f);
    vec_set_length_us(&b, &g, 0.3f);
    vec_add_ab(&f, &b, &f);
    vec_set_length_us(&g, &g, 0.25f);
    p = shot_spawn_us(obj, &f, &g, v->damage.damage, 0);
    if (p != 0)
        p->parent = obj;
    return 1;
}
/* localdecomp:end func_L19_003B08B0 */
