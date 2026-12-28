#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_effects_records.h"
#include "structs/enemies_types.h"
#include "structs/effects_types.h"
#include "structs/globals_camera.h"
#include "structs/particle.h"
extern struct CameraTransform D_L01_001E2AC0_00330C80[];
extern f32 D_L01_002AF490[];
extern u8 particle_type_textures_us[];
extern s32 D_L01_001DCF40;
extern f32 fast_atan2_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* localdecomp:start func_L01_00330C80 */
__asm__(".extern D_L01_001DCF40, 4");

extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 sphere_in_view(void *, s32, f32);
extern void light_moby_spawn(u8 *, u8 *, s32, s32);
extern void func_L01_00331720_00330C80(struct Moby *, f32);
extern void explosion_dome_spawn_us(f32, void *, void *, void *, s32, u8, u8, u8, u8);
extern u8 D_L01_002AF440[];
extern s32 D_001D52F0_00330C80;


/* Spawns an explosion's first effects from its settings: flame and spark particles, an optional
   shockwave dome, a light when it is in view, and area damage. */
void explosion_burst_spawn_us(struct Moby *a0, void *a1, void *a2, f32 f12) {
    vu0_v4 v1;
    vu0_v4 v2;
    struct ExplosionBurstVars *s = a0->pvar;
    struct Particle *e;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 t;
    f32 ang;
    f32 a;
    f32 b;
    f32 c;
    f32 sx;
    f32 sy;

    sx = s->scale * 3.0f * 210000.0f;
    sy = s->scale * 4.5f * 210000.0f;
    e = particle_spawn_flame(&a0->position, a2, 30, s->color_40, 0, 0x64, 0,
                          sx, sy, 0, 0.0f);
    if (e != 0) {
        e->texture = *((ParticleTypeTexturesData *)particle_type_textures_us)->unk_170;
    }
    e = particle_spawn_flame(&a0->position, a2, 30, s->color_44, 0, 0x64, 0,
                          sx, sy, 0, 0.0f);
    if (e != 0) {
        e->texture = **(u8 **)&((ParticleTypeTexturesData *)particle_type_textures_us)->unk_170;
    }
    for (i = 0; i < 2; i++) {
        struct ExplosionBurstSpawnParticleTypeTextures *g = (struct ExplosionBurstSpawnParticleTypeTextures *)particle_type_textures_us;
        e = particle_spawn_flame(&a0->position, a2, 30, s->color_40, 0, 0x7F, 0,
                              sx, sy, 0, 0.0f);
        if (e != 0) {
            e->texture = (((u8 *)g->unk_170))[5];
        }
    }
    for (j = 0; j < 2; j++) {
        struct ExplosionBurstSpawnParticleTypeTextures *g = (struct ExplosionBurstSpawnParticleTypeTextures *)particle_type_textures_us;
        e = particle_spawn_flame(&a0->position, a2, 30, s->color_40, 0, 0x7F, 0,
                              sx, sy, 0, 0.0f);
        if (e != 0) {
            e->texture = (((u8 *)g->unk_170))[6];
        }
    }
    ang = fast_atan2_us(D_L01_001E2AC0_00330C80[D_001D52F0_00330C80].pos - a0->position.x,
                        D_L01_001E2AC0_00330C80[D_001D52F0_00330C80].y - a0->position.y);
    for (k = 0; k < s->unk_20; k++) {
        s32 n;
        struct Particle *q;
        struct ExplosionBurstSpawnParticleTypeTextures *g;

        n = rand_range_signed_us(2.0f, 5.0f);
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.x = a0->position.x + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.y = a0->position.y + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.z = a0->position.z + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        a = rand_range_us(0.6f, 1.0f) * s->scale;
        b = rand_range_us(9.0f, 12.0f) * s->scale;
        c = angle_add_us(ang, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
        b *= NTSC_FRAME_TIME;
        v2.x = fast_cos_us(c) * b;
        v2.y = fast_sin_us(c) * b;
        v2.z = 0.0f;
        b = rand_range_us(0.0f, 12.0f) * s->scale;
        v2.z = b * NTSC_FRAME_TIME;
        vec_add_ba(&v2, &v2, a2);
        particle_spawn_sprite_us(&v1, &v2, rand_int_us(30, 50), s->color_48, n, 0x7F,
                          0x7F, a * 210000.0f, s->scale * 0.01f * 210000.0f, 0.004055556f, 1);
        g = (struct ExplosionBurstSpawnParticleTypeTextures *)particle_type_textures_us;
        n *= -2;
        q = particle_spawn_sprite_us(&v1, &v2, rand_int_us(30, 50), s->color_4C, n, 0x30,
                              0x30, (a *= 6.0f) * 210000.0f, s->scale * 0.02f * 210000.0f, 0.004055556f, 0);
        if (q != 0) {
            q->texture = *(u8 *)g->unk_D4;
        }
    }
    for (m = 0; m < s->unk_24; m++) {
        s32 n;

        n = rand_range_signed_us(2.0f, 5.0f);
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.x = a0->position.x + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.y = a0->position.y + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.z = a0->position.z + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        a = rand_range_us(0.75f, 1.5f) * s->scale;
        b = rand_range_us(9.0f, 12.0f) * s->scale;
        c = angle_add_us(ang, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
        b *= NTSC_FRAME_TIME;
        v2.x = fast_cos_us(c) * b;
        v2.y = fast_sin_us(c) * b;
        v2.z = 0.0f;
        b = rand_range_us(0.0f, 12.0f) * s->scale;
        v2.z = b * NTSC_FRAME_TIME;
        vec_add_ba(&v2, &v2, a2);
        particle_spawn_sprite_us(&v1, &v2, rand_int_us(30, 50), s->color_50, n, 0x7F,
                          0x7F, a * 210000.0f, s->scale * 0.01f * 210000.0f, 0.004055556f, 5);
    }
    for (t = 0; t < s->unk_28; t++) {
        s32 n;

        n = rand_range_signed_us(2.0f, 5.0f);
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.x = a0->position.x + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.y = a0->position.y + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.z = a0->position.z + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        a = rand_range_us(0.6f, 1.0f) * s->scale;
        b = rand_range_us(9.0f, 12.0f) * s->scale;
        c = angle_add_us(ang, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
        b *= NTSC_FRAME_TIME;
        v2.x = fast_cos_us(c) * b;
        v2.y = fast_sin_us(c) * b;
        v2.z = 0.0f;
        b = rand_range_us(0.0f, 12.0f) * s->scale;
        v2.z = b * NTSC_FRAME_TIME;
        vec_add_ba(&v2, &v2, a2);
        particle_spawn_sprite_us(&v1, &v2, rand_int_us(30, 50), s->color_54, n, 0x7F,
                          0x7F, a * 210000.0f, s->scale * 2100.0f, 0.004055556f, 3);
    }
    if (s->unk_1C != 0) {
        s32 col;
        s32 c1;
        s32 c2;
        s32 c3;
        *(vu0_q *)&v2 = 0;
        v2.z = s->scale * 8.0f * NTSC_FRAME_TIME;
        v1 = v2;
        vec_add_ba(&v1, &v1, a2);
        col = s->color_5C;
        c2 = col >> 16;
        c1 = col >> 8;
        c3 = col >> 24;
        explosion_dome_spawn_us(s->scale * 3.5f, a0, &a0->position, &v1, 16, col & 0xFF, c1 & 0xFF, c2 & 0xFF, c3 & 0xFF);
    }
    if (0.0f < f12) {
        v1 = a0->position;
        v1.w = s->scale * 3.0f;
        if (sphere_in_view(&v1, 0, 96.0f) > 0) {
            ExplosionLightTemplate *p = (ExplosionLightTemplate *)D_L01_002AF440;
            p->unk_20.y = f12;
            p->unk_20.z = f12;
            p->unk_20.x = f12;
            light_moby_spawn((u8 *)p, &a0->position, 0, 0);
        }
    }
    if (0.0f < s->damage) {
        func_L01_00331720_00330C80(a0, s->damage);
    }
}
/* localdecomp:end func_L01_00330C80 */
