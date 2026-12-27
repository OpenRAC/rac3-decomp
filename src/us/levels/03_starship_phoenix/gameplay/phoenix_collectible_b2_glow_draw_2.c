#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003BF738 */
extern s32 level_frame_count_us;
extern u8 D_L03_001E24C0_003BF738[];
extern f32 D_001DECB4_sda;
__asm__(".extern D_001DECB4_sda, 4");
extern f32 D_001DECB8_sda;
__asm__(".extern D_001DECB8_sda, 4");
extern f32 D_001DECBC_sda;
__asm__(".extern D_001DECBC_sda, 4");
extern f32 D_001DECC0_sda;
__asm__(".extern D_001DECC0_sda, 4");
extern s32 D_001DECC4_sda;
__asm__(".extern D_001DECC4_sda, 4");
extern s32 D_001DECC8_sda;
__asm__(".extern D_001DECC8_sda, 4");
extern s32 D_001DECCC_sda;
__asm__(".extern D_001DECCC_sda, 4");
extern f32 D_001DECD0_sda;
__asm__(".extern D_001DECD0_sda, 4");
extern f32 D_001DECD4_sda;
__asm__(".extern D_001DECD4_sda, 4");
extern s32 D_001DECD8_sda;
__asm__(".extern D_001DECD8_sda, 4");
extern s32 D_001DECDC_sda;
__asm__(".extern D_001DECDC_sda, 4");
extern f32 D_001DECE0_sda;
__asm__(".extern D_001DECE0_sda, 4");
extern f32 D_001DECE4_sda;
__asm__(".extern D_001DECE4_sda, 4");
extern s32 D_001DECE8_sda;
__asm__(".extern D_001DECE8_sda, 4");
extern s32 D_001DECEC_sda;
__asm__(".extern D_001DECEC_sda, 4");
extern s32 D_001DECF0_sda;
__asm__(".extern D_001DECF0_sda, 4");
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 rand_below_us(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void particle_spawn_still_us(void *, s32, s32, s32, s32, s32, s32, s32, f32);

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ u8 *unk_24;
    /* 0x28 */ u8 pad28[4];
    /* 0x2C */ f32 unk_2C;
} S_003BF738;

/* Per-frame effect for a moby: spawns bursts of particles with random velocities at a rotated
 * position offset, then draws four colour-lerped trail sprites scaled by the moby's size ratio. */
void phoenix_collectible_b2_glow_draw_us(S_003BF738 *self) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 w;
    vu0_v4 q;
    vu0_v4 r;
    s32 i;
    s32 j;
    s32 v;

    vec_rotate_by_matrix_us(&pos, &D_001DECF0_sda, (u8 *)self + 0xC0);
    vec_add_ab(&pos, &pos, (u8 *)self + 0x10);
    if (rand_below_us(4) == 0) {
        vec_random_direction_length(&vel, D_001DECB4_sda * 0.0166666675f, D_001DECB8_sda * 0.0166666675f);
        particle_spawn_drift(&pos, &vel, D_001DECC8_sda, D_001DECD0_sda, D_001DECC4_sda, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
        for (i = 0; i < 3; i++) {
            vec_random_direction_length(&w, D_001DECBC_sda * 0.0166666675f, D_001DECC0_sda * 0.0166666675f);
            vec_add_ab(&vel, &vel, &w);
            particle_spawn_drift(&pos, &vel, D_001DECCC_sda, D_001DECD4_sda, D_001DECC4_sda, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
    vec_sub_ba(&q, D_L03_001E24C0_003BF738, &pos);
    vec_set_length_us(&q, &q, -0.300000012f);
    vec_set_length_us(&r, &q, 0.100000001f);
    vec_add_ab(&q, &q, &pos);
    for (j = 0; j < 4; j++) {
        s32 col = colour_lerp_us(D_001DECD8_sda, D_001DECDC_sda,
                                fabs_asm(0.5f - (f32)(0xFF - ((level_frame_count_us + j * 20) & 0xFF)) / 255.0f));
        v = (u8)level_frame_count_us;
        if (j & 2) v = v << 1;
        if (j & 1) v = 0xFF - v;
        particle_spawn_still_us(&q, col, v & 0xFF, D_001DECEC_sda, D_001DECE8_sda, 2, 0, 0,
                          (D_001DECE0_sda + (f32)j * D_001DECE4_sda) * (self->unk_2C / *(f32 *)&((struct Moby *)self->unk_24)->pclass));
        vec_add_ab(&q, &q, &r);
    }
}
/* localdecomp:end func_L03_003BF738 */
