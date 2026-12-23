#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/weapons/laser_bot_update.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003C7468 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003C7468;
typedef union {
    u8 b[0x500];
    s16 h[0x280];
    u16 uh[0x280];
    s32 i[0x140];
    u32 u[0x140];
    f32 f[0x140];
    void *p[0x140];
    V_003C7468 v[0x50];
} LaserBotOverlay;

/* Update of a walking laser robot. After the common upkeep it runs the state machine: idling or
   following a path, approaching the hero, firing one of its two side beams and patrolling. */
void laser_bot_update(LaserBotOverlay *moby) {
    extern u8 *annihilation_moby_base_003C7468;
    extern u8 *annihilation_cuboids;
    extern s32 *map_path_table_annihilation[];
    extern u8 laser_bot_beam_draw_entry[];
    extern u8 laser_bot_both_beams_draw_entry[];
    extern void laser_bot_init(void *);
    extern void laser_bot_common_update(void *);
    extern s32 moby_state_entered(void *);
    extern s32 laser_bot_can_engage(void *);
    extern s32 timer_tick_short(void *);
    extern void laser_bot_set_state(void *, s32);
    extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, u32, u32);
    extern void laser_bot_choose_start(void *);
    extern void laser_bot_go_idle(void *);
    extern void laser_bot_engage(void *);
    extern void laser_bot_start_patrol(void *);
    extern void laser_bot_go_return(void *);
    extern void laser_bot_approach(void *);
    extern void laser_bot_start_shot(void *);
    extern void laser_bot_end_shot(void *);
    extern void walker_l07_set_path(void *, s32, s32);
    extern s32 walker_follow_path_by_index(void *, s32);
    extern s32 walker_step_in_place(void *);
    extern s32 enemy_knockback_update(void *, void *);
    extern void walker_keep_distance(void *, f32);
    extern void walker_face_movement(void *, void *, f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 dist2_xy(void *, void *);
    extern f32 vec_distance_xy(void *, void *);
    extern f32 angle_between(f32, f32);
    extern void laser_bot_look_at(void *, void *);
    extern void walker_step_in_place_yaw(void *, f32);
    extern s32 walker_step_facing_point(void *, void *);
    extern s32 arena_enemy_queue_slot(void *);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void laser_bot_aim_beam(void *);
    extern void laser_bot_aim_joint(void *, void *);
    extern void laser_bot_charge_effect(void *);
    extern void laser_beam_advance(void *, void *, f32, f32);
    extern void laser_bot_beam_trace(void *);
    extern void laser_bot_beam_sparks(void *);
    extern void draw_callback2_add(void *, void *);
    extern void laser_bot_spin(void *);
    extern f32 walker_path_fraction(void *);
    extern void path_point_at(void *, void *, f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern void laser_bot_animate_motion(void *, void *);

    LaserBotOverlay *vars;
    V_003C7468 old_pos, path_point;
    f32 range, angle, dist, value;

    if (moby->b[0x20] == 1)
        return;
    if (!moby->b[0x20])
        laser_bot_init(moby);
    laser_bot_common_update(moby);
    vars = moby->p[0x68 / 4];
    old_pos = moby->v[0x10 / 16];

    switch (moby->b[0x20]) {
    case 2:
        if (moby_state_entered(moby))
            vars->uh[0x4C6 / 2] = (vars->h[0x4C4 / 2] * 5 + 2) / 6;
        if (laser_bot_can_engage(moby) && timer_tick_short(vars->b + 0x4C6))
            laser_bot_set_state(moby, 3);
        break;
    case 3:
        {
            u8 *spawner = annihilation_moby_base_003C7468 + (vars->i[0x4C0 / 4] << 8);
            teleport_fade_start(moby, spawner + 0x10, spawner + 0xF0, 0, 2, 3, 37, 37, 0x00FF8040, 0x008F1010);
        }
        vars->v[0x440 / 16] = moby->v[0x10 / 16];
        laser_bot_choose_start(moby);
        break;
    case 4:
        if (moby_state_entered(moby))
            walker_l07_set_path(moby, vars->i[0x4A8 / 4], 2);
        if (laser_bot_can_engage(moby))
            laser_bot_engage(moby);
        else if (walker_follow_path_by_index(moby, vars->i[0x4A8 / 4]))
            laser_bot_set_state(moby, 4);
        break;
    case 5:
        walker_step_in_place(moby);
        if (laser_bot_can_engage(moby))
            laser_bot_engage(moby);
        break;
    case 6:
        if (moby_state_entered(moby))
            walker_l07_set_path(moby, vars->i[0x4AC / 4], 1);
        if (laser_bot_can_engage(moby))
            laser_bot_set_state(moby, 10);
        else if (walker_follow_path_by_index(moby, vars->i[0x4AC / 4]))
            laser_bot_go_idle(moby);
        break;
    case 7:
        if (laser_bot_can_engage(moby))
            laser_bot_start_patrol(moby);
        break;
    case 8:
        walker_step_in_place(moby);
        if (enemy_knockback_update(moby, vars->b + 0x70) & 2) {
            if (vars->i[0x4B8 / 4] == -1 && vars->i[0x4B0 / 4] == -1)
                laser_bot_set_state(moby, 9);
            else
                laser_bot_start_patrol(moby);
        }
        break;
    case 9:
        if (moby_state_entered(moby))
            vars->h[0x4C6 / 2] = 250;
        if (laser_bot_can_engage(moby))
            laser_bot_engage(moby);
        else if (timer_tick_short(vars->b + 0x4C6))
            laser_bot_go_return(moby);
        break;
    case 10:
        if (moby_state_entered(moby))
            walker_l07_set_path(moby, vars->i[0x4AC / 4], 0);
        if (!laser_bot_can_engage(moby))
            laser_bot_set_state(moby, 9);
        else if (walker_follow_path_by_index(moby, vars->i[0x4AC / 4]))
            laser_bot_approach(moby);
        break;
    case 11:
        if (moby_state_entered(moby)) {
            LaserBotOverlay *walker_params = (LaserBotOverlay *)(vars->b + 0x150);
            walker_params->u[0x38 / 4] |= 0x10;
        }
        range = vars->f[0x4CC / 4] + (vars->f[0x4D0 / 4] - vars->f[0x4CC / 4]) * 0.6000000238418579f;
        walker_keep_distance(moby, vars->f[0x4CC / 4] + (vars->f[0x4D0 / 4] - vars->f[0x4CC / 4]) * 0.5f);
        angle = fast_atan2(vars->f[0x130 / 4] - moby->f[0x10 / 4], vars->f[0x134 / 4] - moby->f[0x14 / 4]);
        walker_face_movement(moby, &old_pos, angle);
        laser_bot_look_at(moby, vars->b + 0x130);
        if (!laser_bot_can_engage(moby))
            laser_bot_set_state(moby, 9);
        else if (timer_tick_short(vars->b + 0x4D4)) {
            if (!(dist2_xy(moby->b + 0x10, vars->b + 0x130) < range * range))
                break;
            goto select;
        }
        break;
    case 12:
        if (!laser_bot_can_engage(moby))
            laser_bot_set_state(moby, 9);
        else {
            if (vars->i[0x1D0 / 4] >= 9)
                vars->b[0x4DD] = 1;
            if (vars->b[0x4DD] || (walker_step_facing_point(moby, vars->b + 0x440) & 0x80))
                laser_bot_set_state(moby, 13);
        }
        break;
    case 13:
        if (!laser_bot_can_engage(moby)) {
            laser_bot_set_state(moby, 9);
            break;
        }
        angle = fast_atan2(vars->f[0x130 / 4] - moby->f[0x10 / 4], vars->f[0x134 / 4] - moby->f[0x14 / 4]);
        walker_step_in_place_yaw(moby, angle);
        dist = vec_distance_xy(moby->b + 0x10, vars->b + 0x130);
        if (timer_tick_short(vars->b + 0x4D4) && vars->f[0x4CC / 4] < dist && dist < vars->f[0x4D0 / 4]) {
            if (angle_between(angle, moby->f[0xF8 / 4]) < 0.4363323152065277f) {
            select:
                vars->h[0x460 / 2] = arena_enemy_queue_slot(moby);
                if (vars->h[0x460 / 2] <= 0)
                    laser_bot_start_shot(moby);
            }
        }
        break;
    case 14:
    case 18:
        walker_step_in_place(moby);
        if (moby->b[0x60] & 2)
            laser_bot_set_state(moby, moby->b[0x20] + 1);
        break;
    case 15:
    case 19:
        if (moby_state_entered(moby)) {
            moby_play_sound(2, 0, moby);
            vars->h[0x4C6 / 2] = 25;
        }
        walker_step_in_place(moby);
        laser_bot_aim_beam(moby);
        laser_bot_aim_joint(moby, vars->b + 0x470);
        laser_bot_charge_effect(moby);
        if (timer_tick_short(vars->b + 0x4C6))
            laser_bot_set_state(moby, moby->b[0x20] + 1);
        break;
    case 16:
    case 20:
        if (moby_state_entered(moby)) {
            vars->i[0x488 / 4] = 0;
            vars->h[0x4C6 / 2] = 25;
            moby_play_sound(1, 0, moby);
        }
        walker_step_in_place(moby);
        laser_bot_aim_joint(moby, vars->b + 0x470);
        laser_beam_advance(vars->b + 0x488, vars->b + 0x48C, 0.120000005f, 0.192000002f);
        laser_bot_beam_trace(moby);
        laser_bot_beam_sparks(moby);
        draw_callback2_add(laser_bot_beam_draw_entry, moby);
        if (timer_tick_short(vars->b + 0x4C6))
            laser_bot_set_state(moby, moby->b[0x20] + 1);
        break;
    case 17:
    case 21:
        walker_step_in_place(moby);
        if (moby->b[0x60] & 2)
            laser_bot_end_shot(moby);
        break;
    case 22:
        walker_step_in_place(moby);
        if (moby->b[0x60] & 2)
            laser_bot_approach(moby);
        break;
    case 23:
        if (!laser_bot_can_engage(moby))
            goto fail7;
        else if (walker_step_facing_point(moby, annihilation_cuboids + (vars->i[0x4B8 / 4] << 7) + 0x30) & 0x80)
            laser_bot_set_state(moby, 24);
        break;
    case 24:
        if (moby_state_entered(moby)) {
            vars->i[0x488 / 4] = 0;
            vars->f[0x4C8 / 4] = moby->f[0xF8 / 4];
        }
        if (!laser_bot_can_engage(moby))
            goto fail7;
        laser_beam_advance(vars->b + 0x488, vars->b + 0x48C, 0.0120000001f, 0.192000002f);
        draw_callback2_add(laser_bot_both_beams_draw_entry, moby);
        walker_step_in_place(moby);
        goto velocity;
    case 25:
        if (moby_state_entered(moby)) {
            {
                LaserBotOverlay *walker_params = (LaserBotOverlay *)(vars->b + 0x150);
                walker_params->u[0x38 / 4] |= 0x10;
            }
            walker_l07_set_path(moby, vars->i[0x4B0 / 4], 2);
            if (moby->b[0x94] != moby->b[0x20]) {
                vars->i[0x488 / 4] = 0;
                vars->f[0x4C8 / 4] = moby->f[0xF8 / 4];
                if (moby->b[0x94] != moby->b[0x20])
                    moby_play_sound(1, 0, moby);
            }
        }
        if (!laser_bot_can_engage(moby))
            goto fail7;
        laser_beam_advance(vars->b + 0x488, vars->b + 0x48C, 0.0120000001f, 0.192000002f);
        draw_callback2_add(laser_bot_both_beams_draw_entry, moby);
        if (walker_follow_path_by_index(moby, vars->i[0x4B0 / 4]))
            laser_bot_set_state(moby, 25);
        walker_face_movement(moby, &old_pos, moby->f[0xF8 / 4]);
    velocity:
        laser_bot_spin(moby);
        value = vars->f[0x4BC / 4] * 0.01745329238474369f;
        vars->f[0x3A0 / 4] = value;
        vars->f[0x320 / 4] = -value;
        break;
    fail7:
        laser_bot_set_state(moby, 7);
        break;
    case 26:
        if (moby_state_entered(moby)) {
            {
                LaserBotOverlay *walker_params = (LaserBotOverlay *)(vars->b + 0x150);
                walker_params->u[0x38 / 4] |= 0x10;
            }
            walker_l07_set_path(moby, vars->i[0x4B0 / 4], 2);
            if (moby->b[0x94] != moby->b[0x20]) {
                vars->i[0x488 / 4] = 0;
                value = walker_path_fraction(moby);
                path_point_at(map_path_table_annihilation[vars->i[0x4B4 / 4]], vars->b + 0x470,
                                 value * (f32)*map_path_table_annihilation[vars->i[0x4B4 / 4]]);
                if (moby->b[0x94] != moby->b[0x20])
                    moby_play_sound(1, 0, moby);
            }
        }
        if (laser_bot_can_engage(moby)) {
            value = walker_path_fraction(moby);
            path_point_at(map_path_table_annihilation[vars->i[0x4B4 / 4]], &path_point,
                             value * (f32)*map_path_table_annihilation[vars->i[0x4B4 / 4]]);
            vec3_lerp(vars->b + 0x470, vars->b + 0x470, &path_point, 0.1f);
            laser_beam_advance(vars->b + 0x488, vars->b + 0x48C, 0.0120000001f, 0.192000002f);
            laser_bot_beam_trace(moby);
            laser_bot_beam_sparks(moby);
            draw_callback2_add(laser_bot_beam_draw_entry, moby);
            if (walker_follow_path_by_index(moby, vars->i[0x4B0 / 4]))
                laser_bot_set_state(moby, 26);
            walker_face_movement(moby, &old_pos, moby->f[0xF8 / 4]);
            laser_bot_look_at(moby, vars->b + 0x470);
            laser_bot_aim_joint(moby, vars->b + 0x470);
        } else
            laser_bot_set_state(moby, 7);
        break;
    }
    laser_bot_animate_motion(moby, &old_pos);
}
/* localdecomp:end func_L07_003C7468 */

/* localdecomp:start func_L07_003C7E70 */
typedef int Q_003C7E70 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x30 - 0x11];
    f32 f30;
    f32 f34;
    u8 pad38[4];
    f32 f3C;
    u8 pad40[8];
    u8 f48;
    u8 pad49[0x58 - 0x49];
    f32 f58;
    f32 f5C;
    u8 pad60[0x77 - 0x60];
    u8 f77;
    u8 pad78[0xB0 - 0x78];
    f32 fB0;
} LaserBotMoveTuning;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 pad14[0x2C - 0x14];
    f32 f2C;
    f32 f30;
    f32 f34;
    u8 pad38[0xEC - 0x38];
    s32 fEC;
} LaserBotWalkerTuning;

