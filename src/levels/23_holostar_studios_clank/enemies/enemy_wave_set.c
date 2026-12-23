#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "names/variants/levels/23_holostar_studios_clank/enemies/enemy_wave_set.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x10];
    u8 x10;
    u8 pad11[0x1F];
    f32 x30;
    f32 x34;
    s16 x38;
    u8 pad3A[0x2];
    f32 x3C;
    u8 pad40[0x8];
    u8 x48;
    u8 pad49[0xE0 - 0x49];
} WaveEnemyHitBlock;
typedef struct {
    u8 x0[0x10];
    u8 x10[0x30];
} WaveEnemyJointLayer;
typedef struct {
    u8 pad0[0x30];
    f32 x30;
    s16 x34;
    u8 pad36[0x3A];
    f32 x70;
    f32 x74;
    f32 x78;
    f32 x7C;
    f32 x80;
    u8 pad84[0x18];
    s32 x9C;
    f32 xA0;
    f32 xA4;
    s32 xA8;
    u8 padAC[0xB4];
    WaveEnemyHitBlock x160;
    s32 x240;
    f32 x244;
    s32 x248;
    s32 x24C;
    s32 x250;
    f32 x254;
    u8 pad258[0x4];
    f32 x25C;
    WaveEnemyJointLayer x260;
    s32 x2A0;
    s32 x2A4;
    u8 pad2A8[0x4];
    s32 x2AC;
    u8 x2B0[16];
    f32 x2C0[4];
    u8 x2D0[16];
} WaveEnemyVars;
typedef struct { f32 v[4]; } __attribute__((aligned(16))) V4_3A4460;
typedef struct {
    u8 p0[0x80];
    V4_3A4460 v80;
    V4_3A4460 v90;
    u8 pA0[0x40];
    V4_3A4460 vE0;
} WaveEnemyHeroView;
typedef struct { u8 pad0[0x12]; s16 count; u8 pad14[0xC]; s32 *ids; u8 pad24[0xC]; } WaveSpawnPath;
typedef struct { s32 count; u8 pad4[0x1C]; WaveSpawnPath paths[1]; } WaveSpawnPathTable;
typedef struct { u8 pad0[0x30]; V4_3A4460 pos; u8 pad40[0x40]; } WaveSpawnCuboid;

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


extern WaveEnemyHeroView hero;
extern s32 hero_moby[];
extern s32 frame_counter;
extern u8 *holostar_boss_moby;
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
extern s32 wave_enemy_spawns_left;
__asm__(".extern D_L23_001DE098, 4");
extern s32 wave_enemy_max_alive;
__asm__(".extern D_L23_001DE09C, 4");
extern f32 wave_enemy_aggression;
__asm__(".extern D_L23_001DE0A0, 4");
extern s32 wave_enemy_alive_count;
__asm__(".extern D_L23_001DE094, 4");
extern s32 wave_spawn_point_index;
__asm__(".extern D_L23_001DE0A4, 4");
extern s32 wave_next_spawn_frame;
__asm__(".extern D_L23_001DE0A8, 4");
extern WaveSpawnPathTable *area_table;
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
extern void moby_set_state(u8 *, s32, s32);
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
extern void wave_enemy_post_update(void *);
extern void wave_enemy_upkeep(u8 *);

/* Update of the fight's walking enemy: wanders, approaches, circles, surrounds and shoots at the
   hero, reacts to knockback, and after dying waits for the wave to respawn it at a free point
   away from the hero. */
