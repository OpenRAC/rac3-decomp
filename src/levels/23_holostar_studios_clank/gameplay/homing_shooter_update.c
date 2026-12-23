#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    f32 m[4][4];
    s32 c40, c44, c48, c4C;
    s32 x50, x54, x58;
    f32 x5C, x60;
    s32 x64;
    f32 x68, x6C;
    long x70, x78, x80, x88;
    V4 r[4];
} ShooterMarkQuad;
typedef struct { s32 cooldown; f32 yaw_speed; u8 pad8[8]; u128_t home_position; } StraightShooterVars;

/* localdecomp:start func_L23_003AAA58 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero;
extern f32 dist2_xy(void *, void *);
extern void moby_set_state(void *, s32, s32);
void homing_shooter_check_destroy(u8 *self);
void homing_shooter_init(u8 *a0);
void homing_shooter_fire(u8 *self);
void homing_shooter_explode(u8 *a0);
extern s32 frame_counter;
__asm__(".extern D_L23_001DEC40, 16");
extern struct Moby *coll_hit_moby[];
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void walker_step_in_place();
extern f32 fast_atan2(f32, f32);
extern void angle_approach(void *a0, f32 f12, f32 f13, f32 f14, f32 f15, void *a1, s32 a2);
extern f32 angle_between(f32, f32);
extern s32 moby_state_entered(u8 *);
extern void draw_callback3_add(void *, u8 *);
extern s32 timer_tick(void *);
void homing_shooter_mark_draw(u8 *self);

/* Update of a stationary enemy that fires homing shots: it waits until it has a clear line to
   the hero, turns to face him, fires, and pauses before aiming again. When it is destroyed it
   only queues its mark on the ground. */
void homing_shooter_update(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4 eye;
    f32 direction;
    u8 *position;

    if (moby[0x20] != 4)
        homing_shooter_check_destroy(moby);
    switch (moby[0x20]) {
    case 0:
        homing_shooter_init(moby);
        break;
    case 1:
        if ((frame_counter & 0xF) == (((s32)moby >> 8) & 0xF) &&
            dist2_xy(moby + 0x10, &hero.pos) < 800.0f) {
            eye = *(V4 *)(moby + 0x10);
            eye.z += 1.5f;
            if (coll_line(&eye, &hero.pickup_point, 0, moby, 0) == 0 || coll_hit_moby[0] == hero.body_moby)
                moby_set_state(moby, 2, -1);
        }
        walker_step_in_place(moby);
        break;
    case 2:
        direction = fast_atan2(hero.pos.x - *(f32 *)(moby + 0x10), hero.pos.y - *(f32 *)(moby + 0x14));
        angle_approach(moby + 0xF8, direction, 0.0025132743f, 0.0025132743f, 0.12566371f, pvars + 4, 0);
        *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x10);
        if (dist2_xy(moby + 0x10, &hero.pos) > 800.0f)
            moby_set_state(moby, 1, -1);
        if (angle_between(*(f32 *)(moby + 0xF8), direction) < 0.08726646f) {
            if (fabs_asm(*(f32 *)(pvars + 4)) < 0.00087266468f) {
                *(f32 *)(pvars + 4) = 0.0f;
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0)
            homing_shooter_fire(moby);
        position = moby + 0x10;
        *(u128_t *)position = *(u128_t *)(pvars + 0x10);
        if (*(s32 *)pvars <= 0) {
            if (coll_line(position, hero.pad_A0 + 0x30, 0, moby, 0) != 0 && coll_hit_moby[0] != hero.body_moby)
                moby_set_state(moby, 1, -1);
            else
                moby_set_state(moby, 2, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            homing_shooter_explode(moby);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) |= 0x41;
        }
        draw_callback3_add(homing_shooter_mark_draw, moby);
        return;
    }
    /* +0x96 counts the moby's age; the timer at pvars+0 is the pause between shots. */
    *(u16 *)(moby + 0x96) += 1;
    timer_tick(pvars);
}
/* localdecomp:end func_L23_003AAA58 */

