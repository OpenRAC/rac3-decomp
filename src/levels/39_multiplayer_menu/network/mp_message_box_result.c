#include "common.h"

/* localdecomp:start func_L39_00699828 */
/* mp_message_box_result: (box) Return the button result at +0x2A8 after the modal message box
 * closes. */
s32 func_L39_00699828(void *box) {
    return (*(s32 *)((u8 *)box + 0x2A8));
}
/* localdecomp:end func_L39_00699828 */