/* Initializes the laser robot: sets its class, scales health and damage by the arena mode, fills
   in the movement and walker tuning and resets it. */
void laser_bot_init(void *moby_ptr) {
    extern void moby_set_class(void *, s32);
    extern s32 arena_get_mode(void);
    extern f32 annihilation_mode_scale(s32);
    extern void moby_class_change(void *, s32, s32);
    extern void walker_set_params(void *, f32, f32, f32, f32);
    extern void laser_bot_deactivate(char *);
    u8 *moby = moby_ptr;
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *stats;
    LaserBotMoveTuning *move;
    LaserBotWalkerTuning *tune;
    s32 mode;
    f32 scale;
    f32 half;
    moby_set_class(moby, 0x19BD);
    stats = vars + 0x30;
    mode = arena_get_mode();
    scale = annihilation_mode_scale(mode);
    *(s16 *)(stats + 4) = (s32)(*(s16 *)(vars + 0x34) * scale);
    *(f32 *)(vars + 0x30) = *(s16 *)(stats + 4);
    stats[0x14] = (s32)(vars[0x44] * scale);
    stats[0x15] = (s32)(vars[0x45] * scale);
    stats[0x16] = (s32)(vars[0x46] * scale);
    if (mode == 1 || mode == 3) {
        moby_class_change(moby, 0x1D8A, 0x19BD);
    }
    stats[0x28] = 20;
    stats[0x2A] = 14;
    *(f32 *)(stats + 0x10) = 1.0f;
    stats[0xF] = 0;
    stats[9] = 0;
    move = (LaserBotMoveTuning *)(vars + 0x70);
    move->f3C = 0.15f;
    move->f30 = 1.0f;
    move->fB0 = 1.0f;
    half = 0.5f;
    move->f58 = 0.35f;
    move->f48 = 255;
    move->f10 = 8;
    move->f34 = half;
    move->f5C = half;
    move->f77 = 1;
    tune = (LaserBotWalkerTuning *)(vars + 0x150);
    tune->f0 = 0.6f;
    tune->f4 = 0.3f;
    tune->fEC = 0;
    tune->fC = tune->f8 = half;
    tune->f10 = 1.5707963705062866f;
    tune->f30 = 0.24434609711170197f;
    tune->f2C = 0.19600002467632294f;
    tune->f34 = 0.2f;
    *(Q_003C7E70 *)(vars + 0x440) = *(Q_003C7E70 *)(moby + 0x10);
    *(Q_003C7E70 *)(vars + 0x450) = *(Q_003C7E70 *)(moby + 0xF0);
    walker_set_params(moby, 0.002400000113993883f, 0.12000000476837158f, 0.005026548635214567f, 0.12566371262073517f);
    laser_bot_deactivate((char *)moby);
}
/* localdecomp:end func_L07_003C7E70 */

