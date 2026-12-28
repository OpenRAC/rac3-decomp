#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/final_boss_records.h"
#include "structs/enemies_types.h"
#include "structs/globals_camera.h"
#include "structs/globals_enemies.h"
extern s32 current_view_index_us;
extern struct CameraTransform D_L20_001E2E80_003ED568[];
extern f32 D_L20_002C51D0_003ED568[];
extern u8 D_L20_00220258_003ED568[];
extern s32 random_offset_index_final_boss_us;
extern f32 fast_atan2_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* localdecomp:start func_L20_003ED568 */
#include "vu0.h"

__asm__(".extern D_L20_001DF378, 4");
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 sphere_in_view(void *, s32, f32);
extern void light_moby_spawn(u8 *, u8 *, s32, s32);
extern void boss_explosion_damage(struct Moby *, f32);
extern u8 D_L20_002C5180_003ED568[];


typedef struct {
    u8 pad0[0x20];
    vu0_v4 unk_20;
} T_003EF550;


/* The explosion's first burst: flame particles at the center, then the fire, smoke and spark
   sprites counted in the pvars, an effect of size `effect_scale` if it is in view, and area
   damage if the damage is above 0. */
void boss_explosion_burst_us(struct Moby *a0, void *a1, vu0_v4 *a2, f32 f12) {
    vu0_v4 v1;
    vu0_v4 v2;
    struct BossExplosionBurstVars *s = a0->pvar;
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
    e = particle_spawn_flame(&a0->position, a2, 0x1E, s->color_40, 0, 0x64, 0,
                          sx, sy, 0, 0.0f);
    if (e != 0) {
        e->texture = *((DataView2View2View2 *)D_L20_00220258_003ED568)->unk_170;
    }
    e = particle_spawn_flame(&a0->position, a2, 0x1E, s->color_44, 0, 0x64, 0,
                          sx, sy, 0, 0.0f);
    if (e != 0) {
        e->blend = 0x44;
        e->texture = **(u8 **)&((DataView2View2View2 *)D_L20_00220258_003ED568)->unk_170;
    }
    for (i = 0; i < 2; i++) {
        struct FinalBossParticleTextureLists *g = (struct FinalBossParticleTextureLists *)D_L20_00220258_003ED568;
        e = particle_spawn_flame(&a0->position, a2, 0x1E, s->color_40, 0, 0x7F, 0,
                              sx, sy, 0, 0.0f);
        if (e != 0) {
            e->texture = (((u8 *)g->unk_170))[5];
        }
    }
    for (j = 0; j < 2; j++) {
        struct FinalBossParticleTextureLists *g = (struct FinalBossParticleTextureLists *)D_L20_00220258_003ED568;
        e = particle_spawn_flame(&a0->position, a2, 0x1E, s->color_40, 0, 0x7F, 0,
                              sx, sy, 0, 0.0f);
        if (e != 0) {
            e->texture = (((u8 *)g->unk_170))[6];
        }
    }
    ang = fast_atan2_us(D_L20_001E2E80_003ED568[current_view_index_us].pos - a0->position.x,
                        D_L20_001E2E80_003ED568[current_view_index_us].y - a0->position.y);
    for (k = 0; k < s->unk_20; k++) {
        s32 n;
        struct Particle *q;

        n = rand_range_signed_us(2.0f, 5.0f);
        random_offset_index_final_boss_us = (random_offset_index_final_boss_us + 1) % 44;
        v1.x = a0->position.x + D_L20_002C51D0_003ED568[random_offset_index_final_boss_us] * 0.1f * s->scale;
        random_offset_index_final_boss_us = (random_offset_index_final_boss_us + 1) % 44;
        v1.y = a0->position.y + D_L20_002C51D0_003ED568[random_offset_index_final_boss_us] * 0.1f * s->scale;
        random_offset_index_final_boss_us = (random_offset_index_final_boss_us + 1) % 44;
        v1.z = a0->position.z + D_L20_002C51D0_003ED568[random_offset_index_final_boss_us] * 0.1f * s->scale;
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
        q = particle_spawn_sprite_us(&v1, &v2, rand_int_us(30, 50), s->color_48, n, 0x7F,
                              0x7F, a * 210000.0f, s->scale * 0.01f * 210000.0f, 0.004055556f, 1);
        if (q != 0) {
            struct FinalBossParticleTextureLists *g = (struct FinalBossParticleTextureLists *)D_L20_00220258_003ED568;
            q->blend = 0x44;
            q->texture = *(u8 *)g->unk_D4;
        }
        n *= -2;
        q = particle_spawn_sprite_us(&v1, &v2, rand_int_us(30, 50), s->color_4C, n, 0x30,
                              0x30, a * 6.0f * 210000.0f, s->scale * 0.02f * 210000.0f, 0.004055556f, 0);
        if (q != 0) {
            struct FinalBossParticleTextureLists *g = (struct FinalBossParticleTextureLists *)D_L20_00220258_003ED568;
            q->blend = 0x44;
            q->texture = *(u8 *)g->unk_D4;
        }
    }
    for (m = 0; m < s->unk_24; m++) {
        s32 n;

        n = rand_range_signed_us(2.0f, 5.0f);
        random_offset_index_final_boss_us = (random_offset_index_final_boss_us + 1) % 44;
        v1.x = a0->position.x + D_L20_002C51D0_003ED568[random_offset_index_final_boss_us] * 0.1f * s->scale;
        random_offset_index_final_boss_us = (random_offset_index_final_boss_us + 1) % 44;
        v1.y = a0->position.y + D_L20_002C51D0_003ED568[random_offset_index_final_boss_us] * 0.1f * s->scale;
        random_offset_index_final_boss_us = (random_offset_index_final_boss_us + 1) % 44;
        v1.z = a0->position.z + D_L20_002C51D0_003ED568[random_offset_index_final_boss_us] * 0.1f * s->scale;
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
        random_offset_index_final_boss_us = (random_offset_index_final_boss_us + 1) % 44;
        v1.x = a0->position.x + D_L20_002C51D0_003ED568[random_offset_index_final_boss_us] * 0.1f * s->scale;
        random_offset_index_final_boss_us = (random_offset_index_final_boss_us + 1) % 44;
        v1.y = a0->position.y + D_L20_002C51D0_003ED568[random_offset_index_final_boss_us] * 0.1f * s->scale;
        random_offset_index_final_boss_us = (random_offset_index_final_boss_us + 1) % 44;
        v1.z = a0->position.z + D_L20_002C51D0_003ED568[random_offset_index_final_boss_us] * 0.1f * s->scale;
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
    if (0.0f < f12) {
        v1 = a0->position;
        v1.w = s->scale * 3.0f;
        if (sphere_in_view(&v1, 0, 96.0f) > 0) {
            T_003EF550 *p = (T_003EF550 *)D_L20_002C5180_003ED568;
            p->unk_20.y = f12;
            p->unk_20.z = f12;
            p->unk_20.x = f12;
            light_moby_spawn((u8 *)p, &a0->position, 0, 0);
        }
    }
    if (0.0f < s->damage) {
        boss_explosion_damage(a0, s->damage);
    }
}
/* localdecomp:end func_L20_003ED568 */
