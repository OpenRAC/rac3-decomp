#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"

typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x47]; void *w68; } M_3D5548;
typedef struct {
    void (*fn0)(void *);
} Iface;
typedef struct {
    char pad0[0x30];
    int timer;
    char pad34[0x3E - 0x34];
    unsigned char b62;
    char pad3F[0x40 - 0x3F];
    float f64;
} Vars;
typedef struct {
    char pad0[0x30];
    unsigned char b48;
    char pad31[0x32 - 0x31];
    short h50;
} Obj;

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L12_003D4B18.c, which this file was cut from */
extern f32 fast_atan2(f32, f32);

typedef struct {
    f32 x, y, z, w;
    u8 p10[0x460 - 0x10];
} ExplosionCameraPos;
typedef struct {
    u8 p0[0x170];
    u8 *p170;
} ParticleTextureLists;

/* localdecomp:start func_L12_003D5D08 */
typedef struct { f32 x, y, z, w; } BlastSpriteVector;
extern s32 current_view_index;
__asm__(".extern D_001D52F0, 16");
extern ExplosionCameraPos camera_transform_rilgar[];
extern ParticleTextureLists particle_texture_lists_rilgar;
extern s32 homing_rocket_blast_first_count;
__asm__(".extern D_L12_001DEFB4, 4");
extern s32 homing_rocket_blast_second_count;
__asm__(".extern D_L12_001DEFB8, 4");
extern s32 homing_rocket_blast_third_count;
__asm__(".extern D_L12_001DEFBC, 4");
extern u32 homing_rocket_blast_first_colour;
__asm__(".extern D_L12_001DEFE4, 4");
extern u32 homing_rocket_blast_first_halo_colour;
__asm__(".extern D_L12_001DEFE8, 4");
extern u32 homing_rocket_blast_second_colour;
__asm__(".extern D_L12_001DEFEC, 4");
extern u32 homing_rocket_blast_third_colour;
__asm__(".extern D_L12_001DEFF0, 4");
extern f32 scatter_table_next(void);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns the three bursts of explosion sprites around the rocket, thrown in a fan toward the
   camera; how many of each comes from the level's tuning values. */
