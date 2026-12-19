#include "structs/mp_input.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern InputState D_001EB760;
extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);

/* localdecomp:start func_00190580 */
void func_00190580(InputReport *report)
{
    u8 *data = report->data;
    Mouse *mouse;
    MouseEvent *event;
    s32 i;

    for (i = 0; i < D_001EB760.mouseCount; i++) {
        if (D_001EB760.mice[i].device.id == report->id) {
            break;
        }
    }
    if (i < D_001EB760.mouseCount) {
        mouse = &D_001EB760.mice[i];
        event = &mouse->events[mouse->write];
        if ((mouse->device.flags & 0x8000) && *data++ != 1) {
            return;
        }
        if (report->error) {
            mouse->error = report->error;
            return;
        }
        func_001262A0(D_001EB760.lock);
        event->time = report->time;
        event->buttons = *data++;
        event->x = *data++;
        event->y = *data++;
        if (mouse->device.flags & 0x4000) {
            event->wheel = *data;
        }
        mouse->write++;
        mouse->write %= 5;
        if (mouse->write == mouse->read) {
            mouse->read++;
            mouse->read %= 5;
        } else {
            mouse->count++;
        }
        func_00126280(D_001EB760.lock);
    }
}
/* localdecomp:end func_00190580 */
