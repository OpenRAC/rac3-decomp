#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"

/* localdecomp:start func_L01_003BDF10 */
extern u8 zero_vector;
extern void moby_break_apart(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_killed(void *, s32, s32);
/* Breaks the carrier into pieces and reports it as killed. */
void small_carrier_break_apart(void *moby) {
    moby_break_apart(moby, 0x1FE0, &zero_vector, 1, 0x19, 0xFF, 0xB4, 0, 0.8f, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f);
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L01_003BDF10 */

/* localdecomp:start func_L01_003BDF98 */
typedef struct { u8 p0[0x31]; u8 b31; u8 p32[0x36]; u8 *f68; u8 p6C[0x29]; u8 b95; u16 h96; } S_DF98_O;
extern f32 small_carrier_bob_amplitude, small_carrier_bob_speed, small_carrier_wobble_phase_speed, small_carrier_wobble_turn_speed, small_carrier_wobble_amplitude;
__asm__(".extern D_L01_001DEA4C, 4");
__asm__(".extern D_L01_001DEA50, 4");
__asm__(".extern D_L01_001DEA54, 4");
__asm__(".extern D_L01_001DEA58, 4");
__asm__(".extern D_L01_001DEA5C, 4");
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
extern void draw_callback2_add(void *, void *);
extern void moby_draw_joint_glows(void *);
/* Per-frame visuals of the smaller carrier: drives its joint layer, counts frames, bobs and
   wobbles it and, while visible and active, queues its joint glow draw callback. */
void small_carrier_update_visuals(S_DF98_O *moby) {
    u8 *pvars = moby->f68;
    joint_layer_drive(moby, pvars + 0x270, 0, 1.0f, 0.0f);
    if (moby->h96 <= 0xFFFE) moby->h96 = moby->h96 + 1;
    moby_bob(moby, pvars + 0x300, pvars + 0x304, small_carrier_bob_amplitude, small_carrier_bob_speed * 0.017453292f * 0.020000001f, -1.0f);
    moby_wobble(moby, pvars + 0x308, pvars + 0x30C, small_carrier_wobble_amplitude * 0.017453292f, small_carrier_wobble_phase_speed * 0.017453292f * 0.020000001f, small_carrier_wobble_turn_speed * 0.017453292f * 0.020000001f);
    if (moby->b31 != 0) {
        if (moby->b95 != 0) draw_callback2_add(moby_draw_joint_glows, moby);
    }
}
/* localdecomp:end func_L01_003BDF98 */
