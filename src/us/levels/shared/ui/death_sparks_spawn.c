#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_00314620 (src/levels/shared/L01_00314158.c): the particle lifetimes are
 * passed as they are and the per-frame constants are 60 Hz ones (0.000833333354f, 0.0166666675f); PAL
 * scales the lifetimes with (n * 5 + 2) / 6 and has 0.0012f and 0.02f. The first loop takes the table
 * pointer where each branch uses it, not once at the top of the loop */
/* localdecomp:start func_L01_003142F0 */
typedef struct { s32 first, second; } DeathColorPair; /* two colours (0x00BBGGRR) */
typedef struct { vu0_v4 a, b; } CollisionShapeEntry;
typedef struct { u8 pad0[0x19]; u8 b19; } DeathShapeInfo;
typedef struct { vu0_v4 pos; u8 pad10[0x450]; } Cam_00314620;
extern u8 zero_vector_us_l01[8];
extern u8 particle_type_textures_us[];
extern Cam_00314620 D_L01_001E2AC0_003142F0[];
extern s32 current_view_index_us;
extern f32 D_L01_001DC7C0_003142F0;
__asm__(".extern D_L01_001DC7C0_003142F0, 4");
void death_sparks_spawn(u8 *obj, DeathColorPair *colors, s32 c, f32 t, s32 kind) {
    extern s32 fe_func_003C2B88(void *, s32);
    extern void fe_func_00382580(void *, f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 fe_func_003824E0(f32, f32);
    extern s32 fe_func_00382498(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void fe_func_0038CDF8(void *, void *, void *, f32);
    extern s32 fe_func_00382468(s32);
    extern DeathShapeInfo *moby_reaction_vars(void *);
    extern s32 moby_random_volume_points(void *, s32, void *, s32, f32);
    extern f32 fe_func_0038D160(f32, f32);
    extern f32 fe_func_0038DAB8(f32, f32);
    extern f32 fe_func_0038D098(f32);
    extern f32 fe_func_0038D0B0(f32);
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 d;
    vu0_v4 pts[16];
    DeathShapeInfo *r;
    s32 count;
    s32 num;
    s32 k;
    s32 n;
    s32 v;

    count = fe_func_003C2B88(obj, 0);
    if (count != 0) {
        CollisionShapeEntry *e = (CollisionShapeEntry *)0x70000000;

        for (k = 0; k < count; k++, e++) {
            if (e->b.w == 0.0f) {
                u8 *p;
                f32 size;

                *(vu0_q *)&a = *(vu0_q *)&e->a;
                a.w = 1.0f;
                fe_func_00382580(&b, 0.0f, e->a.w);
                vec_add_ab(&a, &a, &b);
                n = rand_range_signed(2.0f, 5.0f);
                size = fe_func_003824E0(0.7f, 1.0f) * e->a.w;
                particle_spawn_sprite(&a, zero_vector_us_l01, fe_func_00382498(10, 15), colors->first, n, 0x7F, 0x7F, size * 210000.0f,
                                  0.01f * 210000.0f, -0.000833333354f, 1);
                n *= -2;
                p = particle_spawn_sprite(&a, zero_vector_us_l01, fe_func_00382498(10, 15), colors->second, n, 0x30, 0x30, size * 6.0f * 210000.0f,
                                  0.02f * 210000.0f, -0.000833333354f, 0);
                if (p != 0) {
                    u8 *g = particle_type_textures_us;

                    p[2] = **(u8 **)(g + 0xD4);
                    if (kind == 7) p[3] = fe_func_00382468(5) ? 0x44 : 0x48;
                }
            } else {
                u8 *p;
                f32 size;

                *(vu0_q *)&a = *(vu0_q *)&e->a;
                *(vu0_q *)&b = *(vu0_q *)&e->b;
                a.w = 1.0f;
                b.w = 1.0f;
                fe_func_0038CDF8(&d, &a, &b, fe_func_003824E0(0.0f, 1.0f));
                d.x += fe_func_003824E0(-e->a.w * 0.4f, e->a.w * 0.4f);
                d.y += fe_func_003824E0(-e->a.w * 0.4f, e->a.w * 0.4f);
                d.z += fe_func_003824E0(-e->a.w * 0.4f, e->a.w * 0.4f);
                n = rand_range_signed(2.0f, 5.0f);
                size = fe_func_003824E0(0.7f, 1.0f) * e->a.w;
                particle_spawn_sprite(&d, zero_vector_us_l01, fe_func_00382498(10, 15), colors->first, n, 0x7F, 0x7F, size * 210000.0f,
                                  0.01f * 210000.0f, -0.000833333354f, 1);
                n *= -2;
                p = particle_spawn_sprite(&d, zero_vector_us_l01, fe_func_00382498(10, 15), colors->second, n, 0x30, 0x30, size * 6.0f * 210000.0f,
                                  0.02f * 210000.0f, -0.000833333354f, 0);
                if (p != 0) {
                    u8 *g = particle_type_textures_us;

                    p[2] = **(u8 **)(g + 0xD4);
                    if (kind == 7) p[3] = fe_func_00382468(5) ? 0x44 : 0x48;
                }
            }
        }
        return;
    }
    r = moby_reaction_vars(obj);
    v = c;
    if (r != 0 && v == 0) v = r->b19;
    num = moby_random_volume_points(obj, 0x10, pts, v, D_L01_001DC7C0_003142F0);
    {
        f32 ang;
        f32 speed;
        f32 dir;
        s32 j;
        u8 *g2;

        ang = fe_func_0038D160(D_L01_001E2AC0_003142F0[current_view_index_us].pos.x - ((vu0_v4 *)(obj + 0x10))->x,
                            D_L01_001E2AC0_003142F0[current_view_index_us].pos.y - ((vu0_v4 *)(obj + 0x10))->y);
        for (j = 0; j < num; j++) {
            f32 size;
            u8 *p;
            n = rand_range_signed(2.0f, 5.0f);
            size = fe_func_003824E0(0.6f, 1.0f) * 0.1f;
            speed = fe_func_003824E0(9.0f, 12.0f);
            dir = fe_func_0038DAB8(ang, rand_range_signed(0.0f, 1.3962634f));
            speed *= 0.0166666675f;
            a.x = fe_func_0038D098(dir) * speed;
            a.y = fe_func_0038D0B0(dir) * speed;
            a.z = 0.0f;
            a.z = fe_func_003824E0(0.0f, 12.0f) * 0.0166666675f;
            particle_spawn_sprite(&pts[j], zero_vector_us_l01, fe_func_00382498(30, 50), colors->first, n, 0x7F, 0x7F, size * 210000.0f,
                                  0.01f * 210000.0f, 0.000833333354f, 1);
            g2 = particle_type_textures_us;
            n *= -2;
            p = particle_spawn_sprite(&pts[j], zero_vector_us_l01, fe_func_00382498(30, 50), colors->second, n, 0x30, 0x30, (size *= 6.0f) * 210000.0f,
                                  0.02f * 210000.0f, 0.000833333354f, 0);
            if (p != 0) {
                p[2] = **(u8 **)(g2 + 0xD4);
            }
        }
    }
}
/* localdecomp:end func_L01_003142F0 */
