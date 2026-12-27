#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"

/* localdecomp:start func_L07_00351240 */
#include "vu0.h"
extern struct Hero hero;
extern u8 hero_velocity[];
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern s32 flame_enemy_hero_burn_timer;
__asm__(".extern D_L07_001DD5C0, 4");
extern f32 flame_enemy_aim_gain;
__asm__(".extern D_L07_001DD5C4, 4");
extern f32 flame_enemy_aim_damping;
__asm__(".extern D_L07_001DD5C8, 4");
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void moby_volume_flames(s32, void *, s32);
extern void moby_point_position(void *, s32, void *);
extern f32 vec_distance(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 angle_add(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Per-frame upkeep for the enemy: ticks its timers and turns three joint layers so it looks at
   its target point (a fixed angle in state 5). */
void flame_enemy_aim_update(struct Moby *moby) {
    struct FlameEnemyAimVars *vars = moby->pvar;
    vu0_v4 point;
    vu0_v4 aim_point;
    f32 gain;
    f32 r;

    timer_tick(vars->unk_298);
    timer_tick_short(vars->unk_29C);
    if (moby->state_time <= 0xFFFE) {
        moby->state_time += 1;
    }
    if (hero.attacker == moby && flame_enemy_hero_burn_timer == 0) {
        flame_enemy_hero_burn_timer = 50;
    }
    if (flame_enemy_hero_burn_timer > 0) {
        moby_volume_flames(hero.body_moby, zero_vector, 0xFFFF);
        timer_tick(&flame_enemy_hero_burn_timer);
    }
    moby_point_position(moby, 1, &point);
    if (moby->state != 5) {
        r = vec_distance(&point, &vars->target_info.position);
        gain = 0.5f;
        vec_scale(&aim_point, hero_velocity, (r - 1.0f) / 0.6f);
        aim_point.z = 0.0f;
        vec_add_ab(&aim_point, &aim_point, &vars->target_info.position);
        vec_sub_ab(&point, &aim_point, &point);
        vars->layer_2B0.target.z = angle_sub(fast_atan2(point.x, point.y), moby->rotation.z);
        moby_point_position(moby, 0, &point);
        vec_sub_ab(&point, &aim_point, &point);
        r = angle_sub(-fast_atan2(vec_length_xy(&point), point.z), moby->rotation.x);
        vars->layer_330.target.x = r;
        vars->layer_3C0.target.x = r;
    } else {
        gain = 0.085f;
        vars->layer_2B0.target.z = angle_add(vars->layer_2B0.rotation.z, 0.5235988f);
    }
    joint_layer_drive(moby, &vars->layer_2B0, 2, flame_enemy_aim_gain * 1.44f * gain, flame_enemy_aim_damping * 1.44f * gain);
    joint_layer_drive(moby, &vars->layer_330, 0, flame_enemy_aim_gain * 1.44f * gain, flame_enemy_aim_damping * 1.44f * gain);
    joint_layer_drive(moby, &vars->layer_3C0, 1, flame_enemy_aim_gain * 1.44f * gain, flame_enemy_aim_damping * 1.44f * gain);
}
/* localdecomp:end func_L07_00351240 */

/* localdecomp:start func_L07_00351498 */
extern void enemy_group_alert(struct Moby *);
extern u16 *annihilation_group_members[];
extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
extern s32 annihilation_last_group_id __attribute__((section(".sdata")));

/* from rac2-decomp's func_L16_0040D188 */
/* Alerts the moby's group: walks the group's member list and sets the alert word in the pvars of
   members of classes 0x161E and 0xEA3. */
void enemy_group_alert(struct Moby *moby)
{
    u16 *member;
    struct Moby *other;
    if (moby->group == 0xFF)
        return;
    member = annihilation_group_members[moby->group];
    while (moby->group != 0xFF && moby->group <= annihilation_last_group_id && member != 0 &&
           ((member != 0 && (s16)member[-1] >= 0) || member == annihilation_group_members[moby->group])) {
        other = annihilation_moby_base + ((*member & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (other->oclass == 0x161e)
            ((struct EnemyGroupAlertVars *)other->pvar)->unk_2A4 = 1;
        else if (other->oclass == 0xEA3)
            ((struct EnemyGroupAlertVars *)other->pvar)->unk_27C = 1;
        member++;
    }
}
/* localdecomp:end func_L07_00351498 */
