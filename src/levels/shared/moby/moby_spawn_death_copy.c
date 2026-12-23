#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_spawn_death_copy.h"
#include "vu0.h"

/* localdecomp:start func_L31_003A4280 */
typedef int u128_t __attribute__((mode(TI)));

extern s32 D_L31_001DE910;
__asm__(".extern D_L31_001DE910, 4");
extern s32 death_copy_default_frames;
__asm__(".extern D_L31_001DE930, 4");
extern void *moby_spawn(s32, s32);
extern void moby_set_class(void *, s32);
extern void moby_follow_parent(void *, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern void moby_anim_keys(void *);
extern void moby_anim_advance(void *);
extern void class_sound_play(s32, s32, void *, s32);

/* Spawns a class 0x1A94 copy of a moby, with the same model, position, size and animation pose,
   that remembers the original and lasts for duration frames (a default when -1). Probably the
   fading body left when an enemy dies. */
s32 moby_spawn_death_copy(u8 *source, s32 duration) {
    u8 *copy;
    u8 *vars;
    u8 *weight;
    u8 *copy_angles;
    u8 anim;
    s32 i;

    if (source == 0) {
        return 0;
    }
    copy = moby_spawn(0x1A94, 0x80);
    if (copy == 0) {
        return 0;
    }
    *(u128_t *)(copy + 0x10) = *(u128_t *)(source + 0x10);
    copy_angles = copy + 0xF0;
    *(u128_t *)(copy + 0xF0) = *(u128_t *)(source + 0xF0);
    moby_set_class(copy, *(s16 *)(source + 0xAA));
    moby_follow_parent(copy, 0);
    mat3_from_euler_vu0(copy + 0xC0, copy_angles);
    *(f32 *)(copy + 0x2C) = *(f32 *)(*(u8 **)(copy + 0x24) + 0x24) * (*(f32 *)(source + 0x2C) / *(f32 *)(*(u8 **)(source + 0x24) + 0x24));
    refresh_moby_spatial_bounds_from_basis(copy);
    *(u16 *)(copy + 0x34) = *(u16 *)(copy + 0x34) & 0xFEDE;
    *(s32 *)(copy + 0x98) = 0;
    anim = *(u8 *)(source + 0x43);
    *(u8 *)(copy + 0x43) = anim;
    *(u8 *)(copy + 0x42) = anim;
    *(u8 *)(copy + 0x40) = *(u8 *)(source + 0x40);
    *(u8 *)(copy + 0x41) = *(u8 *)(source + 0x41);
    moby_anim_keys(copy);
    *(s32 *)(copy + 0x48) = 0;
    *(s32 *)(source + 0x48) = 0;
    *(s32 *)(copy + 0x44) = 0;
    moby_anim_advance(copy);
    vars = *(u8 **)(copy + 0x68);
    *(u8 **)vars = source;
    i = 3;
    weight = vars + 0x24;
    do {
        *(s32 *)(weight - 0x20) = 0;
        i--;
        *(s32 *)(weight - 0x10) = 0;
        *(f32 *)weight = 1.0f;
        weight += 4;
    } while (i >= 0);
    *(s32 *)(vars + 0x34) = D_L31_001DE910;
    if (duration == -1) {
        *(s32 *)(vars + 0x38) = death_copy_default_frames;
    } else {
        *(s32 *)(vars + 0x38) = duration;
    }
    *(s32 *)(vars + 0x44) = 1;
    *(s32 *)(vars + 0x3C) = *(s32 *)(vars + 0x38);
    *(s32 *)(vars + 0x40) = 0;
    *(s32 *)(vars + 0x48) = *(s16 *)(*(u8 **)vars + 0xAA);
    class_sound_play(0, 0, copy, 0x1A94);
    return (s32)copy;
}
/* localdecomp:end func_L31_003A4280 */

/* localdecomp:start func_L31_003A4410 */
/* `vidcomic_l31_enemy_update`: the vidcomic enemy's state machine (switch on the moby's state byte).
   Needs -mvu0-use-vf0-vf2 (vec_sub_ba/vec_add_ab in state 4) and --as ps2as (inline lui/ori float
   constants; the $gp floats then need their .extern size hints), plus the div.s nop row 2 2 2 0 2 1.
   Log: first draft with locals for &s->v180 / &a0->pos / &s->v160 gave other registers (no $s5);
   writing the expressions in place gave gcse's copies as retail has them. The query struct of
   state 4 is 0x30 bytes (frame 0xC0). Its store order is the scheduler's: equal-priority stores
   come out last-written first, and the load of s->b14 waits for the stores written before it. */
typedef int q_003A4410 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x14];
    u8 b14;
    u8 pad15[0x50 - 0x15];
    u8 a50[0xB8 - 0x50];
    f32 fB8;
    u8 padBC[0xD0 - 0xBC];
    u8 aD0[0x138 - 0xD0];
    f32 f138;
    u8 pad13C[0x160 - 0x13C];
    f32 v160[4];
    u8 pad170[0x180 - 0x170];
    f32 v180[4];
    u8 pad190[0x1B0 - 0x190];
    s32 w1B0;
    u8 pad1B4[4];
    s32 w1B8;
    u8 pad1BC[4];
    s32 w1C0;
    u8 a1C4[4];
    s32 w1C8;
    s32 w1CC;
    f32 f1D0;
    s32 w1D4;
} VidcomicSideEnemyVars;

