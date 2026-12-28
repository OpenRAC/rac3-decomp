#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/enemies_types.h"

/*
 * NTSC-U version of `carrier_update_visuals` in src/levels/01_veldin/enemies/carrier_update.c.
 * Constants changed from PAL to NTSC-U: 0.0432 -> 0.03; 0.432 -> 0.3; 0.02 -> 0.0166667.
 */
/* localdecomp:start func_L01_003AF490 */
extern f32 carrier_wobble_phase_speed_us, carrier_wobble_turn_speed_us, carrier_wobble_amplitude_us;
__asm__(".extern D_L01_001DE57C, 4");
__asm__(".extern D_L01_001DE580, 4");
__asm__(".extern D_L01_001DE584, 4");
extern s32 D_L01_001D6694_003AF490;
__asm__(".extern D_L01_001D6694_003AF490, 16");
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
extern void draw_callback2_add(void *, void *);
extern void carrier_glows_draw(void *);

/* Per-frame update: drives the moby's joint layer, counts up its frame counter (capped at 0xFFFF),
 * applies a rotation from three global angle values, and queues a draw callback while it is active
 * and visible. */
void carrier_update_visuals_us(CarrierUpdateView *a0) {
    u8 *d = a0->pvars;
    joint_layer_drive(a0, d + 0x240, 0, 0.0299999993f, 0.300000012f);
    if (a0->state_time <= 0xFFFE) a0->state_time = a0->state_time + 1;
    moby_wobble(a0, d + 0x2D8, d + 0x2DC, carrier_wobble_amplitude_us * DEG_TO_RAD(1.0f), carrier_wobble_phase_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, carrier_wobble_turn_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    if (D_L01_001D6694_003AF490 == 0) {
        if (a0->in_view != 0) {
            if (a0->behavior != 0) draw_callback2_add(carrier_glows_draw, a0);
        }
    }
}
/* localdecomp:end func_L01_003AF490 */