void homing_rocket_blast_particles(void *moby_ptr, void *unused) {
    u8 *moby = moby_ptr;
    BlastSpriteVector pos;
    BlastSpriteVector vel;
    ExplosionCameraPos *camera;
    f32 camera_yaw;
    f32 yaw;
    f32 size;
    f32 speed;
    s32 spin;
    s32 i;
    s32 j;
    s32 life;
    u8 *particle;

    camera = &camera_transform_rilgar[current_view_index];
    camera_yaw = fast_atan2(camera->x - *(f32 *)(moby + 0x10), camera->y - *(f32 *)(moby + 0x14));
    for (i = 0; i < homing_rocket_blast_first_count; i++) {
        u8 *g = particle_texture_lists_rilgar.p0;
        spin = rand_range_signed(2.0f, 5.0f);
        pos.x = *(f32 *)(moby + 0x10) + scatter_table_next() * 0.1f * 1.75f;
        pos.y = *(f32 *)(moby + 0x14) + scatter_table_next() * 0.1f * 1.75f;
        pos.z = *(f32 *)(moby + 0x18) + scatter_table_next() * 0.1f * 1.75f * 0.25f;
        size = rand_range(0.6f, 1.0f) * 1.75f;
        speed = rand_range(9.0f, 12.0f) * 1.75f;
        yaw = angle_add(camera_yaw, rand_range_signed(0.0f, 1.3962634f));
        speed *= 0.020000001f;
        vel.x = fast_cos(yaw) * speed;
        vel.y = fast_sin(yaw) * speed;
        vel.z = 0.0f;
        speed = rand_range(0.0f, 12.0f) * 1.75f;
        vel.z = speed * 0.020000001f * 0.25f;
        particle_spawn_sprite(&pos, &vel, (rand_int(30, 50) * 5 + 2) / 6, homing_rocket_blast_first_colour, spin, 0x7F, 0x7F,
                          size * 210000.0f, 3675.0f, 0.00584f, 1);
        spin = -(spin * 2);
        life = (rand_int(30, 50) * 5 + 2) / 6;
        size *= 6.0f;
        particle = particle_spawn_sprite(&pos, &vel, life, homing_rocket_blast_first_halo_colour, spin, 0x30, 0x30,
                              size * 210000.0f, 7350.0f, 0.00584f, 0);
        if (particle != 0) {
            particle[2] = (*(u8 **)(g + 0xD4))[0];
        }
    }
    for (j = 0; j < homing_rocket_blast_second_count; j++) {
        spin = rand_range_signed(2.0f, 5.0f);
        pos.x = *(f32 *)(moby + 0x10) + scatter_table_next() * 0.1f * 1.75f;
        pos.y = *(f32 *)(moby + 0x14) + scatter_table_next() * 0.1f * 1.75f;
        pos.z = *(f32 *)(moby + 0x18) + scatter_table_next() * 0.1f * 1.75f * 0.25f;
        size = rand_range(0.75f, 1.5f) * 1.75f;
        speed = rand_range(9.0f, 12.0f) * 1.75f;
        yaw = angle_add(camera_yaw, rand_range_signed(0.0f, 1.3962634f));
        speed *= 0.020000001f;
        vel.x = fast_cos(yaw) * speed;
        vel.y = fast_sin(yaw) * speed;
        vel.z = 0.0f;
        speed = rand_range(0.0f, 12.0f) * 1.75f;
        vel.z = speed * 0.020000001f * 0.25f;
        particle_spawn_sprite(&pos, &vel, (rand_int(30, 50) * 5 + 2) / 6, homing_rocket_blast_second_colour, spin, 0x7F, 0x7F,
                          size * 210000.0f, 3675.0f, 0.00584f, 5);
    }
    for (j = 0; j < homing_rocket_blast_third_count; j++) {
        spin = rand_range_signed(2.0f, 5.0f);
        pos.x = *(f32 *)(moby + 0x10) + scatter_table_next() * 0.1f * 1.75f;
        pos.y = *(f32 *)(moby + 0x14) + scatter_table_next() * 0.1f * 1.75f;
        pos.z = *(f32 *)(moby + 0x18) + scatter_table_next() * 0.1f * 1.75f * 0.25f;
        size = rand_range(0.6f, 1.0f) * 1.75f;
        speed = rand_range(9.0f, 12.0f) * 1.75f;
        yaw = angle_add(camera_yaw, rand_range_signed(0.0f, 1.3962634f));
        speed *= 0.020000001f;
        vel.x = fast_cos(yaw) * speed;
        vel.y = fast_sin(yaw) * speed;
        vel.z = 0.0f;
        speed = rand_range(0.0f, 12.0f) * 1.75f;
        vel.z = speed * 0.020000001f * 0.25f;
        particle_spawn_sprite(&pos, &vel, (rand_int(30, 50) * 5 + 2) / 6, homing_rocket_blast_third_colour, spin, 0x7F, 0x7F,
                          size * 210000.0f, 3675.0f, 0.00584f, 3);
    }
}
/* localdecomp:end func_L12_003D5D08 */

/* localdecomp:start func_L12_003D63D8 */
#include "vu0.h"


extern s32 current_view_index;
extern ExplosionCameraPos camera_transform_rilgar[];
extern vu0_v4 coll_hit_normal[];
extern ParticleTextureLists particle_texture_lists_rilgar;
extern s32 hero_moby[];
extern s32 homing_rocket_debris_smoke_count;
__asm__(".extern D_L12_001DEFC0, 4");
extern s32 homing_rocket_glare_count;
__asm__(".extern D_L12_001DEFC4, 4");
extern s32 homing_rocket_second_ring_enabled;
__asm__(".extern D_L12_001DEFD4, 4");
extern s32 homing_rocket_first_ring_enabled;
__asm__(".extern D_L12_001DEFD8, 4");
extern u32 homing_rocket_smoke_colour;
__asm__(".extern D_L12_001DEFF4, 4");
extern u32 homing_rocket_ring_colour;
__asm__(".extern D_L12_001DEFF8, 4");
extern s32 homing_rocket_sparse_ring_enabled;
__asm__(".extern D_L12_001DEFFC, 4");

extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern f32 fast_atan2(f32, f32);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern void *particle_spawn_glare(void *, void *, s32, f32);
extern f32 scatter_table_next(void);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern f32 rand_angle(void);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern void draw_callback_add(void *, void *);
extern void homing_rocket_flash_draw(u8 *);

/* Runs the explosion after impact, one effect on each of particular frames of the countdown at
   pvars +0x24 (glares, smoke with debris, and two rings of sprites), queues the flash draw, and
   deletes the moby when the countdown ends. */
void homing_rocket_explosion_update(u8 *moby, u8 *pvars) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 g;
    f32 camera_yaw;
    f32 ang;
    s32 i1, i2, i3, i4, i5;
    u8 *p1, *p2, *p3, *p4;

    if (timer_tick(pvars + 0x24) == 0) {
    {
        ExplosionCameraPos *e = &camera_transform_rilgar[current_view_index];
        camera_yaw = fast_atan2(e->x - *(f32 *)(moby + 0x10), e->y - *(f32 *)(moby + 0x14));
    }
    if (*(s32 *)(pvars + 0x24) == 0x3A) {
        for (i1 = 0; i1 < homing_rocket_glare_count; i1++) {
            rand_direction(&a, 0.52500004f, 0.70000005f);
            a.z *= 0.25f;
            particle_spawn_glare(moby + 0x10, &a, (rand_int(0x19, 0x28) * 5 + 2) / 6, 0.00584f);
        }
    }
    if (*(s32 *)(pvars + 0x24) == 0x39) {
        s32 sign = 1;
        for (i2 = 0; i2 < homing_rocket_debris_smoke_count; i2++) {
            f32 sp, pitch, roll;
            sign = -sign;
            a.x = *(f32 *)(moby + 0x10) + scatter_table_next() * 1.75f;
            a.y = *(f32 *)(moby + 0x14) + scatter_table_next() * 1.75f;
            a.z = *(f32 *)(moby + 0x18) + scatter_table_next() * 1.75f * 0.25f;
            sp = rand_range(0.020000001f, 0.040000003f) * 1.75f;
            pitch = rand_range_signed(0.0f, 1.3962634f);
            roll = angle_add(camera_yaw, rand_range_signed(0.0f, 1.5707964f));
            dir_from_angles(&b, sp, roll, pitch);
            b.z *= 0.25f;
            p1 = particle_spawn_smoke(&a, 0.0f, 1.0f, 1.01f, 551250.0f, sign, &b, homing_rocket_smoke_colour, 0);
            if (p1 != 0) {
                s32 n = rand_int(0x28, 0x46);
                u8 *q = p1 + 0x20;
                *(u8 *)(p1 + 9) = 0x44;
                *(s16 *)(p1 + 0xA) = (n * 5 + 2) / 6;
                *(s32 *)(q + 4) = 3;
                n = rand_int(1, 10);
                *(u8 *)(q + 0xA) = 0x40;
                *(f32 *)(q + 0x1C) = (f32)((n * 5 + 2) / 6);
                *(u8 *)(q + 0xB) = *(u8 *)(p1 + 0xA);
            }
        }
    }
    if (*(s32 *)(pvars + 0x24) == 0x37 && homing_rocket_first_ring_enabled != 0) {
        ang = rand_angle();
        rand_direction(&a, 1.0f, 1.0f);
        vec_sub_ba(&b, &camera_transform_rilgar[current_view_index], moby + 0x10);
        vec3_cross(&c, &b, &a);
        vec_set_length(&c, &c, 1.0f);
        for (i3 = 0; i3 < 100; i3++) {
            s32 k = (s32)rand_range_signed(2.0f, 5.0f);
            vec_rotate_axis(&d, &c, &a, ang);
            vec_set_length(&d, &d, 0.52500004f);
            d.z *= 0.25f;
            p2 = particle_spawn_sprite(moby + 0x10, &d, (rand_int(0x14, 0x1B) * 5 + 2) / 6, homing_rocket_ring_colour, k, 0x4F, 0, 404250.0f,
                                  441000.03f, 0.0f, 1);
            if (p2 != 0) {
                p2[2] = *particle_texture_lists_rilgar.p170;
            }
            ang = angle_add(ang, 0.06346652f);
        }
    }
    if (*(s32 *)(pvars + 0x24) == 0x36 && homing_rocket_second_ring_enabled != 0) {
        ang = rand_angle();
        if (coll_sphere_push(moby + 0x10, 1.0f, 0x14, (void *)hero_moby[0]) != 0) {
            a = coll_hit_normal[0];
            b = coll_hit_normal[-2];
        } else {
            rand_direction(&a, 1.0f, 1.0f);
            b = *(vu0_v4 *)(moby + 0x10);
        }
        vec_set_length(&a, &a, 0.05f);
        vec_add_ba(&b, &b, &a);
        vec_set_length(&a, &a, 1.0f);
        vec_sub_ba(&c, &camera_transform_rilgar[current_view_index], moby + 0x10);
        vec3_cross(&d, &c, &a);
        vec_set_length(&d, &d, 1.0f);
        if (homing_rocket_sparse_ring_enabled != 0) {
            for (i4 = 0; i4 < 100; i4++) {
                s32 k = (s32)rand_range_signed(2.0f, 5.0f);
                vec_rotate_axis(&g, &d, &a, ang);
                vec_set_length(&g, &g, rand_range(5.0f, 9.0f) * 0.020000001f * 1.75f);
                g.z *= 0.25f;
                if (i4 % 3 == 0) {
                    p3 = particle_spawn_sprite(&b, &g, (rand_int(0x14, 0x1B) * 5 + 2) / 6, homing_rocket_ring_colour, k, 0x4F, 0, 404250.0f,
                                          441000.03f, 0.0f, 1);
                    if (p3 != 0) {
                        p3[2] = *particle_texture_lists_rilgar.p170;
                    }
                }
                ang = angle_add(ang, 0.06346652f);
            }
        } else {
            for (i5 = 0; i5 < 100; i5++) {
                s32 k = (s32)rand_range_signed(2.0f, 5.0f);
                vec_rotate_axis(&g, &d, &a, ang);
                vec_set_length(&g, &g, 0.52500004f);
                g.z *= 0.25f;
                p4 = particle_spawn_sprite(&b, &g, (rand_int(0x14, 0x1B) * 5 + 2) / 6, homing_rocket_ring_colour, k, 0x4F, 0, 404250.0f,
                                      441000.03f, 0.0f, 1);
                if (p4 != 0) {
                    p4[2] = *particle_texture_lists_rilgar.p170;
                }
                ang = angle_add(ang, 0.06346652f);
            }
        }
    }
    timer_tick(pvars + 0x34);
    draw_callback_add(homing_rocket_flash_draw, moby);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L12_003D63D8 */

/* localdecomp:start func_L12_003D6C70 */
typedef struct {
    f32 m[4][4];
    s32 c40, c44, c48, c4C;
    s32 x50, x54, x58;
    f32 x5C, x60;
    s32 x64;
    f32 x68, x6C;
    long x70, x78, x80, x88;
    vu0_v4 axis;
    vu0_v4 r[6];
} ExplosionFlashQuad;
extern s32 homing_rocket_screen_flash_enabled;
__asm__(".extern D_L12_001DEFCC, 4");
extern f32 homing_rocket_glow_start_size;
__asm__(".extern D_L12_001DF000, 4");
extern f32 homing_rocket_glow_end_size;
__asm__(".extern D_L12_001DF004, 4");
extern s32 homing_rocket_blast_quad_enabled;
__asm__(".extern D_L12_001DEFD0, 4");
extern f32 homing_rocket_blast_quad_alpha_step;
__asm__(".extern D_L12_001DF008, 4");
__asm__(".extern D_001D52F0, 16");
typedef struct {
    u8 pad0[0x150];
    s16 h150;
    s16 h152;
} ScreenFlashSize;
extern ScreenFlashSize screen_state;
extern void packet_set_gs_register(s32, u32);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern void homing_rocket_glow_draw(void *, s32, f32, f32);
extern void gravity_direction(void *, void *, s32);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_draw(ExplosionFlashQuad *, vu0_v4 *, s32);

/* Draw callback for the explosion: flashes the whole screen for the first frames when flagged,
   draws a growing then shrinking glow quad, and a fading camera-facing quad at the blast. */
void homing_rocket_flash_draw(u8 *moby) {
    ExplosionFlashQuad quad;
    u8 *pvars;
    s32 n;
    s32 colour;
    f32 size;
    f32 k;

    pvars = *(u8 **)(moby + 0x68);
    if (homing_rocket_screen_flash_enabled != 0) {
        if (0x32 - *(s32 *)(pvars + 0x24) < 2 && *(s32 *)(pvars + 0x34) != 0) {
            packet_set_gs_register(0x42, 0x48);
            fx_screen_rect(0, screen_state.h152, 0, screen_state.h150, (s32)0x80808080);
        }
    }
    if (*(s32 *)(pvars + 0x30) != 0) {
        n = 0x32 - *(s32 *)(pvars + 0x24);
        if (n < 10) {
            size = homing_rocket_glow_start_size + (homing_rocket_glow_end_size - homing_rocket_glow_start_size) * ((f32)n / 10.0f);
            homing_rocket_glow_draw(moby + 0x10, 0x3B, size, 0.5f);
        } else if ((u32)(*(s32 *)(pvars + 0x24) - 0x2E) < 4) {
            n = *(s32 *)(pvars + 0x24) - 0x2D;
            size = homing_rocket_glow_start_size + (homing_rocket_glow_end_size - homing_rocket_glow_start_size) * ((f32)n / 10.0f);
            homing_rocket_glow_draw(moby + 0x10, 0x3B, size, 0.5f);
        }
    }
    if (homing_rocket_blast_quad_enabled != 0) {
        if (*(s32 *)(pvars + 0x34) != 0) {
            gravity_direction(moby + 0x10, &quad.axis, 1);
            size = (f32)*(s32 *)(pvars + 0x34);
            size = size * homing_rocket_blast_quad_alpha_step;
            fx_quad_setup(&quad, 0xB, 4, 0x80);
            colour = ((s32)(size * 255.0f) << 24) | 0xFFFFFF;
            k = 0.075f;
            quad.x50 = 0;
            quad.x54 = 0;
            quad.x58 = 0;
            quad.x5C = 1.0f;
            quad.x60 = 1.0f;
            quad.c4C = colour;
            quad.c48 = colour;
            quad.c44 = colour;
            quad.c40 = colour;
            quad.x64 = 0;
            quad.x68 = 1.0f;
            quad.x6C = 1.0f;
            vec_sub_ab(&quad.r[0], moby + 0x10, &camera_transform_rilgar[current_view_index]);
            vec_set_length(&quad.r[1], &quad.r[0], 0.1f);
            vec_add_ba(&quad.r[2], &camera_transform_rilgar[current_view_index], &quad.r[1]);
            vec3_cross(&quad.r[3], &quad.r[0], &quad.axis);
            vec_set_length(&quad.r[3], &quad.r[3], k);
            vec3_cross(&quad.r[4], &quad.r[3], &quad.r[0]);
            vec_set_length(&quad.r[4], &quad.r[4], k);
            vec_add_ab(&quad.r[5], &quad.r[2], &quad.r[4]);
            vec_add_ab(&quad.m[0], &quad.r[5], &quad.r[3]);
            vec_sub_ab(&quad.m[1], &quad.r[5], &quad.r[3]);
            vec_sub_ab(&quad.r[5], &quad.r[2], &quad.r[4]);
            vec_add_ba(&quad.m[2], &quad.r[5], &quad.r[3]);
            vec_sub_ab(&quad.m[3], &quad.r[5], &quad.r[3]);
            fx_quad_draw(&quad, 0, 0);
        }
    }
}
/* localdecomp:end func_L12_003D6C70 */

/* localdecomp:start func_L12_003D6FC0 */
typedef struct { f32 u, v; } GlowQuadUv;
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    GlowQuadUv uv[4];
    long x70, x78, x80, x88;
} CameraGlowQuad;

