#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern s32 frame_counter;

/* localdecomp:start func_L30_00352050 */
#include "vu0.h"
__asm__(".extern D_L30_001DF2C0, 16");
__asm__(".extern D_L30_001DDA18, 4");
__asm__(".extern D_L30_001DDA1C, 4");
extern s32 frame_counter;
extern f32 vidcomic_flame_fire_puff_size;
extern f32 vidcomic_flame_fire_puff_offset;
extern u8 D_L30_001E2120[];
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void vec_scale(void *, void *, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern u32 colour_swap_channels(u32, s32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

/* Every tenth frame, spawns a fire puff near the nozzle, thrown in a random direction. */
void vidcomic_flamethrower_fire_puff(s32 moby, void *position, void *velocity) {
    vu0_v4 pos;
    vu0_v4 v;
    f32 s;
    f32 pitch;
    f32 yaw;
    u32 c1;
    u32 c2;

    if (frame_counter % 10 != 0) {
        return;
    }
    s = vidcomic_flame_fire_puff_size;
    pitch = rand_range(0.261799395f, 1.04719758f);
    yaw = rand_angle();
    vec_scale(&v, D_L30_001E2120, vidcomic_flame_fire_puff_offset);
    vec_add_ab(&pos, &v, &pos);
    dir_from_angles(&pos, rand_range(7.0f, 10.5f) * 0.0200000014f * 0.7f, yaw, pitch);
    vec_scale(&v, D_L30_001E2120, vidcomic_flame_fire_puff_offset);
    vec_add_ba(&pos, &v, &pos);
    vec_add_ba(&pos, &pos, velocity);
    c1 = colour_swap_channels(0x4F007FFF, 0);
    c2 = colour_swap_channels(0x1F00007F, 0);
    particle_spawn_fire_puff(position, &pos, c1, c2, rand_int(0x21, 0x36), 1, -1, -1, 0, s * 40000.0f);
}
/* localdecomp:end func_L30_00352050 */

/* localdecomp:start func_L30_00352208 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00352208;
typedef struct { u8 pad[0x18]; f32 aim_angle; s32 frames_active; } VidcomicFlameEmitVars;
typedef struct { u8 pad[0x10]; V4_00352208 pos; u8 pad20[0x68 - 0x20]; VidcomicFlameEmitVars *x68; } O_00352208;
typedef struct { u8 pad[0xAA]; s16 xAA; } M_00352208;
typedef struct { u8 pad[0xE0]; V4_00352208 xE0; } H_00352208;
typedef struct {
    u8 pad[0x88]; f32 x88;
    u8 pad8C[0x110 - 0x8C]; V4_00352208 x110;
    u8 pad120[0x1B24 - 0x120]; M_00352208 *x1B24;
    u8 pad1B28[0x25C0 - 0x1B28]; H_00352208 *x25C0;
} VidcomicEmitHeroView;

extern VidcomicEmitHeroView hero;
__asm__(".extern D_L30_001DD868, 4");
__asm__(".extern D_L30_001DD864, 4");
__asm__(".extern D_L30_001DD860, 4");
__asm__(".extern D_L30_001DD8A0, 4");
__asm__(".extern D_L30_001DD8A4, 4");
__asm__(".extern D_L30_001DDA34, 4");
__asm__(".extern D_L30_001DDA30, 4");
__asm__(".extern D_L30_001DD9E0, 4");
__asm__(".extern D_L30_001DD9E4, 4");
__asm__(".extern D_L30_001DDA20, 4");
__asm__(".extern D_L30_001DD974, 1");
__asm__(".extern D_L30_001DD975, 1");
__asm__(".extern D_L30_001DD976, 1");
__asm__(".extern D_L30_001DD977, 1");
__asm__(".extern D_L30_001DD979, 1");
__asm__(".extern D_L30_001DD984, 4");
__asm__(".extern D_L30_001DD998, 4");
__asm__(".extern D_L30_001DD99C, 4");
__asm__(".extern D_L30_001DD9F0, 4");
__asm__(".extern D_L30_001DD994, 4");
__asm__(".extern D_L30_001DD97C, 4");
__asm__(".extern D_L30_001DD980, 4");
__asm__(".extern D_L30_001DD98C, 4");
__asm__(".extern D_L30_001DD990, 4");
__asm__(".extern D_L30_001DD988, 4");
__asm__(".extern D_L30_001DD9F4, 4");
__asm__(".extern D_L30_001DD9D0, 4");
__asm__(".extern D_L30_001DD9C4, 4");
__asm__(".extern D_L30_001DD9CC, 4");
__asm__(".extern D_L30_001DD9D4, 4");
__asm__(".extern D_L30_001DD9D8, 4");
__asm__(".extern D_L30_001DD9C8, 4");
__asm__(".extern D_L30_001DD9F8, 4");
__asm__(".extern D_L30_001DD9E8, 4");
__asm__(".extern D_L30_001DD9A8, 4");
__asm__(".extern D_L30_001DD9A0, 4");
__asm__(".extern D_L30_001DD9A4, 4");
__asm__(".extern D_L30_001DD9EC, 4");
__asm__(".extern D_L30_001DD9B8, 4");
__asm__(".extern D_L30_001DD9B4, 4");
__asm__(".extern D_L30_001DD9FC, 4");
__asm__(".extern D_L30_001DD9BC, 4");
__asm__(".extern D_L30_001DD9AC, 4");
__asm__(".extern D_L30_001DD9B0, 4");
__asm__(".extern D_L30_001DDA2C, 4");
__asm__(".extern D_L30_001DD9C0, 4");
__asm__(".extern D_L30_001DDA24, 4");
__asm__(".extern D_L30_001DDA28, 4");
extern s32 vidcomic_flame_warmup_time;
extern f32 vidcomic_flame_aim_spread;
extern f32 vidcomic_flame_trail_damage;
extern f32 vidcomic_flame_speed_max;
extern f32 vidcomic_flame_speed_min;
extern f32 D_L30_001DDA34;
extern f32 vidcomic_flame_damage_drop;
extern f32 vidcomic_flame_stream_speed_min;
extern f32 vidcomic_flame_stream_speed_max;
extern s32 vidcomic_flame_damage_interval;
extern u8 vidcomic_flame_stream1_enabled;
extern u8 vidcomic_flame_stream2_enabled;
extern u8 vidcomic_flame_stream3_enabled;
extern u8 vidcomic_flame_stream4_enabled;
extern u8 vidcomic_flame_hit_glow_enabled;
extern f32 D_L30_001DD984;
extern f32 vidcomic_flame_stream1_speed_min;
extern f32 vidcomic_flame_stream1_speed_max;
extern s32 vidcomic_flame_stream1_count;
extern s32 vidcomic_flame_stream1_life;
extern f32 vidcomic_flame_stream1_size;
extern f32 vidcomic_flame_stream1_end_size;
extern s32 vidcomic_flame_stream1_alpha;
extern s32 vidcomic_flame_stream1_end_alpha;
extern f32 vidcomic_flame_stream1_gravity;
extern s32 vidcomic_flame_stream2_count;
extern s32 vidcomic_flame_stream2_life;
extern f32 vidcomic_flame_stream2_size;
extern f32 vidcomic_flame_stream2_end_size;
extern s32 vidcomic_flame_stream2_alpha;
extern s32 vidcomic_flame_stream2_end_alpha;
extern f32 vidcomic_flame_stream2_gravity;
extern s32 vidcomic_flame_stream3_count;
extern f32 vidcomic_flame_stream3_speed_scale;
extern s32 vidcomic_flame_stream3_life;
extern f32 vidcomic_flame_stream3_size;
extern f32 vidcomic_flame_stream3_end_size;
extern f32 vidcomic_flame_stream4_speed_scale;
extern f32 D_L30_001DD9B8;
extern f32 D_L30_001DD9B4;
extern s32 vidcomic_flame_stream4_count;
extern s32 vidcomic_flame_stream4_life;
extern f32 vidcomic_flame_stream4_size;
extern f32 vidcomic_flame_stream4_end_size;
extern s32 vidcomic_flame_stream4_colour;
extern s32 vidcomic_flame_stream4_alpha;
extern s32 vidcomic_flame_stream4_texture_type;
extern s32 vidcomic_flame_stream4_texture_frame;
extern f32 camera_position[];
extern V4_00352208 D_L30_001E2110;
extern V4_00352208 crawler_coll_hit_point[];
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 *crawler_particle_texture_table[];

extern f32 vidcomic_aim_angle(void);
extern void moby_point_position(void *, s32, void *);
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_projectile_spawn(void *, void *);
extern void vidcomic_ball_damage(u8 *, void *, s32, s32, s32, s32, f32, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_glow(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vidcomic_flamethrower_nozzle_effects(void *, void *, void *);

/* Per-frame output of the vid-comic flamethrower while the hero holds its gadget: finds the
   nozzle and aim angle, launches flame particles and damage on a fixed interval, and spawns the
   streams of fire, glow and smoke. */
void vidcomic_flamethrower_emit(O_00352208 *moby) {
    VidcomicFlameEmitVars *vars = moby->x68;
    f32 warmup;
    f32 angle;
    f32 speed;
    f32 r;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    V4_00352208 aim_velocity;
    V4_00352208 pos;
    V4_00352208 v30;
    V4_00352208 v40;
    V4_00352208 v50;
    V4_00352208 v60;
    V4_00352208 v70;
    V4_00352208 v80;
    V4_00352208 v90;
    V4_00352208 vA0;
    V4_00352208 vB0;
    V4_00352208 vC0;
    V4_00352208 vD0;
    V4_00352208 vE0;
    V4_00352208 vF0;
    V4_00352208 v100;
    V4_00352208 v110;

    warmup = (f32)vars->frames_active / (f32)vidcomic_flame_warmup_time;
    if (warmup > 1.0f) {
        warmup = 1.0f;
    }
    if (hero.x1B24 == 0 || hero.x1B24->xAA != 0x1C7E) {
        return;
    }
    vars->aim_angle = vidcomic_aim_angle();
    moby_point_position(hero.x1B24, 1, &moby->pos);
    angle = angle_add(angle_wrap_front(rand_range(-vidcomic_flame_aim_spread, vidcomic_flame_aim_spread)), vars->aim_angle);
    speed = rand_range(vidcomic_flame_speed_min, vidcomic_flame_speed_max);
    aim_velocity.x = fast_cos(angle) * speed;
    aim_velocity.z = fast_sin(angle) * speed;
    pos = moby->pos;
    pos.y = 100.0f;
    aim_velocity.y = 0.0f;
    if (hero.x88 < camera_position[2] - 1.0f) {
        pos.z += D_L30_001DDA34;
    }
    vec_set_length(&v30, &aim_velocity, warmup * 7.0f);
    v40 = pos;
    v40.z -= vidcomic_flame_damage_drop;
    vec_set_length(&v50, &aim_velocity, rand_range(vidcomic_flame_stream_speed_min, vidcomic_flame_stream_speed_max) * 0.0200000014f);
    v60 = hero.x110;
    v60.z = 0.0f;
    vec_add_ab(&v50, &v50, &v60);
    if (frame_counter % vidcomic_flame_damage_interval == 0 || vars->frames_active == 1) {
        vidcomic_projectile_spawn(&moby->pos, &v50);
        vidcomic_ball_damage((u8 *)moby, &aim_velocity, 0, -1, (s32)&v40, 0, vidcomic_flame_trail_damage, 2.0f);
    }
    if (vidcomic_flame_hit_glow_enabled && coll_sphere_push(&v30, 0, hero.x25C0, 1.25f)) {
        u8 *p;
        vec_scale(&v80, &D_L30_001E2110, 0.05f);
        vec_set_length(&v70, &crawler_coll_hit_point[2], 0.05f);
        vec_add_ba(&v70, &v70, &crawler_coll_hit_point[0]);
        p = particle_spawn_glow(&v70, zero_vector, 0x4F5050FF, 0x102434EE,
                              rand_range(0.4f, 0.7f) * 210000.0f, 1.5f, rand_int(8, 0x11), 1, -1, -1, 1);
        if (p) {
            p[2] = crawler_particle_texture_table[91][0];
        }
    }
    v90 = hero.x25C0->xE0;
    vec_scale(&v90, &v90, D_L30_001DD984);
    v70 = pos;
    vec_set_length(&v80, &aim_velocity, rand_range(vidcomic_flame_stream1_speed_min, vidcomic_flame_stream1_speed_max) * 0.0200000014f);
    vec_sub_ab(&v80, &v80, &v90);
    vec_add_ab(&v80, &v80, &v60);
    for (i = 0; i < vidcomic_flame_stream1_count; i++) {
        if (vidcomic_flame_stream1_enabled) {
            particle_spawn_flame(&v70, &v80, (vidcomic_flame_stream1_life * 5 + 2) / 6, 0x808080, 0x1E,
                              vidcomic_flame_stream1_alpha, vidcomic_flame_stream1_end_alpha, 0,
                              vidcomic_flame_stream1_size * 210000.0f, vidcomic_flame_stream1_end_size * 210000.0f, vidcomic_flame_stream1_gravity);
        }
    }
    vA0 = pos;
    vB0 = v80;
    for (j = 0; j < vidcomic_flame_stream2_count; j++) {
        if (vidcomic_flame_stream2_enabled) {
            u8 *p;
            p = particle_spawn_flame(&vA0, &vB0, (vidcomic_flame_stream2_life * 5 + 2) / 6, 0x800000, 0x1E,
                                  vidcomic_flame_stream2_alpha, vidcomic_flame_stream2_end_alpha, 0,
                                  vidcomic_flame_stream2_size * 210000.0f, vidcomic_flame_stream2_end_size * 210000.0f, vidcomic_flame_stream2_gravity);
            if (p) {
                p[2] = crawler_particle_texture_table[23][0];
                p[3] = rand_below(2) ? 0x44 : 0x48;
            }
        }
    }
    vC0 = aim_velocity;
    vD0 = v50;
    for (k = 0; k < vidcomic_flame_stream3_count; k++) {
        vC0.x = fast_cos(vars->aim_angle) * speed;
        vC0.z = fast_sin(vars->aim_angle) * speed;
        vC0.y = 0.0f;
        vec_set_length(&vD0, &vC0, rand_range(vidcomic_flame_stream_speed_min * vidcomic_flame_stream3_speed_scale, vidcomic_flame_stream_speed_max * vidcomic_flame_stream3_speed_scale) * 0.0200000014f);
        vec_rotate_axis(&vD0, &vD0, D_L30_001E2120, rand_range(-0.14835298f, 0.04363323f));
        if (vidcomic_flame_stream3_enabled) {
            s32 n = (vidcomic_flame_stream3_life * 5 + 2) / 6;
            s32 life = rand_below(0x1E);
            f32 a = vidcomic_flame_stream3_size * 210000.0f;
            f32 b = vidcomic_flame_stream3_end_size * 210000.0f;
            u8 *p = particle_spawn_flame(&pos, &vD0, n, 0x808080, life, 0x7F, 0, 0, a, b,
                                  rand_range_signed(-0.002f, 0.0f));
            if (p) {
                if (rand_below(4)) {
                    p[2] = crawler_particle_texture_table[91][4];
                    p[3] = rand_below(4) ? 0x44 : 0x48;
                } else {
                    p[2] = crawler_particle_texture_table[91][0];
                    p[3] = 0x48;
                }
            }
        }
    }
    vF0 = aim_velocity;
    v100 = v50;
    vF0.x = fast_cos(vars->aim_angle) * speed;
    vF0.z = fast_sin(vars->aim_angle) * speed;
    vF0.y = 0.0f;
    vec_set_length(&v100, &vF0, rand_range(vidcomic_flame_stream_speed_min * vidcomic_flame_stream4_speed_scale, vidcomic_flame_stream_speed_max * vidcomic_flame_stream4_speed_scale) * 0.0200000014f);
    vec_scale(&v110, D_L30_001E2120, D_L30_001DD9B8);
    vec_add_ba(&v100, &v110, &v100);
    vec_scale(&v110, D_L30_001E2120, D_L30_001DD9B4);
    vec_add_ab(&vE0, &v110, &pos);
    for (m = 0; m < vidcomic_flame_stream4_count; m++) {
        if (vidcomic_flame_stream4_enabled) {
            u8 *p = particle_spawn_flame(&vE0, &v100, (vidcomic_flame_stream4_life * 5 + 2) / 6, vidcomic_flame_stream4_colour, 0x1E, vidcomic_flame_stream4_alpha, vidcomic_flame_stream2_end_alpha, 0,
                                  vidcomic_flame_stream4_size * 210000.0f, vidcomic_flame_stream4_end_size * 210000.0f, rand_range_signed(-0.002f, 0.0f));
            if (p) {
                p[3] = rand_below(8) ? 0x48 : 0x44;
                p[2] = crawler_particle_texture_table[vidcomic_flame_stream4_texture_type][vidcomic_flame_stream4_texture_frame];
            }
        }
    }
    vidcomic_flamethrower_nozzle_effects(moby, &pos, &vD0);
    vidcomic_flamethrower_fire_puff((s32)moby, &pos, &vD0);
}
/* localdecomp:end func_L30_00352208 */
