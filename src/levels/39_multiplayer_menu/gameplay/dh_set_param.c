#include "common.h"

/* localdecomp:start func_L39_004DD340 */
typedef struct DhSetParamView_004DD340 {
    char _p0[0x4];
    s32 params;
} DhSetParamView_004DD340;
extern s32 func_L39_004E48A8(s32, s32, s32, s32, s32, s32, s32);

/* dh_set_param: Store length bytes of data for DH parameter id in group 0x12. Return the store
 * status. */
s32 func_L39_004DD340(void *dh, s32 id, void *data, s32 length) {
    return func_L39_004E48A8(((DhSetParamView_004DD340 *)dh)->params, 0x12, id, 2, (s32)data, length, 0x12);
}
/* localdecomp:end func_L39_004DD340 */
