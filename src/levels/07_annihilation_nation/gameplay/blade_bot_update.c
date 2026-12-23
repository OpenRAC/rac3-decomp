#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    s32 f4;
} BladeBotAttackRange;

/* localdecomp:start func_L07_003CC2B0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003CC2B0;

struct BladeBotMoby;
extern void blade_bot_init(struct BladeBotMoby *);
extern void blade_bot_common_update(u8 *);
extern void blade_bot_set_state(void *, s32);
extern void blade_bot_circle_step(void *);
extern void blade_bot_close_in(void *, f32);
extern void moby_anim_leap(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 blade_bot_pick_attack(void *, s32);
extern void blade_bot_start_approach(void *);
extern void blade_bot_attack_update(void *);
extern void blade_bot_dodge_end(void *);
extern void blade_bot_taunt_end(void *);
extern void blade_bot_hit_joints_low(void *);
extern void blade_bot_hit_joints_high(void *);
extern void blade_bot_hit_blade(void *);
extern s32 blade_bot_can_engage(void *);
extern s32 moby_state_entered(void *);
extern void walker_step_in_place(void *);
extern void walker_turn_towards(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 walker_step_facing_point(void *, void *);
extern s32 anim_frame_reached(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern void moby_set_state(void *, s32, s32);
extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void ninjabot_throw(void *, void *, void *, void *, s32, s32, f32);
extern s32 timer_tick_short(void *);
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 annihilation_moby_base;
extern s32 annihilation_cuboids;
__asm__(".extern D_L07_001DF41C, 16");
__asm__(".extern D_L07_001DF500, 16");

/* Update of a bladed fighting robot. After the common upkeep it runs the state machine: waking,
   taking its place around the target, choosing an attack by distance, lunging, dodging and
   patrolling. */
