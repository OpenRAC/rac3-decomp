#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/particle.h"
#include "structs/enemy.h"
extern s32 level_custom_gravity_us;
extern void blob_shadow_add(void *, f32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern void projectile_curve_update(s32, void *, s32);
extern void gravity_up(void *, void *);
extern void projectile_curve_release(s32);
extern u8 ball_touched_mobys_us[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern struct Hero hero_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/shared_effects_records.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L01_0039B500 */
extern struct Hero D_001A4BE0_001A4BE0;
extern f32 D_L01_001DE138, D_L01_001DE13C;
extern vu0_v4 coll_hit_point_us_l01[];
__asm__(".extern D_L01_001DE138, 4");
__asm__(".extern D_L01_001DE13C, 4");
/* Update of the small Infecto-Bomb blob (class 0x1899): it flies with gravity and bounces,
   leaving particles, until it lands or hits something; in state 2 it plays its sound, damages
   what is in range, spawns a ring and gas clouds, and removes itself. */
void infecto_small_blob_update_us(struct Moby *self)
{
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern void infecto_small_blob_trail_us(struct Moby *);
    extern s32 rand_below_us(s32);
    extern void gravity_up(void *, void *);
    extern void vec_set_length_us(Vec4 *, Vec4 *, f32);
    extern s32 coll_line_us(Vec4 *, s32 *, s32, s32, s32);
    extern void infecto_gas_puff(vu0_v4 *);
    extern void gravity_direction_us(void *, void *, s32);
    extern void carry_vector_if_platform(void *, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_gravity(void *, void *, f32);
    extern s32 shot_bounce_resolve(void *, s32);
    extern struct DamageRecord *moby_damage_record_us(void *);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern void moby_play_sound_us(s32, s32, void *);
    extern s32 ball_damage_us(void *, s32, void *, s32, f32);
    extern s32 moby_is_class_500_to_540_us(void *);
    extern s32 ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
    extern f32 rand_angle_us(void);
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern struct Particle *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);
    extern void *fx_ring_spawn_level(void *, s32, f32, f32);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern struct Particle *particle_spawn_bubble_us(void *, void *, s32, f32, f32);
    extern void rand_direction_us(void *, f32, f32);
    extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
    extern void projectile_curve_release(s32);
    extern void moby_remove_us(void *);
    extern f32 angle_add_us(f32, f32);
    extern void blob_shadow_add(void *, f32);
    struct InfectoSmallBlobVars *vars = self->pvar;
    vu0_v4 pos0;       /* sp+0x00 */
    s32 local[2];      /* sp+0x10 */
    vu0_v4 t;          /* sp+0x20 */
    BlobSweep sw; /* sp+0x30 */
    vu0_v4 p90, pa0, pb0;
    struct DamageRecord *other;
    s32 i, j, n, count;
    f32 a, b, c, d;

    if (hero_ground_carry_check()) vec_copy_unless_flag(&self->position, &self->position);
    switch (self->state) {
    case 0:
        self->state = 1;
    case 1: {
        infecto_small_blob_trail_us(self);
        if (level_custom_gravity_us == 0) {
            if (rand_below_us(3) == 0) {
                gravity_up(&self->position, &t);
                vec_set_length_us((Vec4 *)&t, (Vec4 *)&t, -5.0f);
                vec_add_ba(&t, &self->position, &t);
                if (coll_line_us(&self->position, (s32 *)&t, 6, (s32)hero_us.body_moby, 0))
                    infecto_gas_puff(&coll_hit_point_us_l01[0]);
            }
        }
        pos0 = self->position;
        gravity_direction_us(&pos0, &t, 1);
        vec_add_ba(&self->position, &self->position, vars);
        vec_copy_unless_flag(&self->position, &self->position);
        carry_vector_if_platform(vars, vars);
        projectile_curve_update(vars->curve, vars, 0);
        projectile_gravity(&self->position, vars, 0.00333333341f);
        local[0] = 0;
        local[1] = 0xCE3;
        sw.start = pos0;
        sw.pos = self->position;
        sw.vel = vars->velocity;
        sw.obj = self;
        sw.local = local;
        sw.mode = 2;
        sw.f3c = 0.25f;
        sw.unk_40 = D_L01_001DE138;
        sw.unk_44 = D_L01_001DE13C;
        sw.unk_48 = 0;
        sw.w4c = 0;
        sw.unk_58 = 0;
        if (shot_bounce_resolve(&sw, -1) == 2) self->state = 2;
        self->position = sw.pos;
        vars->velocity = sw.vel;
        vars->unk_20 = sw.start;
        if (sw.obj != 0) {
            u8 kind = (*(u8 **)&((struct Moby *)sw.obj)->pclass)[0x46];
            if (kind == 5 || kind == 9 || (((struct Moby *)sw.obj)->mode_flags & 0x4000)) {
                other = moby_damage_record_us(sw.obj);
                gravity_up(sw.obj + 0x10, &pa0);
                p90 = self->position;
                if (other) {
                    vec_scale_us((f32 *)&pb0, (f32 *)&pa0, other->aim_height);
                    vec_add_ab(&p90, &p90, &pb0);
                }
                vec_scale_us((f32 *)&pa0, (f32 *)&pa0, -3.0f);
                self->state = 2;
                vec_add_ab(&pa0, &pa0, &p90);
                self->position = coll_hit_point_us_l01[0];
                vars->unk_20 = coll_hit_point_us_l01[2];
                vec_set_length_us(&vars->unk_20, &vars->unk_20, 1.0f);
                if (coll_line_us((Vec4 *)&p90, (s32 *)&pa0, 6, (s32)sw.obj, 0)) {
                    self->position = coll_hit_point_us_l01[0];
                    vars->unk_20 = coll_hit_point_us_l01[2];
                    vec_set_length_us(&vars->unk_20, &vars->unk_20, 1.0f);
                }
            }
        }
        break;
    }
    case 2: {
        moby_play_sound_us(0, 0, self);
        count = ball_damage_us(&self->position, 0, self, 0, 3.0f);
        {
            for (i = 0; i < count; i++) {
                other = moby_damage_record_us(((u8 **)ball_touched_mobys_us)[i]);
                if (other == 0) continue;
                if (((u8 **)ball_touched_mobys_us)[i] == 0) continue;
                if (((struct Moby *)((u8 **)ball_touched_mobys_us)[i])->pclass == 0) continue;
                if ((*(u8 **)&((struct Moby *)((u8 **)ball_touched_mobys_us)[i])->pclass)[0x46] != 5) continue;
                if (((u8 **)ball_touched_mobys_us)[i] == (u8 *)hero_us.body_moby) continue;
                if (((struct Moby *)((u8 **)ball_touched_mobys_us)[i])->oclass == 0x188A) continue;
                if (((struct Moby *)((u8 **)ball_touched_mobys_us)[i])->oclass == 0x1886) continue;
                if (moby_is_class_500_to_540_us(((u8 **)ball_touched_mobys_us)[i]) == 0) other->infected = 1;
            }
        }
        ball_damage_pushed(self, &self->position, 0x8000000, 1.5f, 1.0f, 1.0f, 0, 1, 0);
        if (level_custom_gravity_us == 0) {
            for (i = 1; i >= 0; i--) {
                f32 a, b, c, d;
                s32 n;
                a = rand_angle_us();
                b = rand_range_us(0.0f, 0.6f);
                c = rand_range_us(0.0f, 1.5f);
                d = rand_range_us(1.5f, 5.5f);
                n = rand_int_us(100, 160);
                t.x = fast_cos_us(a) * b;
                t.y = fast_sin_us(a) * b;
                t.z = 0.0f;
                vec_add_ba(&t, &t, &self->position);
                particle_spawn_gas_cloud(&t, 0x30305020, 0x182810, c, d, n);
            }
        }
        {
            void *r = fx_ring_spawn_level(&self->position, 5, rand_range_us(2.0f, 2.5f), 1.04f);
            if (r) moby_set_colour(r, 0x52, 0xD1, 5);
        }
        for (j = 0; j < 1; j++) {
            struct Particle *pt;
            gravity_up(&self->position, &t);
            vec_set_length_us((Vec4 *)&t, (Vec4 *)&t, -1.0f);
            vec_add_ba(&t, &self->position, &t);
            *(vu0_q *)&sw.pos = 0;
            sw.pos.x = rand_range_us(-1.0f, 1.0f);
            sw.pos.y = rand_range_us(-1.0f, 1.0f);
            sw.pos.z = rand_range_us(0.5f, 1.0f);
            sw.start = sw.pos;
            vec_set_length_us((Vec4 *)&sw.start, (Vec4 *)&sw.start, rand_range_us(0.00333333365f, 0.0100000007f));
            pt = particle_spawn_bubble_us(&t, &sw.start, 0x8810D162, rand_range_us(0.05f, 0.15f) * 210000.0f, D_001A4BE0_001A4BE0.pos.z + 1.0f);
            if (pt) pt->blend = 0x44;
        }
        if (rand_below_us(3) == 0) {
            rand_direction_us(&t, 0.01f, 0.03f);
            vec_scale_us((f32 *)&t, (f32 *)&t, 4.0f);
            particle_spawn_spark_us(&self->position, &t, 0x4005A182, -1.0f, -0.00833333377f);
        }
        if (level_custom_gravity_us == 0) {
            for (i = 0; i < 1; i++) {
                struct Particle *pt;
                a = rand_angle_us();
                b = rand_range_us(0.0f, 2.5f);
                c = rand_range_us(0.0f, 1.5f);
                d = rand_range_us(3.0f, 5.0f);
                n = rand_int_us(100, 160);
                t.x = fast_cos_us(a) * b;
                t.y = fast_sin_us(a) * b;
                t.z = 0.0f;
                vec_add_ba(&t, &t, &self->position);
                pt = particle_spawn_gas_cloud(&t, 0x5005D152, 0x5D152, c, d, n);
                if (pt) pt->blend = 0x44;
            }
        }
        projectile_curve_release(vars->curve);
        moby_remove_us(self);
        return;
    }
    }
    self->rotation.x = angle_add_us(self->rotation.x, vars->angle);
    self->rotation.y = angle_add_us(self->rotation.y, vars->angle2);
    blob_shadow_add(self, 0.2f);
    if (self->position.x < 2.0f || self->position.x > 1021.0f ||
        self->position.y < 2.0f || self->position.y > 1021.0f ||
        self->position.z < 2.0f || self->position.z > 1021.0f) {
        projectile_curve_release(vars->curve);
        moby_remove_us(self);
    }
}
/* localdecomp:end func_L01_0039B500 */
