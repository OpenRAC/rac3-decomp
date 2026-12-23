#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* declared by functions of L07_0035DFD0.c, which this file was cut from */
extern f32 angle_add(f32, f32);

/* localdecomp:start func_L07_0035E618 */
#include "vu0.h"
typedef struct { vu0_v4 vel; u8 p10[4]; s32 w14; } EnergyShotVars;
typedef struct { u8 p0[0x10]; vu0_v4 pos; u8 p20[0x48]; EnergyShotVars *p68; } EnergyShotMoby;
extern u8 *particle_texture_lists_l07[];
extern vu0_v4 hero_gravity_down;
extern f32 energy_shot_trail_angles[] __attribute__((section(".sdata")));
extern f32 energy_shot_trail_radius;
__asm__(".extern D_L07_001DD720, 4");
extern f32 energy_shot_trail_spread_speed;
__asm__(".extern D_L07_001DD724, 4");
extern f32 energy_shot_trail_spin_rate_x;
__asm__(".extern D_L07_001DD730, 4");
extern f32 energy_shot_trail_spin_rate_y;
extern f32 energy_shot_trail_spin_rate_z;
extern u8 energy_shot_trail_offsets[8];
__asm__(".extern D_L07_001DD6F0, 8");
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern s32 func_0013D3E0(void);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 rand_below(s32);
extern void vec_jitter(f32 *, f32);
extern u8 *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Emits the energy shot's trail between its previous and current positions: a line of sparks, an
   occasional puff of fire, and three particles from offsets that rotate around it. */
void energy_shot_trail(void *shot, vu0_v4 *pos, vu0_v4 *prev_pos) {
    EnergyShotMoby *m = shot;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 v30;
    vu0_v4 point;
    vu0_v4 step;
    vu0_v4 v60;
    vu0_v4 rotation[3];
    vu0_v4 vA0;
    EnergyShotVars *vars;
    u8 *vp;
    f32 length;
    s32 count;
    s32 i;
    s32 j;
    a = *pos;
    vars = m->p68;
    b = *prev_pos;
    length = vec_length(vars);
    count = (s32)(length / 0.1f);
    point = b;
    vec_sub_ab(&step, &a, &b);
    vec_set_length(&step, &step, length / (f32)count);
    for (i = 0; i < count; i++) {
        s32 life = (s32)rand_range_signed(1.0f, 3.0f);
        f32 speed = rand_range(0.1f, 0.2f);
        s32 r;
        s32 size;
        s32 color;
        u8 *particle;
        vec_scale(&v30, &hero_gravity_down, -(speed * 0.020000001f));
        r = rand_int(3, 6);
        if (func_0013D3E0() & 2) {
            size = 0x40;
            color = 0xFF7F40;
        } else {
            size = 0x60;
            color = 0xFF4040;
        }
        particle = particle_spawn_ember(&point, &v30, (r * 5 + 2) / 6, size, color, life, 126000.01f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&point, &point, &step);
        if (particle != 0) {
            particle[2] = *particle_texture_lists_l07[0x5C / 4];
            particle[3] = (size == 0x40) ? 0x48 : 0x44;
        }
    }
    if (rand_below(2)) {
        s32 color;
        u8 *particle;
        vec_scale(&v60, vars, -0.040000003f);
        color = 0x7F80DFFF;
        vec_jitter(&v60.x, 0.120000005f);
        v60.z += 0.060000002f;
        if (rand_below(2)) color = 0x7F407FFF;
        j = rand_int(8, 0x11);
        particle = particle_spawn_fire_puff(&m->pos, &v60, color, 0xFF0000, j, 0, -1, -1, 0, 157500.0f);
        if (particle != 0) {
            *(f32 *)(particle + 0x2C) = 0.0024f;
            particle[2] = *particle_texture_lists_l07[0xD4 / 4];
        }
    }
    energy_shot_trail_angles[0] = angle_add(energy_shot_trail_angles[0], energy_shot_trail_spin_rate_x * 0.017453292f * 0.020000001f);
    energy_shot_trail_angles[1] = angle_add(energy_shot_trail_angles[1], energy_shot_trail_spin_rate_y * 0.017453292f * 0.020000001f);
    energy_shot_trail_angles[2] = angle_add(energy_shot_trail_angles[2], energy_shot_trail_spin_rate_z * 0.017453292f * 0.020000001f);
    mat3_from_euler_vu0(rotation, energy_shot_trail_angles);
    for (j = 0; j < 3; j++) {
        u8 *particle;
        s32 life;
        vu0_q q1, q2;
        vec_rotate_by_matrix(&vA0, &energy_shot_trail_offsets[j * 0x10], rotation);
        if (vars->w14 >= 6) {
            vec_set_length(&vA0, &vA0, energy_shot_trail_radius);
        } else {
            vec_set_length(&vA0, &vA0, 0.0f);
        }
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(vA0));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(m->pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
        __asm__("sqc2 %1, %0" : "=m"(vA0) : "j"(q2));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(vA0));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(m->pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(v60) : "j"(q1));
        vec_set_length(&v60, &v60, energy_shot_trail_spread_speed * 0.020000001f);
        life = (s32)rand_range_signed(2.0f, 5.0f);
        particle = particle_spawn_sprite(&vA0, &v60, 0xC, 0x802020, life, 0x6F, 0, 126000.01f, rand_range(0.12f, 0.18f) * 210000.0f,
                              0.0f, 6);
        if (particle != 0) {
            particle[3] = rand_below(4) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L07_0035E618 */
