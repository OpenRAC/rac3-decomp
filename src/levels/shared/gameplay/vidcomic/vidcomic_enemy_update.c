#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_enemy_update.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} Vec_00349D18;
typedef struct {
    u8 pad[0x68];
    Vec_00349D18 *w68;
} Obj_00349D18;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003480E0;
typedef struct {
    u8 pad0[0x44];
    u8 b44;
    u8 pad45[0x4B];
    V4_003480E0 move;
    u8 padA0[0x10];
    f32 fB0;
    f32 fB4;
    s32 fB8;
    s32 fBC;
    s32 fC0;
    f32 fC4;
    u8 fC8[4];
} VidcomicEnemyVars;
typedef struct {
    u8 pad0[0x10];
    V4_003480E0 pos;
    u8 state;
    u8 pad21[0x22];
    u8 b43;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x14];
    u8 flags;
    u8 pad61[7];
    VidcomicEnemyVars *vars;
    u8 pad6C[0x28];
    u8 b94;
    u8 pad95;
    u16 h96;
    s32 f98;
    u8 pad9C[0x24];
    u8 fC0[0x30];
    u8 fF0[8];
    f32 fF8;
} VidcomicEnemyMoby;

/* localdecomp:start func_L31_003480E0 */
#include "vu0.h"
/* Vidcomic 1 actor state machine (levels 31 and 36). States 6 and 8 read the hero's x as a float (`hero_position_x`, another
 * spelling of `hero_position`) while `vidcomic_target_on_level` gets the position vector: two symbols, so gcse does not share one
 * %hi register across those states (retail rebuilds it there; s0 holds it in states 4, 7 and 9). */


extern f32 hero_position[];
extern f32 hero_position_x[];
extern s32 vidcomic_enemy_anim_blend_frames;
__asm__(".extern D_L31_001DCFFC, 4");
extern f32 vidcomic_enemy_walk_anim_speed;
__asm__(".extern D_L31_001DD000, 4");
extern f32 vidcomic_enemy_standoff_x;
__asm__(".extern D_L31_001DD004, 4");
extern f32 vidcomic_enemy_attack_hit_frame;
__asm__(".extern D_L31_001DD00C, 4");
extern f32 vidcomic_enemy_attack_range_x;
__asm__(".extern D_L31_001DD014, 4");
extern f32 vidcomic_target_height_margin;
__asm__(".extern D_L31_001DD018, 4");
extern f32 vidcomic_enemy_hurt_braking;
__asm__(".extern D_L31_001DD024, 4");
extern f32 vidcomic_enemy_death_braking;
__asm__(".extern D_L31_001DD030, 4");
extern f32 vidcomic_enemy_facing_tolerance;
__asm__(".extern D_L31_001DD03C, 4");
extern f32 vidcomic_enemy_decide_frame;
__asm__(".extern D_L31_001DD040, 4");
extern f32 vidcomic_enemy_gravity;
__asm__(".extern D_L31_001DD044, 4");
extern f32 vidcomic_enemy_walk_braking;
__asm__(".extern D_L31_001DD068, 4");
extern f32 vidcomic_enemy_walk_accel;
__asm__(".extern D_L31_001DD078, 4");
extern f32 vidcomic_enemy_walk_decel;
__asm__(".extern D_L31_001DD07C, 4");
extern f32 vidcomic_enemy_walk_speed_max;
__asm__(".extern D_L31_001DD080, 4");
extern f32 vidcomic_enemy_air_speed_max;
__asm__(".extern D_L31_001DD084, 4");
extern f32 vidcomic_enemy_fall_speed_max;
__asm__(".extern D_L31_001DD088, 4");
extern f32 vidcomic_enemy_walk_anim_min_speed;
__asm__(".extern D_L31_001DD08C, 4");

