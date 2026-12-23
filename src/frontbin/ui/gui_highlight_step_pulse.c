#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BB530.c's earlier functions */
extern void gui_highlight_step_pulse();
extern f32 highlight_pulse_value;

extern f32 highlight_pulse_speed;
extern f32 highlight_pulse_value;
/* localdecomp:start func_003BB5D0 */
__asm__(".extern D_001D8C30, 4");
__asm__(".extern D_001D8C2C, 4");
/* Advances the highlight pulse by one frame: the phase `highlight_pulse_value` bounces between 0 and 1. */
void gui_highlight_step_pulse(void) {
    f32 velocity;
    highlight_pulse_value += highlight_pulse_speed * 0.05f;
    velocity = highlight_pulse_speed;
    if (highlight_pulse_value > 1.0f || highlight_pulse_value < 0.0f) {
        velocity = -velocity;
    }
    highlight_pulse_speed = velocity;
    highlight_pulse_value = (highlight_pulse_value > 1.0f) ? 1.0f : highlight_pulse_value;
    highlight_pulse_value = (highlight_pulse_value < 0.0f) ? 0.0f : highlight_pulse_value;
}
/* localdecomp:end func_003BB5D0 */
