#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/vector.h"
#include "structs/globals_camera.h"
#include "structs/globals_render.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"


/* declared by functions of L12_003D4B18.c, which this file was cut from */
extern f32 fast_atan2(f32, f32);


/* localdecomp:start func_L12_003D5D08 */
extern s32 current_view_index;
__asm__(".extern D_001D52F0, 16");
extern struct CameraTransform camera_transform_rilgar[];
extern HomingRocketBlastParticlesParticleTextureLists particle_texture_lists_rilgar;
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
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);


/* Spawns the three bursts of explosion sprites around the rocket, thrown in a fan toward the
   camera; how many of each comes from the level's tuning values. */
void homing_rocket_blast_particles(void *moby_ptr, void *unused) {
    struct Moby *moby = moby_ptr;
    Vec4f pos;
    Vec4f vel;
    struct CameraTransform *camera;
    f32 camera_yaw;
    f32 yaw;
    f32 size;
    f32 speed;
    s32 spin;
    s32 i;
    s32 j;
    s32 life;
    struct Particle *particle;

    camera = &camera_transform_rilgar[current_view_index];
    camera_yaw = fast_atan2(camera->pos - moby->position.x, camera->y - moby->position.y);
    for (i = 0; i < homing_rocket_blast_first_count; i++) {
        HomingRocketBlastParticlesData *g = particle_texture_lists_rilgar.unk_00;
        spin = rand_range_signed(2.0f, 5.0f);
        pos.x = moby->position.x + scatter_table_next() * 0.1f * 1.75f;
        pos.y = moby->position.y + scatter_table_next() * 0.1f * 1.75f;
        pos.z = moby->position.z + scatter_table_next() * 0.1f * 1.75f * 0.25f;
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
            particle->texture = (g->unk_D4)[0];
        }
    }
    for (j = 0; j < homing_rocket_blast_second_count; j++) {
        spin = rand_range_signed(2.0f, 5.0f);
        pos.x = moby->position.x + scatter_table_next() * 0.1f * 1.75f;
        pos.y = moby->position.y + scatter_table_next() * 0.1f * 1.75f;
        pos.z = moby->position.z + scatter_table_next() * 0.1f * 1.75f * 0.25f;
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
        pos.x = moby->position.x + scatter_table_next() * 0.1f * 1.75f;
        pos.y = moby->position.y + scatter_table_next() * 0.1f * 1.75f;
        pos.z = moby->position.z + scatter_table_next() * 0.1f * 1.75f * 0.25f;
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


extern vu0_v4 coll_hit_normal[];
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
extern void rand_direction(void *, f32, f32);
extern struct Particle *particle_spawn_glare(void *, void *, s32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern struct Particle *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern f32 rand_angle(void);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern void draw_callback_add(void *, void *);
extern void homing_rocket_flash_draw(struct Moby *);

/* Runs the explosion after impact, one effect on each of particular frames of the countdown at
   pvars +0x24 (glares, smoke with debris, and two rings of sprites), queues the flash draw, and
   deletes the moby when the countdown ends. */
void homing_rocket_explosion_update(struct Moby *moby, struct HomingRocketVars *pvars) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 g;
    f32 camera_yaw;
    f32 ang;
    s32 i1, i2, i3, i4, i5;
    struct HomingRocketExplosionRecord2 *p1; u8 *p2, *p3, *p4;

    if (timer_tick(&pvars->timer_24) == 0) {
    {
        struct CameraTransform *e = &camera_transform_rilgar[current_view_index];
        camera_yaw = fast_atan2(e->pos - moby->position.x, e->y - moby->position.y);
    }
    if (pvars->timer_24 == 0x3A) {
        for (i1 = 0; i1 < homing_rocket_glare_count; i1++) {
            rand_direction(&a, 0.52500004f, 0.70000005f);
            a.z *= 0.25f;
            particle_spawn_glare(&moby->position, &a, (rand_int(0x19, 0x28) * 5 + 2) / 6, 0.00584f);
        }
    }
    if (pvars->timer_24 == 0x39) {
        s32 sign = 1;
        for (i2 = 0; i2 < homing_rocket_debris_smoke_count; i2++) {
            f32 sp, pitch, roll;
            sign = -sign;
            a.x = moby->position.x + scatter_table_next() * 1.75f;
            a.y = moby->position.y + scatter_table_next() * 1.75f;
            a.z = moby->position.z + scatter_table_next() * 1.75f * 0.25f;
            sp = rand_range(0.020000001f, 0.040000003f) * 1.75f;
            pitch = rand_range_signed(0.0f, 1.3962634f);
            roll = angle_add(camera_yaw, rand_range_signed(0.0f, 1.5707964f));
            dir_from_angles(&b, sp, roll, pitch);
            b.z *= 0.25f;
            p1 = (struct HomingRocketExplosionRecord2 *)particle_spawn_smoke(&a, 0.0f, 1.0f, 1.01f, 551250.0f, sign, &b, homing_rocket_smoke_colour, 0);
            if (p1 != 0) {
                s32 n = rand_int(0x28, 0x46);
                struct HomingRocketExplosionRecord *q = p1->unk_20;
                p1->unk_09 = 0x44;
                p1->unk_0A = (n * 5 + 2) / 6;
                q->unk_04 = 3;
                n = rand_int(1, 10);
                q->unk_0A = 0x40;
                q->unk_1C = (f32)((n * 5 + 2) / 6);
                q->unk_0B = (u8)(p1)->unk_0A;
            }
        }
    }
    if (pvars->timer_24 == 0x37 && homing_rocket_first_ring_enabled != 0) {
        ang = rand_angle();
        rand_direction(&a, 1.0f, 1.0f);
        vec_sub_ba(&b, &camera_transform_rilgar[current_view_index], &moby->position);
        vec3_cross(&c, &b, &a);
        vec_set_length(&c, &c, 1.0f);
        for (i3 = 0; i3 < 100; i3++) {
            s32 k = (s32)rand_range_signed(2.0f, 5.0f);
            vec_rotate_axis(&d, &c, &a, ang);
            vec_set_length(&d, &d, 0.52500004f);
            d.z *= 0.25f;
            p2 = particle_spawn_sprite(&moby->position, &d, (rand_int(0x14, 0x1B) * 5 + 2) / 6, homing_rocket_ring_colour, k, 0x4F, 0, 404250.0f,
                                  441000.03f, 0.0f, 1);
            if (p2 != 0) {
                p2[2] = *particle_texture_lists_rilgar.unk_170;
            }
            ang = angle_add(ang, 0.06346652f);
        }
    }
    if (pvars->timer_24 == 0x36 && homing_rocket_second_ring_enabled != 0) {
        ang = rand_angle();
        if (coll_sphere_push(&moby->position, 1.0f, 0x14, (void *)hero_moby[0]) != 0) {
            a = coll_hit_normal[0];
            b = coll_hit_normal[-2];
        } else {
            rand_direction(&a, 1.0f, 1.0f);
            b = moby->position;
        }
        vec_set_length(&a, &a, 0.05f);
        vec_add_ba(&b, &b, &a);
        vec_set_length(&a, &a, 1.0f);
        vec_sub_ba(&c, &camera_transform_rilgar[current_view_index], &moby->position);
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
                        p3[2] = *particle_texture_lists_rilgar.unk_170;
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
                    p4[2] = *particle_texture_lists_rilgar.unk_170;
                }
                ang = angle_add(ang, 0.06346652f);
            }
        }
    }
    timer_tick(&pvars->timer_34);
    draw_callback_add(homing_rocket_flash_draw, moby);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L12_003D63D8 */