/* localdecomp:start func_L07_003C80C0 */

#include "vu0.h"
typedef int Q_003C80C0 __attribute__((mode(TI)));
typedef struct { f32 f[4]; } __attribute__((aligned(16))) V_003C80C0;
extern s32 annihilation_frame_counter;
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 annihilation_camera[];
/* Per-frame upkeep of the laser robot: takes hits, explodes when health runs out, updates
   targeting and keeps its looping sound playing during states 24 and up. */
void laser_bot_common_update(char *moby) {
    extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
    extern s32 explosion_spawn(void *, f32,f32,f32,f32,
        s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
    extern void func_L01_00451FE0(void *,s32,void *,s32,
        f32,f32,f32,f32,f32,f32,f32,f32,s32,s32,s32,s32,s32,s32);
    extern void moby_killed(void *,s32,s32);
    extern void laser_bot_deactivate(char *);
    extern s32 moby_play_sound(s32,s32,void *);
    extern void damage_queue_add(void *,void *,s32,void *,void *,f32);
    extern s32 enemy_infection_update(void *,void *,s32);
    extern void enemy_roster_add(void *,s32);
    extern void enemy_find_target(void *,s32,s32,s32,s32,s32,s32,s32,f32,f32,f32,s32,s32);
    extern void joint_layer_scale_by_flag(void *,s32,void *,f32);
    extern f32 vec_distance_squared(void *,void *);
    extern void moby_ground_probe(void *);
    extern void sound_stop(s32);
    V_003C80C0 blast_pos;
    s32 sound;
    f32 volume;
    u8 *vars = *(u8 **)(moby + 0x68);
    if (func_L01_00452FB0(moby,vars+0x70,0,0,0)) *(s32 *)(vars+0x188) &= ~0x10;
    if (*(f32 *)(vars+0x30) <= 0.0f) {
        *(Q_003C80C0 *)&blast_pos = *(Q_003C80C0 *)(moby+0x10);
        blast_pos.f[2] += *(f32 *)(vars+0x40);
        explosion_spawn(&blast_pos,0.5f,0.0f,0.0f,2.0f,0,10,5,4,10,15,0,
            0,0,0,0,0,1,0x1010000,0,0x388EF7,0x63F7,0x407FFF,0x20FF,0x8FFF,0x3064FF,0x7F60A0FF,0x280000FF,0x3064FF,0);
        func_L01_00451FE0(moby,0x7FFF,zero_vector,0xFF,
            3.0f,6.0f,3.0f,6.0f,-1.0f,-1.0f,1.0f,1.0f,180,0,0,35,0,3);
        moby_killed(moby,0,3);
        laser_bot_deactivate(moby);
        moby_play_sound(8,0,moby);
        return;
    }
    if (*(s32 *)(vars+0x228)==1 || *(s32 *)(vars+0x228)==11) {
        qzero(&blast_pos);
        damage_queue_add(moby,moby,0x10000,&blast_pos,&blast_pos,(f32)*(s16 *)(vars+0x34));
    } else if (vars[0x5E] || vars[0x60] || vars[0x3E]==2) {
        moby_killed(moby,0,3);
        laser_bot_deactivate(moby);
        return;
    }
    enemy_infection_update(moby,vars+0x30,0);
    if (vars[0x5F]) {
        enemy_roster_add(moby,5);
        if ((annihilation_frame_counter&15)==(((s32)moby>>8)&15)) {
            enemy_find_target(moby,((u8)moby[0x20]>=8 ? *(s32 *)(vars+0x498) : *(s32 *)(vars+0x490)),0,0,0,0,3,0,
                ((u8)moby[0x20]>=8 ? *(f32 *)(vars+0x49C) : *(f32 *)(vars+0x494)),10.0f,1.0f,0,0);
        }
    } else {
        enemy_roster_add(moby,3);
        if ((annihilation_frame_counter&15)==(((s32)moby>>8)&15)) {
            enemy_find_target(moby,((u8)moby[0x20]>=8 ? *(s32 *)(vars+0x498) : *(s32 *)(vars+0x490)),0,0,0,0,1,0,
                ((u8)moby[0x20]>=8 ? *(f32 *)(vars+0x49C) : *(f32 *)(vars+0x494)),10.0f,1.0f,0,0);
        }
    }
    joint_layer_scale_by_flag(moby,8,vars+0x400,2.5f);
    if (*((u8 *)moby+0x31) && vec_distance_squared(annihilation_camera,moby+0x10)<576.0f) {
        moby_ground_probe(moby);
        moby[0x6F] = 22;
    }
    if ((u8)moby[0x20] >= 24) {
        if (*(s32 *)(vars+0x4D8)==-1) *(s32 *)(vars+0x4D8) = moby_play_sound(11,4,moby);
    } else {
        if (*(s32 *)(vars+0x4D8)!=-1) {
            sound_stop(*(s32 *)(vars+0x4D8));
            *(s32 *)(vars+0x4D8)=-1;
        }
    }
}
/* localdecomp:end func_L07_003C80C0 */

/* localdecomp:start func_L07_003C84F8 */
#include "vu0.h"
/* Turns the frame's movement from point into a rotation that is accumulated in the private data,
   probably to roll its wheels or legs, then drives three joint layers. */
void laser_bot_animate_motion(u8 *moby, void *old_pos) {
    extern f32 vec3_dot(f32 *, f32 *);
    extern f32 angle_wrap_front(f32);
    extern void quat_from_axis_rotation(void *, s32, f32);
    extern void quat_multiply(void *, void *, void *);
    extern void joint_layer_drive(void *, void *, s32, f32, f32);
    vu0_v4 movement;
    vu0_v4 rotation;
    u8 *vars = *(u8 **)(moby + 0x68);
    vec_sub_ba(&movement, moby + 0x10, old_pos);
    {
        f32 angle = vec3_dot((f32 *)&movement, (f32 *)(moby + 0xC0));
        angle = angle_wrap_front(angle / 0.3f);
        quat_from_axis_rotation(&rotation, 1, angle);
    }
    quat_multiply(vars + 0x3D0, vars + 0x3D0, &rotation);
    joint_layer_drive(moby, vars + 0x240, 6, 0.014400000683963299f, 0.4320000410079956f);
    joint_layer_drive(moby, vars + 0x2C0, 3, 0.0432f, 0.4320000410079956f);
    joint_layer_drive(moby, vars + 0x340, 4, 0.0432f, 0.4320000410079956f);
}
/* localdecomp:end func_L07_003C84F8 */

/* localdecomp:start func_L07_003C8608 */
typedef int Q_003C8608 __attribute__((mode(TI)));
typedef struct { u8 pad[0x480]; u8 enabled[0x40]; } LaserBotRespawnVars;
/* Respawns the laser robot at its saved start position if the slot's enable byte is set, and
   puts it back into its starting state. */
void laser_bot_respawn(u8 *moby, s32 slot) {
    extern void arena_l07_enemy_activate(void *);
    extern void fill_words(void *, s32, s32);
    extern void joint_layer_hook(void *, s32, void *);
    extern void laser_bot_set_state(void *, s32);
    extern void laser_bot_choose_start(void *arg0);
    u8 *vars = *(u8 **)(moby + 0x68);
    if (((LaserBotRespawnVars *)vars)->enabled[slot]) {
        u8 *effect_block = vars + 0x3C0;
        arena_l07_enemy_activate(moby);
        *(Q_003C8608 *)(moby + 0x10) = *(Q_003C8608 *)(vars + 0x440);
        *(Q_003C8608 *)(moby + 0xF0) = *(Q_003C8608 *)(vars + 0x450);
        fill_words(effect_block, 0, 0x40);
        joint_layer_hook(moby, 5, effect_block);
        *(s16 *)(vars + 0x4D4) = 0;
        vars[0x4DD] = 0;
        if (*(s32 *)(vars + 0x4C0) != -1) {
            laser_bot_set_state(moby, 2);
        } else {
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) & 0xFFBE) | 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            laser_bot_choose_start(moby);
        }
    }
}
/* localdecomp:end func_L07_003C8608 */

