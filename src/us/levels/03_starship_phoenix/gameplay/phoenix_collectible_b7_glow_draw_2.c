#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_003C4250 */
extern f32 D_001DEE44_sda;
__asm__(".extern D_001DEE44_sda, 4");
extern f32 D_001DEE48_sda;
__asm__(".extern D_001DEE48_sda, 4");
extern f32 D_001DEE4C_sda;
__asm__(".extern D_001DEE4C_sda, 4");
extern f32 D_001DEE50_sda;
__asm__(".extern D_001DEE50_sda, 4");
extern s32 D_001DEE54_sda;
__asm__(".extern D_001DEE54_sda, 4");
extern s32 D_001DEE58_sda;
__asm__(".extern D_001DEE58_sda, 4");
extern s32 D_001DEE5C_sda;
__asm__(".extern D_001DEE5C_sda, 4");
extern f32 D_001DEE60_sda;
__asm__(".extern D_001DEE60_sda, 4");
extern f32 D_001DEE64_sda;
__asm__(".extern D_001DEE64_sda, 4");
extern s32 D_001DEE68_sda;
__asm__(".extern D_001DEE68_sda, 4");
extern s32 D_001DEE6C_sda;
__asm__(".extern D_001DEE6C_sda, 4");
extern f32 D_001DEE70_sda;
__asm__(".extern D_001DEE70_sda, 4");
extern f32 D_001DEE74_sda;
__asm__(".extern D_001DEE74_sda, 4");
extern s32 D_001DEE78_sda;
__asm__(".extern D_001DEE78_sda, 4");
extern s32 D_001DEE7C_sda;
__asm__(".extern D_001DEE7C_sda, 4");
extern s32 D_001DEE80_sda;
__asm__(".extern D_001DEE80_sda, 4");
extern vu0_v4 D_L03_001E24C0_003C4250;
extern s32 level_frame_count_us;
__asm__(".extern D_L03_001DF540, 16");
extern s32 D_001DF540_sda;
__asm__(".extern D_001DF540_sda, 4");
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_below_us(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void particle_spawn_still_us(void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 colour_lerp_us(s32, s32, f32);

/* Emits the glowing effect for a moby: every few frames it spawns a few particles with random
 * velocities from a rotated offset, and draws four colour-blended, alpha-pulsing sprites along a
 * line toward a fixed point. */
void phoenix_collectible_b7_glow_draw_us(struct Moby *obj) {
    vu0_v4 pos, vel, random, start, delta;
    s32 i, phase, emit;
    s32 color, alpha;
    f32 factor;
    vec_rotate_by_matrix_us(&pos, &D_001DEE80_sda, obj->matrix);
    vec_add_ab(&pos, &pos, &obj->position);
    emit = rand_below_us(4);
    if (emit == 0) {
        s32 n;
        vec_random_direction_length(&vel, D_001DEE44_sda * NTSC_FRAME_TIME, D_001DEE48_sda * NTSC_FRAME_TIME);
        particle_spawn_drift(&pos, &vel, D_001DEE58_sda, D_001DEE60_sda, D_001DEE54_sda, rand_below_us(255) & 255, 0, 0x40, 0);
        for (n = 2; n >= 0; n--) {
            vec_random_direction_length(&random, D_001DEE4C_sda * NTSC_FRAME_TIME, D_001DEE50_sda * NTSC_FRAME_TIME);
            vec_add_ab(&vel, &vel, &random);
            particle_spawn_drift(&pos, &vel, D_001DEE5C_sda, D_001DEE64_sda, D_001DEE54_sda, rand_below_us(255) & 255, 0, 0x40, 0);
        }
    }
    vec_sub_ba(&start, &D_L03_001E24C0_003C4250, &pos);
    vec_set_length_us(&start, &start, -0.3f);
    vec_set_length_us(&delta, &start, 0.1f);
    vec_add_ab(&start, &start, &pos);
    for (i = 0; i < 4; i++) {
        factor = fabs_asm(0.5f - (f32)(255 - ((level_frame_count_us + i * 20) & 255)) / 255.0f);
        color = colour_lerp_us(D_001DEE68_sda, D_001DEE6C_sda, factor);
        factor = (D_001DEE70_sda + (f32)i * D_001DEE74_sda) * (obj->scale / obj->pclass->scale);
        alpha = (u8)level_frame_count_us;
        if (i & 2) alpha *= 2;
        if (i & 1) alpha = 255 - alpha;
        particle_spawn_still_us(&start, color, alpha & 255, D_001DEE7C_sda, D_001DEE78_sda, 2, 0, 0, factor);
        vec_add_ab(&start, &start, &delta);
    }
}
/* localdecomp:end func_L03_003C4250 */
