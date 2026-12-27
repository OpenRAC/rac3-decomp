#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/vehicles/arena_hover_enemy_bob.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003BCDD0 */
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);

/* Bobs the moby up and down: removes last frame's offset from its height, advances the phase and
   adds a new offset of up to 0.2 units. */
void arena_hover_enemy_bob(struct Moby *moby) {
    struct ArenaHoverEnemyVars *vars = moby->pvar;
    f32 phase;
    f32 offset;

    moby->position.z -= vars->offset;
    phase = angle_add(vars->phase, 0.12566371f);
    vars->phase = phase;
    offset = fast_sin(phase) * 0.2f;
    vars->offset = offset;
    moby->position.z += offset;
}
/* localdecomp:end func_L07_003BCDD0 */

/* localdecomp:start func_L07_003BCE50 */
/* Takes the bob offset back off the moby's height, before it is moved. */
void arena_hover_enemy_remove_bob(struct Moby *moby) {
    moby->position.z = (f32) ((moby->position.z) - (((struct ArenaBladeEnemyDisengageVars *)moby->pvar)->unk_2AC));
}
/* localdecomp:end func_L07_003BCE50 */

/* localdecomp:start func_L07_003BCE68 */
extern void arena_hover_enemy_bank(struct Moby *, void *, f32);
/* Advances the bob and adds it back to the height, then banks the moby from its velocity. */
void arena_hover_enemy_apply_bob(struct Moby *moby) {
    struct ArenaHoverEnemyVars *vars = moby->pvar;
    f32 phase = angle_add(vars->phase, 0.12566371f);
    f32 offset;
    vars->phase = phase;
    offset = fast_sin(phase) * 0.2f;
    vars->offset = offset;
    moby->position.z += offset;
    arena_hover_enemy_bank(moby, &vars->walker.velocity, vars->walker.turn_speed);
}
/* localdecomp:end func_L07_003BCE68 */

/* localdecomp:start func_L07_003BCEE8 */
extern f32 vec3_dot(void *, void *);

/* Eases the moby's x and y rotation toward lean angles of up to 20 degrees taken from how
   velocity lies along the moby's axes; t also tips the x rotation. */
void arena_hover_enemy_bank(struct Moby *moby_arg, void *velocity, f32 t) {
    struct Moby *moby = moby_arg;
    f32 lean_x;
    f32 along_side;
    f32 along_forward;
    f32 lean_y;

    moby->rotation.x -= t * 0.2f * 1.164f;
    along_side = vec3_dot(velocity, &moby->matrix[1]) / 0.6f;
    if (along_side < 1.0f) {
        lean_x = vec3_dot(velocity, &moby->matrix[1]) / 0.6f * -0.34906584f;
    } else {
        lean_x = -0.34906584f;
    }
    moby->rotation.x = moby->rotation.x * 0.9640000462532043f + lean_x * 0.035999953746795654f;
    along_forward = vec3_dot(velocity, moby->matrix) / 0.6f;
    if (along_forward < 1.0f) {
        lean_y = vec3_dot(velocity, moby->matrix) / 0.6f * 0.34906584f;
    } else {
        lean_y = 0.34906584f;
    }
    moby->rotation.y = moby->rotation.y * 0.9640000462532043f + lean_y * 0.035999953746795654f;
}
/* localdecomp:end func_L07_003BCEE8 */

/* localdecomp:start func_L07_003BD078 */
extern s32 level_moby_base;
s32 arena_enemy_is_done(s32);
s32 arena_group_is_done(s32);
s32 arena_enemy_queue_slot(void *);

/* Returns whether the hovering enemy may attack: it has a target, the moby and group it waits on
   are done, and its queue place is below its limit. */
s32 arena_hover_enemy_may_engage(struct Moby *moby) {
    struct ArenaHoverEnemyVars *vars;
    s32 slot;

    vars = moby->pvar;
    if (vars->target_info.valid == 0) {
        return 0;
    }
    if (vars->moby_index != -1) {
        if (arena_enemy_is_done(level_moby_base + (vars->moby_index << 8)) == 0) {
            return 0;
        }
    }
    if (vars->group != -1) {
        if (arena_group_is_done(vars->group) == 0) {
            return 0;
        }
    }
    slot = arena_enemy_queue_slot(moby);
    vars->slot = slot;
    return (s16)slot < vars->unk_262;
}
/* localdecomp:end func_L07_003BD078 */

/* localdecomp:start func_L07_003BD118 */
/* The callee's own parameters are (f32, f32, f32, void *, s32, s32, s32, s32, s32);
 * this ABI-equivalent order gives retail's argument moves here. */
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);

