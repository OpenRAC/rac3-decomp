#include "names/us/levels/level_01.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
/* Regional counterpart using the same source pattern as `impact_burst_spawn_alt_us`. */
#include "common.h"

/* NTSC-U counterpart of func_L19_003C41F0 (src/levels/19_thran_asteroid_belt/L19_003C41F0.c) */
#include "vu0.h"

/* localdecomp:start func_L01_003CB998 */
typedef int u128_t_3C41F0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C41F0;
__asm__(".extern D_L01_001DF0B8, 4");
__asm__(".extern D_L01_001DF0C0, 4");
__asm__(".extern D_L01_001DF0C4, 4");
__asm__(".extern D_L01_001DF0C8, 4");
__asm__(".extern D_L01_001DF0CC, 4");
__asm__(".extern D_L01_001DF0D0, 4");
__asm__(".extern D_L01_001DF0D4, 4");
__asm__(".extern D_L01_001DF0D8, 4");
extern s32 bolt_shot_impact_color_us;
extern s32 bolt_shot_impact_glow_color_us;
extern f32 bolt_shot_impact_speed_min_us;
extern f32 bolt_shot_impact_speed_max_us;
extern f32 bolt_shot_impact_rise_min_us;
extern f32 bolt_shot_impact_rise_max_us;
extern f32 bolt_shot_impact_gravity_us;
extern f32 bolt_shot_impact_size_min_us;
extern f32 bolt_shot_impact_size_max_us;
extern V4_3C41F0 D_L01_001E2A40_003CB998;
extern V4_3C41F0 hero_gravity_down_us;
extern u8 *particle_type_textures_us[];
extern f32 rand_range_signed(f32, f32);
extern s32 func_0037E1D8(s32);
extern f32 func_0037E250(f32, f32);
extern void func_00389158(void *, f32, void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern f32 func_0037E2A8(void);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern u8 *particle_spawn_glow_us(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);

/* Spawns an effect at pos: n1 sparkles that fan out toward a target point with random spin, and n2
 * smoke puffs with random size and drift. */
void bolt_shot_impact_effect_us(void *p, s32 n2, s32 n1, s32 flag, u8 *obj) {
    V4_3C41F0 *pos = p;
    V4_3C41F0 axis;
    V4_3C41F0 vel;
    V4_3C41F0 dir;
    V4_3C41F0 a;
    V4_3C41F0 c;
    V4_3C41F0 d;
    s32 spin;
    s32 k;
    s32 i, j;
    s32 one;
    s32 life;
    f32 sz;
    f32 ang;
    f32 el;
    u8 *r;
    u8 *t;
    u8 *q;

    *(u128_t_3C41F0 *)&axis = 0;
    axis.z = 1.0f;
    axis.w = 1.0f;
    vec_sub_ab(&dir, &D_L01_001E2A40_003CB998, pos);
    for (i = 0; i < n1; i++) {
        {
            a = *pos;
            a.x += rand_range_signed(0.0f, 0.05f);
            a.y += rand_range_signed(0.0f, 0.05f);
            a.z += rand_range_signed(0.0f, 0.05f);
            spin = func_0037E1D8(2);
            if (spin == 0)
                spin--;
            func_00389158(&vel, func_0037E250(-1.0471976f, 1.0471976f), &dir, &axis);
            func_00388830(&vel, &vel, func_0037E250(bolt_shot_impact_speed_min_us, bolt_shot_impact_speed_max_us) * 0.0166666675f);
            vel.z = func_0037E250(bolt_shot_impact_rise_min_us, bolt_shot_impact_rise_max_us) * 0.0166666675f;
            particle_spawn_sparkle((u8 *)&a, 0x3C, func_0037E250(bolt_shot_impact_size_min_us, bolt_shot_impact_size_max_us), bolt_shot_impact_size_max_us,
                              bolt_shot_impact_color_us, 0, spin, &vel, bolt_shot_impact_gravity_us, 0);
        }
    }
    for (j = 0; j < n2; j++) {
        {
            func_003886E8(&a, &hero_gravity_down_us, -(func_0037E250(0.1f, 1.5f) * 0.0166666675f));
            k = (s32)rand_range_signed(1.0f, 2.0f);
            sz = func_0037E250(0.15f, 0.35f) * 210000.0f;
            c.x = pos->x + rand_range_signed(0.0f, 0.1f);
            c.y = pos->y + rand_range_signed(0.0f, 0.1f);
            c.z = pos->z + rand_range_signed(0.0f, 0.1f);
            r = particle_spawn_smoke_us(&c, 0.0f, 1.0f, 1.01f, sz, k, &a, 0x7F202020, 0);
            if (r != 0) {
                *(s16 *)(r + 0xA) = 0x5A;
                t = r + 0x20;
                r[0x3] = 0x44;
                r[0x9] = 0x44;
                *(f32 *)(t + 0x1C) = 5.0f;
                *(s32 *)(t + 0x4) = 3;
                t[0xA] = 0x30;
                t[0xB] = r[0xA];
            }
        }
    }
    one = 1;
    for (j = 0; j < 2; j++) {
        el = func_0037E250(-0.9599311f, -1.3962634f);
        ang = func_0037E2A8();
        func_0037E4B8(&a, func_0037E250(0.0f, 0.5f) * 0.0166666675f, ang, el);
        vec_sub_ab(&c, &D_L01_001E2A40_003CB998, pos);
        func_00388830(&c, &c, 0.3f);
        vec_add_ba(pos, pos, &c);
        sz = func_0037E250(20000.0f, 75000.0f);
        d.x = pos->x + rand_range_signed(0.0f, 0.02f);
        d.y = pos->y + rand_range_signed(0.0f, 0.02f);
        d.z = pos->z + rand_range_signed(0.01f, 0.05f);
        if (flag)
            q = particle_spawn_glow_us(&d, &a, bolt_shot_impact_color_us, bolt_shot_impact_glow_color_us, sz, 0.1f, func_0037E208(10, 20), 1, 1, -1, one);
        else
            q = particle_spawn_glow_us(&d, &a, bolt_shot_impact_color_us, bolt_shot_impact_glow_color_us, sz, 0.1f, func_0037E208(25, 60), 1, 1, -1, one);
        if (q != 0)
            q[2] = particle_type_textures_us[0x16C / 4][1];
    }
}
/* localdecomp:end func_L01_003CB998 */