/* localdecomp:start func_L07_003C86D0 */
extern void moby_remove_joint_layer(void *, void *);
extern void arena_enemy_queue_leave(void *);
extern void arena_l07_enemy_deactivate(void *);
extern void laser_bot_set_state(void *, s32);

/* Deactivates the laser robot, leaving it in state 1. */
void laser_bot_deactivate(char *moby) {
    moby_remove_joint_layer(moby, *(char **)(moby + 0x68) + 0x3C0);
    arena_enemy_queue_leave(moby);
    arena_l07_enemy_deactivate(moby);
    laser_bot_set_state(moby, 1);
}
/* localdecomp:end func_L07_003C86D0 */

/* localdecomp:start func_L07_003C8718 */
/* Changes the laser robot's state, blending to the animation that goes with the new state. */
void laser_bot_set_state(void *moby_ptr, s32 state) {
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    u8 *moby = moby_ptr;
    switch (state) {
    case 1: case 2: case 3:
        if (moby[0x43] != 0) moby_anim_blend(moby, 0, 0, 0);
        break;
    case 4:
        if (moby[0x43] != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    case 5:
        if (moby[0x43] != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    case 6:
        if (moby[0x43] != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    case 9:
        if (moby[0x43] != 1) moby_anim_blend(moby, 1, 0, 7);
        break;
    case 13:
        if (moby[0x43] != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    case 14:
        if (moby[0x43] != 5) moby_anim_blend(moby, 5, 0, 7);
        break;
    case 15:
        if (moby[0x43] != 6) moby_anim_blend(moby, 6, 0, 7);
        break;
    case 16:
        if (moby[0x43] != 7) moby_anim_blend(moby, 7, 0, 7);
        break;
    case 17:
        if (moby[0x43] != 8) moby_anim_blend(moby, 8, 0, 7);
        break;
    case 18:
        if (moby[0x43] != 9) moby_anim_blend(moby, 9, 0, 7);
        break;
    case 19:
        if (moby[0x43] != 10) moby_anim_blend(moby, 10, 0, 7);
        break;
    case 20:
        if (moby[0x43] != 11) moby_anim_blend(moby, 11, 0, 7);
        break;
    case 21:
        if (moby[0x43] != 12) moby_anim_blend(moby, 12, 0, 7);
        break;
    case 22:
        if (moby[0x43] != 14) moby_anim_blend(moby, 14, 0, 7);
        break;
    case 7: case 10: case 11: case 12: case 23:
        if (moby[0x43] != 3) moby_anim_blend(moby, 3, 0, 7);
        break;
    case 24: case 25:
        if (moby[0x43] != 13) moby_anim_blend(moby, 13, 0, 7);
        *(f32 *)(moby + 0x48) = 0.15f;
        break;
    case 26:
        if (moby[0x43] != 11) moby_anim_blend(moby, 11, 0, 25);
        break;
    case 8: break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L07_003C8718 */

/* localdecomp:start func_L07_003C8960 */
extern s32 annihilation_moby_base;
s32 arena_enemy_is_done();
s32 arena_group_is_done();

/* Returns 1 if the robot may engage: its walker flag at 0x144 is 1, the optional mobys or groups
   it waits for allow it, and (when it has both patrol paths) byte 0x31 of the moby is set. */
s32 laser_bot_can_engage(void *moby) {
    u8 *vars;
    s32 link;

    vars = *(u8 **)((u8 *)moby + 0x68);
    if (*(s16 *)(vars + 0x144) != 1) {
        return 0;
    }
    link = *(s32 *)(vars + 0x4A0);
    if (link != -1) {
        if (arena_enemy_is_done(annihilation_moby_base + (link << 8)) == 0) {
            return 0;
        }
    }
    link = *(s32 *)(vars + 0x4A4);
    if (link != -1) {
        if (arena_group_is_done() == 0) {
            return 0;
        }
    }
    if (*(s32 *)(vars + 0x4B8) != -1 && *(s32 *)(vars + 0x4B0) != -1) {
        if (*((u8 *)moby + 0x31) == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L07_003C8960 */

/* localdecomp:start func_L07_003C8A10 */
s32 laser_bot_can_engage(void *);
void laser_bot_set_state(void *, s32);
void laser_bot_go_idle(void *);
void laser_bot_engage(void *);

/* Picks the state to start from: state 7 if it has either route at 0x4B0 or 0x4B8, otherwise
   chase or idle depending on whether it can engage. */
void laser_bot_choose_start(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);

    if (*(s32 *)(vars + 0x4B8) == -1 && *(s32 *)(vars + 0x4B0) == -1) {
        if (laser_bot_can_engage(moby)) {
            laser_bot_engage(moby);
        } else {
            laser_bot_go_idle(moby);
        }
    } else {
        laser_bot_set_state(moby, 7);
    }
}
/* localdecomp:end func_L07_003C8A10 */

/* localdecomp:start func_L07_003C8A88 */
void laser_bot_set_state(void *, s32);

/* Goes idle: state 4 if it has an idle path, state 5 otherwise. */
void laser_bot_go_idle(void *moby) {
    if ((*(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x4a8)) != -1) {
        laser_bot_set_state(moby, 4);
        return;
    }
    laser_bot_set_state(moby, 0x5);
}
/* localdecomp:end func_L07_003C8A88 */

/* localdecomp:start func_L07_003C8AD0 */
void laser_bot_set_state(void *, s32);
void laser_bot_go_idle_003C8AD0(void *, void *);

/* Goes to state 6 if it has a combat path, otherwise goes idle. */
void laser_bot_go_return(void *moby) {
    if ((*(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x4AC)) != -1) {
        laser_bot_set_state(moby, 0x6);
        return;
    }
    laser_bot_go_idle_003C8AD0(moby, moby);
}
/* localdecomp:end func_L07_003C8AD0 */

/* localdecomp:start func_L07_003C8B18 */
void laser_bot_set_state(void *, s32);
void laser_bot_approach(void *, void *);

/* Starts engaging: state 10 if it has a combat path, otherwise straight to the attack choice. */
void laser_bot_engage(void *moby) {
    if ((*(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x4AC)) != -1) {
        laser_bot_set_state(moby, 0xA);
        return;
    }
    laser_bot_approach(moby, moby);
}
/* localdecomp:end func_L07_003C8B18 */

/* localdecomp:start func_L07_003C8B60 */
/* Enters the attack approach: state 12 if byte 0x4D6 is set, otherwise state 11. The second
   argument is not used. */
void laser_bot_approach(void *moby, void *unused) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);

    if (vars[0x4D6] != 0) {
        laser_bot_set_state(moby, 0xC);
        return;
    }
    laser_bot_set_state(moby, 0xB);
}
/* localdecomp:end func_L07_003C8B60 */

/* localdecomp:start func_L07_003C8BA0 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_003C8BA0;
/* Picks the side to fire from by which side of the robot the target is on, then starts that
   side's attack (state 14 or 18). */
void laser_bot_start_shot(u8 *moby)
{
    extern f32 vec3_dot(f32 *, f32 *);
    Vec_003C8BA0 to_robot;
    u8 *vars = *(u8 **)(moby + 0x68);
    vars[0x4D7] = 0;
    __asm__ (
        "lqc2 $vf1, 0x130(%1)\n"
        "lqc2 $vf2, 0x10(%2)\n"
        "vsub.xyz $vf2, $vf2, $vf1\n"
        "sqc2 $vf2, %0\n"
        : "=m" (to_robot) : "r" (vars), "r" (moby) : "vf1", "vf2", "memory");
    if (vec3_dot(&to_robot.x, (f32 *)(moby + 0xD0)) >= 0.0f) {
        vars[0x4DC] = 1;
        laser_bot_set_state(moby, 0x12);
    } else {
        vars[0x4DC] = 0;
        laser_bot_set_state(moby, 0xE);
    }
}
/* localdecomp:end func_L07_003C8BA0 */

/* localdecomp:start func_L07_003C8C30 */
void arena_enemy_queue_leave(void *);
void laser_bot_set_state(void *, s32);
void laser_bot_approach_003C8C30(void *) __asm__("func_L07_003C8B60");

/* Finishes a shot: sets the cooldown and, if the beam hit the hero, goes to state 22, otherwise
   back to approaching. */
void laser_bot_end_shot(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);

    arena_enemy_queue_leave(moby);
    *(s16 *)(vars + 0x4D4) = 0x25;
    if (vars[0x4D7] != 0) {
        laser_bot_set_state(moby, 0x16);
    } else {
        laser_bot_approach_003C8C30(moby);
    }
}
/* localdecomp:end func_L07_003C8C30 */

/* localdecomp:start func_L07_003C8C90 */
void laser_bot_set_state(void *, s32);

/* Chooses the patrol state from the robot's routes: state 23 for the route at 0x4B8, state 26 or
   25 for the path at 0x4B0 (26 when there is also a path at 0x4B4). */
void laser_bot_start_patrol(unsigned char *moby)
{
    unsigned char *vars = *(unsigned char **)(moby + 0x68);

    if (*(s32 *)(vars + 0x4B8) != -1) {
        laser_bot_set_state(moby, 0x17);
        return;
    }
    if (*(s32 *)(vars + 0x4B0) == *(s32 *)(vars + 0x4B8)) {
        return;
    }
    if (*(s32 *)(vars + 0x4B4) != *(s32 *)(vars + 0x4B8)) {
        *(u8 *)(vars + 0x4DC) = 1;
        laser_bot_set_state(moby, 0x1A);
    } else {
        laser_bot_set_state(moby, 0x19);
    }
}
/* localdecomp:end func_L07_003C8C90 */

/* localdecomp:start func_L07_003C8CF8 */
typedef struct WalkerTargetVars {
    u8 pad_0[0x130];
    Vec4f origin;
} WalkerTargetVars;
extern void vec_set_length(void *, void *, f32);
extern void walker_step_facing_point(f32 *, f32 *);

/* Walks the moby toward the point at the given distance from its target, along the line from the
   target to the moby. */
void walker_keep_distance(struct Moby *moby, f32 distance) {
    Vec4f goal __attribute__((aligned(16)));
    WalkerTargetVars *vars = moby->pvar;
    vec_sub_ab(&goal, &moby->position, &vars->origin);
    vec_set_length(&goal, &goal, distance);
    vec_add_ab(&goal, &vars->origin, &goal);
    walker_step_facing_point((f32 *)moby, (f32 *)&goal);
}
/* localdecomp:end func_L07_003C8CF8 */

/* localdecomp:start func_L07_003C8D60 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003C8D60;
extern V_003C8D60 annihilation_collision_hit_position;
/* Picks the aim point of the current side's beam: toward the target, limited to the robot's
   range and to 15 degrees of turn from the joint's facing, and stores it at 0x470 of the private
   data. */
void laser_bot_aim_beam(u8 *moby) {
    extern void moby_pose_chain(void *, s32, s32 *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern f32 vec_distance_xy(void *, void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 coll_line(void *, void *, s32, s32, s32);
    V_003C8D60 joint_matrix[4] __attribute__((aligned(16)));
    V_003C8D60 muzzle __attribute__((aligned(16)));
    V_003C8D60 forward __attribute__((aligned(16)));
    V_003C8D60 destination __attribute__((aligned(16)));
    V_003C8D60 delta __attribute__((aligned(16)));
    V_003C8D60 endpoint __attribute__((aligned(16)));
    s32 joint;
    u8 *vars=*(u8 **)(moby+0x68);
    f32 scale=*(f32 *)(moby+0x2C)*0.0009765625f;
    f32 distance, target_angle, facing, turn_step;
    joint=vars[0x4DC]+3;
    moby_pose_chain(moby,1,&joint,joint_matrix);
    vec_scale(&muzzle,&joint_matrix[3],scale);
    vec_rotate_by_matrix(&muzzle,&muzzle,moby+0xC0);
    vec_add_ab(&muzzle,&muzzle,moby+0x10);
    distance=vec_distance_xy(&muzzle,vars+0x130);
    if(distance>*(f32 *)(vars+0x4D0)) distance=*(f32 *)(vars+0x4D0);
    else if(distance<*(f32 *)(vars+0x4CC)) distance=*(f32 *)(vars+0x4CC);
    target_angle=fast_atan2(*(f32 *)(vars+0x130)-muzzle.x,*(f32 *)(vars+0x134)-muzzle.y);
    vec_rotate_by_matrix(&forward,&joint_matrix[1],moby+0xC0);
    facing=fast_atan2(forward.x,forward.y);
    if(vars[0x4DC]==1) facing=angle_add(facing,3.1415927410125732f);
    turn_step=angle_sub(target_angle,facing);
    if(turn_step>0.2617993950843811f) turn_step=0.2617993950843811f;
    else if(turn_step<-0.2617993950843811f) turn_step=-0.2617993950843811f;
    target_angle=angle_add(facing,turn_step);
    destination.x=fast_cos(target_angle)*(distance+1.0f);
    destination.y=fast_sin(target_angle)*(distance+1.0f);
    destination.z=0;
    vec_add_ab(&destination,&muzzle,&destination);
    {
        f32 z=*(f32 *)(vars+0x138)-0.3f;
        if(muzzle.z<z) z=muzzle.z;
        destination.z=z;
    }
    vec_sub_ab(&delta,&destination,&muzzle);
    vec_set_length(&delta,&delta,20.0f);
    vec_add_ab(&endpoint,&muzzle,&delta);
    if(coll_line(&muzzle,&endpoint,2,0,0)) {
        *(V_003C8D60 *)(vars+0x470)=annihilation_collision_hit_position;
    }else {
        *(V_003C8D60 *)(vars+0x470)=endpoint;
    }
}
/* localdecomp:end func_L07_003C8D60 */

/* localdecomp:start func_L07_003C8FF8 */
extern f32 dist2_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_add(f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);

/* If the moby moved since old_pos, turns the angle at 0xF8 toward the direction of travel,
   facing backwards rather than turning more than 90 degrees. */
void walker_face_movement(u8 *moby, u8 *old_pos, f32 yaw) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if (dist2_xy(old_pos, moby + 0x10) > 0.0001f) {
        f32 heading = fast_atan2(*(f32 *)(moby + 0x10) - *(f32 *)old_pos,
                              *(f32 *)(moby + 0x14) - *(f32 *)(old_pos + 4));

        if (angle_between(yaw, heading) > 1.5707964f) {
            heading = angle_add(heading, 3.1415927f);
        }
        angle_approach(moby + 0xF8, vars + 0x204, 0, heading, *(f32 *)(vars + 0x164),
                      *(f32 *)(vars + 0x168), *(f32 *)(vars + 0x16C));
    }
}
/* localdecomp:end func_L07_003C8FF8 */

/* localdecomp:start func_L07_003C90F8 */
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);

/* Advances the spin angle at 0x4C8 by 0.063 radians per frame and writes its offset from the yaw
   into two joint angles. */
void laser_bot_spin(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 angle = angle_add(*(f32 *)(vars + 0x4C8), 0.06283186f);

    *(f32 *)(vars + 0x4C8) = angle;
    angle = angle_sub(angle, *(f32 *)(moby + 0xF8));
    *(f32 *)(vars + 0x288) = angle;
    *(f32 *)(vars + 0x2A8) = angle;
}
/* localdecomp:end func_L07_003C90F8 */

/* localdecomp:start func_L07_003C9150 */
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);

/* Turns a joint (angle at 0x2A8) toward the point, relative to the moby's yaw. */
void laser_bot_look_at(u8 *moby, u8 *point) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 heading = fast_atan2(*(f32 *)(point + 0) - *(f32 *)(moby + 0x10),
                          *(f32 *)(point + 4) - *(f32 *)(moby + 0x14));
    *(f32 *)(vars + 0x2A8) = angle_sub(heading, *(f32 *)(moby + 0xF8));
}
/* localdecomp:end func_L07_003C9150 */

/* localdecomp:start func_L07_003C91A8 */
extern void moby_point_position(u8 *a, s32 b, f32 *out);
extern f32 fast_atan2(f32 x, f32 y);
extern f32 angle_wrap_front(f32 a);

/* Turns the current side's gun joint toward the point, limited to 50 degrees either way. */
void laser_bot_aim_joint(u8 *moby, f32 *point) {
    u8 *vars;
    u8 *q1;
    u8 *q2;
    f32 joint_pos[4];
    f32 angle;

    vars = *(u8 **)(moby + 0x68);
    moby_point_position(moby, vars[0x4DC] + 3, joint_pos);
    angle = fast_atan2(point[0] - joint_pos[0], point[1] - joint_pos[1]);
    angle = angle_wrap_front((angle - *(f32 *)(vars + 0x288)) - *(f32 *)(moby + 0xF8));
    q1 = vars + vars[0x4DC] * 128;
    *(f32 *)(q1 + 0x328) = angle;
    q2 = vars + vars[0x4DC] * 128;
    angle = *(f32 *)(q2 + 0x328);
    if (angle > 0.87266463f) {
        *(f32 *)(q2 + 0x328) = 0.87266463f;
    } else if (angle < -0.87266463f) {
        *(f32 *)(q2 + 0x328) = -0.87266463f;
    }
}
/* localdecomp:end func_L07_003C91A8 */
