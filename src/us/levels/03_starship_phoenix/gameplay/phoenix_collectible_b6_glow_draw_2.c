#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
extern u8 D_L03_001E24C0_003C3340[];
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_below_us(s32);

/* localdecomp:start func_L03_003C3340 */
extern s32 level_frame_count_us;
extern f32 phoenix_collectible_b6_spark_speed_min_us;
__asm__(".extern D_L03_001DEDF4, 4");
extern f32 phoenix_collectible_b6_spark_speed_max_us;
__asm__(".extern D_L03_001DEDF8, 4");
extern f32 phoenix_collectible_b6_trail_jitter_min_us;
__asm__(".extern D_L03_001DEDFC, 4");
extern f32 phoenix_collectible_b6_trail_jitter_max_us;
__asm__(".extern D_L03_001DEE00, 4");
extern s32 D_L03_001DEE04_003C3340;
__asm__(".extern D_L03_001DEE04_003C3340, 4");
extern s32 D_L03_001DEE08_003C3340;
__asm__(".extern D_L03_001DEE08_003C3340, 4");
extern s32 D_L03_001DEE0C_003C3340;
__asm__(".extern D_L03_001DEE0C_003C3340, 4");
extern f32 D_L03_001DEE10_003C3340;
__asm__(".extern D_L03_001DEE10_003C3340, 4");
extern f32 D_L03_001DEE14_003C3340;
__asm__(".extern D_L03_001DEE14_003C3340, 4");
extern s32 D_L03_001DEE18_003C3340;
__asm__(".extern D_L03_001DEE18_003C3340, 4");
extern s32 D_L03_001DEE1C_003C3340;
__asm__(".extern D_L03_001DEE1C_003C3340, 4");
extern f32 D_L03_001DEE20_003C3340;
__asm__(".extern D_L03_001DEE20_003C3340, 4");
extern f32 D_L03_001DEE24_003C3340;
__asm__(".extern D_L03_001DEE24_003C3340, 4");
extern s32 D_L03_001DEE28_003C3340;
__asm__(".extern D_L03_001DEE28_003C3340, 4");
extern s32 D_L03_001DEE2C_003C3340;
__asm__(".extern D_L03_001DEE2C_003C3340, 4");
extern s32 D_L03_001DEE30_003C3340;
__asm__(".extern D_L03_001DEE30_003C3340, 4");
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_random_direction_length(void *, f32, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void particle_spawn_still_us(void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 colour_lerp_us(s32, s32, f32);

static inline s32 pal_time_003C5190(s32 t) { return (t * 5 + 2) / 6; }
static inline f32 pulse_003C5190(s32 j) {
    s32 t = (level_frame_count_us + j * 20) & 0xFF;
    {
        s32 p = 255 - t;
        {
            f32 f = 0.5f - (f32)p / 255.0f;
            return fabs_asm(f);
        }
    }
}
static inline f32 ring_scale_003C5190(struct Moby *self, s32 j) {
    f32 base = D_L03_001DEE20_003C3340 + (f32)j * D_L03_001DEE24_003C3340;
    {
        f32 k = self->scale / *(f32 *)&((struct Moby *)*(u8 **)&self->pclass)->pclass;
        return base * k;
    }
}
#define LERPCOL_003C5190(a, b, t) ({ s32 _a = (a), _b = (b); f32 _t = (t); colour_lerp_us(_a, _b, _t); })
#define SPRITE_003C5190(p, c, al, x, y, s) ({ s32 _c = (c), _al = (al); f32 _s = (s); particle_spawn_still_us(p, _c, _al, x, y, 2, 0, 0, _s); })
static inline void vstep_003C5190(vu0_v4 *a, vu0_v4 *b) { vec_add_ab(a, a, b); }
static inline s32 ring_alpha_003C5190(s32 j) {
    s32 v = (u8)level_frame_count_us;
    if (j & 2) v = v << 1;
    if (j & 1) v = 255 - v;
    return v & 0xFF;
}

/* Draws the collectible's glow: now and then a burst of four drifting sparkles at a point fixed
   in the moby's frame, and every frame four pulsing ring sprites stacked behind that point as
   seen from the camera, scaled with the moby. */
void phoenix_collectible_b6_glow_draw_us(struct Moby *self) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 w;
    vu0_v4 q;
    vu0_v4 r;
    s32 i;
    s32 j;

    vec_rotate_by_matrix_us(&pos, &D_L03_001DEE30_003C3340, self->matrix);
    vec_add_ab(&pos, &pos, &self->position);
    if (rand_below_us(4) == 0) {
        vec_random_direction_length(&vel, phoenix_collectible_b6_spark_speed_min_us * NTSC_FRAME_TIME, phoenix_collectible_b6_spark_speed_max_us * NTSC_FRAME_TIME);
        particle_spawn_drift(&pos, &vel, D_L03_001DEE08_003C3340, D_L03_001DEE10_003C3340, D_L03_001DEE04_003C3340, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
        for (i = 0; i < 3; i++) {
            vec_random_direction_length(&w, phoenix_collectible_b6_trail_jitter_min_us * NTSC_FRAME_TIME, phoenix_collectible_b6_trail_jitter_max_us * NTSC_FRAME_TIME);
            vec_add_ab(&vel, &vel, &w);
            particle_spawn_drift(&pos, &vel, D_L03_001DEE0C_003C3340, D_L03_001DEE14_003C3340, D_L03_001DEE04_003C3340, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
    vec_sub_ba(&q, D_L03_001E24C0_003C3340, &pos);
    vec_set_length_us(&q, &q, -0.300000012f);
    vec_set_length_us(&r, &q, 0.100000001f);
    vec_add_ab(&q, &q, &pos);
    for (j = 0; j < 4; j++) {
        s32 col = LERPCOL_003C5190(D_L03_001DEE18_003C3340, D_L03_001DEE1C_003C3340, pulse_003C5190(j));
        SPRITE_003C5190(&q, col, ring_alpha_003C5190(j), D_L03_001DEE2C_003C3340, D_L03_001DEE28_003C3340, ring_scale_003C5190(self, j));
        vstep_003C5190(&q, &r);
    }
}
/* localdecomp:end func_L03_003C3340 */