/* localdecomp:start func_L12_003D6C70 */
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
extern struct ScreenState screen_state;
extern void packet_set_gs_register(s32, u32);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern void homing_rocket_glow_draw(void *, s32, f32, f32);
extern void gravity_direction(void *, void *, s32);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(ExplosionFlashQuad *, vu0_v4 *, s32);

/* Draw callback for the explosion: flashes the whole screen for the first frames when flagged,
   draws a growing then shrinking glow quad, and a fading camera-facing quad at the blast. */
void homing_rocket_flash_draw(struct Moby *moby) {
    ExplosionFlashQuad quad;
    struct HomingRocketFlashVars *pvars;
    s32 n;
    s32 colour;
    f32 size;
    f32 k;

    pvars = moby->pvar;
    if (homing_rocket_screen_flash_enabled != 0) {
        if (0x32 - pvars->unk_24 < 2 && pvars->size != 0) {
            packet_set_gs_register(0x42, 0x48);
            fx_screen_rect(0, screen_state.height, 0, screen_state.width, (s32)0x80808080);
        }
    }
    if (pvars->unk_30 != 0) {
        n = 0x32 - pvars->unk_24;
        if (n < 10) {
            size = homing_rocket_glow_start_size + (homing_rocket_glow_end_size - homing_rocket_glow_start_size) * ((f32)n / 10.0f);
            homing_rocket_glow_draw(&moby->position, 0x3B, size, 0.5f);
        } else if ((u32)(pvars->unk_24 - 0x2E) < 4) {
            n = pvars->unk_24 - 0x2D;
            size = homing_rocket_glow_start_size + (homing_rocket_glow_end_size - homing_rocket_glow_start_size) * ((f32)n / 10.0f);
            homing_rocket_glow_draw(&moby->position, 0x3B, size, 0.5f);
        }
    }
    if (homing_rocket_blast_quad_enabled != 0) {
        if (pvars->size != 0) {
            gravity_direction(&moby->position, &quad.axis, 1);
            size = (f32)pvars->size;
            size = size * homing_rocket_blast_quad_alpha_step;
            fx_quad_setup(&quad, 0xB, 4, 0x80);
            colour = ((s32)(size * 255.0f) << 24) | 0xFFFFFF;
            k = 0.075f;
            quad.unk_50 = 0;
            quad.unk_54 = 0;
            quad.unk_58 = 0;
            quad.unk_5C = 1.0f;
            quad.unk_60 = 1.0f;
            quad.unk_4C = colour;
            quad.unk_48 = colour;
            quad.unk_44 = colour;
            quad.unk_40 = colour;
            quad.unk_64 = 0;
            quad.unk_68 = 1.0f;
            quad.unk_6C = 1.0f;
            vec_sub_ab(&quad.r[0], &moby->position, &camera_transform_rilgar[current_view_index]);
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
typedef struct {
    /* 0x00 */ f32 u, v;
} GlowQuadUv;
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    GlowQuadUv uv[4];
    long unk_70, unk_78, unk_80, unk_88;
} CameraGlowQuad;


extern vu0_v4 homing_rocket_glow_corners[4];
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void world_to_screen_uv(void *, f32 *, f32 *);
/* `packet_set_gs_register`(s32, u32) as this file declares it; its definition in frontbin takes unsigned long
 * and retail sets $a1 the 64-bit way, so the calls cast to that */

/* Draws a camera-facing quad of texture n and the given size at p, moved g toward the camera and
   squashed vertically to a quarter, in two passes with different pixel test settings. */
void homing_rocket_glow_draw(void *pos, s32 texture, f32 size, f32 camera_offset) {
    CameraGlowQuad q;
    vu0_v4 basis[4];
    vu0_v4 shift;
    s32 i;
    s32 j;
    struct CameraTransform *camera;

    fx_quad_setup(&q, texture, 1, 0x80);
    q.unk_88 = 0x800000004A;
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
    camera = &((struct CameraTransform *)camera_transform_rilgar)[current_view_index];
    vec3_cross(&basis[1], &basis[0], &camera->unk_1D0);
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
    q.unk_88 = 0x8000000054;
    ((void (*)(s32, unsigned long))packet_set_gs_register)(0x47, 0x53001);
    fx_quad_draw((void *)&q, 0, 0);
    ((void (*)(s32, unsigned long))packet_set_gs_register)(0x47, 0x5360B);
}
/* localdecomp:end func_L12_003D6FC0 */
