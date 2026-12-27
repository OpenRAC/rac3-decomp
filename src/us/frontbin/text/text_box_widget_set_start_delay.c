#include "common.h"
#include "names/us/frontbin.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x4C];
    /* 0x4C */ u16 unk_4C;
} TextBoxStartDelayOwnerUsUnk2C;


/*
 * NTSC-U version of `text_box_widget_set_start_delay` in
 * src/frontbin/text/text_box_widget_destroy.c: (frontbin): NTSC-U stores the value as it is; PAL
 * stores (a * 5 + 2) / 6, the same time in 50 Hz frames instead of 60 Hz ones.
 */
/* localdecomp:start func_U_003EB588 */
typedef struct {
    /* 0x00 */ u8 pad[0x2C];
    /* 0x2C */ u8 *unk_2C;
} TextBoxStartDelayOwnerUs;

/* Sets how many frames scrolling text waits before it starts to move. */
void text_box_widget_set_start_delay_us(TextBoxStartDelayOwnerUs *p, s32 a) {
    ((TextBoxStartDelayOwnerUsUnk2C *)p->unk_2C)->unk_4C = a;
}
/* localdecomp:end func_U_003EB588 */
