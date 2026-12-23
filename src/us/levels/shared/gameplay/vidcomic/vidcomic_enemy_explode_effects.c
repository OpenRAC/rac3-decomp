#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_003A14F8 (src/levels/shared/L30_003A14F8.c) */
typedef int u128_t __attribute__((mode(TI)));
typedef union { u128_t q; f32 f[4]; } Vec4;

/* localdecomp:start func_L30_0039FAC8 */
#include "vu0.h"
typedef struct { Vec4 a; Vec4 b; } VidcomicExplodeShape;
typedef struct { u8 pad0[0xD4]; u8 *xD4; u8 pad1[0x16C - 0xD8]; u8 *x16C; } VidcomicParticleTextureTable;
typedef struct { u8 b0, b1, b2, b3; } VidcomicParticleHeader;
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
extern s32 func_003BD668(void *, s32);
extern void func_00388830(void *, void *, f32);
extern void func_L01_0044ED60(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_00388BF0(void *, void *);
extern void func_003888F0(void *, void *, void *);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern VidcomicParticleHeader *particle_spawn_fading_sprite(void *, s32, s32, s32, f32, f32);
extern void func_0037E2F0(void *, f32, f32);
extern VidcomicParticleHeader *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_0037E1D8(s32);
extern f32 rand_range_signed(f32, f32);
extern void func_003886C0(void *, void *, void *, f32);

static __inline__ void spawn_003A14F8(Vec4 *pos, s32 t, f32 size) {
    VidcomicParticleHeader *q;

    q = particle_spawn_sprite(pos, &D_L30_001D66B0_0039FAC8, t, D_L30_001DE9E4_0039FAC8, 0, 0x30, 0x30, size * 210000.0f, 4200.0f, -0.0008333333535119891f, 0);
    if (q != 0) {
        q->b2 = *D_L30_0021F098_0039FAC8.xD4;
    }
}

void vidcomic_enemy_explode_effects(u8 *m) {
    Vec4 v10;
    Vec4 v20;
    Vec4 v30;
    u8 mtx[0x40] __attribute__((aligned(16)));
    Vec4 v80;
    Vec4 v90;
    Vec4 vA0;
    s32 n;
    s32 i;
    s32 j;
    s32 t;
    s32 k;
    f32 f;
    f32 size;
    VidcomicParticleHeader *p;
    VidcomicParticleHeader *q;
    VidcomicExplodeShape *e;

    n = func_003BD668(m, 0);
    if (n <= 0) {
        return;
    }
    func_00388830(&v10, *(void **)(m + 0x68), vidcomic_enemy_debris_velocity_scale_us * 0.0166666675f);
    func_L01_0044ED60(m, 7, (u8 *)&v10, 0xFF, 0xB4, 0, 0, 0x23,
                      vidcomic_enemy_debris_speed_min_us, vidcomic_enemy_debris_speed_max_us, vidcomic_enemy_debris_rise_min_us, D_L30_001DEA10_0039FAC8,
                      -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
    v20.q = 0;
    v20.f[2] = 0.7f;
    v20.f[0] = -0.3f;
    func_00388BF0(mtx, m + 0xF0);
    func_003888F0(&v30, &v20, mtx);
    vec_add_ab(&v20, &v30, m + 0x10);
    t = func_0037E208(D_L30_001DE964_0039FAC8 + 10, D_L30_001DE964_0039FAC8 + 20);
    f = func_0037E250(D_L30_001DE9FC_0039FAC8 * 0.7f, D_L30_001DE9FC_0039FAC8);
    q = particle_spawn_fading_sprite(&v20, D_L30_001DE9F8_0039FAC8, D_L30_001DE9F8_0039FAC8 & 0xFFFFFF, t, f, f * 0.7f);
    if (q != 0) {
        q->b2 = *D_L30_0021F098_0039FAC8.xD4;
    }
    for (i = 0; i < vidcomic_enemy_explode_sprite_count_us; i++) {
        func_0037E2F0(&v80, 0.3f, vidcomic_enemy_explode_sprite_radius_us);
        vec_add_ba(&v80, m + 0x10, &v80);
        k = func_0037E208(-2, 2);
        p = particle_spawn_sprite(&v80, &D_L30_001D66B0_0039FAC8, vidcomic_enemy_explode_sprite_life_us, 0x7F808080, k, vidcomic_enemy_explode_sprite_alpha_us, 0, vidcomic_enemy_explode_sprite_start_size_us * 210000.0f, vidcomic_enemy_explode_sprite_end_size_us * 210000.0f, -0.0008333333535119891f, 1);
        if (p != 0) {
            if (func_0037E1D8(4) != 0) {
                p->b2 = D_L30_0021F098_0039FAC8.x16C[4];
                p->b3 = func_0037E1D8(2) != 0 ? 0x44 : 0x48;
            } else {
                p->b2 = D_L30_0021F098_0039FAC8.x16C[0];
                p->b3 = 0x48;
            }
        }
    }
    e = (VidcomicExplodeShape *)0x70000000; /* scratchpad */
    for (j = 0; j < n; j++, e++) {
        t = func_0037E208(D_L30_001DE964_0039FAC8 - 5, D_L30_001DE964_0039FAC8 + 10);
        if (e->b.f[3] == 0.0f) {
            v80.q = e->a.q;
            v80.f[3] = 1.0f;
            func_0037E2F0(&v90, 0.0f, e->a.f[3]);
            vec_add_ab(&v80, &v80, &v90);
            k = rand_range_signed(2.0f, 5.0f);
            size = func_0037E250(D_L30_001DE9E8_0039FAC8, D_L30_001DE9EC_0039FAC8) * e->a.f[3];
            particle_spawn_sprite(&v80, &D_L30_001D66B0_0039FAC8, t, D_L30_001DE9E0_0039FAC8, k, 0x7F, 0x7F, size * 210000.0f, 2100.0f, -0.0008333333535119891f, 1);
            size *= vidcomic_enemy_explode_core_size_scale_us;
            spawn_003A14F8(&v80, t, size);
        } else {
            v80.q = e->a.q;
            v90.q = e->b.q;
            v80.f[3] = 1.0f;
            v90.f[3] = 1.0f;
            func_003886C0(&vA0, &v80, &v90, func_0037E250(0.0f, 1.0f));
            vA0.f[0] += func_0037E250(-e->a.f[3] * 0.4f, e->a.f[3] * 0.4f);
            vA0.f[1] += func_0037E250(-e->a.f[3] * 0.4f, e->a.f[3] * 0.4f);
            vA0.f[2] += func_0037E250(-e->a.f[3] * 0.4f, e->a.f[3] * 0.4f);
            k = rand_range_signed(2.0f, 5.0f);
            size = func_0037E250(D_L30_001DE9E8_0039FAC8, D_L30_001DE9EC_0039FAC8) * e->a.f[3];
            particle_spawn_sprite(&vA0, &D_L30_001D66B0_0039FAC8, t, D_L30_001DE9E0_0039FAC8, k, 0x7F, 0x7F, size * 210000.0f, 2100.0f, -0.0008333333535119891f, 1);
            size *= 6.0f;
            spawn_003A14F8(&vA0, t, size);
        }
    }
}
/* localdecomp:end func_L30_0039FAC8 */
