#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"

/* localdecomp:start func_L11_003FCBD0 */
typedef int q_3FCBD0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3FCBD0;
/* No size hint for the three level tables: gcc treats them as small data (one-insn `la`),
   Ps2EeAs does not know their size and expands each `la` to lui/addiu. */
extern V4_3FCBD0 obani_cutscene_dome_matrix[] __attribute__((section(".sdata")));
extern q_3FCBD0 obani_cutscene_dome_position[] __attribute__((section(".sdata")));
extern s32 obani_cutscene_dome_tints[] __attribute__((section(".sdata")));
extern u8 obani_dome_rotation_matrix[];
extern s32 obani_cutscene_dome_frame;
extern s32 obani_scene_frame[];
extern q_3FCBD0 D_001D6B20_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D6B20_sda, 4");
extern void mat4_from_mat3(void *, void *);
extern s32 rand_below(s32);
extern void vec_set_length(void *, void *, f32);
extern void fx_ring_fan(void *, s32, s32, f32, s32, s32);

/* Draw callback: draws ten domes spreading out from a fixed point, each growing and fading over
   120 frames, 12 frames apart, in a random red to green tint picked anew each cycle. */
void obani_cutscene_pulse_domes_draw(void)
{
    s32 i, j, k, phase, next_phase, age, scene_frame, frame, red;
    f32 growth, alpha;

    mat4_from_mat3(obani_cutscene_dome_matrix, obani_dome_rotation_matrix);
    scene_frame = obani_scene_frame[0];
    if (scene_frame == 1) {
        obani_cutscene_dome_frame = 1;
        for (j = 0; j < 10; j++)
            obani_cutscene_dome_tints[j] = rand_below(0x14) * 12;
    }
    frame = obani_cutscene_dome_frame;
    frame++;
    obani_cutscene_dome_frame = frame;
    if (frame >= 120)
        obani_cutscene_dome_frame = 0;

    phase = obani_cutscene_dome_frame;
    for (i = 0; i < 10; i++) {
        next_phase = phase + 12;
        age = phase % 120;
        alpha = (f32)(120 - age) * 0.2f;
        growth = (f32)age * 0.1f;
        for (k = 0; k < 3; k++)
            vec_set_length(&obani_cutscene_dome_matrix[k], &obani_cutscene_dome_matrix[k], growth + 76.0f);
        obani_cutscene_dome_position[0] = D_001D6B20_sda[0];
        red = obani_cutscene_dome_tints[i];
        fx_ring_fan(obani_cutscene_dome_matrix, 0x1E, ((s32)alpha << 24) | ((240 - red) << 8) | red, 0.0f, 10, 1);
        phase = next_phase;
        if (next_phase >= 120) {
            phase = next_phase - 120;
            obani_cutscene_dome_tints[i] = rand_below(0x14) * 12;
        }
    }
}
/* localdecomp:end func_L11_003FCBD0 */
