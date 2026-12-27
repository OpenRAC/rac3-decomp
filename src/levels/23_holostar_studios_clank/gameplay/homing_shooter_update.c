#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
typedef struct {
    f32 m[4][4];
    s32 unk_40, unk_44, unk_48, unk_4C;
    s32 unk_50, unk_54, unk_58;
    f32 unk_5C, unk_60;
    s32 unk_64;
    f32 unk_68, unk_6C;
    long unk_70, tex0, unk_80, unk_88;
    vu0_v4 r[4];
} ShooterMarkQuad;
typedef struct {
    /* 0x00 */ s32 cooldown;
    /* 0x04 */ f32 yaw_speed;
    /* 0x08 */ u8 pad8[8];
    /* 0x10 */ vu0_q home_position;
} StraightShooterVars;

/* localdecomp:start func_L23_003AAA58 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero;
extern f32 dist2_xy(void *, void *);
extern void moby_set_state(void *, s32, s32);
void homing_shooter_check_destroy(struct Moby *self);
void homing_shooter_init(struct Moby *a0);
void homing_shooter_fire(struct Moby *self);
void homing_shooter_explode(struct Moby *a0);
extern s32 frame_counter;
__asm__(".extern D_L23_001DEC40, 16");
extern struct Moby *coll_hit_moby[];
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void walker_step_in_place();
extern f32 fast_atan2(f32, f32);
extern void angle_approach(void *a0, f32 f12, f32 f13, f32 f14, f32 f15, void *a1, s32 a2);
extern f32 angle_between(f32, f32);
extern s32 moby_state_entered(struct Moby *);
extern void draw_callback3_add(void *, struct Moby *);
extern s32 timer_tick(void *);
void homing_shooter_mark_draw(struct Moby *self);

/* Update of a stationary enemy that fires homing shots: it waits until it has a clear line to
   the hero, turns to face him, fires, and pauses before aiming again. When it is destroyed it
   only queues its mark on the ground. */