/* Deals the enemy's contact damage at joints 0 and 1, with an extra flag while infected. */
void arena_hover_enemy_joint_damage(struct Moby *moby) {
    struct ArenaHoverEnemyVars *vars = moby->pvar;
    s32 damage_flags = vars->damage.infected != 0 ? 0x10001 : 1;

    ball_damage_pushed_at_joint(moby, 0, 0.17f, damage_flags, (f32)vars->damage.damage, 1.0f, 0, 1, 0);
    ball_damage_pushed_at_joint(moby, 1, 0.17f, damage_flags, (f32)vars->damage.damage, 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_003BD118 */

/* localdecomp:start func_L07_003BD1E8 */
#include "vu0.h"
extern u8 *annihilation_moby_base;
extern u8 *annihilation_cuboids;
extern s32 *map_path_table_annihilation[];

/* Per-frame update of the bladed arena enemy (class 0x19BE and its variants): setup and damage,
   then states for spawning, following paths, waiting, closing in, swinging its blades and attack
   runs. */
void arena_blade_enemy_update(struct Moby *moby) {
    extern void arena_blade_enemy_init(struct Moby *);
    extern void arena_blade_enemy_common_update(struct Moby *);
    extern void arena_blade_enemy_orient(struct Moby *, f32 *);
    extern s32 arena_blade_enemy_may_engage(struct Moby *);
    extern void arena_blade_enemy_set_state(void *, s32);
    extern void arena_blade_enemy_begin(struct Moby *);
    extern void arena_blade_enemy_patrol(struct Moby *);
    extern void arena_blade_enemy_disengage(struct Moby *);
    extern void arena_blade_enemy_engage(struct Moby *);
    extern void arena_blade_enemy_swing(void *);
    extern void arena_blade_enemy_end_swing(void *);
    extern void arena_blade_enemy_attack_run(void *);
    extern void arena_blade_enemy_blade_damage(struct Moby *);
    extern void arena_blade_enemy_record_trails(struct Moby *);
    extern void arena_blade_enemy_draw_trails(void *);
    extern s32 moby_state_entered(struct Moby *);
    extern s32 timer_tick_short(void *);
    extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
    extern s32 path_nearest_point(void *, s32 *, s32);
    extern s32 walker_follow_path_by_index(void *, s32);
    extern s32 walker_step_in_place(void *);
    extern s32 enemy_knockback_update(void *, void *);
    extern s32 walker_step_facing_point(void *, void *);
    extern f32 dist2_xy(void *, void *);
    extern f32 moby_anim_frame_number(void *);
    extern void draw_callback2_add(void (*)(void *), void *);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 rand_angle(void);
    struct ArenaBladeEnemyVars *vars;
    union { vu0_q q; vu0_v4 v; } old_position;
    union { vu0_q q; vu0_v4 v; } point;
    f32 d;

    if (moby->state == 0) {
        arena_blade_enemy_init(moby);
    }
    arena_blade_enemy_common_update(moby);
    old_position.q = *(vu0_q *)&moby->position;
    vars = moby->pvar;

    switch (moby->state) {
    case 2:
        if (moby_state_entered(moby) != 0) {
            vars->timer_4F6 = (vars->unk_4F4 * 5 + 2) / 6;
        }
        if (arena_blade_enemy_may_engage(moby) != 0) {
            if (timer_tick_short(&vars->timer_4F6) != 0) {
                arena_blade_enemy_set_state(moby, 3);
            }
        }
        break;
    case 3: {
        u8 *base = annihilation_moby_base + (vars->moby_index << 8);
        teleport_fade_start(moby, base + 0x10, base + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
        arena_blade_enemy_begin(moby);
        break;
    }
    case 4:
        if (moby_state_entered(moby) != 0) {
            s32 *p = map_path_table_annihilation[vars->path_index];
            s32 v;
            vars->unk_214 = p;
            point.q = *(vu0_q *)&moby->position;
            v = path_nearest_point(&point, p, 0);
            vars->path_point = v;
            if ((p[0] >> 1) < (s16)v) {
                vars->path_end_point = 0;
            } else {
                vars->path_end_point = *(u16 *)p - 1;
            }
        }
        if (arena_blade_enemy_may_engage(moby) != 0) {
            arena_blade_enemy_set_state(moby, 0xA);
        } else if (walker_follow_path_by_index(moby, vars->path_index) != 0) {
            arena_blade_enemy_set_state(moby, 4);
        }
        break;
    case 5:
        walker_step_in_place(moby);
        if (arena_blade_enemy_may_engage(moby) != 0) {
            arena_blade_enemy_set_state(moby, 0xA);
        }
        break;
    case 10:
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            arena_blade_enemy_engage(moby);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            s32 *p = map_path_table_annihilation[vars->path_index2];
            s32 v;
            vars->unk_214 = p;
            point.q = *(vu0_q *)&moby->position;
            v = path_nearest_point(&point, p, 1);
            vars->path_point = v;
            vars->path_end_point = 0;
        }
        if (arena_blade_enemy_may_engage(moby) != 0) {
            arena_blade_enemy_set_state(moby, 0xB);
        } else if (walker_follow_path_by_index(moby, vars->path_index2) != 0) {
            arena_blade_enemy_patrol(moby);
        }
        break;
    case 7:
        if (arena_blade_enemy_may_engage(moby) != 0) {
            arena_blade_enemy_attack_run(moby);
        }
        break;
    case 8:
        walker_step_in_place(moby);
        if ((enemy_knockback_update(moby, &vars->reaction) & 2) != 0) {
            if (*(long *)&vars->path == -1) {
                arena_blade_enemy_set_state(moby, 9);
            } else {
                arena_blade_enemy_attack_run(moby);
            }
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            vars->timer_4F6 = 0xFA;
        }
        if (arena_blade_enemy_may_engage(moby) != 0) {
            arena_blade_enemy_engage(moby);
        } else if (timer_tick_short(&vars->timer_4F6) != 0) {
            arena_blade_enemy_disengage(moby);
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            s32 *p = map_path_table_annihilation[vars->path_index2];
            s32 v;
            vars->unk_214 = p;
            point.q = *(vu0_q *)&moby->position;
            v = path_nearest_point(&point, p, 1);
            vars->path_point = v;
            vars->path_end_point = *(u16 *)p - 1;
        }
        if (arena_blade_enemy_may_engage(moby) == 0) {
            arena_blade_enemy_set_state(moby, 9);
        } else if (walker_follow_path_by_index(moby, vars->path_index2) != 0) {
            arena_blade_enemy_set_state(moby, 0xC);
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            struct ArenaBladeEnemyRecord *q = &vars->walker_radius;
            q->unk_38 |= 0x10;
        }
        walker_step_facing_point(moby, &vars->target_info.position);
        if (arena_blade_enemy_may_engage(moby) == 0) {
            arena_blade_enemy_set_state(moby, 9);
        } else if (timer_tick_short(&vars->timer_4F8) != 0) {
            d = dist2_xy(&moby->position, &vars->target_info.position);
            if (d < 6.25f) {
                arena_blade_enemy_swing(moby);
            }
        }
        break;
    case 13:
    case 14:
        walker_step_in_place(moby);
        d = moby_anim_frame_number(moby);
        if (d > 10.0f) {
            vars->timer_4F6 += 1;
            if (vars->timer_4F6 % 2 == 0) {
                arena_blade_enemy_record_trails(moby);
            }
            draw_callback2_add(arena_blade_enemy_draw_trails, moby);
        }
        if (d > 13.0f && d < 16.0f) {
            arena_blade_enemy_blade_damage(moby);
        }
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            arena_blade_enemy_end_swing(moby);
        }
        break;
    case 15:
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            arena_blade_enemy_set_state(moby, 0xC);
        }
        break;
    case 16:
        if (moby_state_entered(moby) != 0) {
            struct ArenaBladeEnemyRecord *q = &vars->walker_radius;
            s32 *p;
            s32 v;

            q->unk_38 |= 0x10;
            q->unk_20 = 0.003200000151991844f;
            q->unk_28 = 0.10000000894069672f;
            q->unk_14 = 0.005026548635214567f;
            q->unk_24 = 0.003200000151991844f;
            q->unk_1C = 0.12566371262073517f;
            q->unk_18 = 0.005026548635214567f;
            p = map_path_table_annihilation[vars->path];
            vars->unk_214 = p;
            point.q = *(vu0_q *)&moby->position;
            v = path_nearest_point(&point, p, 0);
            vars->path_point = v;
            if ((p[0] >> 1) < (s16)v) {
                vars->path_end_point = 0;
            } else {
                vars->path_end_point = *(u16 *)p - 1;
            }
        }
        if (arena_blade_enemy_may_engage(moby) != 0) {
            vars->timer_4F6 += 1;
            if (vars->timer_4F6 % 2 == 0) {
                arena_blade_enemy_record_trails(moby);
            }
            draw_callback2_add(arena_blade_enemy_draw_trails, moby);
            arena_blade_enemy_blade_damage(moby);
            if (walker_follow_path_by_index(moby, vars->path) != 0) {
                arena_blade_enemy_set_state(moby, 0x10);
            }
        } else {
            arena_blade_enemy_set_state(moby, 7);
        }
        break;
    case 17:
        if (moby_state_entered(moby) != 0) {
            struct ArenaBladeEnemyRecord *q = &vars->walker_radius;
            f32 ang;
            q->unk_38 |= 0x10;
            q->unk_20 = 0.20000000298023224f;
            q->unk_28 = 0.20000001788139343f;
            q->unk_14 = 0.010053097270429134f;
            q->unk_24 = 0.20000000298023224f;
            q->unk_1C = 0.5026548504829407f;
            q->unk_18 = 0.010053097270429134f;
            ang = rand_angle();
            point.v.x = fast_cos(ang) * vars->unk_3A8;
            point.v.y = fast_sin(ang) * vars->unk_3A8;
            point.v.z = 0.0f;
            vec_add_ba(&vars->point2, (annihilation_cuboids + (vars->cuboid_index << 7) + 0x30), &point.v);
        }
        if (arena_blade_enemy_may_engage(moby) != 0) {
            vars->timer_4F6 += 1;
            if (vars->timer_4F6 % 2 == 0) {
                arena_blade_enemy_record_trails(moby);
            }
            draw_callback2_add(arena_blade_enemy_draw_trails, moby);
            arena_blade_enemy_blade_damage(moby);
            if ((walker_step_facing_point(moby, &vars->point2) & 0x80) != 0) {
                arena_blade_enemy_set_state(moby, 0x11);
            }
        } else {
            arena_blade_enemy_set_state(moby, 7);
        }
        break;
    case 1:
    default:
        break;
    }
    arena_blade_enemy_orient(moby, (f32 *)&old_position);
}
/* localdecomp:end func_L07_003BD1E8 */

