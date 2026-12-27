#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "structs/vehicles_types.h"
#include "structs/particle.h"

extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L18_00322EB0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ VehicleShotL18UpdateView *vars;
} M_00323518;
extern u8 *vehicle_shot_trail_texture_us __attribute__((section(".data")));
extern f32 rand_range_signed_us(f32, f32);
extern s32 random_next_us(void);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Emits one particle of the shot's trail somewhere along dir behind the moby, randomly either a
   dark large one or a lighter smaller one. */
void vehicle_shot_l18_emit_trail_us(M_00323518 *m, vu0_v4 *dir) {
    VehicleShotL18UpdateView *p = m->vars;
    vu0_v4 vel;
    vu0_v4 pos;
    f32 size;
    s32 n;
    s32 alpha;
    s32 color;
    struct Particle *q;

    size = rand_range_us(200.0f, 1000.0f);
    n = rand_range_signed_us(1.0f, 3.0f);
    pos = (vu0_v4){0};
    pos.x = rand_range_us(-1.0f, 1.0f);
    pos.y = rand_range_us(-1.0f, 1.0f);
    pos.z = rand_range_us(-1.0f, 1.0f);
    vel = pos;
    vec_set_length_us(&vel, &vel, rand_range_us(0.1f, 0.2f) * 0.016666668f);
    vec_set_length_us(&pos, dir, -rand_range_us(0.0016666668f, 0.016666668f));
    vec_add_ba(&vel, &vel, &pos);
    vec_set_length_us(&pos, dir, rand_range_us(0.0f, 1.0f) * p->unk_38);
    vec_add_ba(&pos, &pos, &m->pos);
    if (random_next_us() & 1) {
        alpha = 0x40;
        color = 0;
        size += size;
    } else {
        color = 0x406080;
        alpha = 0x7F;
    }
    q = particle_spawn_ember_us(&pos, &vel, rand_int_us(0x1C, 0x28), alpha, color, n, 273000.0f, size, 1.0f, 0.0f, 0.0f);
    if (q != 0) {
        q->texture = *vehicle_shot_trail_texture_us;
        q->blend = alpha == 0x7F ? 0x48 : 0x44;
    }
}
/* localdecomp:end func_L18_00322EB0 */