void wave_enemy_update(u8 *moby)
{
    WaveEnemyVars *vars;
    s32 knockback;
    f32 hero_distance;
    f32 node_distance;
    s32 free;
    s32 keep_firing_position;
    s32 start;
    WaveSpawnPath *path;
    WaveSpawnCuboid *node;
    u16 *member;
    u8 *other;
    s32 id;
    f32 t[4];
    u128_t b[2];
    f32 a;
    f32 angle_from_hero;

    if (level_chunk_is_current_at(moby + 0x10) == 0) {
        return;
    }
    vars = *(WaveEnemyVars **)(moby + 0x68);
    wave_enemy_upkeep(moby);
    switch (moby[0x95]) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        if (moby_substate_entered(moby) != 0) {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
        }
        break;
    }
    switch (moby[0x20]) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 0x11);
            }
        }
        if (vars->x240 == 0) {
            vars->x254 = rand_range(-3.1415927f, 3.1415927f);
            vars->x240 = rand_int(0x32, 200);
        }
        if (!(*(f32 *)(*(u8 **)(holostar_boss_moby + 0x68) + 0x30) <= 0.0f) && vars->x24C != 0) {
            if ((frame_counter & 0x3F) == (((s32)moby >> 8) & 0x3F)) {
                *(u128_t *)vars->x2C0 = *(u128_t *)&hero.v80;
                vars->x254 = fast_atan2(hero.v80.v[0] - *(f32 *)(moby + 0x10), hero.v80.v[1] - *(f32 *)(moby + 0x14));
            }
            wave_enemy_walk(moby, vars->x2C0, vars->x254, wave_enemy_walk_speed);
        } else {
            wave_enemy_walk(moby, vars->x2C0, vars->x254, wave_enemy_walk_speed);
        }
        {
            f32 dist = dist2_xy(moby + 0x10, &hero.v80);
            if (!(*(f32 *)(*(u8 **)(holostar_boss_moby + 0x68) + 0x30) <= 0.0f) && dist < wave_enemy_notice_distance) {
                moby_set_state(moby, 2, 1);
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 0x11);
            }
            vars->x250 = hero_moby[0];
        }
        if ((frame_counter & 0x1F) == (((s32)moby >> 8) & 0x1F)) {
            *(u128_t *)vars->x2C0 = *(u128_t *)&hero.v80;
            vars->x254 = fast_atan2(hero.v80.v[0] - *(f32 *)(moby + 0x10), hero.v80.v[1] - *(f32 *)(moby + 0x14));
            t[0] = fast_cos(vars->x254) * (wave_enemy_approach_offset - 1.0f);
            t[1] = fast_sin(vars->x254) * (wave_enemy_approach_offset - 1.0f);
            t[2] = 0;
            vec_sub_ab(vars->x2C0, vars->x2C0, t);
        }
        wave_enemy_walk(moby, vars->x2C0, vars->x254, wave_enemy_approach_speed);
        moby_set_state(moby, 3, 2);
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        if ((frame_counter & 7) == (((s32)moby >> 8) & 7)) {
            vars->x2C0[0] = fast_cos(hero.v90.v[2] + vars->x244) * wave_enemy_circle_radius;
            vars->x2C0[1] = fast_sin(hero.v90.v[2] + vars->x244) * wave_enemy_circle_radius;
            vars->x2C0[2] = 0;
            vec_add_ab(vars->x2C0, vars->x2C0, &hero.v80);
            vars->x254 = fast_atan2(hero.v80.v[0] - *(f32 *)(moby + 0x10), hero.v80.v[1] - *(f32 *)(moby + 0x14));
        }
        wave_enemy_walk(moby, vars->x2C0, vars->x254, wave_enemy_circle_speed);
        {
            f32 dist;

            dist = dist2_xy(moby + 0x10, &hero.v80);
            if (dist < wave_enemy_attack_distance) {
                moby_set_state(moby, 4, -1);
            } else if (wave_enemy_lose_distance < dist) {
                moby_set_state(moby, 2, 1);
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        if ((frame_counter & 7) == (((s32)moby >> 8) & 7)) {
            *(u128_t *)vars->x2C0 = *(u128_t *)&hero.v80;
            vars->x254 = fast_atan2(hero.v80.v[0] - *(f32 *)(moby + 0x10), hero.v80.v[1] - *(f32 *)(moby + 0x14));
            t[0] = fast_cos(vars->x254) * wave_enemy_approach_offset;
            t[1] = fast_sin(vars->x254) * wave_enemy_approach_offset;
            t[2] = 0;
            vec_sub_ab(vars->x2C0, vars->x2C0, t);
        }
        wave_enemy_walk(moby, vars->x2C0, vars->x254, wave_enemy_walk_speed);
        {
            f32 dist;

            dist = dist2_xy(moby + 0x10, &hero.v80);
            if (wave_enemy_lose_distance < dist) {
                moby_set_state(moby, 2, 1);
            } else if (wave_enemy_attack_distance < dist) {
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        keep_firing_position = 0;
        hero_distance = dist2_xy(moby + 0x10, &hero.v80);
        if (wave_enemy_attacking_count < 9 && hero_distance < wave_enemy_lose_distance && wave_enemy_fire_distance_min < hero_distance) {
            if (angle_between(*(f32 *)(moby + 0xF8), fast_atan2(hero.v80.v[0] - *(f32 *)(moby + 0x10), hero.v80.v[1] - *(f32 *)(moby + 0x14))) < 0.5235988f) {
                keep_firing_position = 1;
            }
        }
        if ((frame_counter & 7) == (((s32)moby >> 8) & 7)) {
            a = fast_atan2(*(f32 *)(moby + 0x10) - hero.v80.v[0], *(f32 *)(moby + 0x14) - hero.v80.v[1]);
            StepAngleTowardTarget(&a, 0, hero.v90.v[2] + vars->x244, 0.34906584f);
            vars->x2C0[0] = fast_cos(a) * wave_enemy_surround_radius;
            vars->x2C0[1] = fast_sin(a) * wave_enemy_surround_radius;
            vars->x2C0[2] = 0;
            vec_add_ab(vars->x2C0, vars->x2C0, &hero.v80);
            vars->x254 = fast_atan2(hero.v80.v[0] - *(f32 *)(moby + 0x10), hero.v80.v[1] - *(f32 *)(moby + 0x14));
        }
        wave_enemy_walk(moby, vars->x2C0, vars->x254, wave_enemy_walk_speed);
        if (keep_firing_position == 0) {
            if (1.0f < wave_enemy_aggression && hero_distance < wave_enemy_fire_distance_min) {
                moby_set_state(moby, 5, -1);
            } else {
                moby_set_state(moby, 2, 1);
            }
        }
        if (anim_frame_reached(moby, wave_enemy_fire_anim_frame) != 0) {
            b[0] = *(u128_t *)&hero.v80;
            b[1] = *(u128_t *)&hero.vE0;
            math_lerp_vec4(t, &b[0], &b[1], rand_range(0.4f, 1.2f));
            wave_enemy_fire(moby, t);
        }
        break;
    case 6:
        knockback = enemy_knockback_update(moby, &vars->x160);
        if (knockback & 1) {
            wave_enemy_die(moby);
        } else if (knockback & 2) {
            moby_set_state(moby, 2, 1);
        }
        wave_enemy_walk(moby, (f32 *)(moby + 0x10), *(f32 *)(moby + 0xF8), wave_enemy_circle_speed);
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            wave_enemy_alive_count = wave_enemy_alive_count - 1 < 0 ? 0 : wave_enemy_alive_count - 1;
        }
        if (wave_enemy_alive_count < wave_enemy_max_alive && wave_enemy_spawns_left != 0 && wave_next_spawn_frame <= frame_counter) {
            if (wave_enemy_aggression <= 1.0f) {
                wave_next_spawn_frame = frame_counter + 0x32;
            }
            vars->x24C = 1.0f <= wave_enemy_aggression;
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        path = &area_table->paths[vars->x248];
        start = wave_spawn_point_index;
        do {
            id = path->ids[wave_spawn_point_index];
            node = &cuboid_array_holostar[id];
            wave_spawn_point_index++;
            if (wave_spawn_point_index >= path->count) {
                wave_spawn_point_index = 0;
            }
            free = 1;
            node_distance = dist2_xy(&node->pos, &hero.v80);
            if (node_distance < wave_spawn_hero_distance_min) {
                free = 0;
            }
            angle_from_hero = fast_atan2(node->pos.v[0] - hero.v80.v[0], node->pos.v[1] - hero.v80.v[1]);
            if (node_distance < wave_spawn_front_distance_min) {
                if (fabs_asm(angle_sub(hero.v90.v[2], angle_from_hero)) < 0.785398f) {
                    free = 0;
                }
            }
            member = moby_groups[moby[0x21]];
            while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_count_holostar && member != 0 &&
                   ((s16)member[-1] >= 0 || member == moby_groups[moby[0x21]])) {
                other = moby_array + ((*member & 0x7FFF) << 8);
                if (other == 0) {
                    break;
                }
                if (other != moby && (*(u16 *)(other + 0x34) & 1) == 0) {
                    if (point_in_cuboid(other + 0x10, id, 0) != 0) {
                        free = 0;
                        break;
                    }
                }
                member++;
            }
            if (free != 0) {
                *(u128_t *)vars->x2C0 = *(u128_t *)(moby + 0x10) = *(u128_t *)vars->x2B0 = *(u128_t *)&node->pos;
                ((V4_3A4460 *)(moby + 0x10))->v[2] = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f) + vars->x70;
                wave_enemy_alive_count += 1;
                if (wave_enemy_spawns_left > 0) {
                    wave_enemy_spawns_left -= 1;
                }
                vars->x160.x38 = 0;
                *(u16 *)(moby + 0x34) &= 0xFFBE;
                *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
                *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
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
extern u8 *holostar_boss_moby;
extern void wave_enemy_init(u8 *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void quat_from_axis_rotation(void *, s32, f32);
extern f32 angle_sub(f32, f32);
extern void moby_set_state(u8 *, s32, s32);


/* Common per-frame work for the enemy: initializes it, handles hits, keeps the count of enemies
   in state 2, and sends it back to wandering once the moby at `holostar_boss_moby` has no health left. */
void wave_enemy_upkeep(u8 *moby) {
    WaveEnemyVars *vars = *(WaveEnemyVars **)(moby + 0x68);
    if (moby[0x20] == 0) {
        wave_enemy_init(moby);
    }
    if (moby[0x95] != 4) {
        func_L01_00452FB0(moby, &vars->x160, 0, 0, 0);
        if (moby[0x31] != 0) {
            quat_from_axis_rotation(vars->x260.x10, 2, vars->x25C);
            vars->x25C = angle_sub(vars->x25C, wave_enemy_joint_spin_step);
        }
    }
    if (vars->x2A0 != 0) {
        if (moby[0x95] != 2) {
            vars->x2A0 = 0;
            wave_enemy_attacking_count--;
        }
    } else if (moby[0x95] == 2) {
        vars->x2A0 = 1;
        wave_enemy_attacking_count++;
    }
    if (moby[0x95] != 4 && *(f32 *)(*(u8 **)(holostar_boss_moby + 0x68) + 0x30) <= 0.0f) {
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
extern s32 wave_enemy_alive_count;
__asm__(".extern D_L23_001DE094, 4");
extern s32 wave_next_spawn_frame;
__asm__(".extern D_L23_001DE0A8, 4");
extern s32 wave_enemy_spawns_left;
__asm__(".extern D_L23_001DE098, 4");
extern s32 wave_enemy_max_alive;
__asm__(".extern D_L23_001DE09C, 4");
extern f32 wave_enemy_aggression;
__asm__(".extern D_L23_001DE0A0, 4");
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 rand_angle(void);
extern void joint_layer_hook(u8 *, s32, u8 *);

/* Initializes the enemy: scale, walker and knockback settings, cleared variables and wave
   counters, then puts it in state 7 to wait for spawning. */
void wave_enemy_init(u8 *moby)
{
    WaveEnemyVars *vars;

    *(f32 *)(moby + 0x2C) = *(f32 *)(moby + 0x2C) * wave_enemy_scale;
    *(s16 *)(moby + 0x7C) = 0xFF;
    vars = *(WaveEnemyVars **)(moby + 0x68);
    vars->x160.x10 = 6;
    vars->x160.x48 = 3;
    vars->x160.x3C = 0.15f;
    vars->x160.x30 = 0.5f;
    vars->x160.x34 = 0.5f;
    if (vars->x34 == 0) {
        vars->x34 = 1;
        vars->x30 = 1.0f;
    }
    vars->x74 = -wave_enemy_ground_offset;
    vars->xA0 = 0.08726646f;
    vars->xA8 |= 0x514;
    vars->x78 = 20.0f;
    vars->x7C = 20.0f;
    vars->x80 = 1.5707964f;
    vars->xA4 = 0.5f;
    vars->x70 = wave_enemy_ground_offset;
    vars->x9C = 0;
    walker_set_params(moby, wave_enemy_acceleration, wave_enemy_top_speed, wave_enemy_turn_acceleration, wave_enemy_top_turn);
    vars->x244 = rand_angle() * 0.5f;
    vars->x240 = 0;
    vars->x24C = 0;
    vars->x250 = 0;
    vars->x254 = 0;
    vars->x25C = 0.0f;
    qzero(vars->x2B0);
    qzero(vars->x2C0);
    qzero(vars->x2D0);
    vars->x2A4 = 0;
    vars->x2A0 = 0;
    vars->x2AC = -1;
    joint_layer_hook(moby, 0, (u8 *)&vars->x260);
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

/* End-of-update housekeeping: probes the ground when the moby is drawn and near `camera_transform_holostar`
   (probably the camera), ticks a timer and advances the saturating counter at +0x96. */
void wave_enemy_post_update(void *moby) {
    u8 *vars;
    u16 frames;

    vars = *(u8 **)((u8 *)moby + 0x68);
    if (((*(u8 *)((u8 *)moby + 0x31)) != 0) && (vec_distance_squared(camera_transform_holostar, moby + 0x10) < 1024.0f)) {
        moby_ground_probe(moby);
        *(s8 *)((u8 *)moby + 0x6F) = 0x1E;
    }
    timer_tick(vars + 0x240);
    frames = *(u16 *)((u8 *)moby + 0x96);
    if (frames <= 0xFFFEU) {
        *(u16 *)((u8 *)moby + 0x96) = (u16) (frames + 1);
    }
}
/* localdecomp:end func_L23_003A5290 */

/* localdecomp:start func_L23_003A5328 */
extern float wave_enemy_shot_speed;
__asm__(".extern D_L23_001DE064, 4");
extern float wave_enemy_scale;
__asm__(".extern D_L23_001DE028, 4");
extern s32 wave_enemy_shot_damage;
__asm__(".extern D_L23_001DE068, 4");
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, float);
extern s32 moby_play_sound(s32, s32, void *);
extern void *projectile_spawn(void *, void *, void *, float);

/* Fires a projectile from each of the moby's joints 1 and 2, along the joint's first axis. The
   second argument is not used. */
void wave_enemy_fire(void *moby, void *unused_target) {
    char matrix[64] __attribute__((aligned(16)));
    u128_t shot[2];
    s32 i;

    for (i = 1; i < 3; i++) {
        moby_joint_matrix(moby, i, matrix);
        shot[0] = *(u128_t *)(matrix + 0x30);
        vec_set_length(&shot[1], matrix, wave_enemy_shot_speed);
        moby_play_sound(2, 0, moby);
        projectile_spawn(&shot[0], &shot[1], &wave_enemy_shot_damage, wave_enemy_scale);
    }
}
/* localdecomp:end func_L23_003A5328 */