/* localdecomp:start func_L07_003BD9D0 */
extern void moby_set_class(struct Moby *moby, s32 class_id);
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void arena_blade_enemy_reset(struct Moby *);

/* Initialises the walker class, tuning constants and saved transform. */
void arena_blade_enemy_init(struct Moby *moby) {
    struct ArenaBladeEnemyVars *vars;
    struct ArenaBladeEnemyStats *stats;
    struct ArenaBladeEnemyHitConfig *hit_config;
    s32 arena_mode;
    f32 mode_scale;

    vars = moby->pvar;
    moby_set_class(moby, 0x19BE);
    stats = &vars->damage;
    arena_mode = arena_get_mode();
    mode_scale = annihilation_mode_scale(arena_mode);
    stats->health = (f32)vars->damage.max_health * mode_scale;
    vars->damage.health = (f32)stats->health;
    stats->unk_14 = (f32)vars->damage.damage * mode_scale;
    stats->unk_15 = (f32)vars->damage.damage2 * mode_scale;
    stats->unk_16 = (f32)vars->damage.damage3 * mode_scale;
    if (arena_mode == 1 || arena_mode == 3) {
        moby_class_change(moby, 0x1D89, 0x19BE);
    }
    stats->unk_28 = 0x14; stats->unk_2A = 0xE; stats->unk_10 = 1.0f; stats->unk_0F = 0; stats->unk_09 = 0;
    hit_config = &vars->reaction;
    hit_config->unk_48 = 0xFF; hit_config->unk_10 = 8; hit_config->unk_3C = 0.15f; hit_config->unk_58 = 0.35f; hit_config->unk_30 = 1.0f; hit_config->unk_34 = 0.5f; hit_config->unk_B0 = 1.0f; hit_config->unk_5C = 0.5f; hit_config->unk_A8 = 0; hit_config->unk_77 = 1;
    vars->walker_radius = 1.0f; vars->clearance = 0.3f; vars->max_slope = 1.5707964f; vars->turn_limit = 0.2443461f; vars->gravity = 0.00392000005f; vars->unk_23C = 0; vars->step_up = 0.5f; vars->step_down = 0.5f; vars->stop_distance = 0.5f; vars->timer_4F6 = 0;
    vars->position = moby->position;
    vars->rotation = moby->rotation;
    walker_set_params(moby, 0.002000000095f, 0.100000009f, 0.00502654864f, 0.125663713f);
    arena_blade_enemy_reset(moby);
}
/* localdecomp:end func_L07_003BD9D0 */