extern void vidcomic_enemy_init();
extern void vidcomic_l31_enemy_set_state(void *, s32);
extern void vidcomic_enemy_upkeep();
extern s32 moby_state_entered(void *);
extern void moby_play_sound(s32, s32, void *);
extern void vidcomic_move_with_gravity(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern s32 anim_frame_reached(void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_ball_damage(void *, void *, s32, s32, s32, s32, f32, f32);
extern void moby_spawn_death_copy(void *, s32);
extern void light_release(void *);
extern void moby_remove(void *);
extern s32 vidcomic_snap_to_ground(void *, void *, s32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern s32 vidcomic_is_facing_hero(void *, f32, f32, f32);
extern s32 vidcomic_target_on_level(void *, void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern f32 vidcomic_enemy_patrol_x(void *);
extern f32 vidcomic_enemy_goal_x(void *);
extern void vidcomic_steer_towards_x(void *, f32, f32, f32, f32, f32, void *);
extern s32 hero_in_front_within(void *, f32, f32);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);

/* State machine of a vid-comic enemy: it sleeps until triggered, falls and lands, waits, turns,
   patrols within its cuboid, chases the hero along x, attacks, reacts to hits and dies. */
void vidcomic_enemy_update(VidcomicEnemyMoby *moby) {
    VidcomicEnemyVars *vars = moby->vars;

    if (moby->state == 0) {
        vidcomic_enemy_init(moby);
        vidcomic_l31_enemy_set_state(moby, vars->fB8 ? 0xA : 3);
    }
    vidcomic_enemy_upkeep(moby);
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby)) {
            moby_play_sound(0, 0, moby);
        }
        if (moby->flags & 2) {
            vidcomic_l31_enemy_set_state(moby, 8);
        }
        vidcomic_move_with_gravity(moby, &moby->pos, &vars->move, vidcomic_enemy_gravity, vars->fB4, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 1.0f, 0.0f, 1);
        if (anim_frame_reached(moby, vidcomic_enemy_attack_hit_frame)) {
            V4_003480E0 d;
            vec_sub_ba(&d, hero_position, &moby->pos);
            vec_set_length(&d, &d, 1.0f);
            vidcomic_ball_damage(moby, &d, 1, 2, 0, 0, (f32)vars->b44, vars->fC4);
        }
        break;
    case 0x42:
        if (moby_state_entered(moby)) {
            moby_spawn_death_copy(moby, -1);
            light_release(vars->fC8);
            moby_remove(moby);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            moby->f98 = 0;
            vidcomic_move_with_gravity(moby, &moby->pos, &vars->move, vidcomic_enemy_gravity, vars->fB4, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 0.0f, vidcomic_enemy_death_braking, 1);
        }
        vidcomic_move_with_gravity(moby, &moby->pos, &vars->move, vidcomic_enemy_gravity, vars->fB4, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 0.0f, vidcomic_enemy_death_braking, 1);
        if (moby->flags & 2) {
            vidcomic_l31_enemy_set_state(moby, 0x42);
        }
        break;
    case 3:
        moby_state_entered(moby);
        vidcomic_move_with_gravity(moby, &moby->pos, &vars->move, vidcomic_enemy_gravity, vars->fB4, vidcomic_enemy_walk_speed_max, vidcomic_enemy_air_speed_max, vidcomic_enemy_fall_speed_max, 0.0f, vidcomic_enemy_walk_braking, 1);
        if (vidcomic_snap_to_ground(moby, &moby->pos, 1, vars->fB4)) {
            vidcomic_l31_enemy_set_state(moby, 7);
        }
        break;
    case 4:
        moby_state_entered(moby);
        vidcomic_move_with_gravity(moby, &moby->pos, &vars->move, vidcomic_enemy_gravity, vars->fB4, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 1.0f, 0.0f, 1);
        if ((moby->flags & 2) && moby->b43 == 7) {
            moby_anim_blend(moby, 1, 0, 1);
            moby->h96 = 0;
        }
        if (moby->b43 == 1 && moby->h96 == 1) {
            moby->fF8 = angle_add(moby->fF8, 3.1415927f);
            mat3_from_euler_vu0(moby->fC0, moby->fF0);
        }
        if (anim_frame_reached(moby, vidcomic_enemy_decide_frame) && moby->b43 == 1) {
            if (vidcomic_is_facing_hero(moby, 3.1415927f, 0.0f, vidcomic_enemy_facing_tolerance) && vidcomic_target_on_level(moby, hero_position)) {
                vidcomic_l31_enemy_set_state(moby, 8);
            } else if (vidcomic_target_on_level(moby, hero_position)) {
                vidcomic_l31_enemy_set_state(moby, 4);
            } else if (point_in_cuboid(&moby->pos, vars->fC0, 0)) {
                vidcomic_l31_enemy_set_state(moby, 6);
            } else {
                vidcomic_l31_enemy_set_state(moby, 5);
            }
        }
        break;
    case 5:
        moby_state_entered(moby);
        vidcomic_move_with_gravity(moby, &moby->pos, &vars->move, vidcomic_enemy_gravity, vars->fB4, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 1.0f, 0.0f, 1);
        if (vidcomic_is_facing_hero(moby, 3.1415927f, 0.0f, vidcomic_enemy_facing_tolerance) && vidcomic_target_on_level(moby, hero_position)) {
            vidcomic_l31_enemy_set_state(moby, 8);
        }
        if (moby->flags & 2) {
            vidcomic_l31_enemy_set_state(moby, 4);
        }
        break;
    /* Patrol: walk towards a target x, picking a new one on each entry. */
    case 6: {
        f32 a;
        if (moby_state_entered(moby)) {
            f32 b;
            if (moby->b94 == 8) {
                b = hero_position_x[0];
            } else {
                b = vidcomic_enemy_patrol_x(moby);
            }
            vars->fB0 = b;
        }
        moby->f48 = vidcomic_enemy_walk_anim_speed * fabs_asm(vars->move.x) / vidcomic_enemy_walk_speed_max;
        if (!point_in_cuboid(&moby->pos, vars->fC0, 0)) {
            vidcomic_l31_enemy_set_state(moby, 5);
        }
        if (!vidcomic_snap_to_ground(moby, &moby->pos, 1, vars->fB4)) {
            vidcomic_l31_enemy_set_state(moby, 3);
        }
        a = vidcomic_enemy_goal_x(moby);
        vidcomic_steer_towards_x(moby, a, vidcomic_enemy_standoff_x, vidcomic_enemy_walk_speed_max, vidcomic_enemy_walk_accel, vidcomic_enemy_walk_decel, &vars->move);
        vidcomic_move_with_gravity(moby, &moby->pos, &vars->move, vidcomic_enemy_gravity, vars->fB4, vidcomic_enemy_walk_speed_max, vidcomic_enemy_air_speed_max, vidcomic_enemy_fall_speed_max, 0.0f, vidcomic_enemy_walk_braking, 1);
        if (fabs_asm(vars->move.x) < vidcomic_enemy_walk_anim_min_speed && moby->b43 == 6 && a != vars->fB0) {
            moby_anim_blend(moby, 1, 0, (vidcomic_enemy_anim_blend_frames * 5 + 2) / 6);
        }
        if (vidcomic_enemy_walk_anim_min_speed <= fabs_asm(vars->move.x) && moby->b43 != 6) {
            moby_anim_blend(moby, 6, 0, (vidcomic_enemy_anim_blend_frames * 5 + 2) / 6);
        }
        if (moby->b43 != 6) {
            moby->f48 = 1.0f;
        }
        if (vidcomic_target_on_level(moby, hero_position)) {
            if (vidcomic_is_facing_hero(moby, 3.1415927f, 0.0f, vidcomic_enemy_facing_tolerance)) {
                vidcomic_l31_enemy_set_state(moby, 8);
            } else {
                vidcomic_l31_enemy_set_state(moby, 4);
            }
        }
        if (fabs_asm(vars->fB0 - moby->pos.x) < vidcomic_enemy_standoff_x) {
            vidcomic_l31_enemy_set_state(moby, 4);
        }
        break;
    }
    case 7:
        moby_state_entered(moby);
        if (!vidcomic_snap_to_ground(moby, &moby->pos, 1, vars->fB4)) {
            vidcomic_l31_enemy_set_state(moby, 3);
        }
        if (moby->flags & 2) {
            if (vidcomic_is_facing_hero(moby, 3.1415927f, 0.0f, vidcomic_enemy_facing_tolerance) && vidcomic_target_on_level(moby, hero_position)) {
                vidcomic_l31_enemy_set_state(moby, 8);
            } else if (!vidcomic_target_on_level(moby, hero_position)) {
                vidcomic_l31_enemy_set_state(moby, 6);
            } else {
                vidcomic_l31_enemy_set_state(moby, 4);
            }
        }
        break;
    case 8: {
        f32 a;
        moby_state_entered(moby);
        a = vidcomic_enemy_goal_x(moby);
        vidcomic_steer_towards_x(moby, a, vidcomic_enemy_standoff_x, vidcomic_enemy_walk_speed_max, vidcomic_enemy_walk_accel, vidcomic_enemy_walk_decel, &vars->move);
        vidcomic_move_with_gravity(moby, &moby->pos, &vars->move, vidcomic_enemy_gravity, vars->fB4, vidcomic_enemy_walk_speed_max, vidcomic_enemy_air_speed_max, vidcomic_enemy_fall_speed_max, 0.0f, vidcomic_enemy_walk_braking, 1);
        moby->f48 = vidcomic_enemy_walk_anim_speed * fabs_asm(vars->move.x) / vidcomic_enemy_walk_speed_max;
        if (fabs_asm(vars->move.x) < vidcomic_enemy_walk_anim_min_speed && moby->b43 == 6 && a != hero_position_x[0]) {
            moby_anim_blend(moby, 1, 0, (vidcomic_enemy_anim_blend_frames * 5 + 2) / 6);
        }
        if (vidcomic_enemy_walk_anim_min_speed <= fabs_asm(vars->move.x) && moby->b43 != 6) {
            moby_anim_blend(moby, 6, 0, (vidcomic_enemy_anim_blend_frames * 5 + 2) / 6);
        }
        if (moby->b43 != 6) {
            moby->f48 = 1.0f;
        }
        if (!vidcomic_is_facing_hero(moby, 3.1415927f, 0.0f, vidcomic_enemy_facing_tolerance)) {
            vidcomic_l31_enemy_set_state(moby, 4);
        }
        if (!vidcomic_target_on_level(moby, hero_position)) {
            vidcomic_l31_enemy_set_state(moby, 6);
        }
        if (hero_in_front_within(moby, vidcomic_enemy_attack_range_x, vidcomic_target_height_margin)) {
            vidcomic_l31_enemy_set_state(moby, 1);
        }
        if (!vidcomic_snap_to_ground(moby, &moby->pos, 1, vars->fB4)) {
            vidcomic_l31_enemy_set_state(moby, 3);
        }
        break;
    }
    case 9:
        if (moby_state_entered(moby)) {
            vidcomic_move_with_gravity(moby, &moby->pos, &vars->move, vidcomic_enemy_gravity, vars->fB4, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 0.0f, vidcomic_enemy_hurt_braking, 1);
        }
        vidcomic_move_with_gravity(moby, &moby->pos, &vars->move, vidcomic_enemy_gravity, vars->fB4, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 0.0f, vidcomic_enemy_hurt_braking, 1);
        if (moby->flags & 2) {
            if (vidcomic_is_facing_hero(moby, 3.1415927f, 0.0f, vidcomic_enemy_facing_tolerance) && vidcomic_target_on_level(moby, hero_position)) {
                vidcomic_l31_enemy_set_state(moby, 8);
            } else if (!vidcomic_target_on_level(moby, hero_position)) {
                vidcomic_l31_enemy_set_state(moby, 6);
            } else {
                vidcomic_l31_enemy_set_state(moby, 4);
            }
        }
        break;
    case 10:
        moby_state_entered(moby);
        if (moby_is_triggered(moby) || point_in_shape_group(hero_position, vars->fBC)) {
            vidcomic_l31_enemy_set_state(moby, 8);
        }
        vidcomic_move_with_gravity(moby, &moby->pos, &vars->move, vidcomic_enemy_gravity, vars->fB4, 0.0f, 0.0f, vidcomic_enemy_fall_speed_max, 1.0f, 0.0f, 1);
        break;
    }
}
/* localdecomp:end func_L31_003480E0 */