/* localdecomp:start func_L23_003AAD58 */
#include "vu0.h"
#include "structs/hero.h"
extern u8 camera_transform_holostar[];
extern struct Hero hero;
extern u8 *holostar_boss_moby;
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void enemy_roster_add(void *, s32);
extern f32 dist2_xy(void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Damage and proximity check of the homing shooter: it is destroyed when the hero or the moby in
   `holostar_boss_moby` comes within 4 units at about its height, or when hits use up its health at
   pvars+8. */
void homing_shooter_check_destroy(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;

    if (moby[0x31] != 0 && vec_distance_squared(camera_transform_holostar, moby + 0x10) < 1024.0f) {
        moby_ground_probe(moby);
        moby[0x6F] = 0x1E;
    }
    if (moby[0x20] == 0)
        return;
    enemy_roster_add(moby, 3);
    if ((fabs_asm(*(f32 *)(moby + 0x18) - hero.pos.z) < 1.0f &&
         dist2_xy(moby + 0x10, &hero.pos) < 16.0f) ||
        (fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(holostar_boss_moby + 0x18)) < 1.0f &&
         dist2_xy(moby + 0x10, holostar_boss_moby + 0x10) < 16.0f)) {
        moby_set_state(moby, 4, -1);
    }
    hit = (u8 *)damage_queue_get(moby, -1, 0);
    if (hit != 0) {
        *(f32 *)(pvars + 8) -= *(f32 *)(hit + 0x2C);
        if (*(f32 *)(pvars + 8) <= 0.0f)
            moby_set_state(moby, 4, -1);
    }
}
/* localdecomp:end func_L23_003AAD58 */

/* localdecomp:start func_L23_003AAED8 */
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);

/* Sets up the homing shooter: drops it to the ground, gives it 40 health, clears its timers,
   saves its position and moves to state 1. */
void homing_shooter_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(u16 *)(moby + 0x34) |= 0x10;
    *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
    *(f32 *)(pvars + 8) = 40.0f;
    *(s32 *)(pvars + 0) = 0;
    *(s32 *)(pvars + 4) = 0;
    *(u128_t *)(pvars + 0x10) = *(u128_t *)(moby + 0x10);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L23_003AAED8 */

/* localdecomp:start func_L23_003AAF58 */
#include "vu0.h"
__asm__(".extern D_L23_001DE1D0, 4");
extern s32 homing_shooter_fire_cooldown;
extern s32 hero_moby[];
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern void *holostar_projectile_spawn(void *, void *, void *, s32, s32, s32);

/* Fires a homing projectile at the hero from just above the shooter, along its yaw, and starts
   the pause before the next shot. */
void homing_shooter_fire(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4 position, velocity;

    position.x = fast_cos(*(f32 *)(moby + 0xF8)) * 0.1f;
    position.y = fast_sin(*(f32 *)(moby + 0xF8)) * 0.1f;
    position.z = 1.0f;
    vec_add_ba(&position, &position, moby + 0x10);
    velocity.x = fast_cos(*(f32 *)(moby + 0xF8)) * 0.5f;
    velocity.y = fast_sin(*(f32 *)(moby + 0xF8)) * 0.5f;
    velocity.z = 0.5f;
    vec_set_length(&velocity, &velocity, 0.40000004f);
    holostar_projectile_spawn(moby, &position, &velocity, hero_moby[0], 0x96, 1);
    *(s32 *)pvars = homing_shooter_fire_cooldown;
}
/* localdecomp:end func_L23_003AAF58 */

/* localdecomp:start func_L23_003AB058 */
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);

/* Spawns the shooter's destruction explosion and plays its sound 0. */
void homing_shooter_explode(u8 *moby) {
    explosion_spawn(moby + 16, 1, 4, 20, 2, 10, 20, 4, 2.0f, 0.0f, 0.0f, 0.0f,
                      1, 1, 1, 1, 1, 0, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 1);
    moby_play_sound(0, 0, moby);
}
/* localdecomp:end func_L23_003AB058 */

