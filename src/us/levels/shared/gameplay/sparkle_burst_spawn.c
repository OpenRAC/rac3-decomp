#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L02_003B2960 */
extern s32 level_frame_count_florana_us;
extern u8 D_L02_001E1300_003B2960[];
extern f32 glow_particle_speed_min_us;
__asm__(".extern D_L02_001DDF54, 4");
extern f32 glow_particle_speed_max_us;
__asm__(".extern D_L02_001DDF58, 4");
extern f32 glow_particle_jitter_min_us;
__asm__(".extern D_L02_001DDF5C, 4");
extern f32 glow_particle_jitter_max_us;
__asm__(".extern D_L02_001DDF60, 4");
extern s32 glow_particle_life_us;
__asm__(".extern D_L02_001DDF64, 4");
extern s32 glow_particle_color_us;
__asm__(".extern D_L02_001DDF68, 4");
extern s32 glow_particle_second_color_us;
__asm__(".extern D_L02_001DDF6C, 4");
extern f32 glow_particle_size_us;
__asm__(".extern D_L02_001DDF70, 4");
extern f32 glow_particle_second_size_us;
__asm__(".extern D_L02_001DDF74, 4");
extern s32 glow_ring_color_from_us;
__asm__(".extern D_L02_001DDF78, 4");
extern s32 glow_ring_color_to_us;
__asm__(".extern D_L02_001DDF7C, 4");
extern f32 glow_ring_base_size_us;
__asm__(".extern D_L02_001DDF80, 4");
extern f32 glow_ring_size_step_us;
__asm__(".extern D_L02_001DDF84, 4");
extern s32 D_L02_001DDF88;
__asm__(".extern D_L02_001DDF88, 4");
extern s32 D_L02_001DDF8C;
__asm__(".extern D_L02_001DDF8C, 4");
extern s32 glow_collectible_glow_offset_us;
__asm__(".extern D_L02_001DDF90, 4");
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 rand_below_us(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void particle_spawn_still_us(void *, s32, s32, s32, s32, s32, s32, s32, f32);


/* Ring sprites of the PAL build: the ring brightness runs on (t * 5 + 2) / 6, the 50 Hz time
   of the NTSC-U (0xFF - t) / 255. The helpers are the original's: inline and macro scopes put the
   ring loop over haifa's 100-insn region limit (notes count), so sched1 keeps every block on its
   own (no interblock motion) and loop.c leaves 255 in the loop (the alpha flip stays a branch). */
static inline f32 pulse(s32 j) {
    s32 t = (level_frame_count_florana_us + j * 20) & 0xFF;
    {
        s32 p = 255 - t;
        {
            f32 f = 0.5f - (f32)p / 255.0f;
            return fabs_asm(f);
        }
    }
}
static inline f32 ring_scale(struct Moby *self, s32 j) {
    f32 base = glow_ring_base_size_us + (f32)j * glow_ring_size_step_us;
    {
        f32 k = self->scale / *(f32 *)&((struct Moby *)*(u8 **)&self->pclass)->pclass;
        return base * k;
    }
}
#define LERPCOL(a, b, t) ({ s32 _a = (a), _b = (b); f32 _t = (t); colour_lerp_us(_a, _b, _t); })
#define SPRITE(p, c, al, x, y, s) ({ s32 _c = (c), _al = (al); f32 _s = (s); particle_spawn_still_us(p, _c, _al, x, y, 2, 0, 0, _s); })
static inline void vstep(vu0_v4 *a, vu0_v4 *b) { vec_add_ab(a, a, b); }
static inline s32 ring_alpha(s32 j) {
    s32 v = (u8)level_frame_count_florana_us;
    if (j & 2) v = v << 1;
    if (j & 1) v = 255 - v;
    return v & 0xFF;
}

/* Draws the object's glow: now and then sends out drifting particles from a point in front of it,
   then draws four pulsing ring sprites stepped away from the camera. */
void glow_collectible_florana_draw_us(struct Moby *self) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 w;
    vu0_v4 q;
    vu0_v4 r;
    s32 i;
    s32 j;

    vec_rotate_by_matrix_us(&pos, &glow_collectible_glow_offset_us, self->matrix);
    vec_add_ab(&pos, &pos, &self->position);
    if (rand_below_us(4) == 0) {
        vec_random_direction_length(&vel, glow_particle_speed_min_us * NTSC_FRAME_TIME, glow_particle_speed_max_us * NTSC_FRAME_TIME);
        particle_spawn_drift(&pos, &vel, glow_particle_color_us, glow_particle_size_us, glow_particle_life_us, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
        for (i = 0; i < 3; i++) {
            vec_random_direction_length(&w, glow_particle_jitter_min_us * NTSC_FRAME_TIME, glow_particle_jitter_max_us * NTSC_FRAME_TIME);
            vec_add_ab(&vel, &vel, &w);
            particle_spawn_drift(&pos, &vel, glow_particle_second_color_us, glow_particle_second_size_us, glow_particle_life_us, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
    vec_sub_ba(&q, D_L02_001E1300_003B2960, &pos);
    vec_set_length_us(&q, &q, -0.300000012f);
    vec_set_length_us(&r, &q, 0.100000001f);
    vec_add_ab(&q, &q, &pos);
    for (j = 0; j < 4; j++) {
        s32 col = LERPCOL(glow_ring_color_from_us, glow_ring_color_to_us, pulse(j));
        SPRITE(&q, col, ring_alpha(j), D_L02_001DDF8C, D_L02_001DDF88, ring_scale(self, j));
        vstep(&q, &r);
    }
}
/* localdecomp:end func_L02_003B2960 */