typedef struct {
    u8 pad0[0x10];
    f32 pos[4];
    u8 state;
    u8 pad21[0x43 - 0x21];
    u8 b43;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x60 - 0x4C];
    u8 b60;
    u8 pad61[0x68 - 0x61];
    VidcomicSideEnemyVars *vars;
    u8 pad6C[0x98 - 0x6C];
    s32 w98;
    u8 pad9C[0xAA - 0x9C];
    u16 hAA;
    u8 padAC[0xF8 - 0xAC];
    f32 fF8;
} VidcomicSideEnemy;

typedef struct {
    u8 pad0[0x80];
    f32 pos[4];
} VidcomicSideEnemyTarget;

typedef struct {
    u8 pad0[0x10];
    void *moby;
    s32 mask;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    u8 pad20[0x10];
} VidcomicStrikeQuery;

extern VidcomicSideEnemyTarget hero;
extern f32 hero_position[4];

extern f32 vidcomic_enemy_turn_accel;
extern f32 vidcomic_enemy_turn_decel;
extern f32 vidcomic_enemy_facing_tolerance_l31;
extern f32 vidcomic_enemy_turn_rate_max;
extern f32 vidcomic_enemy_goal_reach_distance;
extern f32 vidcomic_enemy_windup_end_frame;
extern f32 vidcomic_enemy_strike_hit_frame;
extern f32 vidcomic_enemy_hit_braking;
extern f32 vidcomic_enemy_death_braking_l31;
extern f32 vidcomic_enemy_body_radius;
extern s32 vidcomic_enemy_blend_ticks;
extern f32 vidcomic_enemy_gravity_l31;
extern f32 vidcomic_enemy_gait_anim_speed;
extern f32 vidcomic_enemy_walk_accel_l31;
extern f32 vidcomic_enemy_walk_decel_l31;
extern f32 vidcomic_enemy_sway_angle;
extern s32 vidcomic_enemy_sway_period;
extern f32 vidcomic_enemy_walk_braking_l31;
extern f32 vidcomic_enemy_walk_speed;
extern f32 vidcomic_enemy_run_accel;
extern f32 vidcomic_enemy_run_decel;
extern f32 vidcomic_enemy_run_braking;
extern f32 vidcomic_enemy_run_speed;
extern f32 vidcomic_enemy_idle_anim_threshold;
extern f32 vidcomic_enemy_sight_range;
extern f32 vidcomic_enemy_strike_reach;
extern f32 vidcomic_enemy_turn_anim_speed;
extern f32 vidcomic_enemy_joint2_damping;
extern f32 vidcomic_enemy_joint2_gain;
extern f32 vidcomic_enemy_joint1_damping;
extern f32 vidcomic_enemy_joint1_gain;

