#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"
#include "structs/vector.h"
#include "structs/globals_camera.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `homing_rocket_blast_particles`: 60 Hz values (1/60 step, gravity 0.00584 *
 * 25/36, lifetime without the 5/6 scale).
 */
/* localdecomp:start func_L12_003D4058 */
extern s32 current_view_index_us;
__asm__(".extern D_001D52F0, 16");
extern struct CameraTransform camera_transform_rilgar_us[];
extern HomingRocketBlastParticlesParticleTextureLists particle_texture_lists_rilgar_us;
extern s32 homing_rocket_blast_first_count_us;
__asm__(".extern D_L12_001DEFF4, 4");
extern s32 homing_rocket_blast_second_count_us;
__asm__(".extern D_L12_001DEFF8, 4");
extern s32 homing_rocket_blast_third_count_us;
__asm__(".extern D_L12_001DEFFC, 4");
extern u32 D_L12_001DF024_003D4058;
__asm__(".extern D_L12_001DF024_003D4058, 4");
extern u32 D_L12_001DF028_003D4058;
__asm__(".extern D_L12_001DF028_003D4058, 4");
extern u32 homing_rocket_blast_second_colour_us;
__asm__(".extern D_L12_001DF02C, 4");
extern u32 D_L12_001DF030_003D4058;
__asm__(".extern D_L12_001DF030_003D4058, 4");
extern f32 scatter_table_next(void);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);


/* Spawns the three bursts of explosion sprites around the rocket, thrown in a fan toward the
   camera; how many of each comes from the level's tuning values. */
void homing_rocket_blast_particles_us(void *o, void *unused) {
    struct HomingRocketBlastRecord *self = o;
    Vec4f pos;
    Vec4f vel;
    struct CameraTransform *p;
    f32 ang;
    f32 a;
    f32 s;
    f32 t;
    s32 n;
    s32 i;
    s32 j;
    s32 life;
    struct Particle *q;

    p = &camera_transform_rilgar_us[current_view_index_us];
    ang = fast_atan2_us(p->pos - self->unk_10, p->y - self->unk_14);
    for (i = 0; i < homing_rocket_blast_first_count_us; i++) {
        HomingRocketBlastParticlesData *g = particle_texture_lists_rilgar_us.unk_00;
        n = rand_range_signed_us(2.0f, 5.0f);
        pos.x = self->unk_10 + scatter_table_next() * 0.1f * 1.75f;
        pos.y = self->unk_14 + scatter_table_next() * 0.1f * 1.75f;
        pos.z = self->unk_18 + scatter_table_next() * 0.1f * 1.75f * 0.25f;
        s = rand_range_us(0.6f, 1.0f) * 1.75f;
        t = rand_range_us(9.0f, 12.0f) * 1.75f;
        a = angle_add_us(ang, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
        t *= NTSC_FRAME_TIME;
        vel.x = fast_cos_us(a) * t;
        vel.y = fast_sin_us(a) * t;
        vel.z = 0.0f;
        t = rand_range_us(0.0f, 12.0f) * 1.75f;
        vel.z = t * NTSC_FRAME_TIME * 0.25f;
        particle_spawn_sprite_us(&pos, &vel, rand_int_us(30, 50), D_L12_001DF024_003D4058, n, 0x7F, 0x7F,
                          s * 210000.0f, 3675.0f, 0.004055556f, 1);
        n = -(n * 2);
        life = rand_int_us(30, 50);
        s *= 6.0f;
        q = particle_spawn_sprite_us(&pos, &vel, life, D_L12_001DF028_003D4058, n, 0x30, 0x30,
                              s * 210000.0f, 7350.0f, 0.004055556f, 0);
        if (q != 0) {
            q->texture = (g->unk_D4)[0];
        }
    }
    for (j = 0; j < homing_rocket_blast_second_count_us; j++) {
        n = rand_range_signed_us(2.0f, 5.0f);
        pos.x = self->unk_10 + scatter_table_next() * 0.1f * 1.75f;
        pos.y = self->unk_14 + scatter_table_next() * 0.1f * 1.75f;
        pos.z = self->unk_18 + scatter_table_next() * 0.1f * 1.75f * 0.25f;
        s = rand_range_us(0.75f, 1.5f) * 1.75f;
        t = rand_range_us(9.0f, 12.0f) * 1.75f;
        a = angle_add_us(ang, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
        t *= NTSC_FRAME_TIME;
        vel.x = fast_cos_us(a) * t;
        vel.y = fast_sin_us(a) * t;
        vel.z = 0.0f;
        t = rand_range_us(0.0f, 12.0f) * 1.75f;
        vel.z = t * NTSC_FRAME_TIME * 0.25f;
        particle_spawn_sprite_us(&pos, &vel, rand_int_us(30, 50), homing_rocket_blast_second_colour_us, n, 0x7F, 0x7F,
                          s * 210000.0f, 3675.0f, 0.004055556f, 5);
    }
    for (j = 0; j < homing_rocket_blast_third_count_us; j++) {
        n = rand_range_signed_us(2.0f, 5.0f);
        pos.x = self->unk_10 + scatter_table_next() * 0.1f * 1.75f;
        pos.y = self->unk_14 + scatter_table_next() * 0.1f * 1.75f;
        pos.z = self->unk_18 + scatter_table_next() * 0.1f * 1.75f * 0.25f;
        s = rand_range_us(0.6f, 1.0f) * 1.75f;
        t = rand_range_us(9.0f, 12.0f) * 1.75f;
        a = angle_add_us(ang, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
        t *= NTSC_FRAME_TIME;
        vel.x = fast_cos_us(a) * t;
        vel.y = fast_sin_us(a) * t;
        vel.z = 0.0f;
        t = rand_range_us(0.0f, 12.0f) * 1.75f;
        vel.z = t * NTSC_FRAME_TIME * 0.25f;
        particle_spawn_sprite_us(&pos, &vel, rand_int_us(30, 50), D_L12_001DF030_003D4058, n, 0x7F, 0x7F,
                          s * 210000.0f, 3675.0f, 0.004055556f, 3);
    }
}
/* localdecomp:end func_L12_003D4058 */
