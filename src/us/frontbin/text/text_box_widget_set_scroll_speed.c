#include "common.h"
#include "names/us/frontbin.h"

/* localdecomp:start func_U_003EB578 */
typedef struct {
    u8 reserved[0x2C];
    u8 *state;
} TextBoxScrollSpeedOwnerUs;

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 unk_50;
} TextBoxScrollSpeedOwnerUsState;


/* Sets the text box's scroll speed per frame; the value is multiplied by 5/6, the 60 Hz to 50 Hz
   factor. */
void text_box_widget_set_scroll_speed_us(TextBoxScrollSpeedOwnerUs *owner, f32 value) {
    ((TextBoxScrollSpeedOwnerUsState *)owner->state)->unk_50 = value;
}
/* localdecomp:end func_U_003EB578 */
