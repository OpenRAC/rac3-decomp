#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union { u128_t q; f32 f[4]; } Vec4;

/* localdecomp:start func_L30_003A14F8 */
#include "vu0.h"
typedef struct { Vec4 a; Vec4 b; } VidcomicExplodeShape;
typedef struct { u8 pad0[0xD4]; u8 *xD4; u8 pad1[0x16C - 0xD8]; u8 *x16C; } VidcomicParticleTextureTable;
typedef struct { u8 b0, b1, b2, b3; } VidcomicParticleHeader;
extern VidcomicParticleTextureTable crawler_particle_texture_table;
extern u8 zero_vector;
extern f32 vidcomic_enemy_debris_velocity_scale;
__asm__(".extern D_L30_001DE9F0, 4");
extern f32 vidcomic_enemy_debris_rise_max;
__asm__(".extern D_L30_001DE9D0, 4");
extern f32 vidcomic_enemy_debris_rise_min;
__asm__(".extern D_L30_001DE9CC, 4");
extern f32 vidcomic_enemy_debris_speed_min;
__asm__(".extern D_L30_001DE9C4, 4");
extern f32 vidcomic_enemy_debris_speed_max;
__asm__(".extern D_L30_001DE9C8, 4");
extern s32 vidcomic_enemy_halo_life;
__asm__(".extern D_L30_001DE924, 4");
extern f32 vidcomic_enemy_explode_glow_size;
__asm__(".extern D_L30_001DE9BC, 4");
extern s32 vidcomic_enemy_explode_glow_color;
__asm__(".extern D_L30_001DE9B8, 4");
extern s32 vidcomic_enemy_explode_sprite_count;
__asm__(".extern D_L30_001DE9DC, 4");
extern f32 vidcomic_enemy_explode_sprite_radius;
__asm__(".extern D_L30_001DE9E4, 4");
extern f32 vidcomic_enemy_explode_sprite_start_size;
__asm__(".extern D_L30_001DE9E8, 4");
extern f32 vidcomic_enemy_explode_sprite_end_size;
__asm__(".extern D_L30_001DE9EC, 4");
extern s32 vidcomic_enemy_explode_sprite_life;
__asm__(".extern D_L30_001DE9E0, 4");
extern u8 vidcomic_enemy_explode_sprite_alpha;
__asm__(".extern D_L30_001DE9D8, 4");
extern f32 vidcomic_enemy_explode_core_size_scale;
__asm__(".extern D_L30_001DE9D4, 4");
extern f32 vidcomic_enemy_explode_shape_size_min;
__asm__(".extern D_L30_001DE9A8, 4");
extern f32 vidcomic_enemy_explode_shape_size_max;
__asm__(".extern D_L30_001DE9AC, 4");
extern s32 vidcomic_enemy_explode_shape_color;
__asm__(".extern D_L30_001DE9A0, 4");
extern s32 vidcomic_enemy_explode_core_color;
__asm__(".extern D_L30_001DE9A4, 4");
extern s32 func_003C2B88(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void matrix_from_angles(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern VidcomicParticleHeader *particle_spawn_fading_sprite(void *, s32, s32, s32, f32, f32);
extern void rand_direction(void *, f32, f32);
extern VidcomicParticleHeader *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern void vec3_lerp(void *, void *, void *, f32);

/* Spawns one large additive-style sprite particle of the explosion at a point and gives it the
   texture at `crawler_particle_texture_table`+0xD4. */
static __inline__ void spawn_003A14F8(Vec4 *position, s32 life, f32 size) {
    VidcomicParticleHeader *particle;

    particle = particle_spawn_sprite(position, &zero_vector, life, vidcomic_enemy_explode_core_color, 0, 0x30, 0x30, size * 210000.0f, 4200.0f, -0.0012f, 0);
    if (particle != 0) {
        particle->b2 = *crawler_particle_texture_table.xD4;
    }
}

/* Spawns the explosion of a vid-comic enemy: a light flash of debris, a glow, `vidcomic_enemy_explode_sprite_count`
   random sprites, and a burst on each of the moby's collision shapes (spheres when the second
   vector's w is 0, otherwise a random point between the two ends). */
void vidcomic_enemy_explode_effects(u8 *moby) {
    Vec4 debris_velocity;
    Vec4 glow_position;
    Vec4 glow_offset;
    u8 rotation[0x40] __attribute__((aligned(16)));
    Vec4 point;
    Vec4 point_b;
    Vec4 mid_point;
    s32 shape_count;
    s32 i;
    s32 j;
    s32 life;
    s32 spin;
    f32 glow_size;
    f32 size;
    VidcomicParticleHeader *particle;
    VidcomicParticleHeader *glow;
    VidcomicExplodeShape *shape;

    shape_count = func_003C2B88(moby, 0);
    if (shape_count <= 0) {
        return;
    }
    vec_set_length(&debris_velocity, *(void **)(moby + 0x68), vidcomic_enemy_debris_velocity_scale * 0.020000001f);
    func_L01_00451FE0(moby, 7, (u8 *)&debris_velocity, 0xFF, 0xB4, 0, 0, 0x23,
                      vidcomic_enemy_debris_speed_min, vidcomic_enemy_debris_speed_max, vidcomic_enemy_debris_rise_min, vidcomic_enemy_debris_rise_max,
                      -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
    glow_position.q = 0;
    glow_position.f[2] = 0.7f;
    glow_position.f[0] = -0.3f;
    matrix_from_angles(rotation, moby + 0xF0);
    vec4_transform(&glow_offset, &glow_position, rotation);
    vec_add_ab(&glow_position, &glow_offset, moby + 0x10);
    life = (rand_int(vidcomic_enemy_halo_life + 10, vidcomic_enemy_halo_life + 20) * 5 + 2) / 6;
    glow_size = rand_range(vidcomic_enemy_explode_glow_size * 0.7f, vidcomic_enemy_explode_glow_size);
    glow = particle_spawn_fading_sprite(&glow_position, vidcomic_enemy_explode_glow_color, vidcomic_enemy_explode_glow_color & 0xFFFFFF, life, glow_size, glow_size * 0.7f);
    if (glow != 0) {
        glow->b2 = *crawler_particle_texture_table.xD4;
    }
    for (i = 0; i < vidcomic_enemy_explode_sprite_count; i++) {
        rand_direction(&point, 0.3f, vidcomic_enemy_explode_sprite_radius);
        vec_add_ba(&point, moby + 0x10, &point);
        spin = rand_int(-2, 2);
        particle = particle_spawn_sprite(&point, &zero_vector, vidcomic_enemy_explode_sprite_life, 0x7F808080, spin, vidcomic_enemy_explode_sprite_alpha, 0, vidcomic_enemy_explode_sprite_start_size * 210000.0f, vidcomic_enemy_explode_sprite_end_size * 210000.0f, -0.0012f, 1);
        if (particle != 0) {
            if (rand_below(4) != 0) {
                particle->b2 = crawler_particle_texture_table.x16C[4];
                particle->b3 = rand_below(2) != 0 ? 0x44 : 0x48;
            } else {
                particle->b2 = crawler_particle_texture_table.x16C[0];
                particle->b3 = 0x48;
            }
        }
    }
    shape = (VidcomicExplodeShape *)0x70000000; /* scratchpad */
    for (j = 0; j < shape_count; j++, shape++) {
        life = (rand_int(vidcomic_enemy_halo_life - 5, vidcomic_enemy_halo_life + 10) * 5 + 2) / 6;
        if (shape->b.f[3] == 0.0f) {
            point.q = shape->a.q;
            point.f[3] = 1.0f;
            rand_direction(&point_b, 0.0f, shape->a.f[3]);
            vec_add_ab(&point, &point, &point_b);
            spin = rand_range_signed(2.0f, 5.0f);
            size = rand_range(vidcomic_enemy_explode_shape_size_min, vidcomic_enemy_explode_shape_size_max) * shape->a.f[3];
            particle_spawn_sprite(&point, &zero_vector, life, vidcomic_enemy_explode_shape_color, spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f, -0.0012f, 1);
            size *= vidcomic_enemy_explode_core_size_scale;
            spawn_003A14F8(&point, life, size);
        } else {
            point.q = shape->a.q;
            point_b.q = shape->b.q;
            point.f[3] = 1.0f;
            point_b.f[3] = 1.0f;
            vec3_lerp(&mid_point, &point, &point_b, rand_range(0.0f, 1.0f));
            mid_point.f[0] += rand_range(-shape->a.f[3] * 0.4f, shape->a.f[3] * 0.4f);
            mid_point.f[1] += rand_range(-shape->a.f[3] * 0.4f, shape->a.f[3] * 0.4f);
            mid_point.f[2] += rand_range(-shape->a.f[3] * 0.4f, shape->a.f[3] * 0.4f);
            spin = rand_range_signed(2.0f, 5.0f);
            size = rand_range(vidcomic_enemy_explode_shape_size_min, vidcomic_enemy_explode_shape_size_max) * shape->a.f[3];
            particle_spawn_sprite(&mid_point, &zero_vector, life, vidcomic_enemy_explode_shape_color, spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f, -0.0012f, 1);
            size *= 6.0f;
            spawn_003A14F8(&mid_point, life, size);
        }
    }
}
/* localdecomp:end func_L30_003A14F8 */
