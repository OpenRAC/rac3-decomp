#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_004CA1E8 */
extern s32 str_copy_n_us(void *, s32, s32);
extern void hud_label_show_lines_us(void *, s32, s32, f32, f32);

/* Copies up to 255 characters of a string into the object, then initialises its text box at (255,
 * 80) in mode 1 with the given limit (360 if count is -1). */
void hud_l01_message_show_us(u8 *object, s32 value, s32 count) {
    s32 limit = count == -1 ? 360 : count;
    u8 *state = object + 0x4ED0;
    str_copy_n_us(object + 0x4F58, value, 255);
    hud_label_show_lines_us(state, 1, limit, 255.0f, 80.0f);
}
/* localdecomp:end func_L01_004CA1E8 */