/* localdecomp:start func_L07_003BDC08 */
#include "vu0.h"
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 annihilation_camera[];
/* Handles the bladed enemy's hits, death, infection, target search and joint scaling each frame. */
void arena_blade_enemy_common_update(struct Moby *moby)
{
    extern s32 enemy_take_hit(void *,void *,s32,s32,s32);
    extern s32 explosion_spawn(void *,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,f32,f32,f32,f32);
    extern void crate_debris_spawn(void *,s32,void *,f32,f32,f32,f32,s32,s32,s32,s32,s32,s32,s32,f32,f32,f32,f32);
    extern void moby_killed(void *,s32,s32);
    extern void arena_blade_enemy_reset(struct Moby *);
    extern void moby_play_sound(s32,s32,void *);
    extern void damage_queue_add(void *,void *,s32,void *,void *,f32);
    extern s32 enemy_infection_update(void *,void *,s32);
    extern void enemy_roster_add(void *,s32);
    extern void enemy_find_target(void *,s32,s32,s32,s32,s32,s32,s32,s32,s32,f32,f32,f32);
    extern void joint_layer_scale_by_flag(void *,s32,void *,f32);
    extern f32 vec_distance_squared(void *,void *);
    extern void moby_ground_probe(void *);
    struct ArenaBladeEnemyVars *vars = moby->pvar;
    vu0_v4 position;
    s32 target_id;
    f32 speed;
    if (enemy_take_hit(moby,(u8 *)vars+0x70,0,0,0)) {
        *(s32 *)&vars->walker_flags &= ~0x10;
    }
    if (vars->damage.health <= 0.0f) {
        position = *(vu0_v4 *)&moby->position;
        position.z += vars->damage.aim_height;
        explosion_spawn(&position,0,10,5,4,10,15,0,
            0,0,0,0,0,1,0x1010000,0,0x388EF7,0x63F7,0x407FFF,0x20FF,
            0x8FFF,0x3064FF,0x7F60A0FF,0x280000FF,0x3064FF,0,
            0.5f,0.0f,0.0f,2.0f);
        crate_debris_spawn(moby,0x7FFF,zero_vector,3.0f,6.0f,3.0f,6.0f,
            0xFF,0xB4,0,0,0x23,0,3,-1.0f,-1.0f,1.0f,1.0f);
        moby_killed(moby,0,3);
        arena_blade_enemy_reset(moby);
        moby_play_sound(8,0,moby);
        return;
    }
    if (vars->ground_material==1 || vars->ground_material==11) {
        qzero(&position);
        damage_queue_add(moby,moby,0x10000,&position,&position,(f32)vars->damage.max_health);
    } else if (vars->damage.swallowed || vars->damage.sucked_in || vars->damage.life_state==2) {
        moby_killed(moby,0,3);
        arena_blade_enemy_reset(moby);
        return;
    }
    enemy_infection_update(moby,(u8 *)vars+0x30,0);
    if (vars->damage.infected) {
        enemy_roster_add(moby,5);
        target_id = moby->state>=8 ? vars->unk_388 : vars->unk_380;
        speed = moby->state>=8 ? vars->unk_38C : vars->unk_384;
        enemy_find_target(moby,target_id,0,0,0,0,3,0,0,0,speed,10.0f,1.0f);
    } else {
        enemy_roster_add(moby,3);
        target_id = moby->state>=8 ? vars->unk_388 : vars->unk_380;
        speed = moby->state>=8 ? vars->unk_38C : vars->unk_384;
        enemy_find_target(moby,target_id,0,0,0,0,1,0,0,0,speed,10.0f,1.0f);
    }
    joint_layer_scale_by_flag(moby,5,(u8 *)vars+0x300,2.5f);
    if (moby->in_view && vec_distance_squared(annihilation_camera,&moby->position) < 576.0f) {
        moby_ground_probe(moby);
        moby->shadow_range=0x16;
    }
}
/* localdecomp:end func_L07_003BDC08 */

