#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_weapons_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L01_00345350 */
extern u8 item_weapon_rows_us[];
extern struct Hero hero_us;
extern struct WeaponRow D_L01_002C5640_00345350[];
extern u8 camera_matrix_us[];
extern u8 camera_transform_us[];
extern u8 gun_target_now_us[];
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));

extern s32 carry_platform_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} FluxRifleShotData;

/* Fires one Flux Rifle shot from the muzzle: aims it (scoped, locked on or along the gun), spawns
   the light, the damage ball, the shot moby and the level's muzzle flash; from the scope it
   spawns the hitscan beam instead of the flash. */
void flux_rifle_shot_us(void *arg) {
    struct Moby *self = arg;
    extern void moby_point_position_us(s32, s32, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec_scale_us(void *, void *, f32);
    extern f32 vec3_dot_us(void *, void *);
    extern s32 light_add(f32, f32, void *, s32);
    extern void aim_bend_to_point(void *, void *, f32, f32, f32);
    extern void aim_at_target(u8 *, void *, void *, f32);
    extern void ball_damage_pushed(struct FluxOwner *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern u8 *flux_shot_spawn_us(u8 *, u8 *, s32, s32);
    extern void flux_scope_beam_spawn_us(struct FluxOwner *, void *, void *, void *, s32, s32, s32, f32);
    extern void rand_direction_us(void *, f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
    extern u8 *particle_spawn_sparkle(void *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind, s32 spin, void *velocity, f32 unk, s32 delay);
    extern u8 *particle_spawn_burst(u8 *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
    SpawnExplosionEffectsView q10, q20, q30, q40, q50;
    struct FluxRifleShotVars *v = self->pvar;
    u8 *fp;
    FluxRifleShotData *t; struct Moby *r;
    f32 f20, f;
    s32 mode, w, tier;
    s32 c16, c17;

    f20 = (((struct WeaponRow *)D_L01_002C5640_00345350)[item_weapon_rows_us[0x6F]]).shot_speed * NTSC_FRAME_TIME;
    if (hero_us.gun_points_up == 1) {
        moby_point_position_us((s32)self, 1, &q10);
        vec_set_length_us(&q20, &self->matrix[1], -f20);
    } else if (hero_us.look_cam_mode != 0) {
        moby_point_position_us((s32)self, 1, &q10);
        vec_set_length_us(&q20, camera_matrix_us, f20);
    } else {
        moby_point_position_us((s32)self, 1, &q10);
        vec_set_length_us(&q20, &*(u8 *)&((struct Hero *)&hero_us)->aim_matrix[3].x, f20);
    }
    fp = (u8 *)&q20;
    mode = 0;
    v->light = light_add(10.0f, 0.0f, &q10, 0xFF0000FF);
    v->unk_14 = 30;
    w = hero_us.state;
    if (w == 1 || w == 0x1D) {
        if (hero_us.look_cam_ready != 0) {
            mode = 2;
            aim_bend_to_point(fp, &q10, f20, 128.0f, DEG_TO_RAD(20.0f));
            goto have_flag;
        }
    }
    if (hero_us.aimed_target != 0) aim_at_target(hero_us.aimed_target, &q10, fp, f20);
have_flag:
    if (carry_platform_us != 0) {
        t = v->target;
        if ((t != 0 && hero_us.look_cam_mode != 0) ||
            (hero_us.aimed_target != 0 && hero_us.look_cam_mode == 0)) {
            if (t != 0) q30 = *(SpawnExplosionEffectsView *)&t->unk_10;
            else q30 = *(SpawnExplosionEffectsView *)gun_target_now_us;
            vec_sub_ab(&q40, &q30, &q10);
            vec_set_length_us(&q50, fp, 1.0f);
            f = vec3_dot_us(&q50, &q40);
            vec_scale_us(fp, &q50, f + 3.0f);
            mode = 2;
        }
    }
    vec_scale_us(&q30, &self->matrix[1], -1.5f);
    vec_add_ab(&q30, &q30, &self->position);
    vec_scale_us(&q40, &self->matrix[0], 0.2750000059604645f);
    vec_add_ab(&q30, &q30, &q40);
    ball_damage_pushed(self, &q10, 0x10000, 0, 1, 0, 1.5f, (((struct WeaponRow *)D_L01_002C5640_00345350)[item_weapon_rows_us[0x6F]]).damage, 1.0f);
    r = (struct Moby *)flux_shot_spawn_us((u8 *)&q10, fp, v->unk_18, mode);
    if (r != 0) r->parent = self;

    w = hero_us.state;
    if ((w != 1 && w != 0x1D) || hero_us.look_cam_ready == 0) {
        c16 = 0xBF204080;
        c17 = 0xBF2040A0;
        tier = (((struct WeaponRow *)D_L01_002C5640_00345350)[item_weapon_rows_us[0x6F]]).level;
        if (tier == 0) {
            {
            s32 cnt;
            for (cnt = 0; cnt < 10; cnt++) {
                    rand_direction_us(&q50, 0.0833333358f, 0.166666672f);
                    particle_spawn_moving_ray(&q10, &q50, rand_int_us(10, 25), 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0x80408020, 0xFF00, 0, 0);
            }
            }
            c16 = 0xBF408020;
            c17 = 0xBF406020;
        }
        if ((((struct WeaponRow *)D_L01_002C5640_00345350)[item_weapon_rows_us[0x6F]]).level == 1) {
            {
            s32 cnt;
            for (cnt = 0; cnt < 10; cnt++) {
                    rand_direction_us(&q50, 0.0833333358f, 0.166666672f);
                    particle_spawn_moving_ray(&q10, &q50, rand_int_us(10, 25), 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0x80804020, 0xFF0000, 0, 0);
            }
            }
            c16 = 0xBF804020;
            c17 = 0xBF604020;
        }
        if ((((struct WeaponRow *)D_L01_002C5640_00345350)[item_weapon_rows_us[0x6F]]).level == 2) {
            c16 = 0xBF804020;
            c17 = 0xBF204080;
            {
            s32 cnt;
            for (cnt = 0; cnt < 10; cnt++) {
                    rand_direction_us(&q50, 0.0833333358f, 0.166666672f);
                    particle_spawn_moving_ray(&q10, &q50, rand_int_us(10, 25), 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0xBF1432A0, 0xFF, 0, 0);
            }
            }
        }
        if ((((struct WeaponRow *)D_L01_002C5640_00345350)[item_weapon_rows_us[0x6F]]).level == 3) {
            c16 = 0xBF204080;
            c17 = 0xBF2040A0;
            {
            s32 cnt;
            for (cnt = 0; cnt < 12; cnt++) {
                    rand_direction_us(&q50, 0.0833333358f, 0.166666672f);
                    particle_spawn_moving_ray(&q10, &q50, rand_int_us(10, 25), 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0xBF1414A0, 0xFF, 0, 0);
            }
            }
        }
        if ((((struct WeaponRow *)D_L01_002C5640_00345350)[item_weapon_rows_us[0x6F]]).level >= 4) {
            c16 = 0xBF804020;
            c17 = 0xBF604020;
            {
            s32 cnt;
            for (cnt = 0; cnt < 14; cnt++) {
                    rand_direction_us(&q50, 0.0833333358f, 0.166666672f);
                    particle_spawn_moving_ray(&q10, &q50, rand_int_us(10, 25), 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0xBF1414A0, 0xFF, 0, 0);
            }
            }
        }
        particle_spawn_sparkle(&q10, 0xE, 5.25f, 0.10000000149011612f, c16, 2, 1, zero_vector_us_l01, 0.0f, 1);
        particle_spawn_sparkle(&q10, 0xE, 3.75f, 0.10000000149011612f, c17, 2, -1, zero_vector_us_l01, 0.0f, 1);
        particle_spawn_sparkle(&q10, 0xE, 2.625f, 0.10000000149011612f, 0xC0FFFFFF, 2, 1, zero_vector_us_l01, 0.0f, 1);
        particle_spawn_sparkle(&q10, 0xE, 1.875f, 0.10000000149011612f, 0xB0FFFFFF, 2, -1, zero_vector_us_l01, 0.0f, 1);
        particle_spawn_burst((u8 *)&q10, 20, 1.0800000429153442f, 0.8400000333786011f, 0x46787878, 2, 2, zero_vector_us_l01, 0, 2, 6, 1);
        particle_spawn_burst((u8 *)&q10, 20, 2.0400002002716064f, 0.8400000333786011f, 0x46787878, 2, -1, zero_vector_us_l01, 1, 2, 6, 1);
        particle_spawn_burst((u8 *)&q10, 20, 2.4000000953674316f, 1.8000000715255737f, 0x2D787878, 2, 1, zero_vector_us_l01, 1, 2, 6, 1);
    } else {
            if (hero_us.look_cam_mode != 0 || w == 0x1D) {
                struct WeaponRow *row = &(((struct WeaponRow *)D_L01_002C5640_00345350)[item_weapon_rows_us[0x6F]]);
                flux_scope_beam_spawn_us(self, camera_transform_us, fp, camera_transform_us + 0x380,
                                  (row->level >= 3) ? 0x110000 : 0x10000, 0, 1, row->damage);
            }
    }
}
/* localdecomp:end func_L01_00345350 */
