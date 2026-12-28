#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/particle.h"
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern u8 *particle_type_textures_us[];
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
extern u8 hero_gravity_down_us[];
extern void vec_scale_us(vu0_q *, vu0_q *, f32);
extern s32 rand_int_us(s32, s32);
extern s32 random_next_us(void);
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/weapon.h"
extern void vec_scale_us(vu0_q *out, vu0_q *in, f32 scale);


/* localdecomp:start func_L01_00383DA0 */
#include "vu0.h"
extern s32 ryno_missile_puff_texture_type_us;
extern s32 ryno_missile_puff_texture_frame_us;
__asm__(".extern D_L01_001DDDC0, 4");
__asm__(".extern D_L01_001DDDC4, 4");
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 distance;
} RynoMissileV1PuffsVars;


/* Spawns the RY3NO missile's smoke puffs, spaced evenly from its previous position to its present
   one. */
void ryno_missile_v1_puffs_us(struct Moby *m, vu0_q *input) {
    vu0_q v[4];
    f32 distance;
    s32 count, i, spin, life, color, alpha;
    f32 size, speed;
    struct Particle *particle;

    v[0] = *input;
    distance = ((RynoMissileV1PuffsVars *)m->pvar)->distance;
    v[2] = v[0];
    count = (s32)(distance / 0.1f) / 4;
    vec_sub_ab(&v[3], &m->position, &v[0]);
    vec_set_length_us(&v[3], &v[3], distance / count);
    for (i = 0; i < count; i++) {
        spin = rand_range_signed_us(1.0f, 3.0f);
        speed = rand_range_us(0.2f, 1.0f) * NTSC_FRAME_TIME;
        vec_scale_us(&v[1], (vu0_q *)hero_gravity_down_us, -speed);
        life = rand_int_us(30, 50);
        size = rand_range_us(200.0f, 1000.0f);
        if (random_next_us() & 2) {
            alpha = 0x50;
            color = 0x404040;
        } else {
            alpha = 0x50;
            color = 0x7F7F7F;
        }
        particle = particle_spawn_ember_us(&v[2], &v[1], (life), alpha, color, spin, 21000.0f, size, 1.0f, 0.0f, 1.0f);
        vec_add_ab(&v[2], &v[2], &v[3]);
        if (particle) {
            particle->texture = particle_type_textures_us[ryno_missile_puff_texture_type_us][ryno_missile_puff_texture_frame_us];
            particle->blend = alpha == 0x40 ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L01_00383DA0 */