__asm__(".extern D_L31_001DE958, 4");
__asm__(".extern D_L31_001DE95C, 4");
__asm__(".extern D_L31_001DE960, 4");
__asm__(".extern D_L31_001DE964, 4");
__asm__(".extern D_L31_001DE968, 4");
__asm__(".extern D_L31_001DE978, 4");
__asm__(".extern D_L31_001DE97C, 4");
__asm__(".extern D_L31_001DE988, 4");
__asm__(".extern D_L31_001DE99C, 4");
__asm__(".extern D_L31_001DE9B0, 4");
__asm__(".extern D_L31_001DE9B4, 4");
__asm__(".extern D_L31_001DE9BC, 4");
__asm__(".extern D_L31_001DE9C0, 4");
__asm__(".extern D_L31_001DE9C4, 4");
__asm__(".extern D_L31_001DE9C8, 4");
__asm__(".extern D_L31_001DE9CC, 4");
__asm__(".extern D_L31_001DE9D0, 4");
__asm__(".extern D_L31_001DE9D4, 4");
__asm__(".extern D_L31_001DE9D8, 4");
__asm__(".extern D_L31_001DE9E0, 4");
__asm__(".extern D_L31_001DE9E4, 4");
__asm__(".extern D_L31_001DE9E8, 4");
__asm__(".extern D_L31_001DE9EC, 4");
__asm__(".extern D_L31_001DE9F0, 4");
__asm__(".extern D_L31_001DE9F8, 4");
__asm__(".extern D_L31_001DE9FC, 4");
__asm__(".extern D_L31_001DEA04, 4");
__asm__(".extern D_L31_001DEA08, 4");
__asm__(".extern D_L31_001DEA0C, 4");
__asm__(".extern D_L31_001DEA10, 4");
__asm__(".extern D_L31_001DEA14, 4");

