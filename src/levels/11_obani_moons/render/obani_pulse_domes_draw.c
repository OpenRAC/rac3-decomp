#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L11_003BDED0 */
typedef int q_3BDED0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BDED0;
/* No size hint for the three level tables: gcc treats them as small data (one-insn `la`),
   Ps2EeAs does not know their size and expands each `la` to lui/addiu. */
extern V4_3BDED0 obani_pulse_dome_axes[] __attribute__((section(".sdata")));
extern q_3BDED0 D_L11_001E1150[] __attribute__((section(".sdata")));
extern s32 obani_pulse_dome_tints[] __attribute__((section(".sdata")));
extern u8 obani_dome_rotation_matrix[];
extern s32 obani_pulse_dome_frame;
extern s32 obani_scene_frame[];
extern q_3BDED0 D_001DE3C0_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DE3C0_sda, 4");
extern void mat4_from_mat3(void *, void *);
extern s32 rand_below(s32);
extern void vec_set_length(void *, void *, f32);
extern void fx_ring_fan(void *, s32, s32, f32, s32, s32);

/* Draw callback: draws ten domes spreading out from a fixed point, each growing and fading over
   120 frames, 12 frames apart, in a random red to green tint picked anew each cycle. */
void obani_pulse_domes_draw(void *unused)
{
    s32 i, j, k, phase, next_phase, age, scene_frame, frame, red;
    f32 growth, alpha;

    mat4_from_mat3(obani_pulse_dome_axes, obani_dome_rotation_matrix);
    scene_frame = obani_scene_frame[0];
    if (scene_frame == 1) {
        obani_pulse_dome_frame = 1;
        for (j = 0; j < 10; j++)
            obani_pulse_dome_tints[j] = rand_below(0x14) * 12;
    }
    frame = obani_pulse_dome_frame;
    frame++;
    obani_pulse_dome_frame = frame;
    if (frame >= 120)
        obani_pulse_dome_frame = 0;

    phase = obani_pulse_dome_frame;
    for (i = 0; i < 10; i++) {
        next_phase = phase + 12;
        age = phase % 120;
        alpha = (f32)(120 - age) * 0.2f;
        growth = (f32)age * 0.1f;
        for (k = 0; k < 3; k++)
            vec_set_length(&obani_pulse_dome_axes[k], &obani_pulse_dome_axes[k], growth + 76.0f);
        D_L11_001E1150[0] = D_001DE3C0_sda[0];
        red = obani_pulse_dome_tints[i];
        fx_ring_fan(obani_pulse_dome_axes, 0x1E, ((s32)alpha << 24) | ((240 - red) << 8) | red, 0.0f, 10, 1);
        phase = next_phase;
        if (next_phase >= 120) {
            phase = next_phase - 120;
            obani_pulse_dome_tints[i] = rand_below(0x14) * 12;
        }
    }
}
/* localdecomp:end func_L11_003BDED0 */

/* localdecomp:start func_L11_003BE100 */
__asm__(".extern D_L11_001DEA50, 16");
__asm__(".extern D_L11_001DE3D0_003BE100, 16");
__asm__(".extern D_L11_001DE3D0, 4");
extern f32 obani_gravity_center[] __attribute__((section(".sdata")));
extern f32 D_L11_001DE3D0;
extern f32 D_L11_001DE3D0_003BE100[] __attribute__((section(".sdata")));
extern void obani_pulse_domes_draw(void *);
extern void draw_callback2_add(void (*)(void *), s32);

/* Moby update: keeps the draw distance at its maximum and queues the dome effect while the first
   two words at `obani_gravity_center` match those at D_L11_001DE3D0. */
void obani_pulse_domes_update(u8 *moby)
{
    if (moby[0x30] != 0xFF) {
        moby[0x30] = 0xFF;
    }
    if (obani_gravity_center[0] == D_L11_001DE3D0 && obani_gravity_center[1] == D_L11_001DE3D0_003BE100[1]) {
        draw_callback2_add(obani_pulse_domes_draw, 0);
    }
}
/* localdecomp:end func_L11_003BE100 */
