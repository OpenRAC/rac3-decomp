#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
} ObjView2;


/* localdecomp:start func_L39_0066DD80 */
/* Returns the word of the object arg0. */
s32 func_L39_0066DD80(ObjView2 *obj) {
    return (obj->unk_18);
}
/* localdecomp:end func_L39_0066DD80 */
