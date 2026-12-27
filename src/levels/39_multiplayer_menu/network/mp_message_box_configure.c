#include "common.h"
#include "names/levels/level_39.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_00699690 */
typedef struct MpMessageBoxButton MpMessageBoxButton;
typedef struct {
    char _p0[0x114];
    MpMessageBoxButton *unk_114[6];
    char _p12C[0x180];
    s32 button_count;
    f32 box_size;
    u8 is_tall;
    u8 close_on_disconnect;
} MpMessageBoxScreen;

extern f32 mp_message_box_middle_button_x __attribute__((section(".data")));

/* Sets up the message box (screen 11) before it opens. button_mask enables the buttons: bit 0
   Yes, 1 No, 2 OK, 3 Cancel, 4 Retry, 5 Disconnect (enabled state 3, disabled 0; the same bits
   come back as the result). Bit 6 makes the box close with result 0x40 when the connection
   drops. Stores the button count, the tall flag and the size, and moves a lone Disconnect button
   to a fixed position. */
void mp_message_box_configure(MpMessageBoxScreen *menu, s32 button_mask, u8 tall, f32 size) {
    MpMessageBoxButton *button;
    s32 yes_bit = button_mask & 1;

    menu->button_count = ((button_mask >> 5) & 1) + (((button_mask >> 4) & 1) + (((button_mask >> 3) & 1) + (((button_mask >> 2) & 1) + (yes_bit + ((button_mask >> 1) & 1)))));
    menu->box_size = size;
    menu->is_tall = tall;
    menu->close_on_disconnect = (button_mask >> 6) & 1;
    button = menu->unk_114[0];
    button->unk_60->unk_1C(button, yes_bit == 1 ? 3 : 0, 0);
    button = menu->unk_114[1];
    button->unk_60->unk_1C(button, (button_mask & 2) ? 3 : 0, 0);
    button = menu->unk_114[2];
    button->unk_60->unk_1C(button, (button_mask & 4) ? 3 : 0, 0);
    button = menu->unk_114[3];
    button->unk_60->unk_1C(button, (button_mask & 8) ? 3 : 0, 0);
    button = menu->unk_114[4];
    button->unk_60->unk_1C(button, (button_mask & 16) ? 3 : 0, 0);
    button = menu->unk_114[5];
    button->unk_60->unk_1C(button, (button_mask & 32) ? 3 : 0, 0);
    if (menu->button_count == 1) {
        button = menu->unk_114[5];
        if (button->unk_04 == 3) {
            button->unk_60->unk_28(button, mp_message_box_middle_button_x, 0.6125f);
        }
    }
}
/* localdecomp:end func_L39_00699690 */
