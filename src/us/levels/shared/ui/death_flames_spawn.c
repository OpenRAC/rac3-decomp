#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

typedef struct { s32 first, second; } DeathColorPair;
typedef struct { vu0_v4 pos; u8 pad10[0x450]; } Cam_00314620;

/* NTSC-U counterpart of func_L01_00314C90. Particle lifetimes and rates use 60 Hz. */
/* localdecomp:start func_L01_003148F0 */
typedef struct { vu0_v4 a, b; } Scratch_00314C90;
typedef struct {
    u8 pad0[0x19];
    u8 b19;
} R_00314C90;
extern u8 zero_vector_us_l01[8];
extern u8 particle_type_textures_us[];
extern s32 current_view_index_us;
extern Cam_00314620 camera_transform_us[];
extern f32 D_L01_001DC7C0;
__asm__(".extern D_L01_001DC7C0, 4");
extern s32 death_flames_smoke_texture_type_us;
__asm__(".extern D_L01_001DC7CC, 4");
extern s32 death_flames_smoke_color_us;
__asm__(".extern D_L01_001DC7C8, 4");

void death_flames_spawn(u8 *obj, DeathColorPair *colors, f32 t) {
    extern R_00314C90 *moby_reaction_vars(void *);
    extern s32 func_003BD668(void *, s32);
    extern void func_0037E2F0(void *, f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_003886C0(void *, void *, void *, f32);
    extern s32 moby_random_volume_points(void *, s32, void *, s32, f32);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 pts[16];
    R_00314C90 *r;
    s32 count;
    s32 num;
    s32 k;
    s32 n;
    u8 *g;

    r = moby_reaction_vars(obj);
    if (r == 0) {
        return;
    }
    count = func_003BD668(obj, 0);
    if (count != 0) {
        Scratch_00314C90 *e = (Scratch_00314C90 *)0x70000000;

        for (k = 0; k < count; k++, e++) {
            f32 size;

            g = particle_type_textures_us;
            if (e->b.w == 0.0f) {
                u8 *p;

                *(vu0_q *)&a = *(vu0_q *)&e->a;
                a.w = 1.0f;
                func_0037E2F0(&b, 0.0f, e->a.w);
                vec_add_ab(&a, &a, &b);
                n = rand_range_signed(2.0f, 5.0f);
                size = func_0037E250(0.7f, 1.0f) * e->a.w;
                particle_spawn_sprite(&a, zero_vector_us_l01, func_0037E208(10, 15), 0x407FFF, n, 0x7F,
                                  0x7F, size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
                n *= -2;
                p = particle_spawn_sprite(&a, zero_vector_us_l01, func_0037E208(10, 15), 0x20FF, n, 0x30,
                                      0x30, (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 0);
                if (p != 0) {
                    p[2] = **(u8 **)(g + 0x198);
                }
            } else {
                u8 *p;

                *(vu0_q *)&a = *(vu0_q *)&e->a;
                *(vu0_q *)&b = *(vu0_q *)&e->b;
                a.w = 1.0f;
                b.w = 1.0f;
                func_003886C0(&c, &a, &b, func_0037E250(0.0f, 1.0f));
                c.x += func_0037E250(-e->a.w * 0.4f, e->a.w * 0.4f);
                c.y += func_0037E250(-e->a.w * 0.4f, e->a.w * 0.4f);
                c.z += func_0037E250(-e->a.w * 0.4f, e->a.w * 0.4f);
                n = rand_range_signed(2.0f, 5.0f);
                size = func_0037E250(0.7f, 1.0f) * e->a.w;
                p = particle_spawn_sprite(&c, zero_vector_us_l01, func_0037E208(10, 15), 0, n, 0x4F,
                                      0x4F, size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
                n *= -2;
                if (p != 0) {
                    p[2] = **(u8 **)(g + death_flames_smoke_texture_type_us * 4);
                    p[3] = 0x44;
                }
                p = particle_spawn_sprite(&c, zero_vector_us_l01, func_0037E208(10, 15), death_flames_smoke_color_us, n, 0x20,
                                      0x10, size * 4.0f * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 0);
                if (p != 0) {
                    p[2] = **(u8 **)(g + 0xD4);
                }
            }
        }
        return;
    }
    num = moby_random_volume_points(obj, 0x10, pts, r->b19, D_L01_001DC7C0);
    {
        f32 ang;
        f32 speed;
        f32 dir;
        s32 j;
        u8 *g2;

        ang = func_00388A28(camera_transform_us[current_view_index_us].pos.x - ((vu0_v4 *)(obj + 0x10))->x,
                            camera_transform_us[current_view_index_us].pos.y - ((vu0_v4 *)(obj + 0x10))->y);
        for (j = 0; j < num; j++) {
            f32 size;
            u8 *p;
            n = rand_range_signed(2.0f, 5.0f);
            size = func_0037E250(0.6f, 1.0f) * 0.1f;
            speed = func_0037E250(9.0f, 12.0f);
            dir = func_00389380(ang, rand_range_signed(0.0f, 1.3962634f));
            speed *= 0.0166666675f;
            a.x = func_00388960(dir) * speed;
            a.y = func_00388978(dir) * speed;
            a.z = 0.0f;
            a.z = func_0037E250(0.0f, 12.0f) * 0.0166666675f;
            particle_spawn_sprite(&pts[j], zero_vector_us_l01, func_0037E208(30, 50), 0x407FFF, n, 0x7F,
                              0x7F, size * 210000.0f, 0.01f * 210000.0f, 0.00083333335f, 1);
            g2 = particle_type_textures_us;
            n *= -2;
            p = particle_spawn_sprite(&pts[j], zero_vector_us_l01, func_0037E208(30, 50), 0x20FF, n, 0x30,
                                  0x30, (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, 0.00083333335f, 0);
            if (p != 0) {
                p[2] = **(u8 **)(g2 + 0xD4);
            }
        }
    }
}
/* localdecomp:end func_L01_003148F0 */