void blade_bot_update(u8 *moby) {
    V4_003CC2B0 throw_dir;
    V4_003CC2B0 throw_pos;
    u8 *vars;
    u8 *cuboid;
    f32 dist, heading;
    s32 spawner;
    s32 attack;

    if (moby[0x20] == 0) blade_bot_init((struct BladeBotMoby *)moby);
    blade_bot_common_update(moby);
    vars = *(u8 **)(moby + 0x68);

    switch (moby[0x20]) {
    case 1:
        if (*(s16 *)(vars + 0x144) == 1) moby_set_state(moby, 5, -1);
        break;
    case 2:
        walker_step_in_place(moby);
        if (enemy_knockback_update(moby, vars + 0x70) & 2) {
            if (moby[0x94] >= 6) blade_bot_set_state(moby, 6);
            else blade_bot_set_state(moby, 5);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) *(s16 *)(vars + 0x42E) = (*(s16 *)(vars + 0x42C) * 5 + 2) / 6;
        if (blade_bot_can_engage(moby)) {
            if (timer_tick_short(vars + 0x42E)) blade_bot_set_state(moby, 4);
        }
        break;
    case 4:
        spawner = annihilation_moby_base + (*(s32 *)(vars + 0x428) << 8);
        teleport_fade_start(moby, (void *)(spawner + 0x10), (void *)(spawner + 0xF0), 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
        blade_bot_set_state(moby, 5);
        break;
    case 5:
        if (blade_bot_can_engage(moby)) {
            if (*(s32 *)(vars + 0x40C) != -1) blade_bot_set_state(moby, 0x18);
            else blade_bot_set_state(moby, 6);
        }
        break;
    case 6:
        if (!blade_bot_can_engage(moby)) {
            blade_bot_set_state(moby, 5);
            break;
        }
        if (*(s32 *)(vars + 0x40C) != -1) {
            blade_bot_set_state(moby, 0x18);
            break;
        }
        attack = blade_bot_pick_attack(moby, 0);
        if (attack != -1) {
            vars[0x405] = 1;
            vars[0x404] = attack;
            vars[0x406] = 0;
            blade_bot_start_approach(moby);
        }
        break;
    case 7:
        blade_bot_close_in(moby, 6.0f);
        break;
    case 8:
        blade_bot_close_in(moby, 10.0f);
        break;
    case 9:
        blade_bot_circle_step(moby);
        if (moby[0x60] & 2) blade_bot_set_state(moby, 0xA);
        break;
    case 10:
        if (!blade_bot_can_engage(moby)) blade_bot_set_state(moby, 5);
        else blade_bot_close_in(moby, -1.0f);
        break;
    case 11:
        if (moby[0x60] & 2) blade_bot_set_state(moby, vars[0x404] + 0xC);
        break;
    case 12:
        if (vars[0x406] == 0) {
            f32 d12 = moby_anim_frame_number(moby);
            if (d12 >= 14.0f && d12 <= 24.0f) blade_bot_hit_joints_low(moby);
        }
        blade_bot_attack_update(moby);
        break;
    case 13:
        if (vars[0x406] == 0) {
            f32 d13 = moby_anim_frame_number(moby);
            if (d13 >= 12.0f && d13 <= 20.0f) blade_bot_hit_joints_high(moby);
        }
        blade_bot_attack_update(moby);
        break;
    case 14:
        if (vars[0x406] == 0) {
            f32 d14 = moby_anim_frame_number(moby);
            if (d14 >= 15.0f && d14 <= 21.0f) blade_bot_hit_blade(moby);
        }
        blade_bot_attack_update(moby);
        break;
    case 15:
        if (vars[0x406] == 0) {
            f32 d15 = moby_anim_frame_number(moby);
            if (d15 >= 22.0f && d15 <= 26.0f) blade_bot_hit_blade(moby);
        }
        moby_anim_leap(moby, 0xD, 0, 1, moby_anim_frame_number(moby), 1.5f, 3.5f, 8.0f, 24.0f, 16.0f);
        blade_bot_attack_update(moby);
        break;
    case 16:
        vars[0x430] = 0;
        moby_anim_leap(moby, 0xD, 0, 1, moby_anim_frame_number(moby), 1.5f, 3.5f, 8.0f, 24.0f, 16.0f);
        blade_bot_attack_update(moby);
        break;
    case 17:
        if (anim_frame_reached(moby, 14.0f)) {
            if (moby[0x42] == 0xE) {
                V4_003CC2B0 *pv = &throw_pos;
                V4_003CC2B0 *pd;
                moby_point_position(moby, 4, pv);
                pd = &throw_dir;
                vec_sub_ab(&throw_dir, vars + 0x130, &throw_pos);
                vec_set_length(pd, pd, 0.50000006f);
                ninjabot_throw(moby, pd, pv, moby + 0xF0, 1, 0, (f32)vars[0x45]);
            }
        }
        blade_bot_attack_update(moby);
        break;
    case 18:
        moby_anim_leap(moby, 8, 1, 1, moby_anim_frame_number(moby), 1.8f, 3.0f, 7.0f, 23.0f, 16.0f);
        blade_bot_dodge_end(moby);
        break;
    case 19:
        moby_anim_leap(moby, 7, 1, -1, moby_anim_frame_number(moby), 1.8f, 3.0f, 7.0f, 23.0f, 16.0f);
        blade_bot_dodge_end(moby);
        break;
    case 20:
        moby_anim_leap(moby, 9, 0, -1, moby_anim_frame_number(moby), 1.5f, 3.0f, 8.0f, 24.0f, 16.0f);
        blade_bot_dodge_end(moby);
        break;
    case 21:
    case 22:
    case 23:
        blade_bot_taunt_end(moby);
        break;
    case 24:
        cuboid = (u8 *)(annihilation_cuboids + (*(s32 *)(vars + 0x40C) << 7));
        if (*(s16 *)(vars + 0x144) != 1) blade_bot_set_state(moby, 5);
        cuboid += 0x30;
        dist = vec_distance_xy(moby + 0x10, cuboid);
        if (dist <= 1.0f) {
            heading = fast_atan2(*(f32 *)(vars + 0x130) - *(f32 *)(moby + 0x10), *(f32 *)(vars + 0x134) - *(f32 *)(moby + 0x14));
            if (angle_between(*(f32 *)(moby + 0xF8), heading) < 0.43633232f || moby[0x42] == 0xE) {
                if (moby[0x43] != 0xE) moby_anim_blend(moby, 0xE, 0, 0xC);
                if (anim_frame_reached(moby, 14.0f) && moby[0x42] == 0xE) {
                    V4_003CC2B0 *pv = &throw_pos;
                    V4_003CC2B0 *pd;
                    moby_point_position(moby, 4, pv);
                    pd = &throw_dir;
                    vec_sub_ab(&throw_dir, vars + 0x130, &throw_pos);
                    vec_set_length(pd, pd, 0.50000006f);
                    ninjabot_throw(moby, pd, pv, moby + 0xF0, 1, 0, 1.0f);
                }
                if (moby[0x60] & 2) {
                    if (moby[0x43] != 3) moby_anim_blend(moby, 3, 0, 8);
                }
            } else {
                if (moby[0x43] != 3) moby_anim_blend(moby, 3, 0, 8);
                {
                    u8 *tgt = *(u8 **)(vars + 0x140);
                    heading = fast_atan2(*(f32 *)(tgt + 0x10) - *(f32 *)(moby + 0x10), *(f32 *)(tgt + 0x14) - *(f32 *)(moby + 0x14));
                }
                walker_turn_towards(moby, heading);
            }
        } else {
            if (moby[0x43] != 3) moby_anim_blend(moby, 3, 0, 8);
            walker_step_facing_point(moby, cuboid);
        }
        break;
    default:
        break;
    }
}
/* localdecomp:end func_L07_003CC2B0 */

/* localdecomp:start func_L07_003CCAF0 */
typedef int Quad_3CCAF0 __attribute__((mode(TI)));
typedef struct BladeBotMoby {
    u8 pad0[0x10];
    Quad_3CCAF0 pos;
    u8 pad20[0x68 - 0x20];
    u8 *vars;
    u8 pad6C[0xF0 - 0x6C];
    Quad_3CCAF0 qF0;
} BladeBotMoby;
typedef struct BladeBotVars {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x44 - 0x36];
    u8 b44, b45, b46;
    u8 pad47[0x150 - 0x47];
    f32 f150, f154, f158, f15C, f160;
    u8 pad164[0x17C - 0x164];
    f32 f17C, f180, f184;
    u8 pad188[0x280 - 0x188];
    Quad_3CCAF0 q280;
    Quad_3CCAF0 q290;
    u8 pad2A0[0x400 - 0x2A0];
    s32 w400;
    u8 pad404[0x40C - 0x404];
    s32 w40C;
} BladeBotVars;
extern void moby_set_class(void *, s32);
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void blade_bot_deactivate(void *);

