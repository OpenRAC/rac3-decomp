#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "names/variants/levels/33_vidcomic_2/gameplay/vidcomic/vidcomic_spitter_splatter.h"

/* localdecomp:start func_L33_0034D190 */
#include "vu0.h"

extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 rand_range(f32, f32);
extern void infector_splash_gas(void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void particle_spawn_spark(void *, void *, s32, f32, f32);
typedef struct { u8 pad[0x25C0]; void *f25C0; } S_1A4BE0_0034D190;
extern S_1A4BE0_0034D190 hero;
extern vu0_v4 vidcomic_blob_coll_hit_point;
extern u8 D_L33_001E2700[];
extern u8 *D_L33_0021F598[];
extern f32 vidcomic_spitter_splatter_speed;
__asm__(".extern D_L33_001DD7B8, 4");

/* Splatter burst of the vid-comic spitter: puffs gas where rays cast downward along its forward
   axis hit the ground, then sprays sprites and sparks from pos in randomly turned and scaled
   copies of velocity (which is modified). */
void vidcomic_spitter_splatter(u8 *moby, vu0_v4 *position, vu0_v4 *velocity) {
    vu0_v4 ray __attribute__((aligned(16)));
    vu0_v4 ray_start __attribute__((aligned(16)));
    vu0_v4 splash_point __attribute__((aligned(16)));
    vu0_v4 ray_end __attribute__((aligned(16)));
    s32 amount = 2;
    s32 i;
    s32 j, k;
    u8 *particle;
    f32 speed;

    *(vu0_q *)&ray = 0;
    ray_start = *position;
    ray.z = -5.0f;
    ray_start.x += *(f32 *)(moby + 0xC0) * 2.5f;
    ray_start.z += 1.5f;
    for (j = 0; j < 10; j++) {
        vec_add_ab(&ray_end, &ray_start, &ray);
        if (coll_line(&ray_start, &ray_end, 2, hero.f25C0, 0) != 0) {
            splash_point = vidcomic_blob_coll_hit_point;
            splash_point.y += rand_range(-0.5f, 0.5f);
            infector_splash_gas(&splash_point);
        }
        ray_start.x -= *(f32 *)(moby + 0xC0) * 0.5f;
    }

    for (i = 0; i < amount * 4 + 2; i++) {
        vec_rotate_axis(velocity, velocity, D_L33_001E2700, rand_range(-2.0f, 1.0f) * 0.017453292f);
        vec_rotate_axis(velocity, velocity, D_L33_001E2700 + 0x20, rand_range(-3.0f, 3.0f) * 0.017453292f);
        vec_set_length(velocity, velocity, rand_range(vidcomic_spitter_splatter_speed * 0.25f, vidcomic_spitter_splatter_speed));
        particle = particle_spawn_sprite(position, velocity, (rand_int(30, 50) * 5 + 2) / 6, 0x5A182, rand_int(1, 4), 0x30, 0, 63000.004f, 42000.0f, 0.002f, 0);
        if (particle != 0) {
            particle[3] = rand_below(2) ? 0x48 : 0x44;
            particle[2] = *D_L33_0021F598[0x1A4 / 4];
        }
    }

    for (i = 0; i < amount * 4; i++) {
        vec_rotate_axis(velocity, velocity, D_L33_001E2700, rand_range(-0.5f, 1.0f) * 0.017453292f);
        vec_rotate_axis(velocity, velocity, D_L33_001E2700 + 0x20, rand_range(-1.0f, 1.0f) * 0.017453292f);
        speed = vidcomic_spitter_splatter_speed;
        vec_set_length(velocity, velocity, rand_range(speed * 0.25f, speed - 0.1f));
        particle = particle_spawn_sprite(position, velocity, (rand_int(30, 50) * 5 + 2) / 6, 0x5A182, rand_int(-1, -3), 0x20, 0, 84000.0f, 168000.0f, 0.002f, 0);
        if (particle != 0) {
            particle[3] = rand_below(2) ? 0x48 : 0x44;
            particle[2] = *D_L33_0021F598[0x5C / 4];
        }
    }

    for (i = 0; i < amount * 2 + 2; i++) {
        vec_rotate_axis(velocity, velocity, D_L33_001E2700, rand_range(-2.0f, 1.0f) * 0.017453292f);
        vec_rotate_axis(velocity, velocity, D_L33_001E2700 + 0x20, rand_range(-3.0f, 3.0f) * 0.017453292f);
        vec_set_length(velocity, velocity, rand_range(vidcomic_spitter_splatter_speed * 0.25f, vidcomic_spitter_splatter_speed));
        particle = particle_spawn_sprite(position, velocity, (rand_int(30, 50) * 5 + 2) / 6, 0x5A182, -1, 0x30, 0, 63000.004f, 21000.0f, 0.00160000008f, 0);
        if (particle != 0) {
            particle[3] = rand_below(2) ? 0x48 : 0x44;
            particle[2] = *D_L33_0021F598[0x88 / 4];
        }
        speed = vidcomic_spitter_splatter_speed;
        vec_set_length(velocity, velocity, rand_range(speed * 0.25f, speed - 0.1f));
    }

    for (k = 0; k < amount * 2 + 2; k++) {
        vec_rotate_axis(velocity, velocity, D_L33_001E2700, rand_range(-2.0f, 1.0f) * 0.017453292f);
        vec_rotate_axis(velocity, velocity, D_L33_001E2700 + 0x20, rand_range(-3.0f, 3.0f) * 0.017453292f);
        vec_set_length(velocity, velocity, rand_range(vidcomic_spitter_splatter_speed * 0.25f, vidcomic_spitter_splatter_speed - 0.1f));
        particle_spawn_spark(position, velocity, 0x4005A182, -1.0f, -0.008f);
    }
}
/* localdecomp:end func_L33_0034D190 */

/* localdecomp:start func_L33_0034D838 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0034D838;

typedef struct {
    u8 pad0[0x60];
    f32 velocity_x;
    u8 pad64[4];
    f32 velocity_z;
    u8 pad6C[0x14];
    V_0034D838 target_position;
    s32 trigger_cuboid;
    s32 patrol_cuboid;
    s32 alt_wake_cuboid;
    s32 starts_hidden;
    u8 padA0[4];
    s32 first_shot;
    s32 timer;
    f32 turn_speed;
    s32 charge_time;
    u8 padB4[4];
    f32 range_x;
    f32 range_z;
    u8 padC0[4];
    s32 sound_handle;
} SpitterVars;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} SpitterClassRef;

typedef struct {
    u8 pad0[0x10];
    V_0034D838 pos;
    u8 state;
    u8 pad21[3];
    SpitterClassRef *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0x12];
    f32 f48;
    u8 pad4C[0x14];
    u8 flags;
    u8 pad61[7];
    SpitterVars *vars;
    u8 pad6C[0x2C];
    s32 f98;
    u8 pad9C[0x24];
    V_0034D838 vC0;
    V_0034D838 vD0;
    u8 padE0[0x18];
    f32 yaw;
} SpitterMoby;

extern s32 vidcomic_is_facing_hero(void *, f32, f32, f32);
extern s32 vidcomic_snap_to_ground(void *, void *, s32, f32);
extern void vidcomic_turn_to_hero(f32, f32, f32, f32, f32, f32);
extern void moby_turn_to_side(f32, f32, f32, f32, f32, f32, f32);
extern void vidcomic_steer_towards_x(void *, void *, f32, f32, f32, f32, f32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void particle_emitter_update(void *, void *);
extern void cuboid_xz_bounds(void *, f32 *, f32 *, f32 *, f32 *);
extern s32 moby_jump_anim_update(u8 *, f32 *, f32, f32, f32, f32, f32, f32, f32);
extern void *vidcomic_glob_spawn(void *, void *, void *, s32, f32, f32, f32, f32, f32, s32);
void vidcomic_glob_set_split(u8 *, f32, f32, s32, s32, s32, f32, f32, f32);
void vidcomic_spitter_init(u8 *);
void vidcomic_spitter_set_state(u8 *, s32);
void vidcomic_spitter_take_hits(u8 *);
extern s32 moby_state_entered(void *);
extern s32 anim_frame_reached(void *, f32);
extern s32 moby_is_triggered(void *);
extern void moby_sounds_stop(void *, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_distance(void *, void *);
extern s32 timer_tick(void *);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 point_in_cuboid(void *, s32, s32);
extern void rand_direction(void *, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 lerp(f32, f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void moby_point_position(void *, s32, void *);
extern void moby_remove(void *);

typedef struct {
    u8 pad0[0x80];
    f32 pos[4];
    u8 pad90[0x10];
} SpitterHeroView;

extern f32 hero_position[];
extern u8 sound_slots_base[];
extern u8 *cuboid_table_base;
typedef struct {
    u8 pad0[0x88];
    u8 *p88;
    u8 pad8C[0x1A4 - 0x8C];
    u8 *p1A4;
} SpitterSpriteTable;

extern SpitterSpriteTable D_0021F598;
extern u8 vidcomic_breakable_glint_velocity[8];
typedef struct {
    u8 pad0[8];
    f32 f8;
    u8 padC[4];
} H_0034D838;

typedef struct {
    u8 obj[0x10];
    s32 val;
} E_0034D838;

extern H_0034D838 vidcomic_spitter_gravity __attribute__((section(".sdata")));
extern E_0034D838 vidcomic_spitter_charge_emitter __attribute__((section(".sdata")));

extern f32 vidcomic_spitter_yaw_facing_neg_x;
__asm__(".extern D_L33_001DD580, 4");
extern f32 vidcomic_spitter_yaw_facing_pos_x;
__asm__(".extern D_L33_001DD584, 4");
extern f32 vidcomic_spitter_walk_anim_speed_min;
__asm__(".extern D_L33_001DD590, 4");
extern f32 vidcomic_spitter_walk_arrive_distance;
__asm__(".extern D_L33_001DD594, 4");
extern f32 vidcomic_spitter_death_hold_frame;
__asm__(".extern D_L33_001DD5A4, 4");
extern f32 vidcomic_spitter_death_rise_frame;
__asm__(".extern D_L33_001DD5A8, 4");
extern f32 vidcomic_spitter_death_friction;
__asm__(".extern D_L33_001DD5B0, 4");
extern f32 vidcomic_spitter_death_fall_gravity;
__asm__(".extern D_L33_001DD5B4, 4");
extern f32 vidcomic_spitter_death_rise_gravity;
__asm__(".extern D_L33_001DD5B8, 4");
extern f32 vidcomic_spitter_facing_tolerance;
__asm__(".extern D_L33_001DD5CC, 4");
extern f32 vidcomic_spitter_max_fall_speed;
__asm__(".extern D_L33_001DD5D0, 4");
extern f32 vidcomic_spitter_spray_anim_frame;
__asm__(".extern D_L33_001DD5D4, 4");
extern f32 vidcomic_spitter_gravity_z;
__asm__(".extern D_L33_001DD5D8, 4");
extern f32 vidcomic_spitter_hit_hold_frame;
__asm__(".extern D_L33_001DD5EC, 4");
extern f32 vidcomic_spitter_hit_rise_frame;
__asm__(".extern D_L33_001DD5F0, 4");
extern f32 vidcomic_spitter_hit_friction;
__asm__(".extern D_L33_001DD5F8, 4");
extern f32 vidcomic_spitter_hit_fall_gravity;
__asm__(".extern D_L33_001DD5FC, 4");
extern f32 vidcomic_spitter_hit_rise_gravity;
__asm__(".extern D_L33_001DD600, 4");
extern f32 vidcomic_spitter_patrol_step;
__asm__(".extern D_L33_001DD60C, 4");
extern f32 vidcomic_spitter_walk_accel;
__asm__(".extern D_L33_001DD614, 4");
extern f32 vidcomic_spitter_walk_anim_speed_scale;
__asm__(".extern D_L33_001DD618, 4");
extern f32 vidcomic_spitter_body_radius;
__asm__(".extern D_L33_001DD61C, 4");
extern f32 vidcomic_spitter_walk_speed;
__asm__(".extern D_L33_001DD620, 4");
extern f32 vidcomic_spitter_walk_friction;
__asm__(".extern D_L33_001DD624, 4");
extern f32 vidcomic_spitter_hidden_damping;
__asm__(".extern D_L33_001DD630, 4");
extern s32 vidcomic_spitter_default_charge_frames;
__asm__(".extern D_L33_001DD760, 4");
extern s32 vidcomic_spitter_spray_frames;
__asm__(".extern D_L33_001DD764, 4");
extern f32 vidcomic_spitter_turn_accel;
__asm__(".extern D_L33_001DD768, 4");
extern f32 vidcomic_spitter_turn_anim_speed_scale;
__asm__(".extern D_L33_001DD76C, 4");
extern f32 vidcomic_spitter_turn_speed_max;
__asm__(".extern D_L33_001DD770, 4");
extern f32 vidcomic_spitter_glob_start_opacity;
__asm__(".extern D_L33_001DD77C, 4");
extern f32 vidcomic_spitter_glob_end_opacity;
__asm__(".extern D_L33_001DD780, 4");
extern s32 vidcomic_spitter_spray_interval;
__asm__(".extern D_L33_001DD784, 4");
extern f32 vidcomic_spitter_glob_radius;
__asm__(".extern D_L33_001DD788, 4");
extern f32 vidcomic_spitter_glob_spin;
__asm__(".extern D_L33_001DD78C, 4");
extern f32 vidcomic_spitter_glob_end_size;
__asm__(".extern D_L33_001DD790, 4");
extern f32 vidcomic_spitter_glob_start_size;
__asm__(".extern D_L33_001DD794, 4");
extern f32 vidcomic_spitter_split_speed_scale;
__asm__(".extern D_L33_001DD798, 4");
extern f32 vidcomic_spitter_split_gravity;
__asm__(".extern D_L33_001DD79C, 4");
extern s32 vidcomic_spitter_split_min_count;
__asm__(".extern D_L33_001DD7A0, 4");
extern s32 vidcomic_spitter_split_max_count;
__asm__(".extern D_L33_001DD7A4, 4");
extern f32 vidcomic_spitter_split_radius;
__asm__(".extern D_L33_001DD7A8, 4");
extern f32 vidcomic_spitter_split_size;
__asm__(".extern D_L33_001DD7AC, 4");
extern f32 vidcomic_spitter_split_spread;
__asm__(".extern D_L33_001DD7B0, 4");
extern f32 vidcomic_spitter_spray_speed;
__asm__(".extern D_L33_001DD7B4, 4");
extern f32 vidcomic_spitter_splatter_speed;
__asm__(".extern D_L33_001DD7B8, 4");
extern f32 vidcomic_spitter_death_spray_turn;
__asm__(".extern D_L33_001DD7BC, 4");
extern f32 vidcomic_spitter_death_drop_speed;
__asm__(".extern D_L33_001DD7C0, 4");

/* Update for the vid-comic spitter, an enemy that walks side to side, charges up and sprays
   globs (class 0x174B) along its facing direction. States: 0 set-up, 1 dying, 2 falling, 3
   charging, 4 recovering, 5 spraying, 6 hit, 7 idle, 8 walking to a point, 9 walking to the
   hero, 10 waiting to be activated. */
void vidcomic_spitter_update(SpitterMoby *moby) {
    SpitterVars *pvars = moby->vars;
    f32 turn_anim_speed = vidcomic_spitter_turn_anim_speed_scale * pvars->turn_speed / vidcomic_spitter_turn_speed_max;
    f32 walk_anim_speed = vidcomic_spitter_walk_anim_speed_scale * fabs_asm(pvars->velocity_x) / vidcomic_spitter_walk_speed;
    s32 facing = vidcomic_is_facing_hero(moby, vidcomic_spitter_yaw_facing_neg_x, vidcomic_spitter_yaw_facing_pos_x, vidcomic_spitter_facing_tolerance) != 0;
    s32 faces_left;
    s32 hero_level;
    s32 hero_near;
    s32 hero_in_zone;
    s32 on_ground;
    u8 *sound_slot;
    u8 *glob;
    s32 old_sound;
    s32 index;
    s32 i;
    u8 *particle;
    f32 facing_yaw;
    f32 speed;
    f32 angle;
    f32 scale;
    V_0034D838 v10;
    V_0034D838 v20;
    V_0034D838 v30;
    V_0034D838 drop_position;
    V_0034D838 drop_velocity;
    f32 x;
    f32 start_x;
    f32 edge_x;
    f32 yaw_error;
    f32 anim_speed;
    f32 splat_z;
    f32 x_min;
    f32 x_max;

    angle = fabs_asm(angle_sub(vidcomic_spitter_yaw_facing_neg_x, moby->yaw));
    faces_left = 1;
    if (!(angle < fabs_asm(angle_sub(vidcomic_spitter_yaw_facing_pos_x, moby->yaw)))) {
        faces_left = 0;
    }
    hero_level = 0;
    if (((SpitterHeroView *)&hero)->pos[2] < pvars->range_z + moby->pos.z) {
        if (moby->pos.z - pvars->range_z < ((SpitterHeroView *)&hero)->pos[2]) {
            hero_level = 1;
        }
    }
    hero_near = fabs_asm(((SpitterHeroView *)&hero)->pos[0] - moby->pos.x) < pvars->range_x;
    hero_in_zone = 0;
    if (pvars->trigger_cuboid == -1 || point_in_cuboid(((SpitterHeroView *)&hero)->pos, pvars->trigger_cuboid, 0) != 0) {
        hero_in_zone = 1;
    }
    on_ground = vidcomic_snap_to_ground(moby, &moby->pos, 0, vidcomic_spitter_body_radius) != 0;

    switch (moby->state) {
    case 1:
        vidcomic_spitter_gravity.f8 = 0.0f < pvars->velocity_z ? vidcomic_spitter_death_rise_gravity : vidcomic_spitter_death_fall_gravity;
        if (moby_state_entered(moby)) {
            *(vu0_q *)&pvars->target_position = *(vu0_q *)&moby->vC0;
            pvars->target_position.w = moby->pos.z + 2.4f;
            sphere_move_collide(moby, &moby->pos, &pvars->velocity_x, &vidcomic_spitter_gravity, vidcomic_spitter_body_radius, vidcomic_spitter_body_radius,
                              vidcomic_spitter_max_fall_speed, 0.0f, 0.0f, vidcomic_spitter_death_friction, 1, 1, 1, 1);
        }
        v10 = moby->pos;
        splat_z = v10.z;
        if (splat_z < pvars->target_position.w) {
            splat_z = pvars->target_position.w - 0.08f;
        }
        v10.z = splat_z;
        vec_scale(&v20, &moby->vD0, -1.0f);
        vec_rotate_axis(&pvars->target_position, &pvars->target_position, &v20, vidcomic_spitter_death_spray_turn);
        vec_scale(&v30, &pvars->target_position, vidcomic_spitter_splatter_speed * 0.020000001f);
        vidcomic_spitter_splatter((u8 *)moby, (vu0_v4 *)&v10, (vu0_v4 *)&v30);
        pvars->target_position.w = v10.z;
        sphere_move_collide(moby, &moby->pos, &pvars->velocity_x, &vidcomic_spitter_gravity, vidcomic_spitter_body_radius, vidcomic_spitter_body_radius,
                          vidcomic_spitter_max_fall_speed, 0.0f, 0.0f, vidcomic_spitter_death_friction, 1, 1, 1, 1);
        moby_jump_anim_update((u8 *)moby, &moby->pos.x, vidcomic_spitter_body_radius, pvars->velocity_z, vidcomic_spitter_death_rise_gravity, vidcomic_spitter_death_rise_frame,
                          vidcomic_spitter_death_hold_frame, vidcomic_spitter_death_fall_gravity, -1.0f);
        if (!(moby->flags & 2)) {
            break;
        }
        for (i = 0; i < 30; i++) {
            rand_direction(&drop_velocity, vidcomic_spitter_death_drop_speed * 0.5f * 0.020000001f, vidcomic_spitter_death_drop_speed * 0.020000001f);
            drop_velocity.y = -fabs_asm(drop_velocity.y);
            drop_velocity.z += vidcomic_spitter_death_drop_speed * 0.4f * 0.020000001f;
            rand_direction(&drop_position, 0.0f, 0.016f);
            vec_add_ab(&drop_position, &drop_position, &moby->pos);
            particle = particle_spawn_spinning_sprite(&drop_position, &drop_velocity, 0x19, rand_int(-3, 3), 0x7F05A182, 0x1005A182, 0,
                                  252000.02f, 42000.0f, 20.0f);
            if (particle != 0) {
                particle[3] = rand_below(2) ? 0x48 : 0x44;
                particle[2] = rand_below(2) ? *D_0021F598.p1A4 : *D_0021F598.p88;
            }
        }
        func_L01_00451FE0(moby, 0xFF, vidcomic_breakable_glint_velocity, 2.5f, 5.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23,
                          1.0f, 1.0f, 0, 3);
        moby_play_sound(9, 0, moby);
        moby_remove(moby);
        return;
    case 2:
        sphere_move_collide(moby, &moby->pos, &pvars->velocity_x, &vidcomic_spitter_gravity, vidcomic_spitter_body_radius, vidcomic_spitter_body_radius,
                          vidcomic_spitter_max_fall_speed, on_ground ? 0.0f : vidcomic_spitter_walk_speed, 0.0f, vidcomic_spitter_walk_friction, 1, 1, 1, 0);
        if (!on_ground) {
            break;
        }
        if (facing && hero_near && hero_level) {
            vidcomic_spitter_set_state((u8 *)moby, 3);
        } else if (hero_in_zone && hero_level) {
            vidcomic_spitter_set_state((u8 *)moby, 9);
        } else {
            vidcomic_spitter_set_state((u8 *)moby, 7);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            if (pvars->charge_time > 0) {
                pvars->timer = pvars->charge_time;
            } else {
                pvars->timer = vidcomic_spitter_default_charge_frames;
            }
            moby_play_sound(8, 0, moby);
        }
        particle_emitter_update(vidcomic_spitter_charge_emitter.obj, moby);
        if (!on_ground) {
            vidcomic_spitter_set_state((u8 *)moby, 2);
        }
        if (timer_tick(&pvars->timer)) {
            vidcomic_spitter_set_state((u8 *)moby, 5);
        }
        break;
    case 4:
        if (!on_ground) {
            vidcomic_spitter_set_state((u8 *)moby, 2);
        }
        if (facing && hero_near && hero_level) {
            vidcomic_spitter_set_state((u8 *)moby, 3);
        } else if (moby->flags & 2) {
            if (hero_in_zone && hero_level) {
                vidcomic_spitter_set_state((u8 *)moby, 9);
            } else {
                vidcomic_spitter_set_state((u8 *)moby, 7);
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            pvars->timer = -1;
            pvars->first_shot = 1;
            pvars->turn_speed = 0.0f;
        }
        if (anim_frame_reached(moby, vidcomic_spitter_spray_anim_frame)) {
            moby->f48 = 0.0f;
            pvars->timer = vidcomic_spitter_spray_frames;
        }
        if (pvars->timer >= 0) {
            if (timer_tick(&pvars->timer)) {
                moby->f48 = 1.0f;
                old_sound = pvars->sound_handle;
                if (old_sound != -1 && (sound_slot = sound_slots_base + old_sound * 128, *(u8 **)(sound_slot + 0xDC) == (u8 *)moby) && sound_slot[0xD0] != 0) {
                    sound_stop(old_sound);
                }
                pvars->sound_handle = -1;
            } else if (pvars->timer % vidcomic_spitter_spray_interval == 0) {
                index = pvars->sound_handle;
                if (index == -1 || (sound_slot = sound_slots_base + index * 128, *(u8 **)(sound_slot + 0xDC) != (u8 *)moby) || sound_slot[0xD0] == 0) {
                    pvars->sound_handle = moby_play_sound(0, 4, moby);
                }
                moby_point_position(moby, 1, &v10);
                if (fabs_asm(angle_sub(vidcomic_spitter_yaw_facing_neg_x, moby->yaw)) <
                    fabs_asm(angle_sub(vidcomic_spitter_yaw_facing_pos_x, moby->yaw))) {
                    angle = 3.1415927f;
                    v20.x = fast_cos(angle) * vidcomic_spitter_spray_speed;
                    v20.z = fast_sin(angle) * vidcomic_spitter_spray_speed;
                    v20.y = 0.0f;
                } else {
                    angle = 0.0f;
                    v20.x = fast_cos(angle) * vidcomic_spitter_spray_speed;
                    v20.z = fast_sin(angle) * vidcomic_spitter_spray_speed;
                    v20.y = 0.0f;
                }
                angle = lerp(vidcomic_spitter_glob_end_opacity, vidcomic_spitter_glob_start_opacity, (f32)pvars->timer / (f32)vidcomic_spitter_spray_frames);
                scale = lerp(vidcomic_spitter_glob_end_size, vidcomic_spitter_glob_start_size, (f32)pvars->timer / (f32)vidcomic_spitter_spray_frames);
                glob = vidcomic_glob_spawn(&v10, &v20, moby, 0, angle, 0.0f, vidcomic_spitter_glob_radius, scale, vidcomic_spitter_glob_spin, pvars->first_shot);
                pvars->first_shot = 0;
                if (glob != 0) {
                    vidcomic_glob_set_split(glob, vidcomic_spitter_split_speed_scale, vidcomic_spitter_split_gravity, vidcomic_spitter_split_min_count, vidcomic_spitter_split_max_count, 0x174B,
                                      vidcomic_spitter_split_radius, vidcomic_spitter_split_size, vidcomic_spitter_split_spread);
                }
            }
        }
        ((void (*)(void *, void *, f32, f32, f32, f32, f32, f32))vidcomic_turn_to_hero)(
            moby, &pvars->turn_speed, vidcomic_spitter_yaw_facing_neg_x, vidcomic_spitter_yaw_facing_pos_x, vidcomic_spitter_turn_speed_max, vidcomic_spitter_turn_accel, vidcomic_spitter_turn_accel, vidcomic_spitter_facing_tolerance);
        if (!on_ground) {
            vidcomic_spitter_set_state((u8 *)moby, 2);
        }
        if (!(moby->flags & 2)) {
            break;
        }
        if (facing && hero_near && hero_level) {
            vidcomic_spitter_set_state((u8 *)moby, 3);
        } else if (hero_in_zone && !facing && hero_level) {
            vidcomic_spitter_set_state((u8 *)moby, 9);
        } else {
            vidcomic_spitter_set_state((u8 *)moby, 4);
        }
        break;
    case 6:
        vidcomic_spitter_gravity.f8 = 0.0f < pvars->velocity_z ? vidcomic_spitter_hit_rise_gravity : vidcomic_spitter_hit_fall_gravity;
        if (moby_state_entered(moby)) {
            sphere_move_collide(moby, &moby->pos, &pvars->velocity_x, &vidcomic_spitter_gravity, vidcomic_spitter_body_radius, vidcomic_spitter_body_radius,
                              vidcomic_spitter_max_fall_speed, 0.0f, 0.0f, vidcomic_spitter_hit_friction, 1, 1, 1, 1);
        }
        sphere_move_collide(moby, &moby->pos, &pvars->velocity_x, &vidcomic_spitter_gravity, vidcomic_spitter_body_radius, vidcomic_spitter_body_radius,
                          vidcomic_spitter_max_fall_speed, 0.0f, 0.0f, vidcomic_spitter_hit_friction, 1, 1, 1, 1);
        moby_jump_anim_update((u8 *)moby, &moby->pos.x, vidcomic_spitter_body_radius, pvars->velocity_z, vidcomic_spitter_hit_rise_gravity, vidcomic_spitter_hit_rise_frame,
                          vidcomic_spitter_hit_hold_frame, vidcomic_spitter_hit_fall_gravity, -1.0f);
        if (!(moby->flags & 2)) {
            break;
        }
        vidcomic_spitter_gravity.f8 = vidcomic_spitter_gravity_z;
        if (on_ground) {
            if (facing && hero_near && hero_level) {
                vidcomic_spitter_set_state((u8 *)moby, 3);
            } else if (hero_in_zone && hero_level) {
                vidcomic_spitter_set_state((u8 *)moby, 9);
            } else {
                vidcomic_spitter_set_state((u8 *)moby, 7);
            }
        } else {
            vidcomic_spitter_set_state((u8 *)moby, 2);
        }
        break;
    case 7:
        if (!on_ground) {
            vidcomic_spitter_set_state((u8 *)moby, 2);
        } else if (facing && hero_near && hero_level) {
            vidcomic_spitter_set_state((u8 *)moby, 3);
        } else if (hero_in_zone && hero_level) {
            vidcomic_spitter_set_state((u8 *)moby, 9);
        } else if (moby->flags & 2) {
            vidcomic_spitter_set_state((u8 *)moby, 8);
        }
        break;
    case 8:
        /* Walks to the stored point; the two angles are the yaws for facing -x and +x. */
        facing_yaw = pvars->target_position.x < moby->pos.x ? vidcomic_spitter_yaw_facing_neg_x : vidcomic_spitter_yaw_facing_pos_x;
        if (moby_state_entered(moby)) {
            pvars->turn_speed = 0.0f;
            *(vu0_q *)&pvars->target_position = *(vu0_q *)&moby->pos;
            index = pvars->patrol_cuboid;
            if (index == -1) {
                x = pvars->target_position.x;
                if (faces_left) {
                    pvars->target_position.x = x + vidcomic_spitter_patrol_step;
                } else {
                    pvars->target_position.x = x - vidcomic_spitter_patrol_step;
                }
            } else {
                cuboid_xz_bounds(cuboid_table_base + index * 128, &x_min, &x_max, 0, 0);
                start_x = pvars->target_position.x;
                if (faces_left) {
                    edge_x = x_max;
                    pvars->target_position.x = start_x + lerp(moby->pos.x, edge_x, rand_range(0.4f, 0.8f));
                } else {
                    edge_x = x_min;
                    pvars->target_position.x = start_x + lerp(edge_x, moby->pos.x, rand_range(0.4f, 0.8f));
                }
            }
        }
        if (!((s32 (*)(void *, void *, f32, f32, f32, f32, f32, f32, f32))moby_turn_to_side)(
                moby, &pvars->turn_speed, pvars->target_position.x, vidcomic_spitter_yaw_facing_neg_x, vidcomic_spitter_yaw_facing_pos_x, vidcomic_spitter_turn_speed_max, vidcomic_spitter_turn_accel,
                vidcomic_spitter_turn_accel, vidcomic_spitter_facing_tolerance)) {
            f32 c = fast_cos(angle_wrap_front(angle_sub(
                pvars->target_position.x < moby->pos.x ? vidcomic_spitter_yaw_facing_neg_x : vidcomic_spitter_yaw_facing_pos_x, moby->yaw)));
            if (c < 0.0f) {
                c = 0.0f;
            }
            speed = vidcomic_spitter_walk_speed * fabs_asm(c);
        } else {
            speed = vidcomic_spitter_walk_speed;
        }
        vidcomic_steer_towards_x(moby, &pvars->velocity_x, pvars->target_position.x, 0.0f, speed, vidcomic_spitter_walk_accel, vidcomic_spitter_walk_accel);
        sphere_move_collide(moby, &moby->pos, &pvars->velocity_x, &vidcomic_spitter_gravity, vidcomic_spitter_body_radius, vidcomic_spitter_body_radius,
                          vidcomic_spitter_max_fall_speed, speed, 0.0f, vidcomic_spitter_walk_friction, 1, 1, 1, 0);
        yaw_error = fabs_asm(angle_sub(moby->yaw, facing_yaw));
        anim_speed = lerp(walk_anim_speed, turn_anim_speed, yaw_error / fabs_asm(angle_sub(vidcomic_spitter_yaw_facing_neg_x, vidcomic_spitter_yaw_facing_pos_x)));
        moby->f48 = anim_speed;
        if (anim_speed < vidcomic_spitter_walk_anim_speed_min) {
            moby->f48 = vidcomic_spitter_walk_anim_speed_min;
        }
        if (!on_ground) {
            vidcomic_spitter_set_state((u8 *)moby, 2);
        } else if (facing && hero_near && hero_level) {
            vidcomic_spitter_set_state((u8 *)moby, 3);
        } else if (hero_in_zone && hero_level) {
            vidcomic_spitter_set_state((u8 *)moby, 9);
        } else if (vec_distance(&pvars->target_position, &moby->pos) < vidcomic_spitter_walk_arrive_distance) {
            vidcomic_spitter_set_state((u8 *)moby, 7);
        }
        break;
    case 0:
        vidcomic_spitter_init((u8 *)moby);
        vidcomic_spitter_set_state((u8 *)moby, 10);
        break;
    case 9:
        facing_yaw = ((SpitterHeroView *)&hero)->pos[0] < moby->pos.x ? vidcomic_spitter_yaw_facing_neg_x : vidcomic_spitter_yaw_facing_pos_x;
        if (moby_state_entered(moby)) {
            pvars->turn_speed = 0.0f;
        }
        if (!((s32 (*)(void *, void *, f32, f32, f32, f32, f32, f32))vidcomic_turn_to_hero)(
                moby, &pvars->turn_speed, vidcomic_spitter_yaw_facing_neg_x, vidcomic_spitter_yaw_facing_pos_x, vidcomic_spitter_turn_speed_max, vidcomic_spitter_turn_accel, vidcomic_spitter_turn_accel,
                vidcomic_spitter_facing_tolerance)) {
            f32 c = fast_cos(angle_wrap_front(angle_sub(
                ((SpitterHeroView *)&hero)->pos[0] < moby->pos.x ? vidcomic_spitter_yaw_facing_neg_x : vidcomic_spitter_yaw_facing_pos_x,
                moby->yaw)));
            if (c < 0.0f) {
                c = 0.0f;
            }
            speed = vidcomic_spitter_walk_speed * fabs_asm(c);
        } else {
            speed = vidcomic_spitter_walk_speed;
        }
        vidcomic_steer_towards_x(moby, &pvars->velocity_x, ((SpitterHeroView *)&hero)->pos[0], 0.0f, speed, vidcomic_spitter_walk_accel, vidcomic_spitter_walk_accel);
        sphere_move_collide(moby, &moby->pos, &pvars->velocity_x, &vidcomic_spitter_gravity, vidcomic_spitter_body_radius, vidcomic_spitter_body_radius,
                          vidcomic_spitter_max_fall_speed, speed, 0.0f, vidcomic_spitter_walk_friction, 1, 1, 1, 0);
        yaw_error = fabs_asm(angle_sub(moby->yaw, facing_yaw));
        anim_speed = lerp(walk_anim_speed, turn_anim_speed, yaw_error / fabs_asm(angle_sub(vidcomic_spitter_yaw_facing_neg_x, vidcomic_spitter_yaw_facing_pos_x)));
        moby->f48 = anim_speed;
        if (anim_speed < vidcomic_spitter_walk_anim_speed_min) {
            moby->f48 = vidcomic_spitter_walk_anim_speed_min;
        }
        if (!on_ground) {
            vidcomic_spitter_set_state((u8 *)moby, 2);
        } else if (facing && hero_near && hero_level) {
            vidcomic_spitter_set_state((u8 *)moby, 3);
        } else if (!hero_in_zone || (hero_near && !hero_level)) {
            vidcomic_spitter_set_state((u8 *)moby, 7);
        }
        break;
    case 10:
        if (moby_state_entered(moby) && pvars->starts_hidden != 0) {
            moby->f98 = 0;
            moby->f34 = (moby->f34 | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
        }
        if (pvars->starts_hidden == 0) {
            sphere_move_collide(moby, &moby->pos, &pvars->velocity_x, &vidcomic_spitter_gravity, vidcomic_spitter_body_radius, vidcomic_spitter_body_radius, 1.0f,
                              0.0f, vidcomic_spitter_hidden_damping, 0.0f, 1, 1, 0, 0);
        }
        if ((pvars->alt_wake_cuboid == -1 && point_in_cuboid(hero_position, pvars->trigger_cuboid, 0)) ||
            point_in_cuboid(hero_position, pvars->alt_wake_cuboid, 0)) {
            if (pvars->starts_hidden != 0) {
                if (!moby_is_triggered(moby)) {
                    break;
                }
                if (pvars->starts_hidden != 0) {
                    SpitterClassRef *q;
                    moby->f34 &= 0xFFBE;
                    q = moby->f24;
                    moby->f34 |= q->f44 & 0x1000;
                    moby->f98 = q->f10;
                }
            }
            vidcomic_spitter_set_state((u8 *)moby, 7);
        }
        break;
    }
    vidcomic_spitter_take_hits((u8 *)moby);
}
/* localdecomp:end func_L33_0034D838 */
