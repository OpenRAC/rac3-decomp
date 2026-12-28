#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L03_003BE830 */
extern s32 level_frame_count_us;
extern u8 D_L03_001E24C0_003BE830[];
extern f32 D_001DEC64_sda;
__asm__(".extern D_001DEC64_sda, 4");
extern f32 D_001DEC68_sda;
__asm__(".extern D_001DEC68_sda, 4");
extern f32 D_001DEC6C_sda;
__asm__(".extern D_001DEC6C_sda, 4");
extern f32 D_001DEC70_sda;
__asm__(".extern D_001DEC70_sda, 4");
extern s32 D_001DEC74_sda;
__asm__(".extern D_001DEC74_sda, 4");
extern s32 D_001DEC78_sda;
__asm__(".extern D_001DEC78_sda, 4");
extern s32 D_001DEC7C_sda;
__asm__(".extern D_001DEC7C_sda, 4");
extern f32 D_001DEC80_sda;
__asm__(".extern D_001DEC80_sda, 4");
extern f32 D_001DEC84_sda;
__asm__(".extern D_001DEC84_sda, 4");
extern s32 D_001DEC88_sda;
__asm__(".extern D_001DEC88_sda, 4");
extern s32 D_001DEC8C_sda;
__asm__(".extern D_001DEC8C_sda, 4");
extern f32 D_001DEC90_sda;
__asm__(".extern D_001DEC90_sda, 4");
extern f32 D_001DEC94_sda;
__asm__(".extern D_001DEC94_sda, 4");
extern s32 D_001DEC98_sda;
__asm__(".extern D_001DEC98_sda, 4");
extern s32 D_001DEC9C_sda;
__asm__(".extern D_001DEC9C_sda, 4");
extern s32 D_001DECA0_sda;
__asm__(".extern D_001DECA0_sda, 4");
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 rand_below_us(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void particle_spawn_still_us(void *, s32, s32, s32, s32, s32, s32, s32, f32);


/* Spawns a burst of effect particles at a point offset from the moby (sometimes a random-velocity
 * group via `particle_spawn_drift`), then draws a short trail of four colour-lerped sprites toward a
 * global target. */
void phoenix_collectible_glow_draw_us(struct Moby *self) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 w;
    vu0_v4 q;
    vu0_v4 r;
    s32 i;
    s32 j;
    s32 v;

    vec_rotate_by_matrix_us(&pos, &D_001DECA0_sda, self->matrix);
    vec_add_ab(&pos, &pos, &self->position);
    if (rand_below_us(4) == 0) {
        vec_random_direction_length(&vel, D_001DEC64_sda * NTSC_FRAME_TIME, D_001DEC68_sda * NTSC_FRAME_TIME);
        particle_spawn_drift(&pos, &vel, D_001DEC78_sda, D_001DEC80_sda, D_001DEC74_sda, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
        for (i = 0; i < 3; i++) {
            vec_random_direction_length(&w, D_001DEC6C_sda * NTSC_FRAME_TIME, D_001DEC70_sda * NTSC_FRAME_TIME);
            vec_add_ab(&vel, &vel, &w);
            particle_spawn_drift(&pos, &vel, D_001DEC7C_sda, D_001DEC84_sda, D_001DEC74_sda, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
    vec_sub_ba(&q, D_L03_001E24C0_003BE830, &pos);
    vec_set_length_us(&q, &q, -0.300000012f);
    vec_set_length_us(&r, &q, 0.100000001f);
    vec_add_ab(&q, &q, &pos);
    for (j = 0; j < 4; j++) {
        s32 col = colour_lerp_us(D_001DEC88_sda, D_001DEC8C_sda,
                                fabs_asm(0.5f - (f32)(0xFF - ((level_frame_count_us + j * 20) & 0xFF)) / 255.0f));
        v = (u8)level_frame_count_us;
        if (j & 2) v = v << 1;
        if (j & 1) v = 0xFF - v;
        particle_spawn_still_us(&q, col, v & 0xFF, D_001DEC9C_sda, D_001DEC98_sda, 2, 0, 0,
                          (D_001DEC90_sda + (f32)j * D_001DEC94_sda) * (self->scale / *(f32 *)&((struct Moby *)*(u8 **)&self->pclass)->pclass));
        vec_add_ab(&q, &q, &r);
    }
}
/* localdecomp:end func_L03_003BE830 */