/* Initializes the bladed robot: sets its class, scales health and damage by the arena mode,
   fills in the walker tuning and resets it. */
void blade_bot_init(BladeBotMoby *moby) {
    BladeBotVars *vars = (BladeBotVars *)moby->vars;
    u8 *stats;
    u8 *move;
    s32 health;
    s32 mode;
    f32 scale;

    moby_set_class(moby, 0x1769);
    mode = arena_get_mode();
    stats = (u8 *)vars + 0x30;
    scale = annihilation_mode_scale(mode);
    health = (f32)vars->h34 * scale;
    *(s16 *)(stats + 4) = health;
    vars->f30 = (f32)(s16)health;
    stats[0x14] = (f32)vars->b44 * scale;
    stats[0x15] = (f32)vars->b45 * scale;
    stats[0x16] = (f32)vars->b46 * scale;
    if (mode == 1) {
        moby_class_change(moby, 0x1D8B, 0x1769);
    }
    move = (u8 *)vars + 0x70;
    stats[0x28] = 0x14;
    stats[0x2A] = 0xE;
    *(f32 *)(stats + 0x10) = 1.25f;
    stats[9] = 0;
    stats[0xF] = 0;
    *(f32 *)(move + 0x30) = 0.5f;
    *(f32 *)(move + 0x34) = 0.5f;
    *(f32 *)(move + 0x3C) = 0.15f;
    move[0x48] = 0xFF;
    move[0x10] = 2;
    if (vars->w40C != -1) {
        move[0x7B] = 0x1A;
        move[0x11] = 0x12;
        move[0x78] = 0;
        move[0x6C] = 0;
        move[0x6D] = 0;
        move[0x12] = 0x12;
        move[0x79] = 0;
        move[0x6E] = 0;
        move[0x6F] = 0;
    }
    vars->f150 = 0.65f;
    vars->f154 = 0.15f;
    vars->f158 = 0.5f;
    vars->f15C = 1.5f;
    vars->f160 = 1.48352981f;
    vars->f180 = 0.34906584f;
    vars->f17C = 0.00392000005f;
    vars->f184 = 0.2f;
    walker_set_params(moby, 0.00320000015f, 0.0500000045f, 0.00502654864f, 0.125663713f);
    vars->w400 = 0;
    vars->q280 = moby->pos;
    vars->q290 = moby->qF0;
    blade_bot_deactivate(moby);
}
/* localdecomp:end func_L07_003CCAF0 */