/* localdecomp:start func_L31_00348BD8 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00348BD8;

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    u8 pad34[0x70 - 0x34];
    u8 f70[7];
    u8 f77;
    u8 pad78[0x90 - 0x78];
    V4_00348BD8 f90;
    u8 padA0[4];
    s32 fA4;
    u8 padA8[0xC8 - 0xA8];
    u8 fC8[4];
    s32 fCC;
} VidcomicEnemyUpkeepVars;

typedef struct {
    u8 pad0[0xAA];
    s16 fAA;
} C_00348BD8;

typedef struct {
    u8 pad0[0x10];
    V4_00348BD8 f10;
    C_00348BD8 *f20;
    u8 pad24[0x2C - 0x24];
    f32 f2C;
} VidcomicEnemyHit;

typedef struct {
    u8 pad0[0x14];
    f32 f14;
    f32 f18;
    u8 pad1C[4];
    u8 f20;
    u8 pad21[0x68 - 0x21];
    VidcomicEnemyUpkeepVars *f68;
    u8 pad6C[0x94 - 0x6C];
    u8 f94;
    u8 pad95;
    u16 f96;
    u8 pad98[0xA8 - 0x98];
    u8 fA8;
} VidcomicEnemyUpkeepMoby;

extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern void moby_point_position(void *, s32, void *);
extern f32 fast_cos(f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 lerp(f32, f32, f32);
extern void vidcomic_light_update(void *, void *, s32, f32, f32);
extern void *damage_queue_get(void *, u32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_l31_enemy_set_state(void *, s32);
extern void vidcomic_push_hero_out(void *, f32, f32);

extern s32 vidcomic_spawner_frame_counter;
extern s32 vidcomic_enemy_glow_color_period;
extern s32 vidcomic_enemy_glow_color_a;
extern s32 vidcomic_enemy_glow_color_b;
extern s32 vidcomic_enemy_glow_size_period;
extern f32 vidcomic_enemy_glow_size_from;
extern f32 vidcomic_enemy_glow_size_to;
extern s32 vidcomic_enemy_glow_off_last_frame;
extern s32 vidcomic_enemy_glow_off_first_frame;
extern f32 vidcomic_enemy_death_knockback;
extern f32 vidcomic_enemy_hurt_knockback;
extern f32 vidcomic_enemy_push_height;
extern f32 vidcomic_enemy_push_width;
typedef struct {
    u8 pad0[0x84];
    f32 f84;
    u8 pad88[0x25C0 - 0x88];
    C_00348BD8 *f25C0;
} VidcomicEnemyHeroView;
extern VidcomicEnemyHeroView hero;
__asm__(".extern D_L31_001DD050, 4");
__asm__(".extern D_L31_001DD048, 4");
__asm__(".extern D_L31_001DD04C, 4");
__asm__(".extern D_L31_001DD064, 4");
__asm__(".extern D_L31_001DD05C, 4");
__asm__(".extern D_L31_001DD060, 4");
__asm__(".extern D_L31_001DD054, 4");
__asm__(".extern D_L31_001DD058, 4");
__asm__(".extern D_L31_001DD02C, 4");
__asm__(".extern D_L31_001DD020, 4");
__asm__(".extern D_L31_001DD074, 4");
__asm__(".extern D_L31_001DD070, 4");

/* Per-frame upkeep of a vid-comic enemy: hit flash and glow light, damage handling with
   knockback (state 2 when health runs out, else 9), keeping it on the hero's plane and pushing
   the hero out of its body. */