/* localdecomp:start func_L07_003BDFB8 */
#include "vu0.h"
/* Tilts the bladed enemy from how far it moved since old_position, turns it toward its travel or
   target direction and drives the joint layer that looks at the target. */
void arena_blade_enemy_orient(struct Moby *moby, f32 *old_position) {
    extern f32 vec3_dot(void *, void *);
    extern f32 angle_wrap_front(f32);
    extern void quat_from_axis_rotation(float *, s32, float);
    extern void quat_multiply(void *, void *, void *);
    extern f32 dist2_xy(void *, void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_between(f32, f32);
    extern f32 angle_add(f32, f32);
    extern void angle_approach(f32 *, f32 *, s32, f32, f32, f32, f32);
    extern f32 angle_sub(f32, f32);
    extern void joint_layer_drive(void *, void *, s32, f32, f32);
    f32 movement[4] __attribute__((aligned(16)));
    f32 tilt[4] __attribute__((aligned(16)));
    struct ArenaBladeEnemyVars *vars = moby->pvar;
    f32 angle;
    u8 *position = &moby->position;
    vec_sub_ba(movement, &moby->position, old_position);
    angle = angle_wrap_front(vec3_dot(movement, moby->matrix) / 0.3f);
    quat_from_axis_rotation(tilt, 1, angle);
    quat_multiply(vars->unk_2D0, vars->unk_2D0, tilt);
    if (vars->walker_flags & 0x10) {
        if (moby->prev_seq == 7) {
            if (dist2_xy(old_position, position) > 0.0001f) {
                angle = fast_atan2(moby->position.x - old_position[0], moby->position.y - old_position[1]);
                if (angle_between(moby->rotation.z, angle) > 1.5707963705062866f) angle = angle_add(angle, 3.1415927410125732f);
                angle_approach(&moby->rotation.z, (f32 *)vars->rate, 0, angle, vars->accel, vars->top, vars->mode);
            }
        } else {
            if (dist2_xy(old_position, position) > 0.0001f) {
                angle = fast_atan2(moby->position.x - old_position[0], moby->position.y - old_position[1]);
                if (angle_between(fast_atan2(vars->target_info.position.x - moby->position.x, vars->target_info.position.y - moby->position.y), angle) > 1.5707963705062866f) angle = angle_add(angle, 3.1415927410125732f);
                angle_approach(&moby->rotation.z, (f32 *)vars->rate, 0, angle, vars->accel, vars->top, vars->mode);
            }
            vars->layer.target.z = angle_sub(fast_atan2(vars->target_info.position.x - moby->position.x, vars->target_info.position.y - moby->position.y), moby->rotation.z);
            if (vars->layer.target.z > 1.5707963705062866f) vars->layer.target.z = 1.5707963705062866f;
            else if (vars->layer.target.z < -1.5707963705062866f) vars->layer.target.z = -1.5707963705062866f;
        }
    } else *(s32 *)&vars->layer.target.z = 0;
    joint_layer_drive(moby, &vars->layer, 2, 0.014400000683963299f, 0.4320000410079956f);
}
/* localdecomp:end func_L07_003BDFB8 */

/* localdecomp:start func_L07_003BE2A0 */

extern void arena_l07_enemy_activate(u8 *);
extern void arena_blade_enemy_set_state(void *, int);
extern void arena_blade_enemy_begin(struct Moby *);

/* Brings the bladed enemy into play if it is flagged for this challenge: restores its spawn
   transform, hooks a joint layer, then waits to be emitted by its spawner or appears at once. */
void arena_blade_enemy_start(struct Moby *moby, s32 challenge) {
    struct ArenaL07Vars *vars = moby->pvar;
    u8 *joint_layer;

    if (((u8 *)vars + challenge)[0x370] != 0) {
        arena_l07_enemy_activate(moby);
        joint_layer = &vars->unk_2AC[20];
        moby->position = vars->unk_340;
        moby->rotation = vars->unk_350;
        fill_words(joint_layer, 0, 0x40);
        joint_layer_hook(moby, 3, joint_layer);
        vars->unk_4F8 = 0;
        if (vars->unk_3AC != -1) {
            arena_blade_enemy_set_state(moby, 2);
        } else {
            moby->mode_flags = (moby->mode_flags & 0xFFBE) | 0x1000;
            moby->collision = moby->pclass->collision;
            arena_blade_enemy_begin(moby);
        }
    }
}
/* localdecomp:end func_L07_003BE2A0 */

/* localdecomp:start func_L07_003BE368 */
extern void moby_remove_joint_layer(void *, void *);
extern void arena_l07_enemy_deactivate(void *);

/* Releases the bladed enemy's joint layer, puts it away and returns it to state 1. */
void arena_blade_enemy_reset(struct Moby *moby) {
    moby_remove_joint_layer(moby, (s8 *)moby->pvar + 0x2C0);
    arena_l07_enemy_deactivate(moby);
    arena_blade_enemy_set_state(moby, 1);
}
/* localdecomp:end func_L07_003BE368 */

/* localdecomp:start func_L07_003BE3A8 */
/* Sets the bladed enemy's state and starts the matching animation. */
void arena_blade_enemy_set_state(void *moby_arg, s32 state) {
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    struct Moby *moby = moby_arg;
    switch (state) {
    case 1: case 2: case 3:
        if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 0);
        break;
    case 4:
        if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    case 5:
        if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    case 10:
        if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 7);
        break;
    case 6:
        if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    case 7:
        if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    case 9:
        if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 7);
        break;
    case 11:
        if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 7);
        break;
    case 12:
        if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 7);
        break;
    case 13:
        if (moby->cur_seq != 5) moby_anim_blend(moby, 5, 0, 7);
        break;
    case 14:
        if (moby->cur_seq != 6) moby_anim_blend(moby, 6, 0, 7);
        break;
    case 15:
        if (moby->cur_seq != 8) moby_anim_blend(moby, 8, 0, 7);
        break;
    case 16:
        if (moby->cur_seq != 7) moby_anim_blend(moby, 7, 0, 7);
        break;
    case 17:
        if (moby->cur_seq != 7) moby_anim_blend(moby, 7, 0, 7);
        break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L07_003BE3A8 */