/* localdecomp:start func_L07_003CCD40 */
typedef int Q_003CCD40 __attribute__((mode(TI)));
/* Respawns the bladed robot at its saved start position if the slot's enable byte is set. */
void blade_bot_respawn(u8 *moby,s32 slot) {
    extern void arena_l07_enemy_activate(u8 *);
    extern void blade_bot_set_state(void *,s32);
    u8 *vars=*(u8 **)(moby+0x68);
    u8 *moby_class;
    if(*(u8 *)((s32)vars+slot+0x2a0)) {
        arena_l07_enemy_activate(moby);
        moby_class=*(u8 **)(moby+0x24);
        *(f32 *)(moby+0x2c)=*(f32 *)(moby_class+0x24);
        *(Q_003CCD40 *)(moby+0x10)=*(Q_003CCD40 *)(vars+0x280);
        *(Q_003CCD40 *)(moby+0xf0)=*(Q_003CCD40 *)(vars+0x290);
        *(u16 *)(moby+0x34)&=0xfffd;
        if(*(s32 *)(vars+0x428)!=-1) {
            blade_bot_set_state(moby,3);
        } else {
            *(u16 *)(moby+0x34)&=0xffbe;
            *(u16 *)(moby+0x34)|=*(u16 *)(moby_class+0x44)&0x1000;
            *(s32 *)(moby+0x98)=*(s32 *)(moby_class+0x10);
            blade_bot_set_state(moby,5);
        }
    }
}
/* localdecomp:end func_L07_003CCD40 */

/* localdecomp:start func_L07_003CCDF8 */
void arena_l07_enemy_deactivate();
void blade_bot_set_state(void *, s32);

/* Resets the bladed robot's combat fields and puts it in the inactive state 25. */
void blade_bot_deactivate(void *moby) {
    void *vars;

    vars = *(void **)((u8 *)moby + 0x68);
    arena_l07_enemy_deactivate();
    *(s32 *)((u8 *)vars + 0x414) = 0;
    *(s8 *)((u8 *)vars + 0x406) = 0;
    *(s8 *)((u8 *)vars + 0x404) = 0;
    *(s8 *)((u8 *)vars + 0x405) = 0;
    *(s8 *)((u8 *)vars + 0x407) = 0;
    *(s32 *)((u8 *)vars + 0x410) = 0;
    *(s32 *)((u8 *)vars + 0x418) = -1;
    blade_bot_set_state(moby, 0x19);
}
/* localdecomp:end func_L07_003CCDF8 */

