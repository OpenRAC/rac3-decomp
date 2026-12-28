#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_U_L07_00350588 */
extern struct Hero hero_us;
extern u8 hero_velocity[];
extern u8 zero_vector_l07_us[] __attribute__((section(".sdata")));
extern s32 D_L07_001DD600_00350588;
__asm__(".extern D_L07_001DD600_00350588, 4");
extern f32 D_L07_001DD604_00350588;
__asm__(".extern D_L07_001DD604_00350588, 4");
extern f32 D_L07_001DD608_00350588;
__asm__(".extern D_L07_001DD608_00350588, 4");
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern void moby_volume_flames_us(s32, void *, s32);
extern void moby_point_position_us(void *, s32, void *);
extern f32 vec_distance_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern f32 angle_add_us(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Per-frame upkeep for the enemy: ticks its timers and turns three joint layers so it looks at
   its target point (a fixed angle in state 5). */
void flame_enemy_aim_update_us(struct Moby *o) {
    struct FlameEnemyAimVars *v = o->pvar;
    vu0_v4 a;
    vu0_v4 b;
    f32 k;
    f32 r;

    timer_tick_us(v->unk_298);
    timer_tick_short_us(v->unk_29C);
    if (o->state_time <= 0xFFFE) {
        o->state_time += 1;
    }
    if (hero_us.attacker == o && D_L07_001DD600_00350588 == 0) {
        D_L07_001DD600_00350588 = 60;
    }
    if (D_L07_001DD600_00350588 > 0) {
        moby_volume_flames_us(hero_us.body_moby, zero_vector_l07_us, 0xFFFF);
        timer_tick_us(&D_L07_001DD600_00350588);
    }
    moby_point_position_us(o, 1, &a);
    if (o->state != 5) {
        r = vec_distance_us(&a, &v->target_info.position);
        k = 0.5f;
        vec_scale_us(&b, hero_velocity, (r - 1.0f) * 2.0f);
        b.z = 0.0f;
        vec_add_ab(&b, &b, &v->target_info.position);
        vec_sub_ab(&a, &b, &a);
        v->layer_2B0.target.z = angle_sub_us(fast_atan2_us(a.x, a.y), o->rotation.z);
        moby_point_position_us(o, 0, &a);
        vec_sub_ab(&a, &b, &a);
        r = angle_sub_us(-fast_atan2_us(vec_length_xy_us(&a), a.z), o->rotation.x);
        v->layer_330.target.x = r;
        v->layer_3C0.target.x = r;
    } else {
        k = 0.085f;
        v->layer_2B0.target.z = angle_add_us(v->layer_2B0.rotation.z, DEG_TO_RAD(30.0f));
    }
    joint_layer_drive(o, &v->layer_2B0, 2, D_L07_001DD604_00350588 * k, D_L07_001DD608_00350588 * k);
    joint_layer_drive(o, &v->layer_330, 0, D_L07_001DD604_00350588 * k, D_L07_001DD608_00350588 * k);
    joint_layer_drive(o, &v->layer_3C0, 1, D_L07_001DD604_00350588 * k, D_L07_001DD608_00350588 * k);
}
/* localdecomp:end func_U_L07_00350588 */