typedef struct { vu0_v4 pos; u8 p10[0x1C0]; vu0_v4 up; u8 p1E0[0x460 - 0x1E0]; } GlowQuadCamera;

extern vu0_v4 homing_rocket_glow_corners[4];
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void world_to_screen_uv(void *, f32 *, f32 *);
/* `packet_set_gs_register`(s32, u32) as this file declares it; its definition in frontbin takes unsigned long
 * and retail sets $a1 the 64-bit way, so the calls cast to that */
extern void packet_set_gs_register(s32, u32);

/* Draws a camera-facing quad of texture n and the given size at p, moved g toward the camera and
   squashed vertically to a quarter, in two passes with different pixel test settings. */
void homing_rocket_glow_draw(void *pos, s32 texture, f32 size, f32 camera_offset) {
    CameraGlowQuad q;
    vu0_v4 basis[4];
    vu0_v4 shift;
    s32 i;
    s32 j;
    GlowQuadCamera *camera;

    fx_quad_setup(&q, texture, 1, 0x80);
    q.x88 = 0x800000004A;
    basis[3] = *(vu0_v4 *)pos;
    q.col[3] = 0x80808080;
    q.col[2] = 0x80808080;
    q.col[1] = 0x80808080;
    q.col[0] = 0x80808080;
    q.uv[0].u = 0.0f;
    q.uv[0].v = 0.0f;
    q.uv[1].u = 0.0f;
    q.uv[1].v = 1.0f;
    q.uv[2].u = 1.0f;
    q.uv[2].v = 0.0f;
    q.uv[3].u = 1.0f;
    q.uv[3].v = 1.0f;
    vec_sub_ba(&basis[0], &camera_transform_rilgar[current_view_index], &basis[3]);
    vec_set_length(&basis[0], &basis[0], 1.0f);
    camera = &((GlowQuadCamera *)camera_transform_rilgar)[current_view_index];
    vec3_cross(&basis[1], &basis[0], &camera->up);
    vec_set_length(&basis[1], &basis[1], 1.0f);
    vec3_cross(&basis[2], &basis[1], &basis[0]);
    basis[0].z *= 0.25f;
    basis[1].z *= 0.25f;
    basis[2].z *= 0.25f;
    vec_scale(&shift, &basis[0], camera_offset);
    vec_add_ab(&basis[3], &basis[3], &shift);
    for (i = 0; i < 4; i++) {
        vec_scale(&q.v[i], &homing_rocket_glow_corners[i], size);
        vec4_transform(&q.v[i], &q.v[i], basis);
    }
    ((void (*)(s32, unsigned long))packet_set_gs_register)(0x47, 0x31001);
    fx_quad_draw((void *)&q, 0, 0);
    for (j = 0; j < 4; j++) {
        world_to_screen_uv(&q.v[j], &q.uv[j].u, &q.uv[j].v);
        if (q.uv[j].u > 1.0f) {
            q.uv[j].u = 1.0f;
        } else if (q.uv[j].u < 0.0f) {
            q.uv[j].u = 0.0f;
        }
        if (q.uv[j].v > 1.0f) {
            q.uv[j].v = 1.0f;
        } else if (q.uv[j].v < 0.0f) {
            q.uv[j].v = 0.0f;
        }
    }
    fx_quad_setup(&q, -1, 1, 0x80);
    q.x88 = 0x8000000054;
    ((void (*)(s32, unsigned long))packet_set_gs_register)(0x47, 0x53001);
    fx_quad_draw((void *)&q, 0, 0);
    ((void (*)(s32, unsigned long))packet_set_gs_register)(0x47, 0x5360B);
}
/* localdecomp:end func_L12_003D6FC0 */
