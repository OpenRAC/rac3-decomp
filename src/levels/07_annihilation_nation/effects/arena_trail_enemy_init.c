#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L07_003AC2D0 */
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
void arena_trail_enemy_reset(void *);
void arena_trail_enemy_activate(void *);

/* Initializes the trail enemy: scales health and damage by the arena mode (changing class in
   modes 1 and 3), sets its movement and reaction tuning and its activate and reset callbacks,
   then resets it. */
void arena_trail_enemy_init(struct Moby *moby) {
    struct ArenaTrailEnemyVars *pvars = moby->pvar;
    s32 mode = arena_get_mode();
    struct ArenaTrailEnemyHealthBlock *health_block = &pvars->damage;
    f32 scale = annihilation_mode_scale(mode);
    health_block->health = pvars->damage.max_health * scale;
    pvars->damage.health = health_block->health;
    health_block->unk_14 = pvars->damage.damage * scale;
    health_block->unk_15 = pvars->damage.damage2 * scale;
    health_block->unk_16 = pvars->damage.damage3 * scale;
    if (mode == 1 || mode == 3) moby_class_change(moby, 0x1D89, 0x19BE);
    health_block->unk_28 = 20;
    health_block->unk_2A = 14;
    health_block->unk_10 = 1.0f;
    health_block->unk_0F = 0;
    health_block->unk_09 = 0;
    pvars->reaction.probe_range = 1.0f;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.repel = 0.15f;
    pvars->step_up = 0.5f;
    pvars->reaction.behavior = 255;
    pvars->reaction.state = 5;
    pvars->reaction.ground_snap = 1.0f;
    pvars->reaction.guard_flags |= 1;
    pvars->walker_radius = 0.9749999642372131f;
    pvars->clearance = 0.15f;
    pvars->step_down = 0.5f;
    pvars->max_slope = 3.1415927f;
    pvars->turn_limit = 0.7853982f;
    pvars->gravity = 0.003920000046491623f;
    pvars->unk_23C = 0;
    pvars->unk_244 = arena_trail_enemy_activate;
    pvars->unk_248 = arena_trail_enemy_reset;
    pvars->unk_25D = 0;
    pvars->unk_24C = -1;
    pvars->unk_25F = 7;
    pvars->timer = 0;
    walker_set_params(moby, 0.0014000000664964318f, 0.07000000774860382f, 0.005026548635214567f, 0.12566371262073517f);
    arena_trail_enemy_reset(moby);
}
/* localdecomp:end func_L07_003AC2D0 */

/* localdecomp:start func_L07_003AC500 */
#include "vu0.h"


extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 annihilation_camera[];

/* Per-frame upkeep of the trail enemy: handles hits and explodes it when its health is gone,
   turns the torso towards the target, rolls the lower joint, turns the head to watch its look
   target and applies contact damage. */
void arena_trail_enemy_common(ArenaTrailEnemyMoby *moby) {
    extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
    extern void arena_record_damage(s32, f32, f32);
    extern void arena_group_attack_order_release(void *);
    extern s32 explosion_spawn(f32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                                 s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
    extern void enemy_group_kill(void *);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
    extern void arena_enemy_targeting_update(void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 angle_wrap_front(f32);
    extern f32 vec_distance_xy(void *, void *);
    extern void moby_point_position(void *, s32, void *);
    extern void joint_layer_drive(void *, void *, s32, f32, f32);
    extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
    extern f32 vec_distance_squared(void *, void *);
    extern void moby_ground_probe(void *);
    extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
    ArenaTrailEnemyCommonArenaTrailEnemyVars *pvars;
    ArenaTrailEnemyPoint point;
    f32 health_before;
    f32 angle;

    pvars = moby->pvars;
    if (moby->state == 1) {
        return;
    }
    health_before = pvars->health_after;
    if (enemy_take_hit(moby, pvars->unk_70, 0, 0, 0) != 0) {
        arena_record_damage(pvars->controller, health_before, pvars->health_after);
        pvars->unk_188 = pvars->unk_188 & ~0x10;
        arena_group_attack_order_release(moby);
    }
    if (pvars->health_after <= 0.0f) {
        point.q = moby->radius.q;
        point.f[2] = point.f[2] + pvars->unk_40;
        explosion_spawn(point.f, 0, 10, 5, 4, 10, 15, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                          0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                          0x280000FF, 0x3064FF, 0);
        crate_debris_spawn(moby, 0x7FFF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        enemy_group_kill(moby);
        moby_play_sound(8, 0, moby);
        return;
    }
    if (pvars->unk_228 == 1) {
        qzero(&point);
        damage_queue_add(moby, moby, 0x10000, &point, &point, (f32)pvars->damage);
    } else if (pvars->unk_5E != 0 || pvars->unk_60 != 0 || pvars->unk_3E == 2) {
        enemy_group_kill(moby);
        return;
    }
    arena_enemy_targeting_update(moby);
    if ((pvars->unk_188 & 0x10) != 0) {
        angle = fast_atan2(pvars->unk_130 - moby->radius.f[0], pvars->unk_134 - moby->radius.f[1]);
        angle = angle_sub(angle, moby->angle);
        pvars->angle = angle;
        if (angle > 1.5707964f) {
            pvars->angle = 1.5707964f;
        } else if (angle < -1.5707964f) {
            pvars->angle = -1.5707964f;
        }
    } else {
        pvars->angle = 0.0f;
    }
    joint_layer_drive(moby, pvars->layer, 2, 0.0144000007f, 0.43200004f);
    pvars->unk_344 = pvars->unk_56C;
    joint_layer_drive(moby, pvars->layer2, 3, 0.0432f, 0.43200004f);
    if (pvars->unk_144 == 1) {
        moby_point_position(moby, 4, &point);
        angle = fast_atan2(pvars->unk_140->unk_10 - point.f[0], pvars->unk_140->unk_14 - point.f[1]);
        angle = angle_wrap_front(angle - pvars->unk_2A8 - moby->angle);
        pvars->angle3 = angle;
        if (angle > 0.7853982f) {
            pvars->angle3 = 0.7853982f;
        } else if (angle < -0.7853982f) {
            pvars->angle3 = -0.7853982f;
        }
        angle = fast_atan2(vec_distance_xy(&point, &pvars->unk_140->unk_10), pvars->unk_140->unk_18 - point.f[2]);
        angle = -angle;
        pvars->angle2 = angle;
        if (angle > 0.2617994f) {
            pvars->angle2 = 0.2617994f;
        } else if (angle < -0.2617994f) {
            pvars->angle2 = -0.2617994f;
        }
    }
    joint_layer_drive(moby, pvars->layer3, 4, 0.0432f, 0.43200004f);
    joint_layer_scale_by_flag(moby, 5, pvars->node, 2.5f);
    if (moby->in_view != 0 && vec_distance_squared(annihilation_camera, &moby->radius) < 576.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 0x16;
    }
    ball_damage_pushed(moby, &moby->radius, 0x8000000, 1.6f, 1.0f, 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_003AC500 */
