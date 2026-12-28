#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gui_highlight_step_pulse();
/* --- end of declarations from other files --- */

/* declarations of 3BB948.c's earlier functions */
extern f32 highlight_pulse_value;

extern f32 highlight_pulse_speed;
/* localdecomp:start func_003BB988 */
__asm__(".extern D_001D8C30, 4");
__asm__(".extern D_001D8C2C, 4");
/* Advances the highlight pulse: moves `highlight_pulse_value` between 0 and 1 by 0.05 times `highlight_pulse_speed` each
   call, reversing direction at either end. */
void gui_highlight_step_pulse(void) {
    f32 value, speed;
    highlight_pulse_value += highlight_pulse_speed * 0.05f;
    speed = highlight_pulse_speed;
    if (highlight_pulse_value > 1.0f || highlight_pulse_value < 0.0f) speed = -speed;
    highlight_pulse_speed = speed;
#ifdef VERSION_KR
    value = highlight_pulse_value < 1.0f ? highlight_pulse_value : 1.0f;
    highlight_pulse_value = 0.0f < value ? value : 0.0f;
#else
    value = (highlight_pulse_value > 1.0f) ? 1.0f : highlight_pulse_value;
    highlight_pulse_value = value;
    {
        f32 z = 0.0f;
        if (!(value < z)) z = value;
        highlight_pulse_value = z;
    }
#endif
}
/* localdecomp:end func_003BB988 */
