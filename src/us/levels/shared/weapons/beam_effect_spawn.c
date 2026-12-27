#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#define CHK(m) ((m) != 0 && ((struct Moby *)(m))->pclass != 0 && ((struct Moby *)(m))->pclass->kind == 18)
#include "vu0.h"
#include "vu0.h"
#include "structs/weapons_types.h"
extern void projectile_curve_release(s32);

/* localdecomp:start func_L01_0031D9D0 */
/* Update of a small flying shot: moves it under gravity, checks for a hit and queues its draw
   callback. It is removed as soon as it leaves the view, after a hit, or when its timer ends. */
void arcing_shot_update_us(struct Moby *obj) {
    extern f32 rand_range_us(f32, f32);
    extern void projectile_gravity(u8 *, struct ArcingShot2Vars *, f32);
    extern void vec_copy_unless_flag(u8 *, u8 *);
    extern void projectile_curve_update(s32, struct ArcingShot2Vars *, s32);
    extern void arcing_shot_hit_test(struct Moby *, void *);
    extern s32 sphere_frustum_classify_us(void *, f32);
    extern s32 timer_tick_us(s32);
    extern void projectile_curve_release(s32);
    extern void moby_remove_us(struct Moby *);
    extern void draw_callback_add(void *, struct Moby *);
    extern void arcing_shot_draw(u8 *);
    BeamEffectSpawnView old, sphere;
    struct ArcingShot2Vars *vars = obj->pvar;
    switch (obj->state) {
    case 0:
        obj->state = 1;
    case 1:
        old.q = *(vu0_q *)&obj->position;
        {
            vu0_q a, b, r;
            __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_q *)&obj->position));
            __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_q *)&vars->velocity));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(b), "j"(a));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&obj->position) : "j"(r));
        }
        projectile_gravity(&obj->position, vars, rand_range_us(4.0f, 7.0f) * 0.000277777785f);
        vec_copy_unless_flag(&obj->position, &obj->position);
        projectile_curve_update(vars->unk_1C, vars, 0);
        arcing_shot_hit_test(obj, &old);
        sphere.q = *(vu0_q *)&obj->position;
        sphere.offsets[3] = 0.1f;
        if (sphere_frustum_classify_us(&sphere, 96.0f) > 0) {
            if (timer_tick_us((s32)(vars->unk_10))) obj->state = 2;
            break;
        }
    case 2:
        projectile_curve_release(vars->unk_1C);
        moby_remove_us(obj);
        return;
    }
    draw_callback_add(arcing_shot_draw, obj);
}
/* localdecomp:end func_L01_0031D9D0 */
