#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_33.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/particle.h"

/* localdecomp:start func_L33_0034C5D0 */
#include "vu0.h"

extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 rand_range_us(f32, f32);
extern void infector_splash_gas(void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
extern struct Hero hero_us;
extern vu0_v4 vidcomic_blob_coll_hit_point_us;
extern u8 D_L33_001E2780[];
extern u8 *D_L33_0021F618[];
extern f32 D_L33_001DD7F8_0034C5D0;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ f32 unk_C0;
} VidcomicSpitterSplatterData;

__asm__(".extern D_L33_001DD7F8_0034C5D0, 4");

/* Splatter burst of the vid-comic spitter: puffs gas where rays cast downward along its forward
   axis hit the ground, then sprays sprites and sparks from pos in randomly turned and scaled
   copies of velocity (which is modified). */
void vidcomic_spitter_splatter_us(VidcomicSpitterSplatterData *p, vu0_v4 *pos, vu0_v4 *vel) {
    vu0_v4 dir __attribute__((aligned(16)));
    vu0_v4 cur __attribute__((aligned(16)));
    vu0_v4 col __attribute__((aligned(16)));
    vu0_v4 end __attribute__((aligned(16)));
    s32 count = 2;
    s32 i;
    s32 j, k;
    struct Particle *r;
    f32 f;

    *(vu0_q *)&dir = 0;
    cur = *pos;
    dir.z = -5.0f;
    cur.x += p->unk_C0 * 2.5f;
    cur.z += 1.5f;
    for (j = 0; j < 10; j++) {
        vec_add_ab(&end, &cur, &dir);
        if (coll_line_us(&cur, &end, 2, hero_us.body_moby, 0) != 0) {
            col = vidcomic_blob_coll_hit_point_us;
            col.y += rand_range_us(-0.5f, 0.5f);
            infector_splash_gas(&col);
        }
        cur.x -= p->unk_C0 * 0.5f;
    }

    for (i = 0; i < count * 4 + 2; i++) {
        vec_rotate_axis_us(vel, vel, D_L33_001E2780, rand_range_us(-2.0f, 1.0f) * DEG_TO_RAD(1.0f));
        vec_rotate_axis_us(vel, vel, D_L33_001E2780 + 0x20, rand_range_us(-3.0f, 3.0f) * DEG_TO_RAD(1.0f));
        vec_set_length_us(vel, vel, rand_range_us(D_L33_001DD7F8_0034C5D0 * 0.25f, D_L33_001DD7F8_0034C5D0));
        r = particle_spawn_sprite_us(pos, vel, rand_int_us(30, 50), 0x5A182, rand_int_us(1, 4), 0x30, 0, 63000.004f, 42000.0f, 0.0013888889225199819f, 0);
        if (r != 0) {
            r->blend = rand_below_us(2) ? 0x48 : 0x44;
            r->texture = *D_L33_0021F618[0x1A4 / 4];
        }
    }

    for (i = 0; i < count * 4; i++) {
        vec_rotate_axis_us(vel, vel, D_L33_001E2780, rand_range_us(-0.5f, 1.0f) * DEG_TO_RAD(1.0f));
        vec_rotate_axis_us(vel, vel, D_L33_001E2780 + 0x20, rand_range_us(-1.0f, 1.0f) * DEG_TO_RAD(1.0f));
        f = D_L33_001DD7F8_0034C5D0;
        vec_set_length_us(vel, vel, rand_range_us(f * 0.25f, f - 0.1f));
        /* BUG: the limits are the wrong way round, so this is always -1. */
        r = particle_spawn_sprite_us(pos, vel, rand_int_us(30, 50), 0x5A182, rand_int_us(-1, -3), 0x20, 0, 84000.0f, 168000.0f, 0.0013888889225199819f, 0);
        if (r != 0) {
            r->blend = rand_below_us(2) ? 0x48 : 0x44;
            r->texture = *D_L33_0021F618[0x5C / 4];
        }
    }

    for (i = 0; i < count * 2 + 2; i++) {
        vec_rotate_axis_us(vel, vel, D_L33_001E2780, rand_range_us(-2.0f, 1.0f) * DEG_TO_RAD(1.0f));
        vec_rotate_axis_us(vel, vel, D_L33_001E2780 + 0x20, rand_range_us(-3.0f, 3.0f) * DEG_TO_RAD(1.0f));
        vec_set_length_us(vel, vel, rand_range_us(D_L33_001DD7F8_0034C5D0 * 0.25f, D_L33_001DD7F8_0034C5D0));
        r = particle_spawn_sprite_us(pos, vel, rand_int_us(30, 50), 0x5A182, -1, 0x30, 0, 63000.004f, 21000.0f, 0.0011111111380159855f, 0);
        if (r != 0) {
            r->blend = rand_below_us(2) ? 0x48 : 0x44;
            r->texture = *D_L33_0021F618[0x88 / 4];
        }
        f = D_L33_001DD7F8_0034C5D0;
        vec_set_length_us(vel, vel, rand_range_us(f * 0.25f, f - 0.1f));
    }

    for (k = 0; k < count * 2 + 2; k++) {
        vec_rotate_axis_us(vel, vel, D_L33_001E2780, rand_range_us(-2.0f, 1.0f) * DEG_TO_RAD(1.0f));
        vec_rotate_axis_us(vel, vel, D_L33_001E2780 + 0x20, rand_range_us(-3.0f, 3.0f) * DEG_TO_RAD(1.0f));
        vec_set_length_us(vel, vel, rand_range_us(D_L33_001DD7F8_0034C5D0 * 0.25f, D_L33_001DD7F8_0034C5D0 - 0.1f));
        particle_spawn_spark_us(pos, vel, 0x4005A182, -1.0f, -0.0055555556900799274f);
    }
}
/* localdecomp:end func_L33_0034C5D0 */