/* localdecomp:start func_L07_003CCE58 */
/* Returns 1 if the bladed robot is inactive (state 25). */
s32 blade_bot_is_inactive(void *moby) {
    return (*(u8 *)((u8 *)moby + 0x20)) == 0x19;
}
/* localdecomp:end func_L07_003CCE58 */

/* localdecomp:start func_L07_003CCE68 */
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

extern void attack_queue_leave(void *);
extern void blade_bot_set_state(void *, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_killed(void *, s32, s32);
extern void blade_bot_deactivate(void *);
extern void moby_play_sound(s32, s32, void *);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void draw_callback2_add(void *, void *);
extern void blade_bot_blades_draw();
extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 annihilation_camera[];

/* Per-frame upkeep of the bladed robot: takes hits, explodes when health runs out, updates
   targeting, scrolls the blades and queues their drawing. */
void blade_bot_common_update(u8 *moby) {
    u8 *vars;
    f32 blast_pos[4] __attribute__((aligned(16)));
    f32 scroll;

    vars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 1) {
        return;
    }
    if (moby[0x20] >= 0xC) {
        if (*(s16 *)(vars + 0x144) != 1) {
            attack_queue_leave(moby);
            blade_bot_set_state(moby, 5);
        }
    }
    if (func_L01_00452FB0(moby, vars + 0x70, 0, 0, 0) != 0) {
        vars[0x407] = 0;
        attack_queue_leave(moby);
    }
    if (*(f32 *)(vars + 0x30) <= 0.0f) {
        *(u128_t *)blast_pos = *(u128_t *)(moby + 0x10);
        blast_pos[2] = blast_pos[2] + *(f32 *)(vars + 0x40);
        explosion_spawn(blast_pos, 0, 0xA, 5, 4, 0xA, 0xF, 0, 0.5f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_L01_00451FE0(moby, 0x3FFF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_killed(moby, 0, 3);
        blade_bot_deactivate(moby);
        moby_play_sound(9, 0, moby);
        return;
    }
    if (*(s32 *)(vars + 0x228) == 1 || *(s32 *)(vars + 0x228) == 0xB) {
        qzero(blast_pos);
        damage_queue_add(moby, moby, 0x10000, blast_pos, blast_pos, (f32)*(s16 *)(vars + 0x34));
    } else if (vars[0x5E] != 0 || vars[0x60] != 0 || vars[0x3E] == 2) {
        moby_killed(moby, 0, 3);
        blade_bot_deactivate(moby);
        return;
    }
    enemy_infection_update(moby, vars + 0x30, 0);
    if (vars[0x5F] != 0) {
        enemy_roster_add(moby, 5);
        if (moby[0x20] == 5) {
            enemy_find_target(moby, *(s32 *)(vars + 0x2B0), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(vars + 0x2B4), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(vars + 0x2B8), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(vars + 0x2BC), 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(moby, 3);
        if (moby[0x20] == 5) {
            enemy_find_target(moby, *(s32 *)(vars + 0x2B0), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(vars + 0x2B4), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(vars + 0x2B8), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(vars + 0x2BC), 10.0f, 1.0f);
        }
    }
    scroll = *(f32 *)(vars + 0x400) - -0.120000005f;
    *(f32 *)(vars + 0x400) = scroll;
    if (scroll < 0.0f) {
        *(f32 *)(vars + 0x400) = scroll + 1.0f;
    }
    draw_callback2_add(blade_bot_blades_draw, moby);
    joint_layer_scale_by_flag(moby, 0xA, vars + 0x240, 2.5f);
    if (moby[0x31] != 0) {
        if (vec_distance_squared(annihilation_camera, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
}
/* localdecomp:end func_L07_003CCE68 */