void vidcomic_enemy_upkeep(VidcomicEnemyUpkeepMoby *moby) {
    VidcomicEnemyUpkeepVars *vars = moby->f68;
    VidcomicEnemyHit *hit;
    V4_00348BD8 knockback;
    V4_00348BD8 light_pos;
    V4_00348BD8 body_pos;
    f32 light_size;

    timer_tick(&vars->fA4);
    moby_colour_pulse_update(moby, vars->f70);
    moby_point_position(moby, 1, &light_pos);
    vars->fCC = colour_lerp(vidcomic_enemy_glow_color_a, vidcomic_enemy_glow_color_b,
        fast_cos((f32)(vidcomic_spawner_frame_counter % vidcomic_enemy_glow_color_period) / (f32)vidcomic_enemy_glow_color_period * 6.2831855f) * 0.5f + 0.5f);
    light_size = lerp(vidcomic_enemy_glow_size_from, vidcomic_enemy_glow_size_to,
        fast_cos((f32)(vidcomic_spawner_frame_counter % vidcomic_enemy_glow_size_period) / (f32)vidcomic_enemy_glow_size_period * 6.2831855f) * 0.5f + 0.5f);
    if (moby->f20 != 0x42) {
        if (moby->f94 != 4 || vidcomic_enemy_glow_off_last_frame < moby->f96 || moby->f96 < vidcomic_enemy_glow_off_first_frame) {
            vidcomic_light_update(&light_pos, vars->fC8, vars->fCC, light_size, 0.0f);
        }
    }
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby->fA8 = 0xFF;
        if (0.0f < hit->f2C && hit->f20->fAA != 0x1644 && moby->f20 != 0x42 && moby->f20 != 2 && vars->fA4 <= 0) {
            vars->f77 = 0xFF;
            vars->f30 = 0.0f;
            vars->fA4 = 0xC;
            moby_hit_flash_start_front(moby, vars->f70);
            moby_play_sound(5, 0, moby);
            if (vars->f30 <= 0.0f) {
                if (hit->f20 == hero.f25C0) {
                    vec_set_length(&knockback, &hit->f10, vidcomic_enemy_death_knockback);
                    __asm__ __volatile__(
                        "lqc2 $vf1, 0x90(%0)\n"
                        "lqc2 $vf2, 0(%1)\n"
                        "vadd.xyz $vf1, $vf1, $vf2\n"
                        "sqc2 $vf1, 0x90(%0)\n"
                        : : "r"(vars), "r"(&knockback) : "memory");
                }
                vidcomic_l31_enemy_set_state(moby, 2);
            } else {
                if (hit->f20 == hero.f25C0) {
                    vec_set_length(&knockback, &hit->f10, vidcomic_enemy_hurt_knockback);
                    __asm__ __volatile__(
                        "lqc2 $vf1, 0x90(%0)\n"
                        "lqc2 $vf2, 0(%1)\n"
                        "vadd.xyz $vf1, $vf1, $vf2\n"
                        "sqc2 $vf1, 0x90(%0)\n"
                        : : "r"(vars), "r"(&knockback) : "memory");
                }
                vidcomic_l31_enemy_set_state(moby, 9);
            }
        }
    }
    moby->f14 = hero.f84;
    if (moby->f96 <= 0xFFFE) {
        moby->f96++;
    }
    moby_point_position(moby, 4, &body_pos);
    body_pos.z = moby->f18;
    if (moby->f20 != 0x42 && moby->f20 != 2) {
        vidcomic_push_hero_out(&body_pos, vidcomic_enemy_push_height, vidcomic_enemy_push_width);
    }
}
/* localdecomp:end func_L31_00348BD8 */

