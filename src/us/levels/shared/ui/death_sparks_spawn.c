#include "version.h"
#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/ui_types.h"
#include "structs/particle.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `death_sparks_spawn` in src/levels/shared/ui/death_list_update.c: the particle
 * lifetimes are passed as they are and the per-frame constants are 60 Hz ones (0.000833333354f,
 * 0.0166666675f); PAL scales the lifetimes with (n * 5 + 2) / 6 and has 0.0012f and 0.02f. The
 * first loop takes the table pointer where each branch uses it, not once at the top of the loop.
 */
/* localdecomp:start func_L01_003142F0 */
typedef struct {
    /* 0x000 */ vu0_v4 pos;
    /* 0x010 */ u8 pad10[0x450];
} Cam;
extern u8 zero_vector_us_l01[8];
extern u8 particle_type_textures_us[];
extern Cam D_L01_001E2AC0_003142F0[];
extern s32 current_view_index_us;
extern f32 D_L01_001DC7C0_003142F0;

typedef struct {
    /* 0x00 */ u8 pad_00[0xD4];
    /* 0xD4 */ u8 *unk_D4;
} DeathSparksSpawnData;

typedef struct {
    /* 0x00 */ u8 pad_00[0xD4];
    /* 0xD4 */ u8 *unk_D4;
} DeathSparksSpawnDataView;


__asm__(".extern D_L01_001DC7C0_003142F0, 4");
/* Spawns two-layer sparks over a dying moby in the two given colors: on its collision spheres and
   capsules when it has any, else on up to 16 points of its surface thrown towards the camera's
   side. `t` is not used. */
void death_sparks_spawn_us(u8 *obj, DeathColorPair *colors, s32 c, f32 t, s32 kind) {
    extern s32 moby_shadow_shapes_build_to_us(void *, s32);
    extern void rand_direction_us(void *, f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern s32 fe_func_00382498(s32, s32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void fe_func_0038CDF8(void *, void *, void *, f32);
    extern s32 fe_func_00382468(s32);
    extern struct HitReaction *moby_reaction_vars(void *);
    extern s32 moby_random_volume_points(void *, s32, void *, s32, f32);
    extern f32 fe_func_0038D160(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 d;
    vu0_v4 pts[16];
    struct HitReaction *r;
    s32 count;
    s32 num;
    s32 k;
    s32 n;
    s32 v;

    count = moby_shadow_shapes_build_to_us(obj, 0);
    if (count != 0) {
        CollisionShapeEntry *e = (CollisionShapeEntry *)0x70000000;

        for (k = 0; k < count; k++, e++) {
            if (e->b.w == 0.0f) {
                struct Particle *p;
                f32 size;

                a = e->a;
                a.w = 1.0f;
                rand_direction_us(&b, 0.0f, e->a.w);
                vec_add_ab(&a, &a, &b);
                n = rand_range_signed_us(2.0f, 5.0f);
                size = rand_range_us(0.7f, 1.0f) * e->a.w;
                particle_spawn_sprite_us(&a, zero_vector_us_l01, fe_func_00382498(10, 15), colors->first, n, 0x7F, 0x7F, size * 210000.0f,
                                  0.01f * 210000.0f, -0.000833333354f, 1);
                n *= -2;
                p = particle_spawn_sprite_us(&a, zero_vector_us_l01, fe_func_00382498(10, 15), colors->second, n, 0x30, 0x30, size * 6.0f * 210000.0f,
                                  0.02f * 210000.0f, -0.000833333354f, 0);
                if (p != 0) {
                    u8 *g = particle_type_textures_us;

                    p->texture = *((DeathSparksSpawnData *)g)->unk_D4;
                    if (kind == 7) p->blend = fe_func_00382468(5) ? 0x44 : 0x48;
                }
            } else {
                struct Particle *p;
                f32 size;

                a = e->a;
                b = e->b;
                a.w = 1.0f;
                b.w = 1.0f;
                fe_func_0038CDF8(&d, &a, &b, rand_range_us(0.0f, 1.0f));
                d.x += rand_range_us(-e->a.w * 0.4f, e->a.w * 0.4f);
                d.y += rand_range_us(-e->a.w * 0.4f, e->a.w * 0.4f);
                d.z += rand_range_us(-e->a.w * 0.4f, e->a.w * 0.4f);
                n = rand_range_signed_us(2.0f, 5.0f);
                size = rand_range_us(0.7f, 1.0f) * e->a.w;
                particle_spawn_sprite_us(&d, zero_vector_us_l01, fe_func_00382498(10, 15), colors->first, n, 0x7F, 0x7F, size * 210000.0f,
                                  0.01f * 210000.0f, -0.000833333354f, 1);
                n *= -2;
                p = particle_spawn_sprite_us(&d, zero_vector_us_l01, fe_func_00382498(10, 15), colors->second, n, 0x30, 0x30, size * 6.0f * 210000.0f,
                                  0.02f * 210000.0f, -0.000833333354f, 0);
                if (p != 0) {
                    u8 *g = particle_type_textures_us;

                    p->texture = *((DeathSparksSpawnData *)g)->unk_D4;
                    if (kind == 7) p->blend = fe_func_00382468(5) ? 0x44 : 0x48;
                }
            }
        }
        return;
    }
    r = moby_reaction_vars(obj);
    v = c;
    if (r != 0 && v == 0) v = r->effect_amount;
    num = moby_random_volume_points(obj, 0x10, pts, v, D_L01_001DC7C0_003142F0);
    {
        f32 ang;
        f32 speed;
        f32 dir;
        s32 j;
        DeathSparksSpawnDataView *g2;

        ang = fe_func_0038D160(D_L01_001E2AC0_003142F0[current_view_index_us].pos.x - ((vu0_v4 *)(obj + 0x10))->x,
                            D_L01_001E2AC0_003142F0[current_view_index_us].pos.y - ((vu0_v4 *)(obj + 0x10))->y);
        for (j = 0; j < num; j++) {
            f32 size;
            struct Particle *p;
            n = rand_range_signed_us(2.0f, 5.0f);
            size = rand_range_us(0.6f, 1.0f) * 0.1f;
            speed = rand_range_us(9.0f, 12.0f);
            dir = angle_add_us(ang, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
#ifdef VERSION_KR
            a.x = fast_cos_us(dir) * NTSC_FRAME_TIME;
            a.x *= speed;
            a.y = fast_sin_us(dir) * NTSC_FRAME_TIME;
            a.y *= speed;
#else
            speed *= NTSC_FRAME_TIME;
            a.x = fast_cos_us(dir) * speed;
            a.y = fast_sin_us(dir) * speed;
#endif
            a.z = 0.0f;
            a.z = rand_range_us(0.0f, 12.0f) * NTSC_FRAME_TIME;
            particle_spawn_sprite_us(&pts[j], zero_vector_us_l01, fe_func_00382498(30, 50), colors->first, n, 0x7F, 0x7F, size * 210000.0f,
                                  0.01f * 210000.0f, 0.000833333354f, 1);
            g2 = particle_type_textures_us;
            n *= -2;
            p = particle_spawn_sprite_us(&pts[j], zero_vector_us_l01, fe_func_00382498(30, 50), colors->second, n, 0x30, 0x30, BY_VERSION((size *= 6.0f) * 210000.0f, (size *= 6.0f) * 210000.0f, size * 6.0f * 210000.0f),
                                  0.02f * 210000.0f, 0.000833333354f, 0);
            if (p != 0) {
                p->texture = *g2->unk_D4;
            }
        }
    }
}
/* localdecomp:end func_L01_003142F0 */