/* localdecomp:start func_L07_003BE570 */
s32 arena_enemy_is_done(s32);
s32 arena_group_is_done(s32);

/* Returns whether the bladed enemy may engage: it has a target and the moby and group it waits
   on are done. */
s32 arena_blade_enemy_may_engage(struct Moby *moby) {
    struct ArenaBladeEnemyMayEngageVars *vars;

    vars = moby->pvar;
    if (vars->target_info.valid != 1) {
        return 0;
    }
    if (vars->moby_index != -1) {
        if (arena_enemy_is_done(level_moby_base + (vars->moby_index << 8)) == 0) {
            return 0;
        }
    }
    if (vars->group != -1) {
        if (arena_group_is_done(vars->group) == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L07_003BE570 */

/* localdecomp:start func_L07_003BE5F8 */
void arena_blade_enemy_clear_trails(struct Moby *);
s32 arena_blade_enemy_may_engage(struct Moby *);
void arena_blade_enemy_patrol(struct Moby *);
void arena_blade_enemy_engage(struct Moby *);
void arena_blade_enemy_set_state(void *, s32);

/* Called once the enemy has appeared: clears the blade trails, then starts its attack run if it
   has one, else engages or patrols. */
void arena_blade_enemy_begin(struct Moby *moby) {
    struct ArenaBladeEnemyVars *vars;

    vars = moby->pvar;
    arena_blade_enemy_clear_trails(moby);
    vars->timer_4F6 = 0;
    if (*(long *)&vars->path == -1) {
        if (arena_blade_enemy_may_engage(moby) != 0) {
            arena_blade_enemy_engage(moby);
        } else {
            arena_blade_enemy_patrol(moby);
        }
    } else {
        arena_blade_enemy_set_state(moby, 7);
    }
}
/* localdecomp:end func_L07_003BE5F8 */

/* localdecomp:start func_L07_003BE678 */
void arena_blade_enemy_set_state(void *, s32);

/* Follows the patrol path (state 4) if there is one, else stands (state 5). */
void arena_blade_enemy_patrol(struct Moby *moby) {
    if (((struct ArenaBladeEnemyDisengageVars *)moby->pvar)->unk_398 != -1) {
        arena_blade_enemy_set_state(moby, 4);
    } else {
        arena_blade_enemy_set_state(moby, 5);
    }
}
/* localdecomp:end func_L07_003BE678 */

/* localdecomp:start func_L07_003BE6C0 */
extern void arena_blade_enemy_patrol(struct Moby *);
/* Follows the path at pvars +0x39C (state 6) if there is one, else patrols. */
void arena_blade_enemy_disengage(struct Moby *moby) {
    if (((struct ArenaBladeEnemyDisengageVars *)moby->pvar)->unk_39C != -1) {
        arena_blade_enemy_set_state(moby, 6);
    } else {
        arena_blade_enemy_patrol(moby);
    }
}
/* localdecomp:end func_L07_003BE6C0 */

/* localdecomp:start func_L07_003BE708 */
void arena_blade_enemy_set_state(void *, s32);

/* Starts engaging: state 11 if there is a path at pvars +0x39C, else state 12, which walks to
   the target point. */
void arena_blade_enemy_engage(struct Moby *moby) {
    if ((((struct ArenaBladeEnemyDisengageVars *)moby->pvar)->unk_39C) != -1) {
        arena_blade_enemy_set_state(moby, 0xB);
        return;
    }
    arena_blade_enemy_set_state(moby, 0xC);
}
/* localdecomp:end func_L07_003BE708 */

/* localdecomp:start func_L07_003BE750 */
void arena_blade_enemy_clear_trails(struct Moby *);
s32 rand_below(s32);

/* Starts a swing with one blade or the other, chosen at random. */
void arena_blade_enemy_swing(struct Moby *moby) {
    struct ArenaBladeEnemyVars *vars = moby->pvar;

    arena_blade_enemy_clear_trails(moby);
    vars->timer_4F6 = 0;
    vars->unk_4FA = 0;
    if (rand_below(2) != 0) {
        vars->unk_4FB = 1;
        arena_blade_enemy_set_state(moby, 0xD);
    } else {
        vars->unk_4FB = 2;
        arena_blade_enemy_set_state(moby, 0xE);
    }
}
/* localdecomp:end func_L07_003BE750 */

/* localdecomp:start func_L07_003BE7C8 */
void arena_blade_enemy_set_state(void *, s32);

/* After a swing: starts a 50-frame cooldown, then state 15 if the swing hit the hero, else back
   to approaching. */
void arena_blade_enemy_end_swing(struct Moby *moby) {
    struct ArenaBladeEnemyVars *vars;

    vars = moby->pvar;
    vars->timer_4F8 = 0x32;
    if ((vars->unk_4FA) != 0) {
        arena_blade_enemy_set_state(moby, 0xF);
        return;
    }
    arena_blade_enemy_set_state(moby, 0xC);
}
/* localdecomp:end func_L07_003BE7C8 */

/* localdecomp:start func_L07_003BE818 */
void arena_blade_enemy_set_state(void *, s32);

/* Starts an attack with both blades: along its attack path (state 16) if it has one, else to a
   random spot around its cuboid (state 17). */
void arena_blade_enemy_attack_run(struct Moby *moby) {
    struct ArenaBladeEnemyVars *vars;
    s32 path;

    vars = moby->pvar;
    path = vars->path;
    if (path != -1) {
        vars->unk_4FB = 3;
        arena_blade_enemy_set_state(moby, 0x10);
        return;
    }
    if (vars->cuboid_index != path) {
        vars->unk_4FB = 3;
        arena_blade_enemy_set_state(moby, 0x11);
    }
}
/* localdecomp:end func_L07_003BE818 */

/* localdecomp:start func_L07_003BE870 */

extern struct Hero hero;
extern s32 sphere_hit_mobys_l07[];
extern void moby_point_position(void *, s32, f32 *);
extern s32 ball_damage_pushed(void *, f32, f32 *, s32, f32, f32, s32, s32, s32);

/* Applies damage at the point of each active blade and notes in pvars if the hero was hit. */
void arena_blade_enemy_blade_damage(struct Moby *moby) {
    struct ArenaBladeEnemyVars *vars = moby->pvar;
    s32 i;
    s32 n;
    s32 j;
    f32 point[4];

    for (i = 0; i < 2; i++) {
        if ((vars->unk_4FB >> i) & 1) {
            moby_point_position(moby, i, point);
            n = ball_damage_pushed(moby, 0.5625f, point, 0x10001, (f32)vars->damage.damage, 1.0f, 0, 1, 0);
            for (j = 0; j < n; j++) {
                if (sphere_hit_mobys_l07[j] == (s32)hero.body_moby) {
                    vars->unk_4FA = 1;
                    break;
                }
            }
        }
    }
}
/* localdecomp:end func_L07_003BE870 */

/* localdecomp:start func_L07_003BE988 */
/* Empties both blade trail buffers. */
void arena_blade_enemy_clear_trails(struct Moby *moby) {
    u8 *trail_state = ((u8 *)moby->pvar) + 0x4F0;
    s32 i;
    for (i = 1; i >= 0; i--) {
        trail_state[2] = 0;
        trail_state[0] = 0;
        trail_state++;
    }
}
/* localdecomp:end func_L07_003BE988 */

/* localdecomp:start func_L07_003BE9B8 */

/* Adds the current point of each active blade to its trail, a ring buffer of 10 positions. */
void arena_blade_enemy_record_trails(struct Moby *moby) {
    struct ArenaBladeEnemyVars *vars = moby->pvar;
    u8 *head = &vars->unk_3B0[322];
    u8 *count = &vars->unk_3B0[320];
    s32 ten = 10;
    s32 i;

    for (i = 0; i < 2; i++) {
        if ((vars->unk_4FB >> i) & 1) {
            u8 *t = count + i;
            u8 *r = &vars->unk_3B0[322];
            if (++head[i - 2] > 10) {
                head[i - 2] = ten;
                head[i] = (head[i] + 1) % ten;
            }
            moby_point_position(moby, i, (f32 *)((u8 *)vars->unk_3B0 + i * 0xA0 + ((r[i] + *t - 1) % ten) * 16));
        }
    }
}
/* localdecomp:end func_L07_003BE9B8 */