void homing_shooter_update(struct Moby *moby)
{
    struct HomingShooterVars *pvars = moby->pvar;
    vu0_v4 eye;
    f32 direction;
    u8 *position;

    if (moby->state != 4)
        homing_shooter_check_destroy(moby);
    switch (moby->state) {
    case 0:
        homing_shooter_init(moby);
        break;
    case 1:
        if ((frame_counter & 0xF) == (((s32)moby >> 8) & 0xF) &&
            dist2_xy(&moby->position, &hero.pos) < 800.0f) {
            eye = *(vu0_v4 *)&moby->position;
            eye.z += 1.5f;
            if (coll_line(&eye, &hero.pickup_point, 0, moby, 0) == 0 || coll_hit_moby[0] == hero.body_moby)
                moby_set_state(moby, 2, -1);
        }
        walker_step_in_place(moby);
        break;
    case 2:
        direction = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
        angle_approach(&moby->rotation.z, direction, 0.0025132743f, 0.0025132743f, 0.12566371f, &pvars->top, 0);
        moby->position = pvars->position;
        if (dist2_xy(&moby->position, &hero.pos) > 800.0f)
            moby_set_state(moby, 1, -1);
        if (angle_between(moby->rotation.z, direction) < 0.08726646f) {
            if (fabs_asm(pvars->top) < 0.00087266468f) {
                pvars->top = 0.0f;
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0)
            homing_shooter_fire(moby);
        position = &moby->position;
        *(vu0_q *)position = *(vu0_q *)&pvars->position;
        if (pvars->unk_00 <= 0) {
            if (coll_line(position, &hero.body_center, 0, moby, 0) != 0 && coll_hit_moby[0] != hero.body_moby)
                moby_set_state(moby, 1, -1);
            else
                moby_set_state(moby, 2, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            homing_shooter_explode(moby);
            moby->collision = 0;
            moby->mode_flags |= 0x41;
        }
        draw_callback3_add(homing_shooter_mark_draw, moby);
        return;
    }
    /* +0x96 counts the moby's age; the timer at pvars+0 is the pause between shots. */
    moby->state_time += 1;
    timer_tick(pvars);
}
/* localdecomp:end func_L23_003AAA58 */

/* localdecomp:start func_L23_003AAD58 */
#include "vu0.h"
#include "structs/hero.h"
extern u8 camera_transform_holostar[];
extern struct Moby *holostar_boss_moby;
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void enemy_roster_add(void *, s32);
extern struct MobyHit *damage_queue_get(void *, s32, s32);

/* Damage and proximity check of the homing shooter: it is destroyed when the hero or the moby in
   `holostar_boss_moby` comes within 4 units at about its height, or when hits use up its health at
   pvars+8. */
void homing_shooter_check_destroy(struct Moby *moby)
{
    struct HomingShooterVars *pvars = moby->pvar;
    struct MobyHit *hit;

    if (moby->in_view != 0 && vec_distance_squared(camera_transform_holostar, &moby->position) < 1024.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 0x1E;
    }
    if (moby->state == 0)
        return;
    enemy_roster_add(moby, 3);
    if ((fabs_asm(moby->position.z - hero.pos.z) < 1.0f &&
         dist2_xy(&moby->position, &hero.pos) < 16.0f) ||
        (fabs_asm(moby->position.z - holostar_boss_moby->position.z) < 1.0f &&
         dist2_xy(&moby->position, &holostar_boss_moby->position) < 16.0f)) {
        moby_set_state(moby, 4, -1);
    }
    hit = damage_queue_get(moby, -1, 0);
    if (hit != 0) {
        pvars->unk_08 -= hit->damage;
        if (pvars->unk_08 <= 0.0f)
            moby_set_state(moby, 4, -1);
    }
}
/* localdecomp:end func_L23_003AAD58 */

/* localdecomp:start func_L23_003AAED8 */
extern f32 raycast_down_height_front(void *, s32, s32, f32);

/* Sets up the homing shooter: drops it to the ground, gives it 40 health, clears its timers,
   saves its position and moves to state 1. */
void homing_shooter_init(struct Moby *moby) {
    struct HomingShooterL23Vars *pvars = moby->pvar;

    moby->mode_flags |= 0x10;
    moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
    pvars->unk_08 = 40.0f;
    pvars->unk_00 = 0;
    pvars->unk_04 = 0;
    pvars->position = moby->position;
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
void homing_shooter_fire(struct Moby *moby)
{
    struct HomingShooterVars *pvars = moby->pvar;
    vu0_v4 position, velocity;

    position.x = fast_cos(moby->rotation.z) * 0.1f;
    position.y = fast_sin(moby->rotation.z) * 0.1f;
    position.z = 1.0f;
    vec_add_ba(&position, &position, &moby->position);
    velocity.x = fast_cos(moby->rotation.z) * 0.5f;
    velocity.y = fast_sin(moby->rotation.z) * 0.5f;
    velocity.z = 0.5f;
    vec_set_length(&velocity, &velocity, 0.40000004f);
    holostar_projectile_spawn(moby, &position, &velocity, hero_moby[0], 0x96, 1);
    pvars->unk_00 = homing_shooter_fire_cooldown;
}
/* localdecomp:end func_L23_003AAF58 */

/* localdecomp:start func_L23_003AB058 */
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);

/* Spawns the shooter's destruction explosion and plays its sound 0. */
void homing_shooter_explode(struct Moby *moby) {
    explosion_spawn(&moby->position, 1, 4, 20, 2, 10, 20, 4, 2.0f, 0.0f, 0.0f, 0.0f,
                      1, 1, 1, 1, 1, 0, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 1);
    moby_play_sound(0, 0, moby);
}
/* localdecomp:end func_L23_003AB058 */

/* localdecomp:start func_L23_003AB140 */
#include "vu0.h"
extern s32 colour_lerp(s32, s32, f32);
extern long fx_tex0(s32);
extern void mat4_from_mat3(void *, void *);
extern void fx_quad_draw(ShooterMarkQuad *, vu0_v4 *, s32);
extern s32 homing_shooter_mark_textures[2];
extern f32 homing_shooter_mark_half_size;
__asm__(".extern D_L23_001DE1D8, 8");
__asm__(".extern D_L23_001DE1D4, 4");

/* Draw callback: draws a flat quad at the destroyed shooter's position, turned with it and
   fading out between 32 and 40 units from the camera. Probably a scorch mark. */
void homing_shooter_mark_draw(struct Moby *moby)
{
    ShooterMarkQuad quad;
    f32 distance_sq;
    s32 color;

    distance_sq = dist2_xy(&moby->position, camera_transform_holostar);
    if (distance_sq > 1600.0f) {
        return;
    }
    if (distance_sq > 1024.0f) {
        color = colour_lerp(0x50000000, 0, (distance_sq - 1024.0f) / 576.0f);
        quad.unk_4C = color;
        quad.unk_48 = color;
        quad.unk_44 = color;
        quad.unk_40 = color;
    } else {
        quad.unk_4C = 0x50000000;
        quad.unk_48 = 0x50000000;
        quad.unk_44 = 0x50000000;
        quad.unk_40 = 0x50000000;
    }
    quad.tex0 = fx_tex0(homing_shooter_mark_textures[((s32)moby >> 8) % 2]);
    qzero(quad.m[0]);
    qzero(quad.m[1]);
    qzero(quad.m[2]);
    qzero(quad.m[3]);
    quad.m[0][0] = -homing_shooter_mark_half_size;
    quad.m[1][1] = homing_shooter_mark_half_size;
    quad.unk_80 = 0xFF9000000379L;
    quad.unk_70 = 5;
    quad.m[2][1] = -homing_shooter_mark_half_size;
    quad.m[3][0] = homing_shooter_mark_half_size;
    quad.unk_88 = 0x8000000044L;
    quad.unk_50 = 0;
    quad.unk_54 = 0;
    quad.unk_58 = 0;
    quad.unk_5C = 1.0f;
    quad.unk_60 = 1.0f;
    quad.unk_64 = 0;
    quad.unk_68 = 1.0f;
    quad.unk_6C = 1.0f;
    quad.m[0][3] = 1.0f;
    quad.m[1][3] = 1.0f;
    quad.m[2][3] = 1.0f;
    quad.m[3][3] = 1.0f;
    mat4_from_mat3(quad.r, moby->matrix);
    quad.r[3] = *(vu0_v4 *)&moby->position;
    quad.r[3].w = 1.0f;
    quad.r[3].z += 0.02f;
    fx_quad_draw(&quad, quad.r, 0);
}
/* localdecomp:end func_L23_003AB140 */

/* localdecomp:start func_L23_003AB2F0 */
#include "vu0.h"
#include "structs/hero.h"
__asm__(".extern D_L23_001DEC40, 16");
void straight_shooter_check_destroy(struct Moby *self);
void straight_shooter_init(struct Moby *self);
void straight_shooter_fire(struct Moby *self);
void straight_shooter_explode(struct Moby *self);
void straight_shooter_mark_draw(struct Moby *self);

/* Update of a second kind of stationary enemy, the same as `homing_shooter_update` except that it
   holds its saved position while idle and fires shots that do not home. */
void straight_shooter_update(struct Moby *moby)
{
    struct StraightShooterVars *pvars = moby->pvar;
    vu0_v4 eye;
    u8 *position;
    f32 direction;

    if (moby->state != 4)
        straight_shooter_check_destroy(moby);
    switch (moby->state) {
    case 0:
        straight_shooter_init(moby);
        break;
    case 1:
        if ((frame_counter & 0xF) == (((s32)moby >> 8) & 0xF)) {
            if (dist2_xy(&moby->position, &hero.pos) < 800.0f) {
                eye = *(vu0_v4 *)&moby->position;
                eye.z += 1.5f;
                if (coll_line(&eye, &hero.pickup_point, 0, moby, 0) == 0 ||
                    coll_hit_moby[0] == hero.body_moby)
                    moby_set_state(moby, 2, -1);
            }
        }
        moby->position = pvars->home_position;
        break;
    case 2:
        direction = fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y);
        angle_approach(&moby->rotation.z, direction, 0.0025132743f, 0.0025132743f, 0.12566371f, &pvars->yaw_speed, 0);
        moby->position = pvars->home_position;
        if (dist2_xy(&moby->position, &hero.pos) > 800.0f)
            moby_set_state(moby, 1, -1);
        if (angle_between(moby->rotation.z, direction) < 0.08726646f) {
            if (fabs_asm(pvars->yaw_speed) < 0.0008726647f) {
                pvars->yaw_speed = 0.0f;
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0)
            straight_shooter_fire(moby);
        position = &moby->position;
        *(vu0_q *)position = *(vu0_q *)&pvars->home_position;
        if (pvars->cooldown <= 0) {
            if (coll_line(position, &hero.body_center, 0, moby, 0) != 0 &&
                coll_hit_moby[0] != hero.body_moby)
                moby_set_state(moby, 1, -1);
            else
                moby_set_state(moby, 2, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            straight_shooter_explode(moby);
            moby->collision = 0;
            moby->mode_flags |= 0x41;
        }
        draw_callback3_add(straight_shooter_mark_draw, moby);
        return;
    }
    (moby->state_time)++;
    timer_tick(pvars);
}
/* localdecomp:end func_L23_003AB2F0 */

/* localdecomp:start func_L23_003AB5F0 */
/* Damage and proximity check of the straight shooter: it is destroyed when the hero or the moby
   in `holostar_boss_moby` comes within 4 units at about its height, or when hits use up its health at
   pvars+8. */
void straight_shooter_check_destroy(struct Moby *moby)
{
    struct StraightShooterVars *pvars = moby->pvar;
    struct MobyHit *hit;

    if (moby->in_view != 0 && vec_distance_squared(camera_transform_holostar, &moby->position) < 1024.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 0x1E;
    }
    if (moby->state == 0)
        return;
    enemy_roster_add(moby, 3);
    if ((fabs_asm(moby->position.z - hero.pos.z) < 1.0f &&
         dist2_xy(&moby->position, &hero.pos) < 16.0f) ||
        (fabs_asm(moby->position.z - holostar_boss_moby->position.z) < 1.0f &&
         dist2_xy(&moby->position, &holostar_boss_moby->position) < 16.0f)) {
        moby_set_state(moby, 4, -1);
    }
    hit = damage_queue_get(moby, -1, 0);
    if (hit != 0) {
        pvars->unk_08 -= hit->damage;
        if (pvars->unk_08 <= 0.0f)
            moby_set_state(moby, 4, -1);
    }
}
/* localdecomp:end func_L23_003AB5F0 */

/* localdecomp:start func_L23_003AB770 */

/* Sets up the straight shooter: drops it to the ground, gives it 40 health, clears its timers,
   saves its position and moves to state 1. */
void straight_shooter_init(struct Moby *moby)
{
    struct StraightShooterL23Vars *pvars = moby->pvar;

    moby->mode_flags |= 0x10;
    moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
    pvars->unk_08 = 40.0f;
    pvars->unk_00 = 0;
    pvars->unk_04 = 0;
    *(vu0_v4 *)&pvars->start_position = *(vu0_v4 *)&moby->position;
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
void straight_shooter_fire(struct Moby *moby)
{
    struct StraightShooterVars *pvars = moby->pvar;
    vu0_v4 position, velocity, particle_velocity, end_velocity;
    s32 i;
    s32 blend_frames, fade_out_frames;

    position.x = fast_cos(moby->rotation.z) * 0.1f;
    position.y = fast_sin(moby->rotation.z) * 0.1f;
    position.z = 1.0f;
    vec_add_ba(&position, &position, &moby->position);
    vec_sub_ab(&velocity, &hero.pickup_point, &moby->position);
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
    pvars->cooldown = straight_shooter_fire_cooldown;
}
/* localdecomp:end func_L23_003AB7F0 */

/* localdecomp:start func_L23_003ABA68 */

/* Spawns the straight shooter's destruction explosion and plays its sound 0. */
void straight_shooter_explode(struct Moby *moby)
{
    explosion_spawn(&moby->position, 1, 4, 20, 2, 10, 20, 4, 2.0f, 0.0f, 0.0f, 0.0f,
                      1, 1, 1, 1, 1, 0, 0, 0, 0x388EF7, 25591, 0x407FFF, 8447, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 1);
    moby_play_sound(0, 0, moby);
}
/* localdecomp:end func_L23_003ABA68 */

/* localdecomp:start func_L23_003ABB50 */
#include "vu0.h"
extern s32 straight_shooter_mark_textures[2];
extern f32 straight_shooter_mark_half_size;
__asm__(".extern D_L23_001DE1E8, 8");
__asm__(".extern D_L23_001DE1E4, 4");

/* Draw callback: draws a flat quad at the destroyed straight shooter's position, turned with it
   and fading out between 32 and 40 units from the camera. Probably a scorch mark. */
void straight_shooter_mark_draw(struct Moby *moby)
{
    ShooterMarkQuad quad;
    f32 distance_sq;
    s32 color;

    distance_sq = dist2_xy(&moby->position, camera_transform_holostar);
    if (distance_sq > 1600.0f) {
        return;
    }
    if (distance_sq > 1024.0f) {
        color = colour_lerp(0x50000000, 0, (distance_sq - 1024.0f) / 576.0f);
        quad.unk_4C = color;
        quad.unk_48 = color;
        quad.unk_44 = color;
        quad.unk_40 = color;
    } else {
        quad.unk_4C = 0x50000000;
        quad.unk_48 = 0x50000000;
        quad.unk_44 = 0x50000000;
        quad.unk_40 = 0x50000000;
    }
    quad.tex0 = fx_tex0(straight_shooter_mark_textures[((s32)moby >> 8) % 2]);
    qzero(quad.m[0]);
    qzero(quad.m[1]);
    qzero(quad.m[2]);
    qzero(quad.m[3]);
    quad.m[0][0] = -straight_shooter_mark_half_size;
    quad.m[1][1] = straight_shooter_mark_half_size;
    quad.unk_80 = 0xFF9000000379L;
    quad.unk_70 = 5;
    quad.m[2][1] = -straight_shooter_mark_half_size;
    quad.m[3][0] = straight_shooter_mark_half_size;
    quad.unk_88 = 0x8000000044L;
    quad.unk_50 = 0;
    quad.unk_54 = 0;
    quad.unk_58 = 0;
    quad.unk_5C = 1.0f;
    quad.unk_60 = 1.0f;
    quad.unk_64 = 0;
    quad.unk_68 = 1.0f;
    quad.unk_6C = 1.0f;
    quad.m[0][3] = 1.0f;
    quad.m[1][3] = 1.0f;
    quad.m[2][3] = 1.0f;
    quad.m[3][3] = 1.0f;
    mat4_from_mat3(quad.r, moby->matrix);
    quad.r[3] = *(vu0_v4 *)&moby->position;
    quad.r[3].w = 1.0f;
    quad.r[3].z += 0.02f;
    fx_quad_draw(&quad, quad.r, 0);
}
/* localdecomp:end func_L23_003ABB50 */