/* localdecomp:start func_L31_00348EE8 */
typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} VidcomicEnemyClass;

typedef struct {
    u8 pad0[0x30];
    f32 unk30;
    s16 unk34;
    u8 pad36[0x44 - 0x36];
    u8 unk44;
    u8 pad45[0x7C - 0x45];
    s16 unk7C;
    s16 unk7E;
    u8 unk80[0xB4 - 0x80];
    f32 unkB4;
    u8 padB8[0xC4 - 0xB8];
    f32 unkC4;
    s32 unkC8;
    s32 unkCC;
} VidcomicEnemyInitVars;

typedef struct {
    u8 pad0[0x24];
    VidcomicEnemyClass *cls;
    u8 pad28[0x2C - 0x28];
    f32 scale;
    u8 pad30[0x68 - 0x30];
    VidcomicEnemyInitVars *vars;
} VidcomicEnemyInitMoby;

__asm__(".extern D_L31_001DD06C, 4");
__asm__(".extern D_L31_001DD010, 4");
__asm__(".extern D_L31_001DD048, 4");
extern f32 vidcomic_enemy_body_radius_base;
extern f32 vidcomic_enemy_attack_radius_base;
extern s32 vidcomic_enemy_glow_color_a;
extern void vidcomic_motion_reset(void *, void *);

/* Initialises a vid-comic enemy's variables: default health 2 and damage 1, the motion record,
   and reach values scaled by the moby's size. */
void vidcomic_enemy_init(VidcomicEnemyInitMoby *moby) {
    VidcomicEnemyInitVars *vars = moby->vars;

    if (vars->unk34 <= 0.0f) {
        vars->unk34 = 2;
    }
    vars->unk30 = vars->unk34;
    if (vars->unk44 <= 0.0f) {
        vars->unk44 = 1;
    }
    vars->unk7C = 4;
    vars->unk7E = 15;
    vidcomic_motion_reset(moby, vars->unk80);
    vars->unkB4 = vidcomic_enemy_body_radius_base * moby->scale / moby->cls->unk24;
    vars->unkC4 = vidcomic_enemy_attack_radius_base * moby->scale / moby->cls->unk24;
    vars->unkC8 = -1;
    vars->unkCC = vidcomic_enemy_glow_color_a;
}
/* localdecomp:end func_L31_00348EE8 */
