#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
} ObjView;


/* localdecomp:start func_L39_005DBAC8 */
/*
 * Returns the word at +8 of the object arg0. Nothing in src/ calls it directly.
 */
s32 func_L39_005DBAC8(ObjView *obj) {
    return (obj->unk_08);
}
/* localdecomp:end func_L39_005DBAC8 */
