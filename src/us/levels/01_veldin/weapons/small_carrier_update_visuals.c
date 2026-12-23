#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003BDF98 (src/levels/01_veldin/L01_003BDF10.c): 0.02 -> 0.0166667 */
/* localdecomp:start func_L01_003BC750 */
typedef struct { u8 p0[0x31]; u8 b31; u8 p32[0x36]; u8 *f68; u8 p6C[0x29]; u8 b95; u16 h96; } S_DF98_O;
extern f32 small_carrier_bob_amplitude_us, small_carrier_bob_speed_us, small_carrier_wobble_phase_speed_us, small_carrier_wobble_turn_speed_us, small_carrier_wobble_amplitude_us;
__asm__(".extern D_L01_001DEA8C, 4");
__asm__(".extern D_L01_001DEA90, 4");
__asm__(".extern D_L01_001DEA94, 4");
__asm__(".extern D_L01_001DEA98, 4");
__asm__(".extern D_L01_001DEA9C, 4");
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
extern void draw_callback2_add(void *, void *);
extern void moby_draw_joint_glows(void *);

/* Per-frame update: drives the joint layer with joint_layer_drive, bumps the age counter up to
 * 0xFFFF, updates two joint rotations from global angles, and queues draw_callback2_add for
 * `moby_draw_joint_glows` when visible. */
void small_carrier_update_visuals_us(S_DF98_O *a0) {
    u8 *d = a0->f68;
    joint_layer_drive(a0, d + 0x270, 0, 1.0f, 0.0f);
    if (a0->h96 <= 0xFFFE) a0->h96 = a0->h96 + 1;
    moby_bob(a0, d + 0x300, d + 0x304, small_carrier_bob_amplitude_us, small_carrier_bob_speed_us * 0.017453292f * 0.0166666675f, -1.0f);
    moby_wobble(a0, d + 0x308, d + 0x30C, small_carrier_wobble_amplitude_us * 0.017453292f, small_carrier_wobble_phase_speed_us * 0.017453292f * 0.0166666675f, small_carrier_wobble_turn_speed_us * 0.017453292f * 0.0166666675f);
    if (a0->b31 != 0) {
        if (a0->b95 != 0) draw_callback2_add(moby_draw_joint_glows, a0);
    }
}
/* localdecomp:end func_L01_003BC750 */
