#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/hero_types.h"
#include "structs/particle.h"


/* localdecomp:start func_L30_0039FAC8 */
#include "vu0.h"
extern VidcomicParticleTextureTable D_L30_0021F098_0039FAC8;
extern u8 D_L30_001D66B0_0039FAC8;
extern f32 vidcomic_enemy_debris_velocity_scale_us;
__asm__(".extern D_L30_001DEA30, 4");
extern f32 D_L30_001DEA10_0039FAC8;
__asm__(".extern D_L30_001DEA10_0039FAC8, 4");
extern f32 vidcomic_enemy_debris_rise_min_us;
__asm__(".extern D_L30_001DEA0C, 4");
extern f32 vidcomic_enemy_debris_speed_min_us;
__asm__(".extern D_L30_001DEA04, 4");
extern f32 vidcomic_enemy_debris_speed_max_us;
__asm__(".extern D_L30_001DEA08, 4");
extern s32 D_L30_001DE964_0039FAC8;
__asm__(".extern D_L30_001DE964_0039FAC8, 4");
extern f32 D_L30_001DE9FC_0039FAC8;
__asm__(".extern D_L30_001DE9FC_0039FAC8, 4");
extern s32 D_L30_001DE9F8_0039FAC8;
__asm__(".extern D_L30_001DE9F8_0039FAC8, 4");
extern s32 vidcomic_enemy_explode_sprite_count_us;
__asm__(".extern D_L30_001DEA1C, 4");
extern f32 vidcomic_enemy_explode_sprite_radius_us;
__asm__(".extern D_L30_001DEA24, 4");
extern f32 vidcomic_enemy_explode_sprite_start_size_us;
__asm__(".extern D_L30_001DEA28, 4");
extern f32 vidcomic_enemy_explode_sprite_end_size_us;
__asm__(".extern D_L30_001DEA2C, 4");
extern s32 vidcomic_enemy_explode_sprite_life_us;
__asm__(".extern D_L30_001DEA20, 4");
extern u8 vidcomic_enemy_explode_sprite_alpha_us;
__asm__(".extern D_L30_001DEA18, 4");
extern f32 vidcomic_enemy_explode_core_size_scale_us;
__asm__(".extern D_L30_001DEA14, 4");
extern f32 D_L30_001DE9E8_0039FAC8;
__asm__(".extern D_L30_001DE9E8_0039FAC8, 4");
extern f32 D_L30_001DE9EC_0039FAC8;
__asm__(".extern D_L30_001DE9EC_0039FAC8, 4");
extern s32 D_L30_001DE9E0_0039FAC8;
__asm__(".extern D_L30_001DE9E0_0039FAC8, 4");
extern s32 D_L30_001DE9E4_0039FAC8;
__asm__(".extern D_L30_001DE9E4_0039FAC8, 4");
extern s32 moby_shadow_shapes_build_to_us(void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void crate_debris_spawn_us(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void matrix_from_angles_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern struct Particle *particle_spawn_fading_sprite(void *, s32, s32, s32, f32, f32);
extern void rand_direction_us(void *, f32, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 rand_below_us(s32);
extern f32 rand_range_signed_us(f32, f32);
extern void vec3_lerp_us(void *, void *, void *, f32);

/* Spawns one large additive-style sprite particle of the explosion at a point and gives it the
   texture at `crawler_particle_texture_table`+0xD4. */
static __inline__ void spawn_003A14F8(GatlingVec4 *pos, s32 t, f32 size) {
    struct Particle *q;

    q = particle_spawn_sprite_us(pos, &D_L30_001D66B0_0039FAC8, t, D_L30_001DE9E4_0039FAC8, 0, 0x30, 0x30, size * 210000.0f, 4200.0f, -0.0008333333535119891f, 0);
    if (q != 0) {
        q->texture = *D_L30_0021F098_0039FAC8.unk_D4;
    }
}

/* Spawns the explosion of a vid-comic enemy: a light flash of debris, a glow,
   `vidcomic_enemy_explode_sprite_count` random sprites, and a burst on each of the moby's
   collision shapes (spheres when the second vector's w is 0, otherwise a random point between the
   two ends). */
void vidcomic_enemy_explode_effects_us(struct Moby *m) {
    GatlingVec4 v10;
    GatlingVec4 v20;
    GatlingVec4 v30;
    u8 mtx[0x40] __attribute__((aligned(16)));
    GatlingVec4 v80;
    GatlingVec4 v90;
    GatlingVec4 vA0;
    s32 n;
    s32 i;
    s32 j;
    s32 t;
    s32 k;
    f32 f;
    f32 size;
    struct Particle *p;
    struct Particle *q;
    VidcomicExplodeShape *e;

    n = moby_shadow_shapes_build_to_us(m, 0);
    if (n <= 0) {
        return;
    }
    vec_set_length_us(&v10, m->pvar, vidcomic_enemy_debris_velocity_scale_us * NTSC_FRAME_TIME);
    crate_debris_spawn_us(m, 7, (u8 *)&v10, 0xFF, 0xB4, 0, 0, 0x23,
                      vidcomic_enemy_debris_speed_min_us, vidcomic_enemy_debris_speed_max_us, vidcomic_enemy_debris_rise_min_us, D_L30_001DEA10_0039FAC8,
                      -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
    v20.q = 0;
    v20.f[2] = 0.7f;
    v20.f[0] = -0.3f;
    matrix_from_angles_us(mtx, &m->rotation);
    vec4_transform_us(&v30, &v20, mtx);
    vec_add_ab(&v20, &v30, &m->position);
    t = rand_int_us(D_L30_001DE964_0039FAC8 + 10, D_L30_001DE964_0039FAC8 + 20);
    f = rand_range_us(D_L30_001DE9FC_0039FAC8 * 0.7f, D_L30_001DE9FC_0039FAC8);
    q = particle_spawn_fading_sprite(&v20, D_L30_001DE9F8_0039FAC8, D_L30_001DE9F8_0039FAC8 & 0xFFFFFF, t, f, f * 0.7f);
    if (q != 0) {
        q->texture = *D_L30_0021F098_0039FAC8.unk_D4;
    }
    for (i = 0; i < vidcomic_enemy_explode_sprite_count_us; i++) {
        rand_direction_us(&v80, 0.3f, vidcomic_enemy_explode_sprite_radius_us);
        vec_add_ba(&v80, &m->position, &v80);
        k = rand_int_us(-2, 2);
        p = particle_spawn_sprite_us(&v80, &D_L30_001D66B0_0039FAC8, vidcomic_enemy_explode_sprite_life_us, 0x7F808080, k, vidcomic_enemy_explode_sprite_alpha_us, 0, vidcomic_enemy_explode_sprite_start_size_us * 210000.0f, vidcomic_enemy_explode_sprite_end_size_us * 210000.0f, -0.0008333333535119891f, 1);
        if (p != 0) {
            if (rand_below_us(4) != 0) {
                p->texture = D_L30_0021F098_0039FAC8.unk_16C[4];
                p->blend = rand_below_us(2) != 0 ? 0x44 : 0x48;
            } else {
                p->texture = D_L30_0021F098_0039FAC8.unk_16C[0];
                p->blend = 0x48;
            }
        }
    }
    e = (VidcomicExplodeShape *)0x70000000; /* scratchpad */
    for (j = 0; j < n; j++, e++) {
        t = rand_int_us(D_L30_001DE964_0039FAC8 - 5, D_L30_001DE964_0039FAC8 + 10);
        if (e->b.f[3] == 0.0f) {
            v80.q = e->a.q;
            v80.f[3] = 1.0f;
            rand_direction_us(&v90, 0.0f, e->a.f[3]);
            vec_add_ab(&v80, &v80, &v90);
            k = rand_range_signed_us(2.0f, 5.0f);
            size = rand_range_us(D_L30_001DE9E8_0039FAC8, D_L30_001DE9EC_0039FAC8) * e->a.f[3];
            particle_spawn_sprite_us(&v80, &D_L30_001D66B0_0039FAC8, t, D_L30_001DE9E0_0039FAC8, k, 0x7F, 0x7F, size * 210000.0f, 2100.0f, -0.0008333333535119891f, 1);
            size *= vidcomic_enemy_explode_core_size_scale_us;
            spawn_003A14F8(&v80, t, size);
        } else {
            v80.q = e->a.q;
            v90.q = e->b.q;
            v80.f[3] = 1.0f;
            v90.f[3] = 1.0f;
            vec3_lerp_us(&vA0, &v80, &v90, rand_range_us(0.0f, 1.0f));
            vA0.f[0] += rand_range_us(-e->a.f[3] * 0.4f, e->a.f[3] * 0.4f);
            vA0.f[1] += rand_range_us(-e->a.f[3] * 0.4f, e->a.f[3] * 0.4f);
            vA0.f[2] += rand_range_us(-e->a.f[3] * 0.4f, e->a.f[3] * 0.4f);
            k = rand_range_signed_us(2.0f, 5.0f);
            size = rand_range_us(D_L30_001DE9E8_0039FAC8, D_L30_001DE9EC_0039FAC8) * e->a.f[3];
            particle_spawn_sprite_us(&vA0, &D_L30_001D66B0_0039FAC8, t, D_L30_001DE9E0_0039FAC8, k, 0x7F, 0x7F, size * 210000.0f, 2100.0f, BY_VERSION(-(0.05f / 60.0f), -(0.05f / 60.0f), -0.0008333333535119891f), 1);
#ifdef VERSION_KR
            {
                struct Particle *q = particle_spawn_sprite_us(&vA0, &D_L30_001D66B0_0039FAC8, t, D_L30_001DE9E4_0039FAC8, 0, 0x30, 0x30, size * 1260000.0f, 4200.0f, -0.0008333333535119891f, 0);
                if (q != 0) {
                    q->texture = *D_L30_0021F098_0039FAC8.unk_D4;
                }
            }
#else
            size *= 6.0f;
            spawn_003A14F8(&vA0, t, size);
#endif
        }
    }
}
/* localdecomp:end func_L30_0039FAC8 */
