#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "names/variants/levels/23_holostar_studios_clank/enemies/enemy_wave_set.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"

extern s32 wave_enemy_attacking_count;
__asm__(".extern D_L23_001DE090, 4");

/* localdecomp:start func_L23_003A4448 */
extern s32 wave_enemy_spawns_left;
__asm__(".extern D_L23_001DE098, 4");
extern s32 wave_enemy_max_alive;
__asm__(".extern D_L23_001DE09C, 4");
extern f32 wave_enemy_aggression;
__asm__(".extern D_L23_001DE0A0, 4");

/* Sets the enemy wave: how many are left to spawn, how many may be alive at once, and an
   aggression factor that scales their speed and changes how they attack. */
void enemy_wave_set(s32 spawn_count, s32 max_alive, f32 aggression) {
    wave_enemy_spawns_left = spawn_count;
    wave_enemy_max_alive = max_alive;
    wave_enemy_aggression = aggression;
}
/* localdecomp:end func_L23_003A4448 */

LINKER_REMNANT("asm/levels", func_L23_003A4458);

/* localdecomp:start func_L23_003A4460 */
#include "common.h"
#include "vu0.h"


extern struct Hero hero;
extern s32 hero_moby[];
extern s32 frame_counter;
extern struct Moby *holostar_boss_moby;
extern u8 *holostar_boss_moby_3A4460;
__asm__(".extern D_L23_001DE2D0_3A4460, 4");
extern f32 wave_enemy_fire_anim_frame;
__asm__(".extern D_L23_001DE030, 4");
extern f32 wave_enemy_walk_speed;
__asm__(".extern D_L23_001DE034, 4");
extern f32 wave_enemy_approach_speed;
__asm__(".extern D_L23_001DE038, 4");
extern f32 wave_enemy_circle_speed;
__asm__(".extern D_L23_001DE03C, 4");
extern f32 wave_enemy_notice_distance;
__asm__(".extern D_L23_001DE040, 4");
extern f32 wave_enemy_circle_radius;
__asm__(".extern D_L23_001DE044, 4");
extern f32 wave_enemy_fire_distance_min;
__asm__(".extern D_L23_001DE048, 4");
extern f32 wave_enemy_surround_radius;
__asm__(".extern D_L23_001DE04C, 4");
extern f32 wave_enemy_attack_distance;
__asm__(".extern D_L23_001DE050, 4");
extern f32 wave_enemy_approach_offset;
__asm__(".extern D_L23_001DE054, 4");
extern f32 wave_enemy_lose_distance;
__asm__(".extern D_L23_001DE058, 4");
extern f32 wave_spawn_hero_distance_min;
__asm__(".extern D_L23_001DE070, 4");
extern f32 wave_spawn_front_distance_min;
__asm__(".extern D_L23_001DE074, 4");
__asm__(".extern D_L23_001DE098, 4");
__asm__(".extern D_L23_001DE09C, 4");
__asm__(".extern D_L23_001DE0A0, 4");
extern s32 wave_enemy_alive_count;
__asm__(".extern D_L23_001DE094, 4");
extern s32 wave_spawn_point_index;
__asm__(".extern D_L23_001DE0A4, 4");
extern s32 wave_next_spawn_frame;
__asm__(".extern D_L23_001DE0A8, 4");
extern struct AreaTable *area_table;
__asm__(".extern D_L23_001DED4C, 16");
extern WaveSpawnCuboid *cuboid_array_holostar;
__asm__(".extern D_L23_001DF240, 16");
extern u8 *moby_array;
__asm__(".extern D_L23_001DF15C, 16");
extern s32 moby_group_count_holostar;
__asm__(".extern D_L23_001DF198, 16");
extern u16 *moby_groups[];
extern s32 level_chunk_is_current_at(void *);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void moby_set_state(struct Moby *, s32, s32);
extern f32 dist2_xy(void *, void *);
extern void StepAngleTowardTarget(f32 *, s32, f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern s32 point_in_cuboid(void *, s32, s32);
extern f32 angle_between(f32, f32);
extern f32 angle_sub(f32, f32);
extern void wave_enemy_die(void *);
extern void wave_enemy_walk(u8 *, f32 *, f32, f32);
extern void wave_enemy_fire(void *, void *);
extern void wave_enemy_post_update(struct Moby *);
extern void wave_enemy_upkeep(struct Moby *);


/* Update of the fight's walking enemy: wanders, approaches, circles, surrounds and shoots at the
   hero, reacts to knockback, and after dying waits for the wave to respawn it at a free point
   away from the hero. */
void wave_enemy_update(struct Moby *moby)
{
    struct WaveEnemyVars *vars;
    s32 knockback;
    f32 hero_distance;
    f32 node_distance;
    s32 free;
    s32 keep_firing_position;
    s32 start;
    WaveSpawnPath *path;
    WaveSpawnCuboid *node;
    u16 *member;
    struct Moby *other;
    s32 id;
    f32 t[4];
    vu0_q b[2];
    f32 a;
    f32 angle_from_hero;

    if (level_chunk_is_current_at(&moby->position) == 0) {
        return;
    }
    vars = moby->pvar;
    wave_enemy_upkeep(moby);
    switch (moby->behavior) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        if (moby_substate_entered(moby) != 0) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
        }
        break;
    }
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 0x11);
            }
        }
        if (vars->timer == 0) {
            vars->heading = rand_range(-3.1415927f, 3.1415927f);
            vars->timer = rand_int(0x32, 200);
        }
        if (!(((WaveEnemyUpdateVars *)holostar_boss_moby->pvar)->unk_30 <= 0.0f) && vars->unk_24C != 0) {
            if ((frame_counter & 0x3F) == (((s32)moby >> 8) & 0x3F)) {
                *(vu0_q *)&vars->target = *(vu0_q *)&hero.pos;
                vars->heading = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
            }
            wave_enemy_walk((u8 *)moby, &vars->target.x, vars->heading, wave_enemy_walk_speed);
        } else {
            wave_enemy_walk((u8 *)moby, &vars->target.x, vars->heading, wave_enemy_walk_speed);
        }
        {
            f32 dist = dist2_xy(&moby->position, &hero.pos);
            if (!(((WaveEnemyUpdateVars *)holostar_boss_moby->pvar)->unk_30 <= 0.0f) && dist < wave_enemy_notice_distance) {
                moby_set_state(moby, 2, 1);
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 0x11);
            }
            vars->unk_250 = hero_moby[0];
        }
        if ((frame_counter & 0x1F) == (((s32)moby >> 8) & 0x1F)) {
            *(vu0_q *)&vars->target = *(vu0_q *)&hero.pos;
            vars->heading = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
            t[0] = fast_cos(vars->heading) * (wave_enemy_approach_offset - 1.0f);
            t[1] = fast_sin(vars->heading) * (wave_enemy_approach_offset - 1.0f);
            t[2] = 0;
            vec_sub_ab(&vars->target.x, &vars->target.x, t);
        }
        wave_enemy_walk((u8 *)moby, &vars->target.x, vars->heading, wave_enemy_approach_speed);
        moby_set_state(moby, 3, 2);
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        if ((frame_counter & 7) == (((s32)moby >> 8) & 7)) {
            vars->target.x = fast_cos(hero.rot.z + vars->unk_244) * wave_enemy_circle_radius;
            vars->target.y = fast_sin(hero.rot.z + vars->unk_244) * wave_enemy_circle_radius;
            vars->target.z = 0;
            vec_add_ab(&vars->target.x, &vars->target.x, &hero.pos);
            vars->heading = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
        }
        wave_enemy_walk((u8 *)moby, &vars->target.x, vars->heading, wave_enemy_circle_speed);
        {
            f32 dist;

            dist = dist2_xy(&moby->position, &hero.pos);
            if (dist < wave_enemy_attack_distance) {
                moby_set_state(moby, 4, -1);
            } else if (wave_enemy_lose_distance < dist) {
                moby_set_state(moby, 2, 1);
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        if ((frame_counter & 7) == (((s32)moby >> 8) & 7)) {
            *(vu0_q *)&vars->target = *(vu0_q *)&hero.pos;
            vars->heading = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
            t[0] = fast_cos(vars->heading) * wave_enemy_approach_offset;
            t[1] = fast_sin(vars->heading) * wave_enemy_approach_offset;
            t[2] = 0;
            vec_sub_ab(&vars->target.x, &vars->target.x, t);
        }
        wave_enemy_walk((u8 *)moby, &vars->target.x, vars->heading, wave_enemy_walk_speed);
        {
            f32 dist;

            dist = dist2_xy(&moby->position, &hero.pos);
            if (wave_enemy_lose_distance < dist) {
                moby_set_state(moby, 2, 1);
            } else if (wave_enemy_attack_distance < dist) {
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        keep_firing_position = 0;
        hero_distance = dist2_xy(&moby->position, &hero.pos);
        if (wave_enemy_attacking_count < 9 && hero_distance < wave_enemy_lose_distance && wave_enemy_fire_distance_min < hero_distance) {
            if (angle_between(moby->rotation.z, fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y)) < 0.5235988f) {
                keep_firing_position = 1;
            }
        }
        if ((frame_counter & 7) == (((s32)moby >> 8) & 7)) {
            a = fast_atan2(moby->position.x - hero.pos.x, moby->position.y - hero.pos.y);
            StepAngleTowardTarget(&a, 0, hero.rot.z + vars->unk_244, 0.34906584f);
            vars->target.x = fast_cos(a) * wave_enemy_surround_radius;
            vars->target.y = fast_sin(a) * wave_enemy_surround_radius;
            vars->target.z = 0;
            vec_add_ab(&vars->target.x, &vars->target.x, &hero.pos);
            vars->heading = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
        }
        wave_enemy_walk((u8 *)moby, &vars->target.x, vars->heading, wave_enemy_walk_speed);
        if (keep_firing_position == 0) {
            if (1.0f < wave_enemy_aggression && hero_distance < wave_enemy_fire_distance_min) {
                moby_set_state(moby, 5, -1);
            } else {
                moby_set_state(moby, 2, 1);
            }
        }
        if (anim_frame_reached(moby, wave_enemy_fire_anim_frame) != 0) {
            b[0] = *(vu0_q *)&hero.pos;
            b[1] = *(vu0_q *)&hero.pickup_point;
            math_lerp_vec4(t, &b[0], &b[1], rand_range(0.4f, 1.2f));
            wave_enemy_fire(moby, t);
        }
        break;
    case 6:
        knockback = enemy_knockback_update(moby, &vars->reaction);
        if (knockback & 1) {
            wave_enemy_die(moby);
        } else if (knockback & 2) {
            moby_set_state(moby, 2, 1);
        }
        wave_enemy_walk((u8 *)moby, (f32 *)&moby->position, moby->rotation.z, wave_enemy_circle_speed);
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            wave_enemy_alive_count = wave_enemy_alive_count - 1 < 0 ? 0 : wave_enemy_alive_count - 1;
        }
        if (wave_enemy_alive_count < wave_enemy_max_alive && wave_enemy_spawns_left != 0 && wave_next_spawn_frame <= frame_counter) {
            if (wave_enemy_aggression <= 1.0f) {
                wave_next_spawn_frame = frame_counter + 0x32;
            }
            vars->unk_24C = 1.0f <= wave_enemy_aggression;
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        path = &((WaveSpawnPath *)&area_table->paths)[vars->path_index2];
        start = wave_spawn_point_index;
        do {
            id = path->ids[wave_spawn_point_index];
            node = &cuboid_array_holostar[id];
            wave_spawn_point_index++;
            if (wave_spawn_point_index >= path->count) {
                wave_spawn_point_index = 0;
            }
            free = 1;
            node_distance = dist2_xy(&node->pos, &hero.pos);
            if (node_distance < wave_spawn_hero_distance_min) {
                free = 0;
            }
            angle_from_hero = fast_atan2(node->pos.v[0] - hero.pos.x, node->pos.v[1] - hero.pos.y);
            if (node_distance < wave_spawn_front_distance_min) {
                if (fabs_asm(angle_sub(hero.rot.z, angle_from_hero)) < 0.785398f) {
                    free = 0;
                }
            }
            member = moby_groups[moby->group];
            while (moby->group != 0xFF && moby->group <= moby_group_count_holostar && member != 0 &&
                   ((s16)member[-1] >= 0 || member == moby_groups[moby->group])) {
                other = moby_array + ((*member & 0x7FFF) << 8);
                if (other == 0) {
                    break;
                }
                if (other != moby && (other->mode_flags & 1) == 0) {
                    if (point_in_cuboid(&other->position, id, 0) != 0) {
                        free = 0;
                        break;
                    }
                }
                member++;
            }
            if (free != 0) {
                *(vu0_q *)&vars->target = *(vu0_q *)&moby->position = *(vu0_q *)&vars->unk_2B0 = *(vu0_q *)&node->pos;
                ((EnemyWaveSetView *)&moby->position)->v[2] = raycast_down_height_front(&moby->position, 0, 0, 0.5f) + vars->walker_radius;
                wave_enemy_alive_count += 1;
                if (wave_enemy_spawns_left > 0) {
                    wave_enemy_spawns_left -= 1;
                }
                vars->reaction.flags = 0;
                moby->mode_flags &= 0xFFBE;
                moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
                moby->collision = moby->pclass->collision;
                moby_set_state(moby, 1, 0);
                break;
            }
        } while (wave_spawn_point_index != start);
        break;
    }
    wave_enemy_post_update(moby);
}
/* localdecomp:end func_L23_003A4460 */

/* localdecomp:start func_L23_003A5008 */
extern f32 wave_enemy_joint_spin_step;
extern void wave_enemy_init(struct Moby *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void quat_from_axis_rotation(void *, s32, f32);


/* Common per-frame work for the enemy: initializes it, handles hits, keeps the count of enemies
   in state 2, and sends it back to wandering once the moby at `holostar_boss_moby` has no health left. */
void wave_enemy_upkeep(struct Moby *moby) {
    struct WaveEnemyVars *vars = moby->pvar;
    if (moby->state == 0) {
        wave_enemy_init(moby);
    }
    if (moby->behavior != 4) {
        enemy_take_hit(moby, &vars->reaction, 0, 0, 0);
        if (moby->in_view != 0) {
            quat_from_axis_rotation(&vars->layer.transform, 2, vars->angle);
            vars->angle = angle_sub(vars->angle, wave_enemy_joint_spin_step);
        }
    }
    if (vars->unk_2A0 != 0) {
        if (moby->behavior != 2) {
            vars->unk_2A0 = 0;
            wave_enemy_attacking_count--;
        }
    } else if (moby->behavior == 2) {
        vars->unk_2A0 = 1;
        wave_enemy_attacking_count++;
    }
    if (moby->behavior != 4 && ((WaveEnemyUpdateVars *)holostar_boss_moby->pvar)->unk_30 <= 0.0f) {
        moby_set_state(moby, 1, 0);
    }
}
/* localdecomp:end func_L23_003A5008 */

/* localdecomp:start func_L23_003A5110 */
extern float wave_enemy_scale;
__asm__(".extern D_L23_001DE028, 4");
extern f32 wave_enemy_ground_offset;
__asm__(".extern D_L23_001DE06C, 4");
extern f32 wave_enemy_top_speed;
__asm__(".extern D_L23_001DE078, 4");
extern f32 wave_enemy_acceleration;
__asm__(".extern D_L23_001DE07C, 4");
extern f32 wave_enemy_top_turn;
__asm__(".extern D_L23_001DE080, 4");
extern f32 wave_enemy_turn_acceleration;
__asm__(".extern D_L23_001DE084, 4");
__asm__(".extern D_L23_001DE094, 4");
__asm__(".extern D_L23_001DE0A8, 4");
__asm__(".extern D_L23_001DE098, 4");
__asm__(".extern D_L23_001DE09C, 4");
__asm__(".extern D_L23_001DE0A0, 4");
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 rand_angle(void);
extern void joint_layer_hook(struct Moby *, s32, u8 *);

/* Initializes the enemy: scale, walker and knockback settings, cleared variables and wave
   counters, then puts it in state 7 to wait for spawning. */
void wave_enemy_init(struct Moby *moby)
{
    EnemyWaveSetWaveEnemyVars *vars;

    moby->scale = moby->scale * wave_enemy_scale;
    moby->bangles = 0xFF;
    vars = moby->pvar;
    vars->unk_160.unk_10 = 6;
    vars->unk_160.unk_48 = 3;
    vars->unk_160.unk_3C = 0.15f;
    vars->unk_160.unk_30 = 0.5f;
    vars->unk_160.unk_34 = 0.5f;
    if (vars->damage.max_health == 0) {
        vars->damage.max_health = 1;
        vars->damage.health = 1.0f;
    }
    vars->clearance = -wave_enemy_ground_offset;
    vars->turn_limit = DEG_TO_RAD(5.0f);
    vars->walker_flags |= 0x514;
    vars->step_up = 20.0f;
    vars->step_down = 20.0f;
    vars->max_slope = DEG_TO_RAD(90.0f);
    vars->stop_distance = 0.5f;
    vars->walker_radius = wave_enemy_ground_offset;
    vars->unk_9C = 0;
    walker_set_params(moby, wave_enemy_acceleration, wave_enemy_top_speed, wave_enemy_turn_acceleration, wave_enemy_top_turn);
    vars->unk_244 = rand_angle() * 0.5f;
    vars->unk_240 = 0;
    vars->unk_24C = 0;
    vars->unk_250 = 0;
    vars->heading = 0;
    vars->angle = 0.0f;
    qzero(vars->unk_2B0);
    qzero(vars->unk_2C0);
    qzero(vars->unk_2D0);
    vars->unk_2A4 = 0;
    vars->unk_2A0 = 0;
    vars->current_node = -1;
    joint_layer_hook(moby, 0, (u8 *)&vars->layer);
    wave_enemy_aggression = 0.5f;
    wave_enemy_attacking_count = 0;
    wave_enemy_alive_count = 0;
    wave_next_spawn_frame = 0;
    wave_enemy_spawns_left = 0;
    wave_enemy_max_alive = 0;
    moby_set_state(moby, 7, 4);
}
/* localdecomp:end func_L23_003A5110 */

/* localdecomp:start func_L23_003A5290 */
extern s32 timer_tick(void *);
f32 vec_distance_squared(void *, void *);
void moby_ground_probe(void *);
extern u8 camera_transform_holostar[];

/*
 * End-of-update housekeeping: probes the ground when the moby is drawn and near
 * `camera_transform_holostar` (probably the camera), ticks a timer and advances the saturating
 * counter.
 */
void wave_enemy_post_update(struct Moby *moby) {
    struct WaveEnemyVars *vars;
    u16 frames;

    vars = moby->pvar;
    if (((moby->in_view) != 0) && (vec_distance_squared(camera_transform_holostar, &moby->position) < 1024.0f)) {
        moby_ground_probe(moby);
        moby->shadow_range = 0x1E;
    }
    timer_tick(&vars->timer);
    frames = moby->state_time;
    if (frames <= 0xFFFEU) {
        moby->state_time = (u16) (frames + 1);
    }
}
/* localdecomp:end func_L23_003A5290 */

/* localdecomp:start func_L23_003A5328 */
extern float wave_enemy_shot_speed;
__asm__(".extern D_L23_001DE064, 4");
__asm__(".extern D_L23_001DE028, 4");
extern s32 wave_enemy_shot_damage;
__asm__(".extern D_L23_001DE068, 4");
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, float);
extern s32 moby_play_sound(s32, s32, void *);
extern void *projectile_spawn(void *, void *, void *, float);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} EnemyWaveSetMatrix;


/* Fires a projectile from each of the moby's joints 1 and 2, along the joint's first axis. The
   second argument is not used. */
void wave_enemy_fire(void *moby, void *unused_target) {
    char matrix[64] __attribute__((aligned(16)));
    vu0_q shot[2];
    s32 i;

    for (i = 1; i < 3; i++) {
        moby_joint_matrix(moby, i, matrix);
        shot[0] = ((EnemyWaveSetMatrix *)matrix)->unk_30;
        vec_set_length(&shot[1], matrix, wave_enemy_shot_speed);
        moby_play_sound(2, 0, moby);
        projectile_spawn(&shot[0], &shot[1], &wave_enemy_shot_damage, wave_enemy_scale);
    }
}
/* localdecomp:end func_L23_003A5328 */
