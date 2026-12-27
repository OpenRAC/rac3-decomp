#include "common.h"
#include "names/us/frontbin.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x54];
    /* 0x54 */ u16 unk_54;
} TextBoxEndDelayOwnerUsUnk2C;


/*
 * NTSC-U version of `text_box_widget_set_end_delay` in
 * src/frontbin/text/text_box_widget_destroy.c: (frontbin): NTSC-U stores the value as it is; PAL
 * stores (a * 5 + 2) / 6, the same time in 50 Hz frames instead of 60 Hz ones.
 */
/* localdecomp:start func_U_003EB598 */
typedef struct {
    /* 0x00 */ u8 pad[0x2C];
    /* 0x2C */ u8 *unk_2C;
} TextBoxEndDelayOwnerUs;

/* Sets how many frames scrolling text rests after it has scrolled past. */
void text_box_widget_set_end_delay_us(TextBoxEndDelayOwnerUs *p, s32 a) {
    ((TextBoxEndDelayOwnerUsUnk2C *)p->unk_2C)->unk_54 = a;
}
/* localdecomp:end func_U_003EB598 */
