#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/infector_throw_spray.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/weapon.h"
#include "structs/particle.h"

/* declarations of src/levels/shared/render/suck_vortex_refract_draw.c this function used (cut from it) */
extern struct WeaponRow weapon_table_l01[];
extern u8 item_weapon_rows[];

/* localdecomp:start func_L01_00369E28 */
#include "vu0.h"
extern struct Hero hero;
extern u8 *particle_type_textures[];
extern vu0_v4 coll_hit_point_l01;

/* The spray as the Infector throws: globs, smoke and drops fanning along `vel`, which is
   jittered again for each particle. From upgrade level 2 there are more of them, and points
   along the aim are probed downward to leave gas clouds where the lines hit. */
void infector_throw_spray(struct Moby *moby, vu0_v4 *pos, vu0_v4 *vel) {
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern void gravity_up(void *, void *);
    extern s32 hero_ground_carry_check(void);
    extern void infector_splash_gas(vu0_v4 *pos);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern s32 rand_below(s32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void particle_spawn_spark(void *, void *, s32, f32, f32);
    vu0_v4 aim;
    vu0_v4 aim_end;
    vu0_v4 below;
    vu0_v4 point;
    s32 i;
    s32 j;
    s32 count;
    s32 half_count;
    struct Particle *particle;
    vu0_v4 *point_ptr;
    vu0_v4 *below_ptr;
    vu0_v4 *aim_end_ptr;

    if ((&weapon_table_l01[item_weapon_rows[0x37]])->level >= 2) {
        aim = hero.body_moby->matrix[0];
        count = 16;
        half_count = 8;
        vec_set_length(&aim, &aim, 12.0f);
        vec_add_ab(&aim_end, &aim, pos);
        aim_end_ptr = &aim_end;
        point_ptr = &point;
        below_ptr = &below;
        for (j = 0; j < half_count; j++) {
            vec3_lerp(&point, pos, aim_end_ptr, rand_range(0.0f, 1.0f));
            gravity_up(&point, &below);
            vec_set_length(&below, &below, -5.0f);
            vec_add_ab(&below, &point, &below);
            if (hero_ground_carry_check() == 0 && coll_line(point_ptr, below_ptr, 0, hero.body_moby, 0) != 0) {
                infector_splash_gas(&coll_hit_point_l01);
            }
        }
        for (i = 0; i < count + 4; i++) {
            s32 life;
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[1], rand_range(-2.0f, 1.0f) * 0.017453292f);
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[2], rand_range(-3.0f, 3.0f) * 0.017453292f);
            vec_set_length(vel, vel, rand_range(0.2f, 0.6f));
            life = (rand_int(30, 50) * 5 + 2) / 6;
            particle = particle_spawn_sprite(pos, vel, life, 0x5A182, rand_int(1, 4), 0x30, 0, 63000.004f, 42000.0f, 0.002f, 0);
            if (particle != 0) {
                particle->blend = rand_below(2) ? 0x48 : 0x44;
                particle->texture = *particle_type_textures[105];
            }
        }
        for (i = 0; i < count; i++) {
            s32 life;
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[1], rand_range(-0.5f, 1.0f) * 0.017453292f);
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[2], rand_range(-1.0f, 1.0f) * 0.017453292f);
            vec_set_length(vel, vel, rand_range(0.2f, 0.5f));
            life = (rand_int(30, 50) * 5 + 2) / 6;
            /* BUG: the limits are the wrong way round, so this is always -1, here and below. */
            particle = particle_spawn_sprite(pos, vel, life, 0x5A182, rand_int(-1, -3), 0x20, 0, 84000.0f, 168000.0f, 0.002f, 0);
            if (particle != 0) {
                particle->blend = rand_below(2) ? 0x48 : 0x44;
                particle->texture = *particle_type_textures[23];
            }
        }
        for (i = 0; i < half_count + 4; i++) {
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[1], rand_range(-2.0f, 1.0f) * 0.017453292f);
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[2], rand_range(-3.0f, 3.0f) * 0.017453292f);
            vec_set_length(vel, vel, rand_range(0.2f, 0.6f));
            particle = particle_spawn_sprite(pos, vel, (rand_int(30, 50) * 5 + 2) / 6, 0x5A182, -1, 0x30, 0, 63000.004f, 21000.0f, 0.0016000000759959221f, 0);
            if (particle != 0) {
                particle->blend = rand_below(2) ? 0x48 : 0x44;
                particle->texture = *particle_type_textures[34];
            }
            vec_set_length(vel, vel, rand_range(0.25f, 0.5f));
        }
        for (i = 0; i < half_count + 4; i++) {
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[1], rand_range(-2.0f, 1.0f) * 0.017453292f);
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[2], rand_range(-3.0f, 3.0f) * 0.017453292f);
            vec_set_length(vel, vel, rand_range(0.2f, 0.5f));
            particle_spawn_spark(pos, vel, 0x4005A182, -1.0f, -0.008f);
        }
    } else {
        count = 16;
        half_count = 8;
        for (i = 0; i < count; i++) {
            s32 life;
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[1], rand_range(-2.5f, 1.0f) * 0.017453292f);
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[2], rand_range(-4.0f, 4.0f) * 0.017453292f);
            vec_set_length(vel, vel, rand_range(0.1f, 0.5f));
            life = (rand_int(30, 50) * 5 + 2) / 6;
            particle = particle_spawn_sprite(pos, vel, life, 0x5A182, rand_int(1, 4), 0x30, 0, 63000.004f, 42000.0f, 0.00040000001899898052f, 0);
            if (particle != 0) {
                particle->blend = rand_below(2) ? 0x48 : 0x44;
                particle->texture = *particle_type_textures[105];
            }
        }
        for (i = 0; i < half_count + 4; i++) {
            s32 life;
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[1], rand_range(-0.5f, 1.0f) * 0.017453292f);
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[2], rand_range(-1.0f, 1.0f) * 0.017453292f);
            vec_set_length(vel, vel, rand_range(0.1f, 0.4f));
            life = (rand_int(20, 40) * 5 + 2) / 6;
            particle = particle_spawn_sprite(pos, vel, life, 0x5A182, rand_int(-1, -3), 0x20, 0, 84000.0f, 168000.0f, 0.0f, 0);
            if (particle != 0) {
                particle->blend = rand_below(2) ? 0x48 : 0x44;
                particle->texture = *particle_type_textures[23];
            }
        }
        for (i = 0; i < half_count; i++) {
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[1], rand_range(-2.5f, 1.0f) * 0.017453292f);
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[2], rand_range(-4.0f, 4.0f) * 0.017453292f);
            vec_set_length(vel, vel, rand_range(0.1f, 0.5f));
            particle = particle_spawn_sprite(pos, vel, (rand_int(20, 40) * 5 + 2) / 6, 0x5A182, -1, 0x30, 0, 63000.004f, 21000.0f, 0.0f, 0);
            if (particle != 0) {
                particle->blend = rand_below(2) ? 0x48 : 0x44;
                particle->texture = *particle_type_textures[34];
            }
            vec_set_length(vel, vel, rand_range(0.25f, 0.5f));
        }
        for (i = 0; i < half_count; i++) {
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[1], rand_range(-2.5f, 1.0f) * 0.017453292f);
            vec_rotate_axis(vel, vel, &hero.body_moby->matrix[2], rand_range(-4.0f, 4.0f) * 0.017453292f);
            vec_set_length(vel, vel, rand_range(0.1f, 0.4f));
            particle_spawn_spark(pos, vel, 0x4005A182, -1.0f, -0.008f);
        }
    }
}
/* localdecomp:end func_L01_00369E28 */
