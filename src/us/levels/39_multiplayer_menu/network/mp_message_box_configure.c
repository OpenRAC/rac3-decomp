#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "structs/network_types.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_00696EC8 */
extern f32 mp_message_box_button_x[]; /* Asia only */
typedef struct MpMessageBoxButton MpMessageBoxButton;
typedef struct {
    char _p0[0x114];
    MpMessageBoxButton *unk_114[6];
    char _p12C[0x180];
    s32 button_count;
    f32 is_tall;
    u8 box_size;
    u8 close_on_disconnect;
} MpMessageBoxScreen;

/* Sets six slot object states from the bits of arg1: stores the count of set bits, arg3 and arg2,
 * then calls each of the six objects' virtual function at 0x1C with 3 for a set bit or 0 for a
 * clear one. */
void mp_message_box_configure_us(MpMessageBoxScreen *box, s32 buttons, u8 box_size, f32 is_tall) {
    MpMessageBoxButton *o;
    s32 b0 = buttons & 1;

    box->button_count = ((buttons >> 5) & 1) + (((buttons >> 4) & 1) + (((buttons >> 3) & 1) + (((buttons >> 2) & 1) + ASIA_OR((b0 + ((buttons >> 1) & 1)), (((buttons >> 1) & 1) + b0)))));
    box->is_tall = is_tall;
    box->box_size = box_size;
    box->close_on_disconnect = (buttons >> 6) & 1;
    o = box->unk_114[0];
    o->unk_60->unk_1C(o, b0 == 1 ? 3 : 0, 0);
    o = box->unk_114[1];
    o->unk_60->unk_1C(o, (buttons & 2) ? 3 : 0, 0);
    o = box->unk_114[2];
    o->unk_60->unk_1C(o, (buttons & 4) ? 3 : 0, 0);
    o = box->unk_114[3];
    o->unk_60->unk_1C(o, (buttons & 8) ? 3 : 0, 0);
    o = box->unk_114[4];
    o->unk_60->unk_1C(o, (buttons & 16) ? 3 : 0, 0);
    o = box->unk_114[5];
    o->unk_60->unk_1C(o, (buttons & 32) ? 3 : 0, 0);
#ifdef VERSION_ASIA
    if (box->button_count == 1) {
        o = box->unk_114[5];
        if (o->unk_04 == 3) {
            ((struct MpWidgetMethods *)o->unk_60)->set_position(o, mp_message_box_button_x[0], 0.6125f);
        }
    }
#endif
}
/* localdecomp:end func_L39_00696EC8 */
