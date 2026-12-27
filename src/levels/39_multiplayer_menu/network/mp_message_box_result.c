#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    /* 0x000 */ u8 pad_00[0x2A8];
    /* 0x2A8 */ s32 unk_2A8;
} MpMessageBoxResultBox;


/* localdecomp:start func_L39_00699828 */
/* Return the button result after the modal message box closes. */
s32 mp_message_box_result(MpMessageBoxResultBox *box) {
    return (box->unk_2A8);
}
/* localdecomp:end func_L39_00699828 */
