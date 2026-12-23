#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005C6E90 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_005C6E90;

typedef struct {
    V_005C6E90 v;
    s32 color;
    s32 endcolor;
    u8 a;
    u8 c;
    u8 b;
    u8 life;
    f32 size;
} FireballParticleData;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 color;
    u8 f8;
    u8 f9;
    s16 life;
    f32 fC;
    V_005C6E90 pos;
    FireballParticleData q;
} FireballParticle;

extern f32 frame_time_fraction_mp;
extern f32 render_time_fraction_mp;
extern u8 *fireball_texture_mp[];
extern s32 rand_below_mp(s32);
extern void *part_alloc(s32);
extern s32 mp_rand(void);
extern f32 rand_range_mp(f32, f32);
extern void vec_set_length(void *, void *, f32);

/* from rac2-decomp's func_002BBCB0 */
/* Spawns a type 11 particle whose velocity is `vel` plus a random offset of length `jitter`.
   Returns 0 when `life` is 0 or no particle is free; when the frame time runs high it also skips
   spawns at random, and spawns none above 1.0 of `frame_time_fraction_mp` or `render_time_fraction_mp`. */
void *func_L39_005C6E90(V_005C6E90 *pos, V_005C6E90 *vel, s32 color, s32 endcolor, s32 life, s32 a,
                        s32 b, f32 size, f32 jitter, s32 c) {
    FireballParticle *particle;
    FireballParticleData *data;
    V_005C6E90 offset;
    V_005C6E90 random_dir;

    if (life == 0) {
        return 0;
    }
    if ((0.85f < frame_time_fraction_mp || 0.85f < render_time_fraction_mp) && rand_below_mp(3) == 0) {
        return 0;
    }
    if ((0.9f < frame_time_fraction_mp || 0.9f < render_time_fraction_mp) && rand_below_mp(2) == 0) {
        return 0;
    }
    if ((1.0f < frame_time_fraction_mp || 1.0f < render_time_fraction_mp) && rand_below_mp(1) == 0) {
        return 0;
    }
    particle = part_alloc(0xB);
    if (particle != 0) {
        particle->pos = *pos;
        particle->color = color;
        particle->f9 = 0xA4;
        particle->f3 = rand_below_mp(100) < 20 ? 0x44 : 0x48;
        particle->f1 = 0;
        particle->fC = 0;
        particle->f8 = mp_rand();
        particle->f2 = *fireball_texture_mp[0];
        data = &particle->q;
        random_dir = (V_005C6E90){0};
        random_dir.x = rand_range_mp(-1.0f, 1.0f);
        random_dir.y = rand_range_mp(-1.0f, 1.0f);
        random_dir.z = rand_range_mp(-1.0f, 1.0f);
        offset = random_dir;
        vec_set_length(&offset, &offset, jitter);
        vec_add_ab(&data->v, vel, &offset);
        data->v.w = jitter * 0.75f;
        particle->life = life;
        data->life = life;
        data->a = a;
        data->size = size;
        data->color = color;
        data->endcolor = endcolor;
        data->b = b;
        data->c = c;
    }
    return particle;
}
/* localdecomp:end func_L39_005C6E90 */
