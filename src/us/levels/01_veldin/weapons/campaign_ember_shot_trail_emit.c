#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/veldin_records.h"

#include "vu0.h"
#include "structs/moby.h"
extern void vec_scale_us(void *, void *, f32);
extern void campaign_ember_shot_trail_emit_us();

/* localdecomp:start func_L01_0035AF18 */
#include "vu0.h"
extern u8 *particle_type_textures_us[];
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void gravity_direction_us(void *, void *, s32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 random_next_us(void);
extern struct CampaignEmberShotParticle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 rand_below_us(s32);
extern void vec_jitter_us(f32 *, f32);
extern struct CampaignEmberShotParticle *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

/* Spawns a trail of ember particles along a moby's velocity between two points, plus an occasional
 * fire puff, with random life, size and a blue tint. */
void campaign_ember_shot_trail_emit_us(struct Moby *m, vu0_v4 *pa, vu0_v4 *pb) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 v30;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 *vel;
    f32 len;
    s32 n;
    s32 i;
    a = *pa;
    vel = m->pvar;
    b = *pb;
    len = vec_length_us(vel);
    n = (s32)(len / 0.1f);
    c = b;
    vec_sub_ab(&d, &a, &b);
    vec_set_length_us(&d, &d, len / (f32)n);
    gravity_direction_us(&m->position, &v60, 1);
    for (i = 0; i < n / 2; i++) {
        s32 life = (s32)rand_range_signed_us(1.0f, 3.0f);
        s32 r;
        s32 size;
        s32 color;
        struct CampaignEmberShotParticle *p;
        f32 s = rand_range_us(0.1f, 0.2f) * 0.0166666675f;
        vec_scale_us(&v30, &v60, -s);
        r = rand_int_us(3, 6);
        if (random_next_us() & 2) {
            size = 0x40;
            color = 0x407FFF;
        } else {
            size = 0x60;
            color = 0x4040FF;
        }
        p = particle_spawn_ember_us(&c, &v30, r, size, color, life, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&c, &c, &d);
        if (p != 0) {
            p->unk_02 = *particle_type_textures_us[0x5C / 4];
            p->unk_03 = (size == 0x40) ? 0x48 : 0x44;
        }
    }
    if (rand_below_us(2)) {
        s32 color;
        s32 x;
        struct CampaignEmberShotParticle *p;
        vec_scale_us(&v70, vel, -0.0333333351f);
        color = 0x7F80DFFF;
        vec_jitter_us(&v70.x, 0.10000000894f);
        v70.z += 0.05000000447f;
        if (rand_below_us(2)) color = 0x7F407FFF;
        x = rand_int_us(10, 20);
        p = particle_spawn_fire_puff_us(&m->position, &v70, color, 0xFF, x, 0, -1, -1, 0, 94500.0f);
        if (p != 0) {
            p->unk_2C = 0.00166666671f;
            p->unk_02 = *particle_type_textures_us[0xD4 / 4];
        }
    }
}
/* localdecomp:end func_L01_0035AF18 */