/* localdecomp:start func_L23_003AB140 */
#include "vu0.h"
extern f32 dist2_xy(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern long fx_tex0(s32);
extern void mat4_from_mat3(void *, void *);
extern void fx_quad_draw(ShooterMarkQuad *, V4 *, s32);
extern u8 camera_transform_holostar[];
extern s32 homing_shooter_mark_textures[2];
extern f32 homing_shooter_mark_half_size;
__asm__(".extern D_L23_001DE1D8, 8");
__asm__(".extern D_L23_001DE1D4, 4");

/* Draw callback: draws a flat quad at the destroyed shooter's position, turned with it and
   fading out between 32 and 40 units from the camera. Probably a scorch mark. */
void homing_shooter_mark_draw(u8 *moby)
{
    ShooterMarkQuad quad;
    f32 distance_sq;
    s32 color;

    distance_sq = dist2_xy(moby + 0x10, camera_transform_holostar);
    if (distance_sq > 1600.0f) {
        return;
    }
    if (distance_sq > 1024.0f) {
        color = colour_lerp(0x50000000, 0, (distance_sq - 1024.0f) / 576.0f);
        quad.c4C = color;
        quad.c48 = color;
        quad.c44 = color;
        quad.c40 = color;
    } else {
        quad.c4C = 0x50000000;
        quad.c48 = 0x50000000;
        quad.c44 = 0x50000000;
        quad.c40 = 0x50000000;
    }
    quad.x78 = fx_tex0(homing_shooter_mark_textures[((s32)moby >> 8) % 2]);
    qzero(quad.m[0]);
    qzero(quad.m[1]);
    qzero(quad.m[2]);
    qzero(quad.m[3]);
    quad.m[0][0] = -homing_shooter_mark_half_size;
    quad.m[1][1] = homing_shooter_mark_half_size;
    quad.x80 = 0xFF9000000379L;
    quad.x70 = 5;
    quad.m[2][1] = -homing_shooter_mark_half_size;
    quad.m[3][0] = homing_shooter_mark_half_size;
    quad.x88 = 0x8000000044L;
    quad.x50 = 0;
    quad.x54 = 0;
    quad.x58 = 0;
    quad.x5C = 1.0f;
    quad.x60 = 1.0f;
    quad.x64 = 0;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    quad.m[0][3] = 1.0f;
    quad.m[1][3] = 1.0f;
    quad.m[2][3] = 1.0f;
    quad.m[3][3] = 1.0f;
    mat4_from_mat3(quad.r, moby + 0xC0);
    quad.r[3] = *(V4 *)(moby + 0x10);
    quad.r[3].w = 1.0f;
    quad.r[3].z += 0.02f;
    fx_quad_draw(&quad, quad.r, 0);
}
/* localdecomp:end func_L23_003AB140 */

/* localdecomp:start func_L23_003AB2F0 */
/* 55 diff: only real difference is case 3's bgtzl (ours) vs bgtz + fallthrough delay slot (retail); everything else is the resulting branch-offset shift */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero;
extern s32 frame_counter;
__asm__(".extern D_L23_001DEC40, 16");
extern struct Moby *coll_hit_moby[];
extern f32 dist2_xy(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 fast_atan2(f32, f32);
extern void angle_approach(void *a0, f32 f12, f32 f13, f32 f14, f32 f15, void *a1, s32 a2);
extern f32 angle_between(f32, f32);
extern s32 moby_state_entered(u8 *);
extern void draw_callback3_add(void *, u8 *);
extern s32 timer_tick(void *);
void straight_shooter_check_destroy(u8 *self);
void straight_shooter_init(u8 *self);
void straight_shooter_fire(u8 *self);
void straight_shooter_explode(u8 *self);
void straight_shooter_mark_draw(u8 *self);

/* Update of a second kind of stationary enemy, the same as `homing_shooter_update` except that it
   holds its saved position while idle and fires shots that do not home. */
void straight_shooter_update(u8 *moby)
{
    StraightShooterVars *pvars = *(StraightShooterVars **)(moby + 0x68);
    V4 eye;
    u8 *position;
    f32 direction;

    if (moby[0x20] != 4)
        straight_shooter_check_destroy(moby);
    switch (moby[0x20]) {
    case 0:
        straight_shooter_init(moby);
        break;
    case 1:
        if ((frame_counter & 0xF) == (((s32)moby >> 8) & 0xF)) {
            if (dist2_xy(moby + 0x10, &hero.pos) < 800.0f) {
                eye = *(V4 *)(moby + 0x10);
                eye.z += 1.5f;
                if (coll_line(&eye, &hero.pickup_point, 0, moby, 0) == 0 ||
                    coll_hit_moby[0] == hero.body_moby)
                    moby_set_state(moby, 2, -1);
            }
        }
        *(u128_t *)(moby + 0x10) = pvars->home_position;
        break;
    case 2:
        direction = fast_atan2(hero.pos.x - *(f32 *)(moby + 0x10), hero.pos.y - *(f32 *)(moby + 0x14));
        angle_approach(moby + 0xF8, direction, 0.0025132743f, 0.0025132743f, 0.12566371f, &pvars->yaw_speed, 0);
        *(u128_t *)(moby + 0x10) = pvars->home_position;
        if (dist2_xy(moby + 0x10, &hero.pos) > 800.0f)
            moby_set_state(moby, 1, -1);
        if (angle_between(*(f32 *)(moby + 0xF8), direction) < 0.08726646f) {
            if (fabs_asm(pvars->yaw_speed) < 0.0008726647f) {
                pvars->yaw_speed = 0.0f;
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0)
            straight_shooter_fire(moby);
        position = moby + 0x10;
        *(u128_t *)position = pvars->home_position;
        if (pvars->cooldown <= 0) {
            if (coll_line(position, hero.pad_A0 + 0x30, 0, moby, 0) != 0 &&
                coll_hit_moby[0] != hero.body_moby)
                moby_set_state(moby, 1, -1);
            else
                moby_set_state(moby, 2, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            straight_shooter_explode(moby);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) |= 0x41;
        }
        draw_callback3_add(straight_shooter_mark_draw, moby);
        return;
    }
    (*(u16 *)(moby + 0x96))++;
    timer_tick(pvars);
}
/* localdecomp:end func_L23_003AB2F0 */

/* localdecomp:start func_L23_003AB5F0 */
/* Damage and proximity check of the straight shooter: it is destroyed when the hero or the moby
   in `holostar_boss_moby` comes within 4 units at about its height, or when hits use up its health at
   pvars+8. */
void straight_shooter_check_destroy(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;

    if (moby[0x31] != 0 && vec_distance_squared(camera_transform_holostar, moby + 0x10) < 1024.0f) {
        moby_ground_probe(moby);
        moby[0x6F] = 0x1E;
    }
    if (moby[0x20] == 0)
        return;
    enemy_roster_add(moby, 3);
    if ((fabs_asm(*(f32 *)(moby + 0x18) - hero.pos.z) < 1.0f &&
         dist2_xy(moby + 0x10, &hero.pos) < 16.0f) ||
        (fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(holostar_boss_moby + 0x18)) < 1.0f &&
         dist2_xy(moby + 0x10, holostar_boss_moby + 0x10) < 16.0f)) {
        moby_set_state(moby, 4, -1);
    }
    hit = (u8 *)damage_queue_get(moby, -1, 0);
    if (hit != 0) {
        *(f32 *)(pvars + 8) -= *(f32 *)(hit + 0x2C);
        if (*(f32 *)(pvars + 8) <= 0.0f)
            moby_set_state(moby, 4, -1);
    }
}
/* localdecomp:end func_L23_003AB5F0 */

/* localdecomp:start func_L23_003AB770 */
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);

/* Sets up the straight shooter: drops it to the ground, gives it 40 health, clears its timers,
   saves its position and moves to state 1. */
void straight_shooter_init(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(u16 *)(moby + 0x34) |= 0x10;
    *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
    *(f32 *)(pvars + 0x8) = 40.0f;
    *(s32 *)(pvars + 0x0) = 0;
    *(s32 *)(pvars + 0x4) = 0;
    *(V4 *)(pvars + 0x10) = *(V4 *)(moby + 0x10);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L23_003AB770 */

extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void vec_scale(void *, void *, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

__asm__(".extern D_L23_001DE1E0, 4");
extern s32 straight_shooter_fire_cooldown;
/* localdecomp:start func_L23_003AB7F0 */
/* Fires a straight projectile toward the hero's chest from just above the shooter, with a spray
   of ten particles, and starts the pause before the next shot. */
void straight_shooter_fire(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4 position, velocity, particle_velocity, end_velocity;
    s32 i;
    s32 blend_frames, fade_out_frames;

    position.x = fast_cos(*(f32 *)(moby + 0xF8)) * 0.1f;
    position.y = fast_sin(*(f32 *)(moby + 0xF8)) * 0.1f;
    position.z = 1.0f;
    vec_add_ba(&position, &position, moby + 0x10);
    vec_sub_ab(&velocity, &hero.pickup_point, moby + 0x10);
    vec_set_length(&velocity, &velocity, 1.2f);
    for (i = 9; i >= 0; i--) {
        particle_velocity = velocity;
        particle_velocity.x += rand_range(-0.40000004f, 0.40000004f);
        particle_velocity.y += rand_range(-0.40000004f, 0.40000004f);
        particle_velocity.z += rand_range(-0.40000004f, 0.40000004f);
        vec_scale(&particle_velocity, &particle_velocity, 0.25f);
        particle_velocity.w = rand_range(0.5f, 1.0f);
        qzero(&end_velocity);
        end_velocity.z = 0.01f;
        end_velocity.w = 1.2f;
        blend_frames = rand_int(0x11, 0x19);
        fade_out_frames = rand_int(8, 0x11);
        particle_spawn_three_phase(&position, &particle_velocity, &end_velocity, 0x80406060, 0x80808080, 1, blend_frames, fade_out_frames, -1);
    }
    holostar_projectile_spawn(moby, &position, &velocity, (s32)hero.body_moby, 0x96, 0);
    *(s32 *)pvars = straight_shooter_fire_cooldown;
}
/* localdecomp:end func_L23_003AB7F0 */

/* localdecomp:start func_L23_003ABA68 */
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);

/* Spawns the straight shooter's destruction explosion and plays its sound 0. */
void straight_shooter_explode(u8 *moby)
{
    explosion_spawn(moby + 16, 1, 4, 20, 2, 10, 20, 4, 2.0f, 0.0f, 0.0f, 0.0f,
                      1, 1, 1, 1, 1, 0, 0, 0, 0x388EF7, 25591, 0x407FFF, 8447, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 1);
    moby_play_sound(0, 0, moby);
}
/* localdecomp:end func_L23_003ABA68 */

/* localdecomp:start func_L23_003ABB50 */
#include "vu0.h"
extern f32 dist2_xy(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern long fx_tex0(s32);
extern void mat4_from_mat3(void *, void *);
extern void fx_quad_draw(ShooterMarkQuad *, V4 *, s32);
extern u8 camera_transform_holostar[];
extern s32 straight_shooter_mark_textures[2];
extern f32 straight_shooter_mark_half_size;
__asm__(".extern D_L23_001DE1E8, 8");
__asm__(".extern D_L23_001DE1E4, 4");

/* Draw callback: draws a flat quad at the destroyed straight shooter's position, turned with it
   and fading out between 32 and 40 units from the camera. Probably a scorch mark. */
void straight_shooter_mark_draw(u8 *moby)
{
    ShooterMarkQuad quad;
    f32 distance_sq;
    s32 color;

    distance_sq = dist2_xy(moby + 0x10, camera_transform_holostar);
    if (distance_sq > 1600.0f) {
        return;
    }
    if (distance_sq > 1024.0f) {
        color = colour_lerp(0x50000000, 0, (distance_sq - 1024.0f) / 576.0f);
        quad.c4C = color;
        quad.c48 = color;
        quad.c44 = color;
        quad.c40 = color;
    } else {
        quad.c4C = 0x50000000;
        quad.c48 = 0x50000000;
        quad.c44 = 0x50000000;
        quad.c40 = 0x50000000;
    }
    quad.x78 = fx_tex0(straight_shooter_mark_textures[((s32)moby >> 8) % 2]);
    qzero(quad.m[0]);
    qzero(quad.m[1]);
    qzero(quad.m[2]);
    qzero(quad.m[3]);
    quad.m[0][0] = -straight_shooter_mark_half_size;
    quad.m[1][1] = straight_shooter_mark_half_size;
    quad.x80 = 0xFF9000000379L;
    quad.x70 = 5;
    quad.m[2][1] = -straight_shooter_mark_half_size;
    quad.m[3][0] = straight_shooter_mark_half_size;
    quad.x88 = 0x8000000044L;
    quad.x50 = 0;
    quad.x54 = 0;
    quad.x58 = 0;
    quad.x5C = 1.0f;
    quad.x60 = 1.0f;
    quad.x64 = 0;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    quad.m[0][3] = 1.0f;
    quad.m[1][3] = 1.0f;
    quad.m[2][3] = 1.0f;
    quad.m[3][3] = 1.0f;
    mat4_from_mat3(quad.r, moby + 0xC0);
    quad.r[3] = *(V4 *)(moby + 0x10);
    quad.r[3].w = 1.0f;
    quad.r[3].z += 0.02f;
    fx_quad_draw(&quad, quad.r, 0);
}
/* localdecomp:end func_L23_003ABB50 */
