#include "common.h"
#include "names/us/frontbin.h"

/* localdecomp:start func_U_003EB578 */
typedef struct {
    u8 reserved[0x2C];
    u8 *state;
} TextBoxScrollSpeedOwnerUs;

void text_box_widget_set_scroll_speed_us(TextBoxScrollSpeedOwnerUs *owner, f32 value) {
    *(f32 *)(owner->state + 0x50) = value;
}
/* localdecomp:end func_U_003EB578 */
