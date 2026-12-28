#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/particle.h"

extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];

/* localdecomp:start func_L01_00368FE8 */
extern struct Hero D_001A4BE0_00369E28;
extern u8 *D_L01_00221118_00369E28[];
extern vu0_v4 D_L01_001EAAA0_00369E28;

/* The spray as the Infector throws: globs, smoke and drops fanning along `vel`, which is jittered
   again for each particle. From upgrade level 2 there are more of them, and points along the aim
   are probed downward to leave gas clouds where the lines hit. */
void infector_throw_spray_us(struct Moby *moby, vu0_v4 *pos, vu0_v4 *vel) {
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    extern void gravity_up(void *, void *);
    extern s32 hero_ground_carry_check(void);
    /* The level 33 copy calls its own instance of this helper. */
    extern void func_L01_00368E20_00368FE8(vu0_v4 *pos);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern s32 rand_below_us(s32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    s32 i;
    s32 j;
    s32 n;
    s32 m;
    struct Particle *p;
    vu0_v4 *pd;
    vu0_v4 *pc;
    vu0_v4 *pb;

    if ((&weapon_table_l01_us[item_weapon_rows_us[0x37]])->level >= 2) {
        a = D_001A4BE0_00369E28.body_moby->matrix[0];
        n = 16;
        m = 8;
        vec_set_length_us(&a, &a, 12.0f);
        vec_add_ab(&b, &a, pos);
        pb = &b;
        pd = &d;
        pc = &c;
        for (j = 0; j < m; j++) {
            vec3_lerp_us(&d, pos, pb, rand_range_us(0.0f, 1.0f));
            gravity_up(&d, &c);
            vec_set_length_us(&c, &c, -5.0f);
            vec_add_ab(&c, &d, &c);
            if (hero_ground_carry_check() == 0 && coll_line_us(pd, pc, 0, D_001A4BE0_00369E28.body_moby, 0) != 0) {
                func_L01_00368E20_00368FE8(&D_L01_001EAAA0_00369E28);
            }
        }
        for (i = 0; i < n + 4; i++) {
            s32 life;
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[1], rand_range_us(-2.0f, 1.0f) * DEG_TO_RAD(1.0f));
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[2], rand_range_us(-3.0f, 3.0f) * DEG_TO_RAD(1.0f));
            vec_set_length_us(vel, vel, rand_range_us(0.2f, 0.6f));
            life = rand_int_us(30, 50);
            p = particle_spawn_sprite_us(pos, vel, life, 0x5A182, rand_int_us(1, 4), 0x30, 0, 63000.004f, 42000.0f, 0.001388888923f, 0);
            if (p != 0) {
                p->blend = rand_below_us(2) ? 0x48 : 0x44;
                p->texture = *D_L01_00221118_00369E28[105];
            }
        }
        for (i = 0; i < n; i++) {
            s32 life;
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[1], rand_range_us(-0.5f, 1.0f) * DEG_TO_RAD(1.0f));
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[2], rand_range_us(-1.0f, 1.0f) * DEG_TO_RAD(1.0f));
            vec_set_length_us(vel, vel, rand_range_us(0.2f, 0.5f));
            life = rand_int_us(30, 50);
            /* BUG: the limits are the wrong way round, so this is always -1, here and below. */
            p = particle_spawn_sprite_us(pos, vel, life, 0x5A182, rand_int_us(-1, -3), 0x20, 0, 84000.0f, 168000.0f, 0.001388888923f, 0);
            if (p != 0) {
                p->blend = rand_below_us(2) ? 0x48 : 0x44;
                p->texture = *D_L01_00221118_00369E28[23];
            }
        }
        for (i = 0; i < m + 4; i++) {
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[1], rand_range_us(-2.0f, 1.0f) * DEG_TO_RAD(1.0f));
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[2], rand_range_us(-3.0f, 3.0f) * DEG_TO_RAD(1.0f));
            vec_set_length_us(vel, vel, rand_range_us(0.2f, 0.6f));
            p = particle_spawn_sprite_us(pos, vel, rand_int_us(30, 50), 0x5A182, -1, 0x30, 0, 63000.004f, 21000.0f, 0.001111111138f, 0);
            if (p != 0) {
                p->blend = rand_below_us(2) ? 0x48 : 0x44;
                p->texture = *D_L01_00221118_00369E28[34];
            }
            vec_set_length_us(vel, vel, rand_range_us(0.25f, 0.5f));
        }
        for (i = 0; i < m + 4; i++) {
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[1], rand_range_us(-2.0f, 1.0f) * DEG_TO_RAD(1.0f));
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[2], rand_range_us(-3.0f, 3.0f) * DEG_TO_RAD(1.0f));
            vec_set_length_us(vel, vel, rand_range_us(0.2f, 0.5f));
            particle_spawn_spark_us(pos, vel, 0x4005A182, -1.0f, -0.00555555569f);
        }
    } else {
        n = 16;
        m = 8;
        for (i = 0; i < n; i++) {
            s32 life;
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[1], rand_range_us(-2.5f, 1.0f) * DEG_TO_RAD(1.0f));
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[2], rand_range_us(-4.0f, 4.0f) * DEG_TO_RAD(1.0f));
            vec_set_length_us(vel, vel, rand_range_us(0.1f, 0.5f));
            life = rand_int_us(30, 50);
            p = particle_spawn_sprite_us(pos, vel, life, 0x5A182, rand_int_us(1, 4), 0x30, 0, 63000.004f, 42000.0f, 0.0002777777845f, 0);
            if (p != 0) {
                p->blend = rand_below_us(2) ? 0x48 : 0x44;
                p->texture = *D_L01_00221118_00369E28[105];
            }
        }
        for (i = 0; i < m + 4; i++) {
            s32 life;
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[1], rand_range_us(-0.5f, 1.0f) * DEG_TO_RAD(1.0f));
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[2], rand_range_us(-1.0f, 1.0f) * DEG_TO_RAD(1.0f));
            vec_set_length_us(vel, vel, rand_range_us(0.1f, 0.4f));
            life = rand_int_us(20, 40);
            p = particle_spawn_sprite_us(pos, vel, life, 0x5A182, rand_int_us(-1, -3), 0x20, 0, 84000.0f, 168000.0f, 0.0f, 0);
            if (p != 0) {
                p->blend = rand_below_us(2) ? 0x48 : 0x44;
                p->texture = *D_L01_00221118_00369E28[23];
            }
        }
        for (i = 0; i < m; i++) {
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[1], rand_range_us(-2.5f, 1.0f) * DEG_TO_RAD(1.0f));
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[2], rand_range_us(-4.0f, 4.0f) * DEG_TO_RAD(1.0f));
            vec_set_length_us(vel, vel, rand_range_us(0.1f, 0.5f));
            p = particle_spawn_sprite_us(pos, vel, rand_int_us(20, 40), 0x5A182, -1, 0x30, 0, 63000.004f, 21000.0f, 0.0f, 0);
            if (p != 0) {
                p->blend = rand_below_us(2) ? 0x48 : 0x44;
                p->texture = *D_L01_00221118_00369E28[34];
            }
            vec_set_length_us(vel, vel, rand_range_us(0.25f, 0.5f));
        }
        for (i = 0; i < m; i++) {
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[1], rand_range_us(-2.5f, 1.0f) * DEG_TO_RAD(1.0f));
            vec_rotate_axis_us(vel, vel, &D_001A4BE0_00369E28.body_moby->matrix[2], rand_range_us(-4.0f, 4.0f) * DEG_TO_RAD(1.0f));
            vec_set_length_us(vel, vel, rand_range_us(0.1f, 0.4f));
            particle_spawn_spark_us(pos, vel, 0x4005A182, -1.0f, -0.00555555569f);
        }
    }
}
/* localdecomp:end func_L01_00368FE8 */
