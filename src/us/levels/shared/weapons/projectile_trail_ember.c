#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005289D0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 pad20[0x68 - 0x20];
    /* 0x68 */ u8 *unk_68;
} O_005289D0;

extern u8 *D_L39_00296974[];
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 mp_rand_us(void);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Spawns an ember particle (`particle_spawn_ember_us`) near the moby with a random size, velocity and
 * count, in one of two colour/alpha variants, and sets its two type bytes. */
void projectile_trail_ember_us(O_005289D0 *o, void *a1) {
    vu0_v4 v0;
    vu0_v4 v10;
    TrailEmberProjectileVars *m = (TrailEmberProjectileVars *)o->unk_68;
    f32 size;
    s32 n;
    s32 color;
    s32 c;
    struct Particle *p;

    size = rand_range_mp_us(200.0f, 1000.0f);
    n = (s32)rand_range_signed_mp_us(1.0f, 3.0f);
    *(vu0_q *)&v10 = 0;
    v10.x = rand_range_mp_us(-1.0f, 1.0f);
    v10.y = rand_range_mp_us(-1.0f, 1.0f);
    v10.z = rand_range_mp_us(-1.0f, 1.0f);
    v0 = v10;
    vec_set_length_us(&v0, &v0, rand_range_mp_us(0.1f, 0.2f) * 0.016666668f);
    vec_set_length_us(&v10, a1, -rand_range_mp_us(0.0016666668f, 0.016666668f));
    vec_add_ba(&v0, &v0, &v10);
    vec_set_length_us(&v10, a1, rand_range_mp_us(0.0f, 1.0f) * m->unk_38);
    vec_add_ba(&v10, &v10, &o->pos);
    if ((mp_rand_us() & 1) != 0) {
        c = 0x40;
        color = 0;
        size = size + size;
    } else {
        color = 0x406080;
        c = 0x7F;
    }
    p = particle_spawn_ember_us(&v10, &v0, rand_int_mp_us(0x1C, 0x28), c, color, n, 273000.0f, size, 1.0f, 0.0f, 0.0f);
    if (p != 0) {
        p->texture = *D_L39_00296974[0];
        p->blend = c == 0x7F ? 0x48 : 0x44;
    }
}
/* localdecomp:end func_L39_005289D0 */
