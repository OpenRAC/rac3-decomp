#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"

/* localdecomp:start func_L04_00353C08 */
extern vu0_v4 D_L04_001E2840_00353C08;
extern u8 D_L04_001D66B0_00353C08;
__asm__(".extern D_L04_001D66B0_00353C08, 64");
extern u8 *particle_type_textures_marcadia_us[];
extern u8 *glow_textures_marcadia_us[];
extern u8 *burst_textures_marcadia_us[];
extern u8 *sprite_textures_marcadia_us[];

extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_set_length_us(void *, void *, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void particle_spawn_glare_us(void *, void *, s32, f32);
extern struct Particle *particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);

/* Spawns the burst where an energy bolt ends: sprite particles thrown towards the camera, a few
   glares and five colored particle bursts. color_a to color_e are particle colors and size is the
   burst size. */
void energy_bolt_burst_us(void *self, s32 a1, s32 a2, s32 a3, f32 ang, s32 p5, s32 p6) {
    u8 *o = self;
    vu0_v4 d;
    vu0_v4 e;
    f32 base;
    f32 sa;
    f32 sb;
    f32 raw;
    f32 th;
    s32 life;
    s32 n;
    s32 m;
    s32 i1;
    s32 i2;
    struct Particle *p;
    struct Particle *q;

    vec_sub_ab(&d, &D_L04_001E2840_00353C08, o);
    base = fast_atan2_us(d.x, d.y);
    for (n = 5; n >= 0; n--) {
        life = (s32)rand_range_signed_us(2.0f, 5.0f);
        sa = rand_range_us(0.6f, 1.0f) * 0.3f;
        raw = rand_range_us(9.0f, 12.0f) * 0.3f;
        th = angle_add_us(base, rand_range_signed_us(0.0f, 1.3962634f));
        sb = raw * 0.016666668f;
        e.x = fast_cos_us(th) * sb;
        e.y = fast_sin_us(th) * sb;
        e.z = 0.0f;
        raw = rand_range_us(0.0f, 12.0f) * 0.3f;
        e.z = raw * 0.016666668f;
        i1 = rand_int_us(30, 50);
        particle_spawn_sprite_us(o, &e, i1, a2, life, 0x7F, 0x7F, sa * 210000.0f, 630.0f, 0.0040555559f, 1);
        life = -(life << 1);
        i2 = rand_int_us(30, 50);
        sa = sa * 6.0f;
        q = particle_spawn_sprite_us(o, &e, i2, a2, life, 0x30, 0x30, sa * 210000.0f, 1260.0f, 0.0040555559f, 0);
        if (q != 0) {
            q->texture = *particle_type_textures_marcadia_us[0xD4 / 4];
        }
    }
    vec_sub_ba(&e, &D_L04_001E2840_00353C08, o);
    vec_set_length_us(&e, &e, rand_range_us(0.05f, 0.1f));
    for (m = 0; m < 6; m++) {
        e.x += rand_range_us(-0.03f, 0.03f);
        e.y += rand_range_us(-0.03f, 0.03f);
        e.z += rand_range_us(0.0f, 0.03f);
        particle_spawn_glare_us(o, &e, rand_int_us(25, 40), 0.0040555559f);
    }
    particle_spawn_burst(o, 0x28, 0.1f, 0.85f, a3, 2, 4, &D_L04_001D66B0_00353C08, 0, 1, 6, 1);
    p = particle_spawn_burst(o, 0x1E, 0.4f, 1.75f, p5, 2, 0, &D_L04_001D66B0_00353C08, 0, 0, 6, 1);
    if (p != 0) {
        p->texture = sprite_textures_marcadia_us[0][2];
    }
    particle_spawn_burst(o, 0x28, 0.15f, 1.35f, p6, 0, 2, &D_L04_001D66B0_00353C08, 0, 4, 6, 1);
    p = particle_spawn_burst(o, 0x1B, 0.5f, ang, a1, 2, 0, &D_L04_001D66B0_00353C08, 3, 0, 6, 1);
    if (p != 0) {
        p->texture = glow_textures_marcadia_us[0][2];
    }
    p = particle_spawn_burst(o, 0x1B, 0.3f, ang - 0.5f, a1, 1, -2, &D_L04_001D66B0_00353C08, 3, 4, 6, 1);
    if (p != 0) {
        p->texture = burst_textures_marcadia_us[0][4];
    }
}
/* localdecomp:end func_L04_00353C08 */
