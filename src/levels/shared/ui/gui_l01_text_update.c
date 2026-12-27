#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0051FF60 */

/* Calls the callback of the object, if it has one, with the second argument. Always returns 0. */
s32 gui_l01_text_update(void *object, s32 arg) {
    void (*callback)(s32) = *(void (**)(s32))((u8 *)object + 0x34);
    if (callback != 0) {
        callback(arg);
    }
    return 0;
}
/* localdecomp:end func_L01_0051FF60 */
