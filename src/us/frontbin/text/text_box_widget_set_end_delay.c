#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U version of func_003F0B48 (frontbin): NTSC-U stores the value as it is; PAL stores
   (a * 5 + 2) / 6, the same time in 50 Hz frames instead of 60 Hz ones */
/* localdecomp:start func_U_003EB598 */
typedef struct { u8 pad[0x2C]; u8 *f2C; } TextBoxEndDelayOwnerUs;
void text_box_widget_set_end_delay_us(TextBoxEndDelayOwnerUs *p, s32 a) {
    *(u16 *)(p->f2C + 0x54) = a;
}
/* localdecomp:end func_U_003EB598 */
