#include "common.h"

/* localdecomp:start func_L39_00699690 */
/*
 * mp_message_box_configure: Prepares the message box the message box screen (screen 11) before
 * it opens. The mask arg1 enables the buttons: bit 0 Yes, bit 1 No, bit 2 OK, bit 3 Cancel, bit
 * 4 Retry and bit 5 Disconnect (an enabled button gets the state 3, a disabled one 0; the same
 * values come back as the result). Bit 6 sets the extra flag (+0x2B5): the box then closes by
 * itself with the result 0x40 when the connection drops. It counts the enabled buttons
 * (+0x2AC), stores the tall flag arg2 and the size parameter arg3, and, when exactly one button
 * is enabled and it is the last (Disconnect), moves it to a fixed position.
 */
typedef struct S3_00699690 S3_00699690;
typedef struct {
    char _p0[0x1C];
    void (*f1C)(S3_00699690 *, s32, s32);
    char _p20[0x8];
    void (*f28)(S3_00699690 *, f32, f32);
} S2_00699690;
struct S3_00699690 {
    char _p0[0x4];
    s32 f4;
    char _p8[0x58];
    S2_00699690 *f60;
};
typedef struct {
    char _p0[0x114];
    S3_00699690 *f114[6];
    char _p12C[0x180];
    s32 button_count;
    f32 box_size;
    u8 is_tall;
    u8 close_on_disconnect;
} S1_00699690;

extern f32 D_L39_002480D4 __attribute__((section(".data")));

/* Sets up the message box (screen 11) before it opens. button_mask enables the buttons: bit 0
   Yes, 1 No, 2 OK, 3 Cancel, 4 Retry, 5 Disconnect (enabled state 3, disabled 0; the same bits
   come back as the result). Bit 6 makes the box close with result 0x40 when the connection
   drops. Stores the button count, the tall flag and the size, and moves a lone Disconnect button
   to a fixed position. */
void func_L39_00699690(S1_00699690 *menu, s32 button_mask, u8 tall, f32 size) {
    S3_00699690 *button;
    s32 yes_bit = button_mask & 1;

    menu->button_count = ((button_mask >> 5) & 1) + (((button_mask >> 4) & 1) + (((button_mask >> 3) & 1) + (((button_mask >> 2) & 1) + (yes_bit + ((button_mask >> 1) & 1)))));
    menu->box_size = size;
    menu->is_tall = tall;
    menu->close_on_disconnect = (button_mask >> 6) & 1;
    button = menu->f114[0];
    button->f60->f1C(button, yes_bit == 1 ? 3 : 0, 0);
    button = menu->f114[1];
    button->f60->f1C(button, (button_mask & 2) ? 3 : 0, 0);
    button = menu->f114[2];
    button->f60->f1C(button, (button_mask & 4) ? 3 : 0, 0);
    button = menu->f114[3];
    button->f60->f1C(button, (button_mask & 8) ? 3 : 0, 0);
    button = menu->f114[4];
    button->f60->f1C(button, (button_mask & 16) ? 3 : 0, 0);
    button = menu->f114[5];
    button->f60->f1C(button, (button_mask & 32) ? 3 : 0, 0);
    if (menu->button_count == 1) {
        button = menu->f114[5];
        if (button->f4 == 3) {
            button->f60->f28(button, D_L39_002480D4, 0.6125f);
        }
    }
}
/* localdecomp:end func_L39_00699690 */