extern s32 vidcomic_point_in_view(void *, f32);
extern void vidcomic_move_with_gravity(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern s32 moby_spawn_death_copy(u8 *, s32);
extern void vidcomic_enemy_switch_patrol_end(u8 *a0);
extern int vidcomic_enemy_is_facing(void *, f32 *);
extern void vidcomic_enemy_take_hits(void *);
extern int vidcomic_enemy_sees_hero(); /* defined below with its own Moby type */
extern void vidcomic_enemy_init_patrol(void *);
extern void vidcomic_enemy_enter_state(u8 *a0, s32 a1);
extern void vidcomic_enemy_run_to_target(u8 *a0, f32 a, f32 b, f32 c, f32 d);
extern s32 vidcomic_enemy_left_area(u8 *a0, f32 r);
extern void vidcomic_enemy_reset_turn_rate(void *arg0);
extern void vidcomic_enemy_resume_behavior(u8 *a0);
extern f32 side_heading_to(void *, f32 *);
extern s32 vidcomic_enemy_has_ground_ahead(void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern f32 vec_length(void *);
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_wrap_front(f32);
extern void moby_remove(void *);
extern void moby_point_position(void *, s32, void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 lerp(f32, f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 moby_state_entered(void *);
extern s32 moby_is_triggered(void *);

typedef void (*Fn5818_003A4410)(void *, void *, s32, f32, f32, f32, f32);

/* Update of the side-view vid-comic enemy: a state machine covering walking, chasing the hero
   along x, attacking, idling, turning, being hit and dying. It finishes by driving two joint
   layers. */
void vidcomic_l31_enemy_update(VidcomicSideEnemy *moby) {
    VidcomicSideEnemyVars *vars = moby->vars;

    if (moby->state == 0) {
        vidcomic_enemy_init_patrol(moby);
        if (vars->w1C0 != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 13);
        } else {
            vidcomic_enemy_resume_behavior((u8 *)moby);
        }
    }
    vidcomic_enemy_take_hits(moby);

    switch (moby->state) {
    case 1:
        moby_state_entered(moby);
        if (fabs_asm(moby->pos[0] - hero.pos[0]) < vidcomic_enemy_sight_range &&
            fabs_asm(moby->pos[2] - hero.pos[2]) < vidcomic_enemy_sight_range &&
            vidcomic_enemy_is_facing(moby, hero.pos) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 4);
        }
        vidcomic_move_with_gravity(moby, moby->pos, vars->v160, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        if (vidcomic_enemy_has_ground_ahead(moby) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 2);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            vidcomic_enemy_reset_turn_rate(moby);
        }
        *(q_003A4410 *)vars->v180 = *(q_003A4410 *)hero_position;
        if (vidcomic_enemy_is_facing(moby, vars->v180) == 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 12);
            break;
        }
        if (vidcomic_enemy_has_ground_ahead(moby) == 0 && vars->w1D4 == 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 1);
            break;
        }
        moby->f48 = vidcomic_enemy_gait_anim_speed * vec_length(vars->v160) / vidcomic_enemy_run_speed;
        ((Fn5818_003A4410)vidcomic_enemy_run_to_target)(moby, vars->v180, 0, vidcomic_enemy_sight_range, vidcomic_enemy_run_speed, vidcomic_enemy_run_accel, vidcomic_enemy_run_decel);
        vidcomic_move_with_gravity(moby, moby->pos, vars->v160, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, vidcomic_enemy_run_speed, vidcomic_enemy_run_speed, 1000.0f, 0.0f, vidcomic_enemy_run_braking, 0);
        if (vidcomic_enemy_sees_hero(moby) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 4);
        }
        break;
    case 3:
        moby_state_entered(moby);
        vidcomic_move_with_gravity(moby, moby->pos, vars->v160, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        if (anim_frame_reached(moby, vidcomic_enemy_windup_end_frame) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 4);
        }
        break;
    case 4: {
        f32 a[4] __attribute__((aligned(16)));
        f32 b[4] __attribute__((aligned(16)));
        f32 alignment[4] __attribute__((aligned(16)));
        VidcomicStrikeQuery query __attribute__((aligned(16)));

        moby_state_entered(moby);
        vidcomic_move_with_gravity(moby, moby->pos, vars->v160, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        query.mask = 0x1010001;
        query.moby = moby;
        query.f1C = vars->b14;
        query.b18 = 3;
        query.b19 = 2;
        query.h1A = moby->hAA;
        qzero(&query);
        moby_point_position(moby, 3, a);
        moby_point_position(moby, 0, b);
        vec_sub_ab(alignment, b, a);
        vec_set_length(alignment, alignment, vidcomic_enemy_strike_reach);
        vec_add_ab(alignment, alignment, b);
        coll_line(b, alignment, 0x10, moby, &query);
        if (anim_frame_reached(moby, vidcomic_enemy_strike_hit_frame) == 0) {
            break;
        }
        if (vidcomic_enemy_sees_hero(moby) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 3);
        } else {
            vidcomic_enemy_enter_state((u8 *)moby, 11);
        }
        break;
    }
    /* State 66 is death. */
    case 66:
        if (moby_state_entered(moby) == 0) {
            break;
        }
        if (vidcomic_point_in_view(moby->pos, 1.0f) != 0) {
            moby_spawn_death_copy((u8 *)moby, -1);
        }
        moby_remove(moby);
        return;
    case 5:
        if (moby_state_entered(moby) != 0) {
            moby->w98 = 0;
            vidcomic_move_with_gravity(moby, moby->pos, vars->v160, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 0.0f, vidcomic_enemy_death_braking_l31, 0);
        }
        vidcomic_move_with_gravity(moby, moby->pos, vars->v160, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 0.0f, vidcomic_enemy_death_braking_l31, 0);
        if (moby->b60 & 2) {
            vidcomic_enemy_enter_state((u8 *)moby, 66);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            vidcomic_enemy_reset_turn_rate(moby);
            if (vec_distance(moby->pos, vars->v180) < vidcomic_enemy_goal_reach_distance) {
                vidcomic_enemy_switch_patrol_end((u8 *)moby);
            }
        }
        if (vidcomic_enemy_is_facing(moby, vars->v180) == 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 12);
            break;
        }
        moby->f48 = vidcomic_enemy_gait_anim_speed * vec_length(vars->v160) / vidcomic_enemy_run_speed;
        ((Fn5818_003A4410)vidcomic_enemy_run_to_target)(moby, vars->v180, 0, vidcomic_enemy_sight_range, vidcomic_enemy_run_speed, vidcomic_enemy_run_accel, vidcomic_enemy_run_decel);
        vidcomic_move_with_gravity(moby, moby->pos, vars->v160, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, vidcomic_enemy_run_speed, vidcomic_enemy_run_speed, 1000.0f, 0.0f, vidcomic_enemy_run_braking, 0);
        if (vidcomic_enemy_sees_hero(moby) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 4);
        }
        if (vidcomic_enemy_is_facing(moby, hero_position) == 0 || point_in_cuboid(hero_position, vars->w1B0, 0) == 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 8);
        }
        if (vidcomic_enemy_left_area((u8 *)moby, vidcomic_enemy_sight_range) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 5);
        }
        if (vec_distance(moby->pos, vars->v180) < vidcomic_enemy_goal_reach_distance) {
            vidcomic_enemy_enter_state((u8 *)moby, 8);
        }
        break;
    case 7:
        moby_state_entered(moby);
        vidcomic_move_with_gravity(moby, moby->pos, vars->v160, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        if (moby->b60 & 2) {
            vidcomic_enemy_resume_behavior((u8 *)moby);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            vidcomic_enemy_reset_turn_rate(moby);
            if (vec_distance(moby->pos, vars->v180) < vidcomic_enemy_goal_reach_distance) {
                vidcomic_enemy_switch_patrol_end((u8 *)moby);
            }
            vars->w1CC = 0;
        }
        vars->w1CC++;
        if (vidcomic_enemy_is_facing(moby, vars->v180) == 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 12);
            break;
        }
        moby->f48 = vidcomic_enemy_gait_anim_speed * vec_length(vars->v160) / vidcomic_enemy_walk_speed;
        ((Fn5818_003A4410)vidcomic_enemy_run_to_target)(moby, vars->v180, 0, vidcomic_enemy_goal_reach_distance, vidcomic_enemy_walk_speed, vidcomic_enemy_walk_accel_l31, vidcomic_enemy_walk_decel_l31);
        vidcomic_move_with_gravity(moby, moby->pos, vars->v160, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, vidcomic_enemy_walk_speed, vidcomic_enemy_walk_speed, 1000.0f, 0.0f, vidcomic_enemy_walk_braking_l31, 0);
        if (vidcomic_enemy_sees_hero(moby) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 3);
        }
        if (vidcomic_enemy_is_facing(moby, hero_position) != 0 && point_in_cuboid(hero_position, vars->w1B0, 0) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 6);
        }
        vars->f138 = vidcomic_enemy_sway_angle * fast_sin((f32)(vars->w1CC % vidcomic_enemy_sway_period) * 6.2831855f / (f32)vidcomic_enemy_sway_period);
        if (vidcomic_enemy_left_area((u8 *)moby, vidcomic_enemy_sight_range) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 5);
        }
        if (vec_distance(moby->pos, vars->v180) < vidcomic_enemy_goal_reach_distance) {
            vidcomic_enemy_enter_state((u8 *)moby, 8);
        }
        break;
    case 9:
        moby_state_entered(moby);
        if (vidcomic_enemy_sees_hero(moby) != 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 3);
        }
        vidcomic_move_with_gravity(moby, moby->pos, vars->v160, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        if (!(moby->b60 & 2)) {
            break;
        }
        if (vidcomic_enemy_idle_anim_threshold < rand_range(0.0f, 1.0f)) {
            if (moby->b43 == 0) {
                break;
            }
            moby_anim_blend(moby, 0, 0, vidcomic_enemy_blend_ticks);
        } else {
            if (moby->b43 == 1) {
                break;
            }
            moby_anim_blend(moby, 1, 0, vidcomic_enemy_blend_ticks);
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            vidcomic_move_with_gravity(moby, moby->pos, vars->v160, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 0.0f, vidcomic_enemy_hit_braking, 0);
        }
        vidcomic_move_with_gravity(moby, moby->pos, vars->v160, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 0.0f, vidcomic_enemy_hit_braking, 0);
        if (moby->b60 & 2) {
            vidcomic_enemy_resume_behavior((u8 *)moby);
        }
        break;
    case 11:
        moby_state_entered(moby);
        vidcomic_move_with_gravity(moby, moby->pos, vars->v160, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        if (!(moby->b60 & 2)) {
            break;
        }
        if (vars->w1C8 == 1 && point_in_cuboid(hero_position, vars->w1B0, 0) == 0) {
            vidcomic_enemy_enter_state((u8 *)moby, 7);
            break;
        }
        vidcomic_enemy_resume_behavior((u8 *)moby);
        break;
    /* Turn round to face the target. */
    case 12: {
        f32 turn_left;
        f32 max_speed;
        f32 speed_ratio;
        f32 alignment;

        if (moby_state_entered(moby) != 0) {
            vars->f1D0 = side_heading_to(moby, vars->v180);
            vars->v160[0] = 0.0f;
        }
        turn_left = angle_sub(vars->f1D0, moby->fF8);
        if (vidcomic_enemy_facing_tolerance_l31 < fabs_asm(turn_left)) {
            angle_approach(&moby->fF8, vars->a1C4, vars->f1D0 == 0.0f ? 1 : -1, vars->f1D0, vidcomic_enemy_turn_accel, vidcomic_enemy_turn_decel, vidcomic_enemy_turn_rate_max);
            if (turn_left > 2.0943952f) {
                turn_left = 2.0943952f;
            } else if (turn_left < -2.0943952f) {
                turn_left = -2.0943952f;
            }
            vars->fB8 = turn_left * 0.5f;
            vars->f138 = turn_left * 0.4f;
        } else {
            vidcomic_enemy_resume_behavior((u8 *)moby);
        }
        if (vars->w1C8 == 0) {
            max_speed = vidcomic_enemy_run_speed;
        } else {
            max_speed = vidcomic_enemy_walk_speed;
        }
        speed_ratio = vec_length(vars->v160) / max_speed;
        alignment = fast_cos(angle_wrap_front(turn_left));
        if (alignment < 0.0f) {
            alignment = 0.0f;
        }
        moby->f48 = lerp(speed_ratio, vidcomic_enemy_turn_anim_speed, fabs_asm(turn_left) / 2.0943952f);
        max_speed = max_speed * fabs_asm(alignment);
        ((Fn5818_003A4410)vidcomic_enemy_run_to_target)(moby, vars->v180, 0, vidcomic_enemy_goal_reach_distance, vidcomic_enemy_walk_speed, vidcomic_enemy_walk_accel_l31, vidcomic_enemy_walk_decel_l31);
        if (max_speed < vars->v160[0]) {
            vars->v160[0] = max_speed;
        } else if (vars->v160[0] < -max_speed) {
            vars->v160[0] = -max_speed;
        }
        vidcomic_move_with_gravity(moby, moby->pos, vars->v160, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, max_speed, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        break;
    }
    case 13:
        moby_state_entered(moby);
        if (moby_is_triggered(moby) != 0 || point_in_cuboid(hero_position, vars->w1B8, 0) != 0) {
            vidcomic_enemy_resume_behavior((u8 *)moby);
        }
        vidcomic_move_with_gravity(moby, moby->pos, vars->v160, vidcomic_enemy_gravity_l31, vidcomic_enemy_body_radius, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        break;
    }
    joint_layer_drive(moby, vars->a50, 1, vidcomic_enemy_joint1_gain, vidcomic_enemy_joint1_damping);
    joint_layer_drive(moby, vars->aD0, 2, vidcomic_enemy_joint2_gain, vidcomic_enemy_joint2_damping);
}
/* localdecomp:end func_L31_003A4410 */
